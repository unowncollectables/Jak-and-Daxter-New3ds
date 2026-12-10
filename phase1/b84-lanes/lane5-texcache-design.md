# JAK — BUILD 84, LANE 5: TEXTURE-CACHE DESIGN MAPPED ONTO OUR FLOW

**Lane:** research/design, read-only. No code changed, nothing built.
**Source doctrine:** `research/zero3ds-comparison.md` §2.3 (rated DIRECTLY
TRANSFERABLE) + §3.2/§3.8 (his gaps: no mips, triple-pass uncompressed
conversion). Design learning only; no zero3ds code copied or proposed for
copying.
**Tree audited:** `jak-proper-work/phase1/spike2-b83/source/` —
`texcache.c/.h`, `gs_ps2.c/.h`, `gs_raster.c`, `texview_gs.h`,
`gklite_dgo.c`, and the LIVE loop in `main.c`. Colour/texture notes read:
`phase1/colour-research.md`, `phase1/textures/TEXTURE-SPEC.md`,
`phase1/textures/etc1a4-alpha-audit.md`, `phase1/texprobe-*`,
`phase1/build83-worklog.md`, `phase1/streaming/streaming-design.md`.

---

## 0. Headline

**There is no single texture cache in B83. There are two disjoint caches
plus an uncached state model, and the one that draws the title screen is
the weakest of the three.**

1. `texcache.c` — the offline **J3DT bundle** cache (pre-converted
   ETC1/ETC1A4/RGB565/RGBA5551/RGBA8 payloads from SD). Reasonably
   disciplined: byte budget, LRU, pinned/active protection, negative
   cache, mip chains carried. But it serves only the legacy
   flight/bench paths in `main.c` — **the LIVE game loop never calls
   it.**
2. `gs_raster.c:texc[24]` — the **actual live cache**: decoded RGBA8
   textures for the software rasterizer that draws the game's own
   frames (font/text today). Keyed on raw TEX0, invalidated by a
   **single global generation counter that nukes all 24 entries on any
   VRAM upload anywhere**, no byte budget, no frame protection, no
   alpha-format tiering, no mips, nearest-only sampling.
