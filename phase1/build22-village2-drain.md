# Build 22 Lane A — Village2 Linear-Memory Drain: Byte Ledger & Conviction

Source audited: `phase1/spike2-b21/source/main.c`, `texcache.c`, `texcache.h`,
`skin_opt.h` (the Build 21 tree). Hardware evidence: Build 21 log
`jakp0-s2-log-07a42407.txt`, village2 section (lines 1702–1758, FINAL
texcache line 2536). Bundle census computed from the actual Build 21 SD
package (`builds/sdcard-b21/jakp0/village2-full-shrub-geo0.bin`,
`village2-merc.j3dm`), parsed with the loaders' own format math.

**Headline: there is no leak and no staging waste in the village2 load.
The drain is 100% legitimate residency — and the single largest
correctable error is an accounting one: the texcache payload IS linear
memory. The Build 20 verdict's "texcache payload is VRAM-backed"
correction is disproven (§3). The pool simply fills: geometry
27.84 MB + texcache 3.11 MB + the first four characters 0.58 MB =
31.54 MB against 31.66 MB free at entry, leaving 91,776 B — not enough
for warrior's 53,240 B sbuf after his idx+pos land.**

---

## 1. The byte ledger (village2 load, in order)

Free at level entry (log line 1703): **31,660,032 B**
(`HEAP level=village2 lfree=31660032`).

| # | Consumer | Size formula | Bytes | Pool | Kept? | Evidence |
|---|----------|--------------|------:|------|-------|----------|
| 1 | Geometry verts, 18 chunks | 759,371 verts × 32 B (`sizeof(vertex)`) | 24,299,872 | linear | kept (residency) | main.c:788 `linearAlloc(sizeof(vertex) * ch->vcount)`, fread directly into the buffer, main.c:795 |
| 2 | Geometry indices, 18 chunks | 1,771,311 idx × 2 B | 3,542,622 | linear | kept (residency) | main.c:789 |
|   | **Geometry subtotal** | | **27,842,494** | | | census: bundle parses exactly (file size 27,847,078 = header + 27,842,494 + draws/draw records in malloc) |
| 3 | Texcache payload, 737 textures | Σ stored bytes (full mip chains) | 3,108,544 | **linear** (see §3) | kept (residency) | texcache.c:140/143 `C3D_TexInitMipmap`/`C3D_TexInit`; log line 2536 `resident=3108544 peak=3108544` |
| 4 | sage-bluehut-lod0 | pos 12·vc + sbuf 20·vc + idx 2·ic, vc=4156, ic=15489 | 163,970 | linear | kept | main.c:1349 (idx), 1401 (pos), 1414 (sbuf) |
| 5 | assistant-village2-lod0 (hut) | vc=3981, ic=15708 | 158,808 | linear | kept | same |
| 6 | assistant-village2-lod0 (lev) | vc=3981, ic=15708 — **second full copy of the same model** | 158,808 | linear | kept | main.c:2301: separate `loadMercFor` call, own buffers |
| 7 | flutflut-bluehut-lod0 | vc=2602, ic=9111 | 101,486 | linear | kept | same |
|   | **Characters 0–3 subtotal** | | **583,072** | | | |
|   | **Total consumed** | | **31,534,110** | | | |
|   | **Predicted free** | 31,660,032 − 31,534,110 | **125,922** | | | |
|   | **Observed free at warrior failure** (log line 1749) | | **91,776** | | | |
|   | **Remainder (unattributed)** | | **34,146 B = 0.108% of the 31,568,256 B delta** | | | |

**Ledger coverage: 99.89% of the observed collapse is accounted for.**
The 34,146 B remainder is the expected slop of the two known
un-modelled terms, spread over the ~785 live linear allocations at
that moment (36 geometry + 737 texcache + 12 character ≈ 43 B each):

- citro3d's mip-chain allocation size (`C3D_TexInitMipmap` allocates
  per citro3d's own level-size math on unpadded dims) vs the bundle's
  stored-bytes accounting (padded-to-8 dims) that `resident=` reports;
- libctru linear-heap per-allocation alignment/header overhead.

No other term is needed, and no other linear allocation exists in the
load path (§2).

### Why each failure fails, exactly (stage=alloc-sbuf)

Allocation order inside `loadMercFor` is idx → pos → sbuf
(main.c:1349, 1401, 1414). Free before each attempt: 91,776 B
(Build 21's leak plugs free the partial attempt, restoring the
identical state before `mercLoadFail` prints `lfree=` — which is why
all three failures print the same 91,776):

