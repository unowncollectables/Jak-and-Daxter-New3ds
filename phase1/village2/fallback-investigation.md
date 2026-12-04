# Village2 cast FALLBACK — investigation and fix (Build 20)

Dec 4, 2026. Defect: in Nate's Build 19 hardware run
(`jakp0-s2-log-eb9254b6.txt`, lines 1757–1761) the Rock Village cast
loaded 5 of 9. `warrior-lod0`, `gambler-lod0`, `geologist-lod0` and
`sharkey-lod0` printed `merc FALLBACK: … not loaded`; sage-bluehut,
assistant-village2 ×2, flutflut-bluehut and oracle loaded. The
village1 cast in the same session loaded 13/13.

## Verdict

**Convicted cause: allocation failure inside `loadMercFor()` —
linear-memory exhaustion at the village2 cast load.** Village2 is
the largest residency in the harness (27.84 MB of geometry vertex /
index buffers + 3.11 MB of texcache textures, all in linear memory)
against the .3dsx's default **32 MiB linear heap**, and the cast's
linear buffers are the last allocations of the load. The first four
characters (583,072 B of linear buffers) fit; warrior — the fifth —
is the first that does not. Every data-side cause is excluded by
host evidence (below). A pre-Build 20 leak in `loadMercFor()`'s own
failure branches then compounded it: a failed character leaked its
partially allocated idx/draws/layout/pos/sbuf blocks, so each later
character had even less room than the one before.

This is not a packaging omission, not a name/table mismatch, not a
renderer failure, and not an extraction gap. The models, clips and
cast table are all correct — the same failure, byte-for-byte the
same four names, already occurred in the Build 17 log
(`jakp0-s2-log-bfe39930.txt`, lines 909–913), in the same
village1 → village2 session order. It is deterministic, not flaky.

## Evidence

### 1. The data is all there (packaging / extraction excluded)

- `builds/jakp0-build19-sdcard.zip` contains `village2-merc.j3dm`
  (3,503,513 B) and every cast `.j3da`, including
  `warrior-lod0.j3da` (145,199 B), `gambler-lod0.j3da` (627,387 B),
  `geologist-lod0.j3da` (115,809 B) and `sharkey-lod0.j3da`
  (23,379 B). The on-disk `builds/sdcard-b19/` tree matches.
- Host parse of `village2-merc.j3dm` using the loader's own walk
  (u16 name length, then `vc × 52 B` verts + `ic × 2 B` indices +
  `dc × 20 B` draws per model) consumes all 47 models and lands
  **exactly** on the file size (3,503,513 / 3,503,513). All nine
  cast models are present with sane headers:

  | model | file idx | verts | indices | draws | max_bones |
  |---|---|---|---|---|---|
  | assistant-village2-lod0 | 1 | 3,981 | 15,708 | 23 | 93 |
  | flutflut-bluehut-lod0 | 8 | 2,602 | 9,111 | 22 | 49 |
  | gambler-lod0 | 9 | 2,428 | 9,324 | 21 | 72 |
  | geologist-lod0 | 12 | 2,869 | 9,558 | 24 | 78 |
  | oracle-lod0 | 20 | 4 | 6 | 1 | 3 |
  | sage-bluehut-lod0 | 30 | 4,156 | 15,489 | 32 | 74 |
  | sharkey-lod0 | 31 | 1,354 | 5,562 | 11 | 13 |
  | warrior-lod0 | 43 | 2,662 | 10,116 | 19 | 59 |

  The bundle is byte-identical across the b16/b17/b18/b19 SD trees
  (sha256 prefix `7fadfae9e393cb00` in all four).
- No vertex in any cast model has zero skinning weights (host
  count: 0 for all nine), so `skinopt_layout_build()`'s only
  data-driven failure (return −1 on a weightless vertex) cannot
  fire. All joint/bone counts are inside `ANIM_MAX_JOINTS 96` /
  `MERC_MAX_BONES 128`. The cast table in
  `setupCharsVillage2()` names exactly the models/clips the spec
  (`cast-integration.md` §5) prescribes — no name mismatch.

### 2. The loader path leaves only allocation branches

`merc FALLBACK` (spike2-b19 `main.c`, in `loadLevelData()`) prints
iff `ch->loaded` is false, and `loaded` is set only by
`loadMercFor()` (`ch->loaded = found`). With the file walk proven
good (§1), `loadMercFor()` can only return false via:

- `malloc` of the whole-file buffer (3,503,513 B — same size for
  every character, so it cannot explain oracle succeeding *after*
  three failures), or
- the size-proportional allocations: `src` (52 B/vert, malloc),
  `idx` (2 B/index, **linearAlloc**), `draws` (malloc),
  the skinopt layout (≈25 B/vert, malloc), `pos` (12 B/vert,
  **linearAlloc**), `sbuf` (20 B/vert, **linearAlloc**).

The success/failure pattern is the signature of a size-proportional
pool running dry mid-cast, in load order:

| char (load order) | linear need (pos+sbuf+idx) | result |
|---|---|---|
| sage-bluehut | 163,970 | ✅ |
| assistant (hut) | 158,808 | ✅ |
| assistant (lev) | 158,808 | ✅ |
| flutflut-bluehut | 101,486 | ✅ (cum. 583,072) |
| warrior | 105,416 | ❌ |
| gambler | 96,344 | ❌ |
| geologist | 110,924 | ❌ |
| oracle | **140** | ✅ |
| sharkey | 54,452 | ❌ |