3. `gs_ps2.c` — the **GS VRAM model + side tables** (`tex_recs[]`,
   `relocs[]`) that cache #2 decodes from. The 4 MiB swizzled model
   itself is sound (and is exactly zero3ds's §2.3 foundation), but its
   change-tracking is a sticky per-page *boolean* and three global
   `gs_vram_gen++` sites, and its texture-state capture silently drops
   TEX0_2, TEXA, TEX1 and MIPTBP — so a full-state key is **not yet
   expressible** in this tree.

The B83 font fix closed one instance of a bug *class* (record-table
truncation). The class — identity-by-VRAM-block with no generation
tracking — is still open in at least four places (§1.3). The design in
§2 closes it with per-page generations, which is also the cheapest
piece to land in B84 (§3).

---

## 1. Audit of today's texcache(s)

### 1.1 `texcache.c` (J3DT bundle cache) — the good cache, on the wrong path

| Aspect | Today |
|---|---|
| Identity / key | `(bundle slot, local tex_id)` → pool index via per-bundle `remap[]`. Identity is *the offline record*, not content. Correct for its world: bundle files are immutable per build. |
| Validation | **None over content in the shipping path.** The FNV-1a `checksum` is computed only in the `TEXCACHE_HOST` build and only ever *compared by the host test* (`streaming/test_texcache.c`), never by `texcache.c` itself. A corrupted/truncated-but-parseable bundle payload installs silently (only `fread` shortfall fails). |
| Formats | Record-declared: ETC1, ETC1A4, RGB565, RGBA5551, RGBA8 (`gpu_fmt[]` in `entry_load`). The two-level-alpha → 5551 decision was made **offline by the converter** (TEXTURE-SPEC.md: binary alpha → RGBA5551 fallback tier; graded alpha → RGBA8) — zero3ds's rule already lives here, at build time. |
| Mips | **Carried properly** — the thing zero3ds lacks. Full chain in `data_bytes`, `C3D_TexInitMipmap`, mip-0 *partial* entries for neighbour preload, upgrade-on-bind, B31 `texcache_set_mip_clamp` A/B arm. |
| Eviction | Byte budget (default 16 MiB, in **linear memory**, not VRAM — streaming-design §2.1/§3). `enforce_budget`: pass 1 LRU over non-active/non-pinned, pass 2 LRU over active too; pinned never. `pool_alloc` same policy when the 3072-entry pool fills. |
| Frame protection | **None.** No notion of "used this frame". Pass 2 can evict a texture bound in the frame currently being submitted by the legacy renderer; there is no last-*frame* stamp, only a global `last_used` tick incremented on get/bind. (In practice the legacy paths preload whole levels, so this has not bitten — it is a latent gap, not a live bug.) |
| Failure handling | Negative cache (`TC_REMAP_FAILED`, B22 F-3): a failed install is never retried for the bundle's lifetime. Good against per-frame SD retry storms; bad in that a transient SD error permanently bars that texture until level reload. Recorded trade-off, keep. |
| Warming | **Already exists and is the model for §2.5:** `texcache_activate` = full preload; `texcache_preload(mip0_only)`; neighbour partials; B30 demand-install surface (`texcache_install` / `bind_resident`). |
| Blind spots | No content validation (above); wrap/filter are hard-coded REPEAT/LINEAR in `entry_load` (bundle records carry no sampler state — fine offline, but means this cache's key *cannot* grow sampler fields); `entry_load`'s per-level size cross-check against citro3d silently `break`s a mip chain short rather than failing the install. |

**Verdict:** do not redesign this cache. It needs two small additions
only (§3, L7): a frame stamp for `enforce_budget` pass 2, and — gate
builds only — an optional payload-hash check at install. Its real
problem is *scope*: none of its discipline reaches the live GS path.

### 1.2 `gs_raster.c` `texc[24]` — the live cache, and the audit's centre

This is what samples the font on the title screen today
(`gameLiveLoop` → `gs_raster_frame` → `tex_get`).

| Aspect | Today (file evidence) |
|---|---|
| Key | `texc[i].tex0 == tex0`, the **raw 64-bit TEX0** of the draw, compared verbatim. That covers TBP/TBW/PSM/TW/TH/TCC/TFX/CBP/CPSM/CSM/CSA — a better key than it looks — but see "can't detect" below. |
| Capacity / budget | Fixed **24 entries, no byte accounting at all.** Entry size is `w*h*4` with w,h ≤ 512 → worst case ≈ 24 MiB of decoded RGBA8, unbounded by any policy. Plus a shared 512×512×4 decode scratch (`texc_tmp`). |
| Eviction | LRU by `used` clock among the 24. No pinned, no frame protection — safe today only because `tex_get` is called per-draw and the returned entry is consumed before the next `tex_get` call; a future caller holding an entry across draws can be evicted under. |
| Invalidation | **Global and total.** `tex_get`: `if (texc_gen != gs_vram_gen) gs_raster_invalidate_textures()` — sets every entry's `tex0 = 0`. *Any* upload *anywhere* in the 4 MiB VRAM discards *every* decoded texture, including the font, forcing a full re-decode of everything sampled next frame. (`px` buffers are retained and freed on reuse, so it costs decode time, not leaks.) |
| Availability gate | `gs_tex0_available(tex0)`: for normal PSMs, a **sticky** per-page boolean (`vram_page_written[]`, set by `vram_mark`, **never cleared**). Once a page has ever been written, its textures are "available" forever — including after a different texture or a framebuffer overwrites the block. |
| Decode | `gs_decode_tex0` → RGBA8 always, level 0 only. Alpha post-expanded (`a8 >= 0x80 ? 255 : a8*2`). No two-level detection, so a 1-bit-alpha PSMCT16 font/texture pays full RGBA8 — 4 B/texel for natively 2 B/texel data. |
| Sampling | Nearest texel (`(int)(s*w)` truncation — not even rounding), no bilinear, no mip selection. Clamp handling reads only CLAMP bits 0 and 2 (WMS/WMT modes 0/1); region-clamp modes 2/3 and the MINU/MAXU/MINV/MAXV region fields are ignored. |
| Sentinel hazard | `tex0 = 0` means "empty", so a legitimate draw with TEX0 == 0 could never be cached — in practice TME draws never carry TEX0 0, but the sentinel is implicit and undocumented in the raster file. |

**What it cannot detect** (the cache-correctness list):

1. **Partial overwrite of its own texture.** A later IMAGE transfer or
   page upload that rewrites *some* pages of a resident texture bumps
   the global gen → total invalidation (correct result, maximal cost).
   The inverse failure is worse: see (2).
2. **Overwrite that arrives through a path that does not bump the
   gen.** `gs_vram_gen++` exists at exactly three sites: `GS_TRXDIR`
   host→local start, `gs_texture_relocate`, `gs_texture_page_upload`.
   Any future VRAM writer that forgets the bump (a translator
   framebuffer write is the obvious one) silently serves stale texels.
   Correctness currently rests on every writer remembering a global
   side effect — the exact failure shape generation counters exist to
   remove (the write itself should stamp the pages it touched;
   `vram_mark` already knows the address and throws the information
   away into a boolean).
3. **CLUT-only change with a stable texture block.** CLUT pages are
   part of VRAM, so a CLUT rewrite does bump the gen today — but only
   via the same total nuke. Under any future per-entry validation,
   CLUT pages (CBP…CBP+CLUT size, in CPSM format) must be in the
   entry's generation set or indexed textures go stale while direct
   textures stay correct — the CSM1 seam in a new costume.
4. **TEXA / TEX1 / alpha-test state changes.** `gs_state` has no field
   for TEXA (TA0/TA1/AEM — the alpha an indexed texture *actually
   samples with*), TEX1 (LOD, mag/min/mipmap filters), or TEST's
   alpha-test function/ref beyond what draws carry. Two draws with
   identical TEX0 but different TEXA are the same cache entry *and*
   the same `gs_draw` (draw grouping in `draw_key_check` masks only
   CLD bits 61–63 off TEX0 and stores no TEXA/TEX1 at all). For
   indexed textures this is a real wrong-alpha seam, invisible to
   every current census.
5. **Context-2 state.** `gs_write` handles `GS_TEX0_1` only; TEX0_2 /
   CLAMP_2 writes fall through unhandled. Any game path using context
   2 samples with context 1's texture. (No evidence Jak's HUD path
   does — but the cache design must not pretend the state was seen.)
6. **Mip levels.** Not decoded, not keyed, not sampled. TEX1 +
   MIPTBP1/MIPTBP2 registers are not even stored, so the data needed
   to find levels 1+ is discarded at the register write.

### 1.3 The font-record bug class — where it can recur

B83's fix (`gs_note_texture` replaces same-(dest,psm) **in place**
instead of truncating the list at that slot; build83-worklog §Step 2,
hostgate line "font textures survive later page uploads") closed the
*truncation* instance. The underlying class is: **identity asserted by
VRAM block address, resolved through a side table, with no record of
which upload generation the identity refers to.** Remaining instances,
all in `gs_ps2.c`:

1. **`relocs[]` resolves by (dst, fmt) → src block, forever.**
   `gs_texture_relocate` records `{dst, fmt, src}` (16 slots; a 17th
   relocate is **silently dropped** — no log, no counter).
   `gs_decode_tex0` for PSMT4HL/HH then trusts
   `tex_rec_find(relocs[i].src)` — the *latest* record for that source
   block. If a later level page upload reuses the font's source block
   for a different texture (exactly the block-sharing behaviour B83's
   comment describes: "the level's pages share VRAM blocks"), the font
   silently decodes as that other texture. B83 made the record
   *survive*; nothing makes it *the same texture it was when the
   relocate happened*. A per-page generation snapshot at relocate
   time, checked at decode, is the closure.
2. **The relocated decode drops CSA (and CSM/CLD).**
   `gs_decode_tex0`'s HL/HH branch rebuilds `t2` from the record's
   dest/width/psm/clutdest/clutpsm and the original TEX0's TW/TH/TCC/
   TFX — but **not CSA bits 56–60**. For a PSMT4 source, CSA selects
   which 16-entry CLUT subset the font uses; dropping it can pick the
   wrong subset while every other field is right. This is a live
   wrong-colour seam of exactly the CSM1 family, in the font path
   itself.
3. **`tex_rec_find` vs `gs_note_texture` key asymmetry.**
   Note replaces the *first* record matching (dest, psm); find returns
   the *last* record matching dest alone (psm unchecked). Duplicate
   (dest, different-psm) records — possible when a block is reused
   across formats — make find return a record note would not have
   updated. Key discipline must be one function, used by both.
4. **Sticky availability (§1.2).** `gs_tex0_available` for the
   non-relocated case is the never-cleared page boolean: after the
   font's page is overwritten, the font is still "available" and
   decodes whatever now lives there. Same class, third instance.
5. **`tex_recs` capacity is a silent wall** (4096 records;
   `gs_note_texture` returns void and drops the note when full). At
   B83's gate the count was 208 — headroom today, but a full-table
   drop recreates "known=0" with no log line. Every silent drop in
   this table family should be a log-once + counter.

**Design consequence:** the fix is not more care in the side tables;
it is giving the side tables the same generation discipline as the
cache (§2.2) so identity = (block, format, **generation at note
time**), and decode can *detect* — and log — a generation mismatch
instead of decoding the wrong texture confidently.

### 1.4 CSM1 / CLUT history — the seam the design must not reopen

- `texview_gs.h` addressing (page/block/column for PSMCT32/16, PSMT8,
  PSMT4) is **checked texel-for-texel against OpenGOAL's
  `texture_conversion.h`** (header comment; `tools/rung3` checker).
  This is the one swizzle surface with cross-implementation proof.
  Keep all reads going through it — it is our equivalent of zero3ds's
  single GS-memory model discipline.