| Character | idx (2·ic) | pos (12·vc) | free before sbuf | sbuf needed (20·vc) | Verdict |
|-----------|----------:|-----------:|-----------------:|--------------------:|---------|
| warrior vc=2662 ic=10116 | 20,232 | 31,944 | 39,600 | 53,240 | FAIL by 13,640 |
| gambler vc=2428 ic=9324 | 18,648 | 29,136 | 43,992 | 48,560 | FAIL by 4,568 |
| geologist vc=2869 ic=9558 | 19,116 | 34,428 | 38,232 | 57,380 | FAIL by 19,148 |
| oracle vc=4 ic=6 | 12 | 48 | 91,716 | 80 | fits (140 B total) |
| sharkey vc=1354 ic=5562 | 11,124 | 16,248 | 64,404 | 27,080 | fits (54,452 B total) |

This is pure arithmetic exhaustion of a contiguous-size request, not
fragmentation pathology: the failing requests are the largest single
allocations in each character, attempted last, against a pool with
91,776 B total free.

**Shortfall for all 9 characters:** chars 4–8 need
105,416 + 96,344 + 110,924 + 140 + 54,452 = **367,276 B**; only
91,776 B is free → **minimum reclaim needed: 275,500 B** (367,276 −
91,776), plus whatever headroom margin is wanted.

---

## 2. What is NOT in the ledger (the suspected staging, audited and cleared)

Every staging candidate named in the brief was read and cleared:

- **Geometry load staging: none.** `loadRealData` freads each chunk
  directly into its final `linearAlloc`'d verts/indices (main.c:788–797).
  No per-chunk fread buffer, no whole-file buffer. Village2's level
  table entry has `cull=0` (main.c:3215–3216), so the Build 18 cell
  partition — the one transient linear allocation in the geometry path
  (`newidx`, main.c:657) — never runs for this level (log confirms
  `cull=off`).
- **`.j3dt` bundle staging (texcache path): none in linear.** 
  `texcache_open_bundle` mallocs records (737 × ~56 B) + remap
  (737 × 4 B) on the regular heap and frees its 737 × 76 B raw parse
  buffer before returning (texcache.c:325–326, 333–355). The legacy
  whole-file path (`loadTextureBundle`, main.c:936) is not used in
  texcache mode and is malloc anyway.
- **Texcache install staging: malloc, freed per texture.**
  `entry_load` mallocs `want` bytes, freads, memcpys into the C3D_Tex,
  frees (texcache.c:125, 160). Regular heap, transient, largest single
  texture only. Not linear, not kept.
- **Per-character staging (`loadMercFor`/`loadAnimFor`): malloc, freed.**
  The whole J3DM file (village2-merc.j3dm = 3,503,513 B) is malloc'd,
  walked, and freed on **every** character load (main.c:1316, freed
  1466) — nine times for this cast. The 52 B/vert `src` copy
  (main.c:1348) and the `newslot` permutation (main.c:1429) are malloc
  and freed in-function. `loadAnimFor` likewise mallocs the whole J3DA
  and frees it (main.c:1717, 1840); the kept clip data (`ch->tq`,
  main.c:1815; `fm_frame`) and the entire `skinopt_layout`
  (skin_opt.h: `pos/b1/w1/b2/w2/b3/w3/perm`, all malloc) live on the
  **regular 24 MiB heap**, not linear. Wasteful in time and malloc-heap
  churn (a 3.5 MB alloc/free ×9), but it is not the linear drain and
  Build 21's failure branches free every partial allocation — the
  identical `lfree=91776` on all three failures proves no per-attempt
  leak survives.

**Conclusion of the audit: the only linear allocations in the whole
village2 load sequence are the three residency terms in §1. There is
no staging arena to build because there is no linear staging.**

---

## 3. CONVICTION #1 — the texcache payload is linear memory (3,108,544 B)

The Build 20 verdict (hardware-verdict-build5.md) corrected the earlier
accounting to "texcache payload is VRAM-backed (C3D_Tex pool), not
linear residency." That correction is wrong, on three independent
grounds:

1. **citro3d source semantics.** texcache.c:136–144 installs every
   texture with `C3D_TexInit` / `C3D_TexInitMipmap`. In citro3d both
   are inline wrappers over `C3D_TexInitWithParams` with the
   `onVram` field **false** (local headers:
   `/opt/devkitpro/libctru/include/c3d/texture.h:94–105`); only
   `C3D_TexInitVRAM` passes true. `onVram=false` allocates the texture
   backing store with `linearAlloc`. This is exactly what
   `phase1/streaming/streaming-design.md` §2.2 verified against the
   same headers before the texcache was built.
