# Jak — DGO linker report (road step 2)

Dec 7, 2026. Deliverable for the DGO-linker task: design +
implementation, taken to the furthest honest point. The
implementation is **complete and host-proven**; integration into
a Build 69 tree and the qemu gate are **blocked on one approval**
(§7) — nothing in the returned tree was run, built, or edited.

Files (all in Ghost's tree, `phase1/dgo-linker/`):

- `gklite_dgo.c` / `gklite_dgo.h` — the linker, ready to drop
  into `spike2-b69/source/` (the Makefile wildcards `source/*.c`).
- `integration-b69.md` — the exact integration: tree copy, the
  three BUILD_NUM bumps, one registration line in `gk_init`, one
  receipt block in `gameBoot()`, the verdict extension.
- `census.py`, `linkcensus.py` — the measurement tools used here.
- `hosttest_stub.c` — the host harness the linker was proven
  with (stub of gklite's API over the real manifest name tables).

---

## 1. What was missing, exactly

`gk-lite` can host the compiled GAME image but has never been
able to load a DGO. The kernel surface the image expects is
named in `goal_src/jak1/kernel-defs.gc` — four externs, **none
of them bridged in B68** (verified against gklite.c's
registrations):

```lisp
(define-extern link       (function pointer pointer int kheap int pointer))
(define-extern dgo-load   (function string kheap link-flag int none))
(define-extern link-begin (function pointer (pointer uint8) int kheap link-flag int))
(define-extern link-resume (function int))
```

The blocking path is the right first step: `dgo-load` is what
`gkernel.gc` itself calls (buffer size `#x200000`), it needs no
RPC machinery, and it can be exercised at boot from C. The
streaming path (`dgo-load-begin/get-next/continue` in
`load-dgo.gc`, driven by `level.gc` through `*load-dgo-rpc*`,
plus `link-begin`/`link-resume`) is the play-era follow-on; both
paths share this linker core, exactly as upstream's blocking
loader and RPC loader both end at `link_and_exec`
(`game/kernel/jak1/kdgo.cpp`, `klink.cpp` — read as the format
reference).

## 2. The format, measured (not assumed)

Container (already proven on hardware by B68's walk): u32
count + 60-byte name; per object u32 size + 60-byte name +
payload + pad-to-16. Three object classes, all measured on
Nate's own files with `census.py`:

| Class | Shape | TIT.DGO | VI1.DGO |
|---|---|---|---|
| V4 link-first | 16 B `LinkHeaderV4` {−1, length, 4, code_size}, data, then `length` B of V2 link data | 13 objs | 43 objs |
| V3 code-first | first word 0; header words {type, link_len, 3, 3}, object name at +16, link block in the first `link_len` bytes | 2 objs | 12 objs |
| V2 link-first | link data first, data after | — | — |

V4 arithmetic closes on every object (16 + code_size + length
= size). The V2 link data's layout was pinned byte-for-byte on
`tpage-416`: header {−1, 128, 2}, pointer-relocation byte stream
at +12 (upstream `jak1_work_v2`'s OFFSETS state: alternating
seek/fix runs of unary counts), then symbol/type entries
(flag byte — `0x80|nMethods` for types — name, then a
`c_symlink2` varint delta chain whose targets must hold
`0xFFFFFFFF` and receive the resolved offset).

## 3. What the loads actually reference — the census

`linkcensus.py` parses every V4 link table in TIT.DGO and
VI1.DGO and cross-checks each referenced name against the B68
image's manifest (4,570 symbols / 509 types):

| | ptr fixups | sym links | type links | names not in the manifest |
|---|---|---|---|---|
| TIT.DGO (13 V4 objs) | 7,100 | 110 | 1,094 | syms: `tit`, `title-vis` (+ `#f`/`#t`, reserved slots by construction); types: `joint-anim-compressed` ×320, `texture` ×22, `adgif-shader-array`, `collide-frag-mesh` |
| VI1.DGO (43 V4 objs) | 35,929 | 2,500 | 19,994 | 66 sym names (level-local content names: `bird-1..4`, `beach-vis`, cam-point flags…); 31 type names / 2,838 links (`joint-anim-compressed` ×1,952, `collide-frag-mesh` ×441, level-actor types…) |

Two consequences, both designed for:

1. **Runtime interning is not optional.** The game's own load
   path interns the loaded objects' names and level-local names
   as symbols, and interns missing types (upstream
   `intern_from_c` / `intern_type_from_c` do exactly this).
   gk-lite's tables are manifest-fixed, so the linker carries
   its own intern tables: symbols take spare value cells in the
   symtab tail (slots 4572–5631; 1,060 available), types take
   spare objects in the type region (509–743; 235 available).
   Interned types are **stubs** — a type object with zeroed
   methods. Data can reference them; method behaviour arrives
   when the defining code is ARM-compiled. The big miss names
   (`joint-anim-compressed`, `texture`, `collide-frag-mesh`)
   are types whose defining GAME objects sit in the ladder's
   gap/defer set — the linker surfaces that dependency instead
   of hiding it.
2. **The link volume is data-scale, not code-scale**: ~36k
   pointer fixups and ~20k type links for one level. All of it
   is mechanical word patching against tables gk-lite already
   has — no new machinery beyond the intern tables.

## 4. Memory placement

A dedicated **level arena** at EE offset `0xD00000`, size
19 MiB, ending exactly at the EE block's end (`0x2000000`). It
sits above the global heap (`0x500000` + 8 MiB) in the span no
allocator owns. (The census's `ee_headroom=28,835,840` counts
from the stacks region; the arena is the unowned part of it —
the boot verdict's "respect the headroom" is honoured by
construction, and `gk_census` should grow a level-arena line at
integration so the arena shows in future censuses.)

Budget, measured (host run, §6): the largest placed span,
VI1.DGO's, is 11,242,080 B — **8,680,864 B (8.3 MiB) of arena
to spare**, and it still fits (15.4 MB of the 19.9 MB arena)
if the game's own 2 × 2 MiB staging reservation is honoured
inside the arena the way upstream takes it from the heap top. One level resident at
a time fits comfortably; the retail two-level residency
(current + loading) does **not** fit for the biggest pairs —
that is a play-step heap question, named here, not solved here.

Placement rules mirror upstream: data segments 64-aligned from
the heap bottom cursor; V3 objects placed whole, 16-aligned.
The GOAL bridge honours a real GOAL kheap when one is passed
(the play-era case) and falls back to the arena otherwise.

## 5. The implementation

`gklite_dgo.c` (~700 lines), written against gklite's real
interfaces (read from the B68 sources):

- **Container walk** with `bootWalkCgo`'s exact stride,
  streaming through a 32 KiB host bounce — no whole-file host
  allocation; link tables through a 256 KiB bounce (largest
  measured: 64,000 B, `village1-vis`).
- **V4/V2 processing**: place the data segment, then apply the
  link table — OFFSETS pointer fixups (`word += data_base`),
  symbol entries (write the symbol's value-cell EE offset —
  with the reserved-slot offset gk-lite's own `sym_cell` uses;
  the host test caught an off-by-two here against the first
  draft, fixed before it ever shipped), type entries (write
  the type object's EE offset), all via the `c_symlink2` delta
  chains. Upstream's asserts become counted misses → the object
  is marked PARTIAL, never an abort.
- **Login**: each placed object's name symbol takes the placed
  data offset as its value (upstream's output-load semantics —
  how level code later finds `title-vis` & friends).
- **Interning** per §3, with capacity guards (512 syms / 192
  types per session in v1; per-file peaks measured at 293 /
  47 — a boot+title+village session fits; the summary line
  prints both counts so exhaustion would be visible, not
  silent). Over-long names (≥128 chars) are refused rather
  than prefix-aliased.
- **The bridge**: `bridge_dgo_load(name, heap, flag, bufsize)`
  in the exact pattern of `bridge_kmalloc4`, registered as
  `dgo-load` by `gk_dgo_register()`. GOAL string read follows
  gk-lite's own convention (chars at +8, raw form accepted).
- **Execution policy, in code**: no loaded object's top-level
  is ever executed. V4/V2 objects are data; their retail
  "reloc method" call is deferred (it dispatches into engine
  state that doesn't exist yet). V3 objects are MIPS: placed,
  header-parsed, counted `CODE-MIPS-NOT-EXEC`.

## 6. Host proof (the gate this environment allows)

The linker was compiled on the host against a stub of gklite's
API (real manifest name tables, real cell-offset formula, a
32 MiB zeroed EE) and run over **all 37 files** of Nate's SD
package. Result: **every file rc=0, zero PARTIAL, zero bad-word
misses.** The two census files match the independent Python
census **exactly, on every counter**:

| | census | linker |
|---|---|---|
| TIT fixups / sym / type | 7,100 / 110 / 1,094 | 7,100 / 110 / 1,094 |
| VI1 fixups / sym / type | 35,929 / 2,500 / 19,994 | 35,929 / 2,500 / 19,994 |
| TIT interned types | 4 named | 4 |
| VI1 interned types | 31 named | 31 |

Two independent implementations of the format (Python census,
C linker) agreeing to the link, with upstream's source as the
third reference. Residual shared-misreading risk is confined to
one upstream quirk both implement identically (the symbol
entry's first-byte rule); the hardware run's per-object counts
will confirm or convict it — the DGOOBJ lines print per-object
fixups/sym/typ precisely so a mismatch is visible per object,
not just in totals.

## 7. The blocker (one approval)

Cloning `proper-handover` locally tripped the runtime's
execution-risk check on the clone's content. Under that notice
the tree may be **read as plain text only** — no building, no
git operations inside it, no copying its files, no running its
gate. (The earlier SD-package audit hit the same flag and
restricted itself the same way.) So, honestly:

- **Done**: design, format census, the full implementation,
  host proof over the complete loadable set.
- **Not done**: the spike2-b69 tree copy + integration edits
  (§integration-b69.md, ~15 minutes of mechanical work), the
  tree's own qemu hostgate (ALL-PASS is a house-rule ship
  requirement), the `nm` drift check, CIA assembly + parse-back.
  **B69 is therefore NOT build-ready today** — it becomes so
  the moment Nate approves working in the cloned tree (or
  provides the tree another way), and the integration doc is
  written so that step is mechanical.

## 8. The B69 hardware card (ready to lift into TEST-CARD-BUILD69.md)

> **JAK AND DAXTER — Build 69 test (DGO linker)**
> Install `JakP0-Build69.cia` (version 63.6.0) with FBI. SD
> data is already on your card — nothing to copy. Boot it and
> let it run through the boot ladder (or pick Start game), then
> send the log.
>
> **Good** (the first level-format load in the port's history):
> - `DGO open TIT.DGO objs=15`
> - 13 lines `DGOOBJ TIT.DGO … class=V4-DATA … verdict=LINKED`
> - 2 lines `… class=V3-CODE … verdict=CODE-MIPS-NOT-EXEC`
>   (title-obs + static-screen — expected: MIPS code, placed
>   not run)
> - `DGO verdict TIT.DGO objs=15 linked=13 partial=0 code=2 … fixups=7100 sym=110 typ=1094 miss=0`
> - `BOOT verdict=DGO-LINKED`, then the usual clean EXIT with
>   `dropped=0`.
>
> **Bad**: `DGO verdict TIT.DGO FAIL …`, any `verdict=PARTIAL`,
> `miss=` above 0, a freeze during the DGO step, or a crash —
> send the log (and the dump if Luma offers one) either way.

The counts in the good lines are the host-proven numbers; on
hardware they must reproduce exactly, because the inputs (the
SD file, the manifest) are identical.

## 9. Named watch items and the road after

- **The inherit-state wart** (B68 verdict: 8× `inherit-state
  got a null parent state` during top-level): B69 does not
  touch it — no loaded top-level executes. It belongs to the
  play step: the states whose parents are null are defined by
  objects whose parents live in gap objects. First diagnostic
  when play is attempted: census the null-parent states against
  the 311-gap list before calling `play`, so the first play
  crash (if it comes) lands on a named suspect.
- **`title-start` stays missing after B69, by design.**
  title-obs is MIPS; B69 links everything *around* it. Making
  it callable is the ARM level-ladder: compile `title-obs.gc`
  and its kin with the patched goalc into an ARM object set —
  that is B70's shape, and the V3 link-table processing (below)
  lands with it, because ARM objects are when V3 links start
  mattering.
- **V3 link tables deferred, one field set unpinned.** The V3
  header's first words and name are measured (§2), and its link
  block demonstrably contains `symlink_v3`-shaped entries (the
  name strings are right there in title-obs's first 4,560
  bytes) — but the segment-info table's exact location relative
  to the name field resisted desk derivation, and guessing it
  in shipped code would risk EE corruption on device. It gets
  pinned against goalc's `ObjectGenerator` v3 writer (the
  producer source) during the B70 pass.
- **Streaming path** (`link`, `link-begin`, `link-resume`, the
  `*load-dgo-rpc*` surface): the play-step build, sharing this
  core.
- **Two-level residency** (§4): a heap-policy question for the
  play step, with the arena numbers already on record.