- `clut_lookup` in `gs_ps2.c` is **not** covered by that check. It is
  hand-rolled CSM1: the 8-bit path computes the 16×16 strip interleave
  inline; the 4-bit path computes `e`, then for CPSM=PSMCT32
  *recomputes* `cx/cy` from `e`'s bits by a second formula. Whether
  this equals OpenGOAL's `swap34(n)` ordering (the form zero3ds uses,
  dossier §2.3) is **unproven in-tree** — colour-research candidate 4
  filed the same equivalence question for the offline converter
  ("a CSM1 unscramble error *shared* by converter and reference would
  pass every check") and its falsifier — cross-decode one terrain
  tpage through OpenGOAL's TextureDB path and byte-diff — has still
  not been run for either path.
- Offline world: the ETC1A4 alpha byte-order was **convicted swapped**
  once already (`etc1a4-alpha-audit.md`, fixed in the converter) —
  proof this programme's texture seams fail at packing/ordering
  details, not at architecture. Any new conversion tier (§2.4) ships
  with a texprobe-style reference sheet or it doesn't ship.

**Rule adopted for §2:** exactly one CLUT expansion function, used by
the software decoder, the warmer, and (later) the translator's
converter; the OpenGOAL cross-decode test is a *gate* item for the
first build that touches CLUT code, not a cleanup item.

---

## 2. The design, mapped onto our flow

### 2.1 GS-memory model scope: keep the full 4 MiB model

**Decision: full 4 MiB model (as today), page-tracked — not
page-level-only tracking.** Justification:

- **It already exists and is the swizzle-faithful surface.**
  `gs_vram()`'s 4 MiB calloc + `texview_gs.h` is precisely zero3ds's
  foundation (§2.3: "one swizzle-faithful memory model, all reads
  through it"). Replacing it with page-granular bookkeeping would
  discard the one proven component to save memory we are not short
  of: 4 MiB against the 48 MiB linear heap is affordable; the J3DT
  cache already budgets 16 MiB on top.
- **Textures are not page-aligned objects.** A texture's texels are
  swizzle-scattered across every page its (TBP, TBW, size) spans;
  its CLUT lives at a *different* block (CBP) in a different format.
  Page-level tracking *without* the byte model cannot answer the
  only question the cache asks — "give me this texture's texels" —
  it can only answer "did something change", forcing a second store
  anyway.
- **IMAGE transfers write texel-wise, not page-wise** (`xfer_word`
  walks TRXREG/TRXPOS through `gs_addr*`). The model is the transfer
  target; there is no page-shaped intermediate to track instead.
- **Relocation aliases** (PSMT4HL/HH fonts) mean one logical texture
  is *defined as* another block's bytes reinterpreted — only a byte
  model with address-level reads expresses that.
- **Future framebuffer-as-texture** (dossier §2.5 policies) needs the
  model to hold rendered output too; a transfer-only page tracker
  would have to be rebuilt then.

What the model lacks today is not scope but *metadata*: zero3ds
pairs his model with a written-words bitmap and per-page generations.
Ours has only the sticky written boolean. §2.2 adds the metadata;
the bytes stay.

Scope boundary (stated so it isn't rediscovered): the model holds
**transfer-written content only** — rendering is not modelled in it
(true today: the rasterizer draws to its own RGB buffer, never back
into VRAM). "Readback of never-written area" is therefore detectable
via the written bitmap, as in zero3ds. When the translator renders
into VRAM, framebuffer pages join the model as a *writer* (§2.2,
path 4) — the model doesn't change shape.

### 2.2 Generation counters

**Structures** (all in `gs_ps2.c`, exported read-only):

```c
#define GS_PAGES 512                      /* 4 MiB / 8 KiB */
uint32_t gs_page_gen[GS_PAGES];           /* per-page generation */
uint32_t gs_vram_epoch;                   /* bumped on model reset/realloc only */
```

2 KiB of counters. `gs_vram_gen` is **kept as a derived value**
(sum of all page gens, or a counter bumped once per *committed
batch* of page stamps) so existing callers keep compiling; new
callers use the per-page API:

```c
uint32_t gs_page_gen_at(uint32_t byte_addr);
uint64_t gs_range_gen_sum(uint32_t base_bytes, uint32_t n_pages); /* fold CLUT range in too */
```

**Where incremented — by write batch, not per word.** Writers mark
pages into a 512-bit dirty bitmap as they write; a *commit* point
folds the bitmap into `gs_page_gen[]` (one increment per dirty page
per batch) and clears it. This keeps `xfer_word`'s inner loop free of
counter churn and gives generations a well-defined meaning: "the
number of completed write batches that touched this page."

| # | Write path (today's code) | Marks pages at | Commit point |
|---|---|---|---|
| 1 | GIF IMAGE host→local: `xfer_word()` via `gif_qword` FLG=IMAGE, armed by `GS_TRXDIR` | each `memcpy`/byte/nibble write (replace `vram_mark`'s boolean set with bitmap set — same address, same cost) | transfer end: where `xfer_on` flips 0 inside `xfer_word`, **and** at `gs_frame_submit` exit (a transfer may span packets; frame end is the visibility boundary the rasterizer samples after) |
| 2 | PC texture-page upload: `gs_texture_page_upload()` (called from `bridge_pc_texture_upload_now`, itself called by the game's texture-page relocate method during DGO load — `gklite_dgo.c` EXECUTE path) | each destination word via `gs_addr32` (already computed per texel-word) | end of each segment loop / function exit. One upload = one batch = +1 on its pages, regardless of segment count — define it as function-exit commit so a multi-segment page upload is a single generation step |
| 3 | `gs_texture_relocate()` | **writes no VRAM bytes — must stop bumping the VRAM generation.** Instead: bump a separate `reloc_epoch` and stamp the new `reloc_rec` with the source pages' current generation sum (§1.3.1 closure) | at the relocate call itself |
| 4 | *(future, translator)* GS framebuffer writes / display-as-texture snapshots | render-target pages | frame end. Reserved now so the translator's first commit uses this table, not a new global |

Also: `gs_vram_page_written()` stays (availability is a different
question from freshness) but becomes *derived* — a page is written
iff its gen > 0 or an explicit written-bitmap bit is set; keep the
bitmap, since a page can be written by a batch and the distinction
matters for §2.1's never-written detection. The sticky boolean's
*semantics* change in one place only: availability for a texture
must additionally require the entry's generation check (§2.3) —
"was written" stops being a freshness claim.

### 2.3 The full-state cache key, and validation order

**Key** (for the GS-path cache — software now, translator later; the
J3DT cache's key stays (slot, id), §1.1):

```c
typedef struct {
    uint64_t tex0;        /* canonicalised: CLD bits 61-63 masked out
                             (load control, not sampling — the mask
                             draw_key_check already applies), all else kept:
                             TBP TBW PSM TW TH TCC TFX CBP CPSM CSM CSA */
    uint64_t texa;        /* NEW state capture: TA0 TA1 AEM (GS TEXA_1) */
    uint32_t tex1;        /* NEW: LOD bias/K/L + MMAG/MMIN/MIP filters (TEX1_1) */
    uint32_t clamp;       /* full CLAMP_1: WMS WMT + region MINU/MAXU/MINV/MAXV
                             (today gs_draw keeps only the low 4 bits) */
    uint32_t miptbp[3];   /* NEW: MIPTBP1_1/MIPTBP2_1 level base pointers
                             (0 when TEX1 says no mip chain) */
    /* resolved identity for PSMT4HL/HH: the relocate resolution, so a
       font and a direct texture at the same block never alias */
    uint32_t reloc_src;   /* 0 = not relocated; else source block */
    uint32_t reloc_fmt;
    /* validation snapshot (not identity — checked, not compared as key) */
    uint64_t gen_tex;     /* gs_range_gen_sum over texture pages */
    uint64_t gen_clut;    /* gs_range_gen_sum over CLUT pages (0 if direct) */
    uint64_t gen_mips;    /* folded sums for mip level pages */
    uint32_t reloc_gen;   /* source-page gen sum at relocate time (fonts) */
    uint32_t epoch;       /* gs_vram_epoch at decode */
} GsTexKey;
```

Prerequisite state capture (the design is explicit that these
registers are **not in `gs_state` today**): add `TEXA_1`, `TEX1_1`,
`MIPTBP1_1`, `MIPTBP2_1`, `TEX0_2`/`CLAMP_2` handling to `gs_write`,
and widen `gs_draw` to carry `texa`, full `clamp`, and a key index.
TEST's alpha-test fields (ATE/ATST/AREF) are *draw* state, not
texture identity — they belong in `gs_draw` beside `alpha`, not in
this key; listed here so nobody files their absence against the key.

**Validation order — cheap first** (per `tex_get` / translator bind):

1. **Epoch.** `entry.epoch != gs_vram_epoch` → dead. (Model reset
   only; near-free.)
2. **Key compare.** Full struct compare of the identity fields
   (tex0/texa/tex1/clamp/miptbp/reloc). Miss → this is a *different
   texture*, decode fresh; not a staleness event.
3. **Generation sums.** Recompute `gen_tex + gen_clut + gen_mips`
   (and `reloc_gen` for relocated entries) from `gs_page_gen[]` over
   the entry's page ranges. Equal → **hit, no byte of VRAM read.**
   This is the step that replaces today's global nuke: an upload to
   an unrelated page now costs one sum over the sampled texture's
   own pages (typically ≤ 8 pages for HUD textures), not a
   re-decode of everything.
4. **Content hash — gate/debug tier only.** FNV-1a over the source
   pages (the same function the host J3DT path already uses),
   compared against the entry's stored hash. Never on the shipping
   path per-frame; used (a) in hostgate to prove generations never
   miss a real change over a recorded stream, and (b) as a
   Witness-triggered on-device spot check. Zero3ds validates
   epoch → gens → hashes on his shipping path; we demote hashes to
   the gate because our generation commit points are *inside* the
   only writers, whereas his model accepts deferred writes — if a
   writer outside §2.2's table ever appears, hashes get promoted
   back. Stated as a deliberate, reversible deviation.
5. Only on a generation mismatch: **re-decode** (software) /
   re-convert + re-upload (translator), re-snapshot the gens.

**Upload-skip (identical re-uploads).** At `gs_texture_page_upload`
entry — the one writer whose *source* is fully known upfront (EE
memory: segment data pointer, size, dest) — sparse-sample the source
(first/middle/last 64 B + total size + dest + mode) against a
per-dest last-upload record; on a full match, skip the VRAM rewrite
*and* the generation commit entirely. This is the common case at
level reload and font re-setup, and today it needlessly nukes the
whole raster cache. For GIF IMAGE transfers the source streams
through the packet walk, so pre-skip is not available to the
software interpreter; the translator, which sees DMA chains in EE
memory before executing them, gets the same per-dest record check
at chain level. (Translator-phase, §3.)

### 2.4 The two-level-alpha rule, in both worlds

**The rule (zero3ds §2.3):** after CLUT expansion and TEXA
application, if every texel's alpha is two-level, store/convert as
RGBA5551; else RGBA8. **Ordering constraint our flow adds:** TEXA
must be applied *before* classification — for PSMT8/PSMT4 the texel
carries no alpha of its own; the sampled alpha *is* TA0 or TA1
selected by the texel's alpha bit (with AEM forcing 0). Classifying
pre-TEXA misclassifies exactly the indexed population. This is
another reason TEXA capture (§2.3) precedes the tier landing.

**Software rasterizer (now) — what it means:**

- *Storage:* `tex_ent.px` becomes a tagged union: `fmt` ∈
  {RGBA8 (4 B/texel), RGBA5551 (2 B), RGB565-opaque (2 B — the
  degenerate two-level case where the two levels are {absent}:
  every alpha == 255 after expansion, including TCC=0 draws where
  texture alpha is never sampled; TCC is in the key, so this is
  sound per-entry)}. Decode already produces the expanded alpha
  (`gs_decode_tex0`'s `a8` line), so classification is a free
  by-product of the decode pass: track `seen_alpha_min/max/interior`
  while writing texels.
- *Memory meaning:* the live cache's worst case halves (≈24 MiB →
  ≈12 MiB) and the *typical* HUD/font case — PSMCT16 sources are
  natively 1-bit alpha (0/0x80 from `c16to32`), fonts are PSMT4 —
  is two-level **by construction**, so the title-screen working set
  halves unconditionally. With per-entry byte accounting (§3 L2)
  the cache gets a real budget for the first time.
- *Sampling cost:* the rasterizer's inner loop unpacks 5551→floats
  per sample instead of loading a u32. For the 2D menu/text load
  this is noise; it is *not* noise for a future software-sampled 3D
  path — which is one more reason 3D belongs to the translator, and
  the software cache's budget should be sized for HUD-class work.
- *Honesty — the price:* RGB drops 8→5 bits/channel. For PSMCT16
  and PSMT4HL/HH sources that is **lossless** (the source *is*
  5551 / CLUT-expanded from 5551-or-8888 CLUT entries — for PSMCT32
  CLUTs the CLUT colours truncate). For direct PSMCT32 textures
  with graded RGB and two-level alpha, it is a real quality trade —
  zero3ds accepts it wholesale; we accept it with a texprobe A/B
  sheet on the gate for the first build that enables the tier, and
  the classification census (§3 L4) reports how much of Jak's
  actual population is natively-lossless vs truncated, so the call
  is made on Jak's data, not Fatal Frame's.

**Hardware translator (later) — what it means:**

- The converted texture is a `C3D_Tex` in `GPU_RGBA5551` instead of
  `GPU_RGBA8`: half the linear-memory (or VRAM) footprint, half the
  upload bandwidth, half the sampler fetch bandwidth — on exactly
  Jak's foliage/alpha-test population (shrub ETC1A4-class content
  in the offline world; in the GS world, the alpha-tested sprite/
  foliage textures the game streams). Budget accounting counts the
  *converted* bytes, as `texcache.c` already does for J3DT records.
- The offline J3DT world already embodies the rule (converter picks
  RGBA5551 for binary alpha, TEXTURE-SPEC.md) — the translator
  adopting it makes both worlds' policies identical, one rule to
  test. Note the offline world's *other* answer for this population
  is ETC1A4 (graded-ish alpha at 1 B/texel, GPU-native); runtime
  ETC1 encoding is not on the table (encode cost), so 5551 is the
  runtime tier and ETC1A4 stays an offline-only tier. Stated so the
  two are never conflated in a budget line.
- Alpha-*test* itself (TEST ATE/ATST/AREF) stays draw state on the
  PICA (alpha test is a TEV/fragment op there); the tier decision
  only changes storage, never test semantics.

### 2.5 Load-time warming — our improvement on zero3ds

Zero3ds converts on first sample because his loader doesn't control
when textures arrive. Ours does, at four distinct events. Warming =
run the decode/convert for an entry *at the event*, so first sample
is a validation (§2.3 steps 1–3), not a conversion.

| # | Loader event (today's code) | Warm what | Why then |
|---|---|---|---|
| W1 | `gs_texture_page_upload()` returns, per texture-page (invoked from the game's own texture-page relocate during DGO load, `gklite_dgo.c` EXECUTE branch → game method 7 → `bridge_pc_texture_upload_now`) | Every `tex_rec` that `note_page_textures` just recorded from this page — decode each into the GS cache under its §2.3 key | The page's bytes are complete and final at this instant (the upload just wrote them); the tex_rec list is already parsed and in hand. This is the single highest-value warming point: level-load cost paid once, at load, behind the loading path — not smeared across the first seconds of play. |
| W2 | `gs_texture_relocate(dst, src, fmt)` (font setup) | The resolved relocated texture, immediately, under its resolved key (incl. `reloc_gen` snapshot) | The font is sampled on the very next frames. Warming here also converts §1.3's silent wrong-font failure into a *load-time* log: if the source record or generation is wrong, the warm decode is where it is seen first, with the relocate's own log line beside it. |
| W3 | DGO load completion for a package containing texture pages — concretely ART.CGO in the LIVE path (`main.c: liveLoadFont` / the game's play load) and level DGOs via `gk_dgo_load_file`'s verdict point | Sweep: any `tex_rec` noted during this package's objects that W1 missed (e.g. pages whose relocate ran before the cache existed at boot) | Catches the ordering gap between "cache initialised" and "first pages uploaded" — the boot path uploads before some subsystems exist; a completion sweep is the honest backstop. Cheap: resident entries validate by gens and skip. |
| W4 | `gs_frame_submit()` exit, per frame | **Not conversion — pre-validation only:** walk `draws_buf`, for each distinct tex0 resolve its key and run §2.3 steps 1–3, collecting the frame's working set (this set is also the frame-protection list for §2.6) | Mid-frame GIF IMAGE uploads (streamed textures) cannot be warmed at load — they don't exist yet. But their first *sample* is the rasterizer loop immediately after submit; validating at submit exit moves even that cost out of the per-pixel path and gives eviction its protected set in the same pass. |

J3DT world: warming already exists (`texcache_activate`/preload +
neighbour mip-0 partials) and needs no change beyond §2.6's frame
stamp. The two worlds' warming vocabularies should share names in
logs (`WARM …` lines with the same fields) so one Witness stream
reads consistently.

### 2.6 Eviction: frame-protected LRU under a hard byte budget

Applies to the GS cache (new) and as an amendment to the J3DT cache:

- **Byte budget, not entry count.** GS software cache: propose
  **8 MiB** of decoded payload (HUD/menu working set is a handful of
  ≤512×512 textures; 8 MiB is ≥ 32 full-size RGBA8 or 64 at 5551 —
  generous for its job, and a *cap* where today there is none).
  Translator cache budget is a translator-phase number (VRAM is
  6 MiB total; linear is the realistic home, per streaming-design
  §2.1) — the *policy shape* is fixed here, the number is not.
- **Frame protection (zero3ds's rule, verbatim in effect):** an
  entry sampled in the current or previous frame may not be
  evicted. Implementation: `last_frame_used` stamp per entry
  (frame counter from `gs_frames_submitted()`), eviction skips
  entries with `last_frame_used >= current_frame - 1`. Past
  budget + 1/8 with only protected entries available → the draw
  renders **untextured** (software: vertex colour only — which is
  already `tex_get`'s NULL behaviour; translator: bind the stand-in)
  rather than evicting a protected entry or exceeding budget.
  Refusal is logged as a counter, never silent.
- **Retirement lag:** a replaced entry (same key, new generation)
  retires two frames after last use (zero3ds's rule) — in the
  software cache this is simply LRU + frame protection interacting;
  stated explicitly for the translator, where a C3D_Tex may still
  be referenced by a queued frame.
- **J3DT amendment:** `enforce_budget` pass 2 and `pool_alloc`'s
  fallback eviction skip entries whose bundle was bound in the
  current frame — needs one exported frame counter the legacy
  renderer increments per flight/frame; until a caller supplies it,
  behaviour is unchanged (stamp defaults to "old"). Small, safe,
  and it removes the only policy gap between the two caches.

### 2.7 Mip carry

Zero3ds has no slot for mips in key or budget (§3.2 of the dossier);
ours must, in both worlds:

- **J3DT world: already carried** (chains in `data_bytes`,
  `C3D_TexInitMipmap`, partial→full upgrade). No design work; the
  B31 mip-clamp A/B remains the open *quality* experiment, not a
  cache-design question.
- **GS world — capture first, decode second.** TEX1 (LOD method,
  filters) + MIPTBP1/MIPTBP2 (level base pointers; levels' TBW
  halves per level) enter `gs_state` and the §2.3 key (`miptbp[]`,
  `gen_mips`). The game's uploads of levels 1+ are ordinary VRAM
  writes, so §2.2's generations cover them with no new writer.
- **Software rasterizer:** store the chain (each level decoded via
  `gs_decode_tex0` generalised to a level's TBP/TBW/dims), account
  its full bytes, but **sample level 0 in B84's world** — the
  rasterizer has no per-pixel derivatives worth trusting, and a
  per-triangle area-based LOD pick is a quality experiment, not a
  cache feature. Storing the chain now means the translator
  inherits validated data instead of re-deriving it.
- **Translator:** chain converts level-by-level into a mipmap
  `C3D_Tex`; TEX1's MMAG/MMIN become the PICA mag/min/mip filters;
  budget counts the full chain (≈ +33% over level 0 for a full
  chain — the number budget discussions must use, not level-0
  bytes; `texcache.c`'s `data_bytes` accounting already does this
  correctly in its world).

---

## 3. B84 landing list — honest split

Constraint honoured throughout: B84 is the title-screen build. The
LIVE path it must not destabilise is `gameLiveLoop →
gs_raster_frame → tex_get → gs_decode_tex0`, and the font path
through ART.CGO. Everything in §3.1 is either (a) additive metadata,
(b) log/census-only, or (c) confined to `gs_raster.c`'s cache
internals behind the existing `tex_get` signature. One variable per
build is the programme rule — the coordinator should treat §3.1 as
a *menu* ordered by value/risk, not a bundle; L1+L3 are the pair
that closes the font class.

### 3.1 Small enough to land WITH B84

| # | Piece | Integration point (file / function) | Risk / evidence |
|---|---|---|---|
| L1 | **Per-page generations + dirty-bitmap commit** (§2.2 paths 1–2); `gs_vram_gen` becomes derived. Raster cache validates per-entry against the pages of *its* texture+CLUT instead of the global nuke | `gs_ps2.c`: `vram_mark` → bitmap; commit in `xfer_word` transfer-end + `gs_frame_submit` exit + `gs_texture_page_upload` exit; new `gs_page_gen_at`/`gs_range_gen_sum`. `gs_raster.c`: `tex_ent` gains `gen_tex/gen_clut/epoch`; `tex_get` validates | Medium-small. Behaviour change is *less* invalidation, never different pixels on a hit — a generation bug shows as a stale texture, so hostgate needs one new line: scripted upload-A / sample / overwrite-one-page-of-A / sample, asserting only A re-decodes. Gate-visible via existing text read. |
| L2 | **Byte accounting + budget cap in the software cache** (§2.6, 8 MiB proposed), LRU unchanged, frame stamp added but protection enforced only against *non-current* entries in B84 (full current+previous protection rides with it — it is the same `if`) | `gs_raster.c`: `tex_ent.bytes`, `texc_bytes_resident`, eviction loop in `tex_get` | Small, single file. Worst case today is already unbounded; any cap is strictly safer. Census line: cache bytes + evictions in the LIVE frame log. |
| L3 | **Font/relocate hardening** (§1.3): relocate stamps `reloc_gen`; decode verifies it and logs once on mismatch instead of decoding confidently; relocated decode carries **CSA/CSM** from the original TEX0; `relocs[]` overflow and `tex_recs[]` full become log-once + counter; one shared key-match helper for note/find | `gs_ps2.c`: `gs_texture_relocate`, `gs_decode_tex0` HL/HH branch, `gs_note_texture`, `tex_rec_find` | Small and squarely in B83's blast radius — same functions B83 just touched, same hostgate pattern ("font textures survive later page uploads" gains a sibling: "…and a *reused* source block is detected, not misdecoded"). Directly protects the title screen's one texture. |
| L4 | **Two-level-alpha classification, census only** (§2.4): decode tracks alpha class; LIVE log reports per-texture class + the population split (natively-lossless 5551 vs truncated vs graded) | `gs_ps2.c`: `gs_decode_tex0` gains an out-param (or a `gs_last_decode_alpha_class()` readback, to avoid signature churn for other callers) | Zero behaviour change — measurement only. Buys the data for the 5551 storage decision instead of importing Fatal Frame's answer. |
| L5 | **TEXA/TEX1/MIPTBP state capture, census only** (§2.3 prerequisite): registers stored in `gs_state`, TEX0_2/CLAMP_2 stop falling through silently (stored or log-once if Jak never writes them — either outcome is information), one census line per frame summarising distinct TEXA values seen | `gs_ps2.c`: `gs_write` cases, `gs_state` fields | Small, additive. Does **not** enter the key or draw grouping in B84 — keying on state the game may set mid-frame in ways we haven't characterised is how a title screen regresses. Capture now, key in the translator. |
| L6 | **W2 font warming** (§2.5): at relocate, pre-decode the resolved font texture into the raster cache | `gs_ps2.c`/`gs_raster.c`: new `gs_raster_warm(tex0)` called from `bridge_pc_texture_relocate` after `gs_texture_relocate` | Small; the decode it performs is the decode the next frame would do anyway. Makes the font's first sampled frame a validation hit and puts any §1.3 failure in the load log, not the frame. (Depends on L3's resolved-key correctness; land after L3 or not at all.) |
| L7 | **J3DT frame stamp** (§2.6 amendment), default-off behaviour identical to today | `texcache.c`: `enforce_budget`/`pool_alloc` skip check; `texcache.h`: one new setter | Tiny, and the legacy paths are not the title screen — included only because it is the same policy landing in the same build's diff, cheaply. Deferrable without consequence. |

**Explicitly NOT in B84** (would destabilise or is untestable at
title-screen scope): changing `tex_ent` storage to 5551 (needs the
L4 census + a texprobe A/B first); upload-skip (needs the per-dest
record + a stream-replay gate test); W1/W3 warming sweeps (the
title screen's only page flow is the font — W2/L6 covers it; level
pages arrive with levels); mip decode in the software path.

### 3.2 Translator-phase (design fixed here, landing later)

| # | Piece | Integration point |
|---|---|---|
| T1 | Full §2.3 key (incl. TEXA/TEX1/clamp-region/MIPTBP) as the hardware cache key; validation order §2.3 steps 1–3 on the bind path, hash tier in gate builds | Translator's texture unit (successor to `tex_get`); state from L5's captured registers |
| T2 | Two-level-alpha → `GPU_RGBA5551` conversion tier (§2.4), Morton re-tile at convert time, converted-bytes budget accounting | Translator converter (successor to `gs_decode_tex0`); classification from L4's logic, promoted from census to decision |
| T3 | Mip chains end-to-end (§2.7): per-level conversion into mipmap `C3D_Tex`, TEX1 filters → PICA filters, full-chain budget accounting | Translator converter + bind (filter state per texture) |
| T4 | Frame-protected LRU over the hardware cache with the §2.6 refusal rule (draw untextured past budget + 1/8) and two-frame retirement of replaced `C3D_Tex` objects | Translator cache manager; frame counter from the translator's frame loop |
| T5 | Upload-skip for GIF IMAGE / DMA-chain transfers via the per-dest sparse-sample record (§2.3) | Translator's DMA interpreter, before chain execution (the point where the full source is visible — unavailable to the software interpreter) |
| T6 | W1 + W3 warming (§2.5): pre-convert tex_recs at page-upload return and sweep at DGO-load completion, on the translator's service thread/schedule (never inside a bind — the `texcache_install` B30 pattern is the shape) | `gs_texture_page_upload` tail; `gk_dgo_load_file` verdict point; ART.CGO/level load events in `main.c` |
| T7 | CLUT cross-decode gate (§1.4): OpenGOAL TextureDB vs our `clut_lookup` byte-diff over sampled tpages, as a standing hostgate line before any CLUT-touching build | Hostgate / `tools/rung3`-style checker; `gs_ps2.c: clut_lookup` is the unit under test |
| T8 | Framebuffer pages as model writers (§2.2 path 4) + display-as-texture snapshot/alias policy (dossier §2.5) | Translator render-target manager |

### 3.3 What this design deliberately does not do

- **Does not merge the two caches.** J3DT (offline, immutable,
  content known at build time) and GS (runtime, mutable VRAM,
  generation-tracked) have different identity semantics; merging
  them was the shape of several pre-B79 confusions. They share
  *policy* (budget, frame-protected LRU, warming vocabulary,
  census fields), not code or keys.
- **Does not copy zero3ds's hash-on-shipping-path validation**
  (§2.3 step 4 gives the reason and the reversal condition).
- **Does not pre-convert Jak's textures offline for the GS path.**
  The game's own upload stream is the title screen's lifeline and
  the translator's input; §2.5 warming gets the same "converted
  before first sample" benefit without a second asset pipeline.

---

## Appendix — evidence index

- Two-cache split & LIVE path: `main.c` `gameLiveLoop` (gs_raster
  only) vs `texcache_*` call sites (legacy flight/bench sections).
- Global-gen invalidation: `gs_raster.c: tex_get`,
  `gs_raster_invalidate_textures`; gen bump sites `gs_ps2.c`
  (TRXDIR case, `gs_texture_relocate`, `gs_texture_page_upload`).
- Sticky availability: `gs_ps2.c: vram_page_written[]`, `vram_mark`,
  `gs_tex0_available`.
- Font class: `gs_ps2.c: gs_note_texture` (B83 in-place replace +
  its comment), `tex_rec_find`, `relocs[16]`, `gs_decode_tex0`
  HL/HH branch (CSA absent from rebuilt `t2`); `build83-worklog.md`.
- Missing state: `gs_ps2.c: gs_state` field list; `gs_write` switch
  (no TEXA/TEX1/MIPTBP/TEX0_2 cases); `draw_key_check` (CLD mask,
  clamp truncated to 4 bits in `gs_draw`).
- CLUT: `gs_ps2.c: clut_lookup`; `texview_gs.h` header (OpenGOAL
  check scope = addressing only); `colour-research.md` §(c) CLUT
  note + candidate 4; `etc1a4-alpha-audit.md` (packing-seam
  precedent).
- J3DT cache: `texcache.c/.h` in full; `streaming-design.md`
  §2.1/§3/§4.3 (linear-memory budget rationale); TEXTURE-SPEC.md
  (offline 5551/ETC1A4 tiers, mip size math).
- Zero3ds doctrine: `research/zero3ds-comparison.md` §2.3, §3.2,
  §3.8, recommendation 2.