2. **The arithmetic only closes if it is linear.** §1's ledger —
   geometry + texcache-stored-bytes + chars 0–3 — predicts the
   observed free space to within 0.108%. If the 3,108,544 B payload
   were in VRAM, the predicted free at the warrior failure would be
   ~3.20 MB and warrior's 53,240 B sbuf could not have failed.
3. **VRAM arithmetic.** VRAM is 6 MiB total and already carries the
   stereo render targets; a design that silently relied on it for a
   16 MiB-budget cache (texcache.h:38) would have failed far earlier
   and far louder.

Downstream correction: every budget that treated textures as free
(lavatube-residency-design.md §4 — which already flagged this exact
tension and parameterised for it) must charge the texcache resident
bytes against linear. For village2 that charge is 3,108,544 B.

## CONVICTION #2 — geometry residency is the pool (27,842,494 B, 88.2% of the delta)

Legitimate and irreducible within the keep-everything-resident design:
759,371 verts × 32 B + 1,771,311 indices × 2 B, fread straight into
final buffers (main.c:788–789). Not waste. Any fix that needs
megabytes (not the 276 KB needed here) is a residency/streaming
redesign, out of scope for this conviction.

## Minor term — duplicate assistant residency (158,808 B)

The hut and levitator Keiras are two independent `loadMercFor` loads
of the same model (main.c:2298 vs 2301), each with its own
pos/sbuf/idx. Legitimate as written (independent Char state), but it
is the only double-pay in the cast and is priced here because the fix
menu can use it.

---

## 4. The fix (sized to the ledger)

Requirement: reclaim ≥ 275,500 B of linear before the character phase,
or grow the pool. Two independent fixes; either alone suffices;
together they give real headroom.

### Fix A (primary, guaranteed, no pool assumptions) — trim the texcache budget so LRU eviction frees the room

`texcache_init(TEXCACHE_DEFAULT_BUDGET)` is called with 16 MiB
(main.c:3335, texcache.h:38) but village2's full residency is only
3,108,544 B, so the budget never binds and nothing is ever evicted
(log: `purges=0`). Setting the per-level budget to
**resident − 1 MiB** (or a flat 2 MiB for village2-class bundles)
makes `enforce_budget()` (texcache.c:232) evict ~1 MiB of LRU
textures during the preload that precedes the character loads.
Evicted textures reload on demand through the existing
`texcache_get` miss path — that is the cache's designed behaviour,
not a new mechanism.

Numbers (1 MiB trim):

- Free at warrior attempt: 91,776 + 1,048,576 = **1,140,352 B**
- Chars 4–8 total need: 367,276 B → **all 9 characters fit**
- Free after all 9 loaded: 1,140,352 − 367,276 = **773,076 B headroom**

(A 512 KiB trim also fits — 616,064 B at warrior, 248,788 B after —
but 1 MiB is the recommended margin; a 256 KiB trim does **not** fit:
353,920 < 367,276, short by 13,356 B. Do not ship the 256 KiB trim.)

Cost: some textures evicted during preload re-load from SD on first
bind in flight (one-time hitches bounded by the evicted set's size,
LRU-ordered so the evicted are the bundle's tail). If that hitch is
unacceptable, Fix B avoids it entirely.

### Fix B (alternative/complementary) — share the duplicated assistant model

Give the levitator Keira the hut Keira's pos/sbuf/idx/layout (same
model, same clip; only placement/anim phase differ in the Char
fields that are actually per-instance). Saves **158,808 B**. Alone it
is **not sufficient** (91,776 + 158,808 = 250,584 < 367,276 — short
116,692 B), so B is a complement to A, not a substitute. A+B ending
headroom: 773,076 + 158,808 = **931,884 B**.

### Fix C (root-cause investigation, highest value if it lands) — the missing ~16 MiB of pool (§5)

If the runtime linear region can be made to match the patched
48 MiB header word, entry lfree rises by ~16.3 MB and no trim or
sharing is needed at all (free at warrior ≈ 16.4 MB, all 9 chars fit
with ~16 MB to spare). This is an investigation, not a promise: §5
shows the app source cannot account for the gap, so the implementing
lane should first log `linearSpaceFree()` as the first statement of
`main()` (before `gfxInitDefault`/`C3D_Init`) and after each init
step to find where the region is sized/clamped.