Oracle — four vertices, 140 B of linear buffers — is the control
case: it loads *between* two failures. A missing file, a bad name
or a corrupt bundle cannot do that; a nearly-empty pool can.
Sharkey (1,354 verts) is smaller than every character that loaded
earlier in the same cast and still fails, which rules out any
per-model property and leaves only the cumulative pool state.

### 3. The pool arithmetic

The shipped Build 19 ELF's crt0 header words (read from
`phase1/spike2-b19/spike2-b19.elf`, vaddrs `0x100010`/`0x100014`)
are `__heap_size = 24 MiB` and **`__linear_heap_size = 32 MiB`
(33,554,432 B)**. Linear consumers resident when the village2 cast
loads, itemised lower bound:

- geometry: 759,371 verts × 32 B + 1,771,311 indices × 2 B
  = **27,842,494 B**
- texcache textures: 737 records, stored payload sum
  = **3,108,544 B** (citro3d allocates texture data with
  `linearAlloc`; `phase1/streaming/streaming-design.md` §2)
- C3D command buffer (`C3D_DEFAULT_CMDBUF_SIZE` 0x40000), the
  `gfxInitDefault()` framebuffers, checker texture, UI VBO
- cast, first four characters: **583,072 B**

Itemised total ≈ **31.8 MB of the 32 MiB heap before warrior is
even attempted**; the full cast needs another 367,276 B. (The
observed bracket — warrior's ~105 KB fails while oracle's 140 B
fits, and after the pre-fix failure-branch leaks sharkey's 11 KB
first allocation also fails — puts the true free space at
warrior's turn well under the itemised estimate; citro3d texture
allocation rounding and the GSP framebuffers account for the
difference. The exact failing call among idx/pos/sbuf cannot be
distinguished from the Build 17/19 logs because the old loader
logged no reason — Build 20 fixes that, §Fix 2.)

Village1 fits because its residency is smaller where it matters:
geometry 23.86 MB (3.98 MB less) against combined textures
4.25 MB (1.14 MB more) — ≈2.8 MB more linear headroom, and its
cast's 1.21 MB of buffers fits inside it.

Note the same ceiling threatens the other texcache levels worse:
citadel geometry is a 30.6 MB bundle and lavatube's is 50.8 MB;
their casts (14 and the lavatube table) load under the same heap.

## Fix applied — new tree `phase1/spike2-b20/` (BUILD_NUM 20)

Source copied from spike2-b19; `main.c` diff is confined to the
BUILD_NUM banner and `loadMercFor()`; all other source files are
byte-identical to b19's. Three changes:

1. **Linear heap 32 → 48 MiB.** `__linear_heap_size` is a strong
   symbol baked into libctru's 3dsx crt0 (a user definition fails
   the link — verified), so the raise is a verified post-build
   patch instead: `phase1/spike2-b20/patch_linear_heap.py` rewrites
   the u32 at code-segment +0x14 in the built `.3dsx` (refusing any
   file whose current heap words are not the known 24 MiB / 32 MiB
   defaults), and the b20 Makefile's `all` target runs it
   automatically after the sub-make. Host-verified end to end:
   `make` in spike2-b20 builds clean and the produced
   `spike2-b20.3dsx` re-reads as `__heap_size = 25,165,824`,
   `__linear_heap_size = 50,331,648` (48 MiB). Total heap
   commitment rises 56 → 72 MiB, inside the New 3DS's 256 MB FCRAM
   (64 MB OS-reserved per the streaming design doc). Residual risk,
   stated plainly: if Nate's loader setup cannot grant the larger
   linear heap, Build 20 would fail at app boot rather than in the
   cast load — immediately visible, and the fallback is the
   unpatched .3dsx (the patch step is a separate, skippable step).
2. **Stage logging.** Every `loadMercFor()` failure path now logs
   `merc LOADFAIL: <model> stage=<open|filebuf|header|
   alloc-src-idx-draws|layout|alloc-pos-sbuf|notfound> vc=… ic=…
   dc=…` before the character is dropped, so any recurrence names
   its exact branch in the log instead of a bare FALLBACK.
3. **Leak plugs.** The `alloc-src-idx-draws`, `layout` and
   `alloc-pos-sbuf` failure branches now release (and NULL) every
   partial allocation — idx, draws, layout, pos, sbuf — instead of
   leaking them. Pre-fix, one failure permanently shrank the pool
   for the rest of the cast; this is part of why gambler,
   geologist and sharkey kept failing after warrior.

No SD-package change can fix this defect: the Build 19 package
already contains every required file (§1). **A new build number is
required** — Build 20 — because the fix is a harness binary change
(heap header + loader). The parent still needs to assemble the
Build 20 SD package / test card from `phase1/spike2-b20/` in the
usual way; the data side of the package is unchanged from Build 19.

## What Nate's next run should show

Build 20, same session shape as the Build 19 run (village1 flight,
then Rock Village):

- village2 cast load: **9/9 `merc model=` lines, zero
  `merc FALLBACK` and zero `merc LOADFAIL` lines** — warrior
  (2,662 verts, `warrior-idle`), gambler (2,428,
  `gambler-idle-tiptoe`), geologist (2,869, `geologist-idle`) and
  sharkey (1,354, `sharkey-idle`, with its known 9.41 cm loop-seam
  pop) all present alongside the five that already loaded.
- If anything still drops, the log will carry a `merc LOADFAIL`
  line naming the stage — send the log and the branch is convicted
  without another investigation round.
- Village1, citadel and lavatube casts should be unaffected
  (identical loader semantics; citadel/lavatube gain the same
  headroom).