**Recommended ship: Fix A now (one constant, provable fit), Fix C as
the follow-up investigation, Fix B only if A+C both stall.**

Explicitly NOT the fix: a reusable character-load staging arena (the
brief's prime suspect). The staging is malloc-heap and already freed;
an arena would reclaim 0 B of linear.

---

## 5. The pre-level ~16.3 MB: what is held before any level entry?

Measured: nominal heap 48 MiB = 50,331,648 B (the shipped .3dsx's
patched header word re-read and verified: `__linear_heap_size =
50331648`). Free at first level entry (village1, log line 4):
31,676,416 B → **held = 18,655,232 B**. At village2 entry:
18,671,616 B held.

**The inter-entry delta is fully identified:** village2's held amount
exceeds village1's by exactly **16,384 B = the checker texture**
(64×64 RGBA8, `makeCheckerTexture`, main.c:337–352, `C3D_TexInit` at
main.c:341), allocated during village1's `sceneInitFlight`
(main.c:2758–2762), kept for the session, freed only in `appExit`.
This exact match also confirms `linearSpaceFree()` readings are
byte-accurate and comparable across entries.

**Priced source-level candidates for the initial hold** (everything
allocated in linear before the first HEAP line, main() order
main.c:3555–3580 → bootGfxInit main.c:556–583):

| Candidate | Bytes | Evidence |
|-----------|------:|----------|
| libctru gfx framebuffers (`gfxInitDefault` → `gfxInit(..., vrambuffers=false)` → linear): top 400×240×3 B ×2 buffers + bottom 320×240×3 B ×2 | 1,036,800 | main.c:3556; gfx.h signature (vrambuffers flag) |
| citro3d command buffer (`C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)`) | 262,144 | main.c:3559; `C3D_DEFAULT_CMDBUF_SIZE 0x40000`, c3d/base.h:5 |
| UI VBO | 96 verts × 32 B = 3,072 | main.c:582 |
| **Priced subtotal** | **1,302,016** | |
| **Unaccounted under the nominal-48 MiB reading** | **17,353,216** | no candidate exists in app source |

Everything else large in the binary is **not** linear: `bundle_tex[1024]`
(main.c:862), texcache's `g_pool[3072]`/`g_bundles[4]` (texcache.c:44–45),
`chars[16]` with their bone palettes (main.c:1251), and the Char layout/tq
allocations are .bss / regular-heap. The boot render target
(`C3D_RenderTargetCreate`, main.c:579) is VRAM. The synthetic batch VBO
(main.c:369, 896,000 B) is allocated only in synthetic mode
(main.c:2750–2751) and is **not** held during real-level entries.

**Conclusion:** no allocation in the application source — or in the
priced libctru/citro3d init path — holds 17.35 MB before the first
level. The consistent reading is that **the effective linear region at
runtime is ~32 MiB, not 48 MiB**: against a 33,554,432 B region, the
initial hold is 1,878,016 B, of which the table above prices
1,302,016 B (69%), leaving a plausible 576,000 B residual in
citro3d/libctru secondary buffers (unpriced, same order as one
top-screen framebuffer pair). Corroboration: the Build 20 lavatube
failure and this run's GEOFAIL both sit at the same ~31.4–31.7 MB
cumulative ceiling, and the pre-patch builds behaved identically at
the nominal 32 MiB size. The patched header word is verified present
in the shipped .3dsx; whether the .3dsx loader/crt0 honours it when
sizing the runtime linear region is **unproven** — that is Fix C's
investigation. For all budgeting until then, the ground truth is the
measured one: **31,660,032 B free at level entry.**

---

## 6. One-paragraph verdict for the implementing lane

Village2 does not leak. Geometry (27,842,494 B) + texcache payload in
**linear** memory (3,108,544 B — `C3D_TexInit` is `onVram=false`;
the Build 20 "VRAM-backed" correction is disproven) + chars 0–3
(583,072 B) consume 31,534,110 of the 31,660,032 B free at entry;
warrior's sbuf then fails by 13,640 B of arithmetic, not mystery.
Ship Fix A (texcache budget trimmed 1 MiB below full residency →
773,076 B free after all 9 characters), and investigate Fix C (the
48 MiB header word vs the ~32 MiB effective region: 17,353,216 B held
pre-entry with no app-source candidate; the only exactly-identified
session-static item beyond the ~1.30 MB of priced init allocations is
the 16,384 B checker texture, which accounts for the village1→village2
entry delta to the byte).
