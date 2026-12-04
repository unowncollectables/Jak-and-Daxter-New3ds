# Build 22 Lane F — Village2 Census: the Data-Side Ledger

Independent cross-check of the village2 linear-memory drain, computed
**only** from the Build 21 SD package (`builds/sdcard-b21/jakp0/`,
read-only) parsed with the loaders' own format math, plus the
allocation formulas in `phase1/spike2-b21/source/main.c` /
`texcache.c` and the shipped libctru/citro3d binaries. Hardware
anchors (Build 21 log): entry `lfree=31,660,032`; `lfree=91,776` at
warrior's `alloc-sbuf` failure; texcache FINAL `resident=3,108,544`.

**Headline: the data side closes the ledger to 56 bytes.** Geometry
payload 27,842,494 B + texcache citro3d allocations 3,093,120 B +
chars 0–3 payload 583,072 B + **49,514 B of MemPool 128 B-alignment
gaps across the 785 allocations** = 31,568,200 B consumed, predicting
**91,832 B free vs 91,776 B observed — residual 56 B**, the size of
exactly one initial alignment-phase gap (§5). The prior ledger's
34,146 B "slop" is not slop: it is +49,514 B alignment gaps −
15,424 B by which citro3d's mip-chain allocation formula
*under*-allocates relative to the bundle's stored bytes.

---

## 1. Geometry — `village2-full-shrub-geo0.bin` (27,847,078 B on SD)

Loader cost model (`loadRealData`, main.c:788–790): per chunk,
`verts = linearAlloc(sizeof(vertex) × vcount)` with
`vertex = {float[3] pos, float[2] uv, float[3] color}` = **32 B**
(main.c:314); `indices = linearAlloc(2 × icount)`; `draws =
malloc(16 × dcount)` (`j3d_draw`, main.c:600) — **regular heap**.
The `j3d_chunk` array itself is the static `.bss` `chunks[40]`
(main.c:609–621), and there is **no GPU copy**: the renderer binds
the linear buffer in place (`BufInfo_Add(bufInfo, ch->verts, …)`,
main.c:3140). Village2's level-table entry has `cull=0`
(main.c:3215–3216), so the one transient linear allocation in the
geometry path (the cell partition's `newidx`, main.c:657) never
runs. Per-chunk linear cost is therefore exactly `32·vc + 2·ic`:

| Chunk | vc | ic | dc | verts (32·vc) | indices (2·ic) | linear total |
|---:|---:|---:|---:|---:|---:|---:|
| 0 | 47,088 | 111,300 | 88 | 1,506,816 | 222,600 | 1,729,416 |
| 1 | 640 | 1,482 | 7 | 20,480 | 2,964 | 23,444 |
| 2 | 404 | 810 | 3 | 12,928 | 1,620 | 14,548 |
| 3 | 55,170 | 134,328 | 1 | 1,765,440 | 268,656 | 2,034,096 |
| 4 | 60,000 | 147,720 | 1 | 1,920,000 | 295,440 | 2,215,440 |
| 5 | 38,242 | 94,884 | 1 | 1,223,744 | 189,768 | 1,413,512 |
| 6 | 31,194 | 72,528 | 1 | 998,208 | 145,056 | 1,143,264 |
| 7 | 60,000 | 147,168 | 1 | 1,920,000 | 294,336 | 2,214,336 |
| 8 | 58,996 | 142,350 | 32 | 1,887,872 | 284,700 | 2,172,572 |
| 9 | 29,040 | 62,766 | 34 | 929,280 | 125,532 | 1,054,812 |
| 10 | 55,696 | 134,556 | 22 | 1,782,272 | 269,112 | 2,051,384 |
| 11 | 32,082 | 78,732 | 45 | 1,026,624 | 157,464 | 1,184,088 |
| 12 | 59,992 | 140,046 | 15 | 1,919,744 | 280,092 | 2,199,836 |
| 13 | 42,694 | 84,618 | 11 | 1,366,208 | 169,236 | 1,535,444 |
| 14 | 60,000 | 150,696 | 1 | 1,920,000 | 301,392 | 2,221,392 |
| 15 | 37,160 | 77,136 | 3 | 1,189,120 | 154,272 | 1,343,392 |
| 16 | 41,760 | 77,256 | 2 | 1,336,320 | 154,512 | 1,490,832 |
| 17 | 49,213 | 112,935 | 4 | 1,574,816 | 225,870 | 1,800,686 |
| **Σ** | **759,371** | **1,771,311** | **272** | **24,299,872** | **3,542,622** | **27,842,494** |

Parse check: the walk consumes the file **exactly** — 27,847,078 =
16 B header (embedded texture section is empty, `ntex=0`) + 18×12 B
chunk headers (216) + 27,842,494 payload + 272 draws × 16 B (4,352,
malloc heap).

**Verdict on "27.84 MB": correct — as decimal MB of payload.**
27,842,494 B = 27.84 MB (10⁶) = **26.55 MiB** (2²⁰). The true
linear *span* is slightly larger: in load order the 36 allocations
accrue 1,808 B of alignment gaps (§5), for **27,844,302 B** of pool
span. Anyone quoting "27.84 MB" against a MiB-denominated budget is
understating by 1.29 MB of unit error alone.

## 2. Texcache — `village2.j3dt` (3,164,584 B on SD)

File: 24 B header + 737 records × 76 B (56,012) + payload region
56,040 → 3,164,584 (4 B pad after the record table). Every record's
`data_bytes` equals the sum of its stored-dims mip levels (verified
for all 737; formats: 442 ETC1, 244 ETC1A4, 40 RGB565, 4 RGBA5551,
7 RGBA8). **Σ `data_bytes` = 3,108,544 B — the hardware FINAL
`resident=` line is the bundle's stored bytes, exactly.**

Per-texture linear-side cost during install (`entry_load`,
texcache.c:99–175):

| Term | Pool | Size |
|---|---|---:|
| `C3D_Tex` backing store | **linear** | citro3d allocation (below) |
| staging buffer `malloc(want)`, `want = data_bytes`, freed at texcache.c:160 | regular heap, transient | per texture = its `data_bytes` (largest single: 87,392 B) |
| remap entry `remap[i]` (texcache.c:326) | regular heap, kept | 4 B × 737 = 2,948 B total |
| record `records[i]` (texcache.c:325; `TexCacheRecord` = 76 B, texcache.h:44–56) | regular heap, kept | 76 B × 737 = 56,012 B total |
| raw parse buffer (texcache.c:333, freed :355) | regular heap, transient | 56,012 B once |
| pool `Entry` structs | static `.bss` `g_pool[3072]` | 0 per install |

**Destination of the payload: LINEAR, settled from the code path.**
`entry_load` installs with `C3D_TexInitMipmap` (mip_levels > 1,
texcache.c:132) or `C3D_TexInit` (texcache.c:135). In the shipped
citro3d headers (`/opt/devkitpro/libctru/include/c3d/texture.h:94–105`)
both are `C3D_TexInitWithParams` with `onVram = false`; only
`C3D_TexInitVRAM` passes `true`. Disassembly of the shipped
`libcitro3d.a` `C3D_TexInitWithParams` confirms the `onVram=false`
branch calls **`linearAlloc`** (the `true` branch calls `vramAlloc`).
The 3.11 MB is not, and cannot be, in the 6 MiB VRAM.

**But the linear charge is not 3,108,544 B.** citro3d allocates
`C3D_TexCalcTotalSize(level0, maxLevel)` (texture.h:73–92):
`((s − (s >> (2·(maxLevel+1)))) · 4) / 3`, with `level0 = table[fmt]
· (pad_w·pad_h/8)` (table recovered from the binary's switch table:
RGBA8 32, RGB565/RGBA5551 16, ETC1 4, ETC1A4 8) and
`maxLevel = floor(log2(min(pad_w,pad_h))) − 3` for mipmapped
textures, 0 otherwise. The quartering formula assumes every mip
level is exactly ¼ the previous; the bundle's stored chain pads
each level's dims to a multiple of 8 (minimum 8), so small tail
levels store *more* than the formula allocates for. Summed over the
737 records in preload (record) order:

- citro3d linear allocated: **3,093,120 B**
- stored bytes (`resident=` accounting): 3,108,544 B
- **delta: −15,424 B** (238 textures differ, all citro ≤ stored;
  worst single: −192 B). The loader's copy loop already tolerates
  this — it stops when citro3d's level size disagrees
  (texcache.c:150–156) — the tail bytes are simply never copied;
  the *allocation* is what the pool feels, and it is the smaller
  number.

Alignment gaps accrued during the 737 installs (record order):
46,706 B. Texcache span in sequence: 3,093,120 + 46,706 =
**3,139,826 B**.

## 3. Characters — `village2-merc.j3dm` (3,503,513 B on SD, 47 models)

J3DM parse check: the walk consumes the file exactly. Per-model
record = `52·vc` verts + `2·ic` indices + `20·dc` draws
(`merc_draw`, main.c:1144). Loader linear formulas (`loadMercFor`,
allocation order idx → pos → sbuf): `idx = linearAlloc(2·ic)`
(main.c:1349), `pos = linearAlloc(12·vc)` (main.c:1401),
`sbuf = linearAlloc(20·vc)` — `merc_static_vert` = uv[2]+color[3]
floats = 20 B (main.c:1145, alloc at :1414). Everything else in the
load is regular heap: the whole-file buffer (3,503,513 B, malloc'd
and freed on **every** character load), the 52 B/vert `src` copy
(freed), `draws` (20·dc, kept), the `skinopt_layout` (kept, sized
from the data's bucket counts below), and all kept anim data
(`tq` = frames·K·40 B, from the selected clip; parsed from each
J3DA, all nine files parse exactly end-to-end).

| # | Character (model) | vc | ic | dc | J3DM record (B) | J3DA file (B) | clip kept: frames×K → `tq` malloc (B) | idx 2·ic | pos 12·vc | sbuf 20·vc | **linear total** |
|---:|---|---:|---:|---:|---:|---:|---|---:|---:|---:|---:|
| 0 | sage-bluehut-lod0 | 4,156 | 15,489 | 32 | 247,730 | 256,648 | 26×72 → 74,880 | 30,978 | 49,872 | 83,120 | **163,970** |
| 1 | assistant-village2-lod0 (hut) | 3,981 | 15,708 | 23 | 238,888 | 412,510 | 8×94 → 30,080 | 31,416 | 47,772 | 79,620 | **158,808** |
| 2 | assistant-village2-lod0 (lev) | 3,981 | 15,708 | 23 | 238,888 | 412,510 | 8×94 → 30,080 | 31,416 | 47,772 | 79,620 | **158,808** |
| 3 | flutflut-bluehut-lod0 | 2,602 | 9,111 | 22 | 153,966 | 129,474 | 33×47 → 62,040 | 18,222 | 31,224 | 52,040 | **101,486** |
| 4 | warrior-lod0 | 2,662 | 10,116 | 19 | 159,036 | 145,199 | 51×57 → 116,280 | 20,232 | 31,944 | **53,240** | 105,416 |
| 5 | gambler-lod0 | 2,428 | 9,324 | 21 | 145,324 | 627,387 | 25×70 → 70,000 | 18,648 | 29,136 | 48,560 | 96,344 |
| 6 | geologist-lod0 | 2,869 | 9,558 | 24 | 168,784 | 115,809 | 33×76 → 100,320 | 19,116 | 34,428 | 57,380 | 110,924 |
| 7 | oracle-lod0 | 4 | 6 | 1 | 240 | 1,055 | 1×4 → 160 | 12 | 48 | 80 | 140 |
| 8 | sharkey-lod0 | 1,354 | 5,562 | 11 | 81,752 | 23,379 | 31×11 → 13,640 | 11,124 | 16,248 | 27,080 | 54,452 |

(Counts for warrior/gambler/geologist match the LOADFAIL lines —
vc=2662 ic=10116 dc=19, vc=2428 ic=9324 dc=21, vc=2869 ic=9558
dc=24 — and sage-bluehut vc=4156 / assistant vc=3981 match the
brief. The duplicate assistant is a genuine second load: two
`loadMercFor` calls, main.c:2298 and :2301, each with its own
idx/pos/sbuf and its own layout/`tq` mallocs.)

**The failed request: warrior's `alloc-sbuf` = 20 × 2,662 =
53,240 B exactly.**

**Residency of the 4 characters loaded before it: 163,970 + 158,808
+ 158,808 + 101,486 = 583,072 B** of linear payload (1,000 B more
of pool span with their 12 allocations' alignment gaps, §5).
Their kept regular-heap footprint (for completeness — not in the
linear ledger): layouts 95,721 + 99,461 + 99,461 + 65,312 =
359,955 B, draws 640+460+460+440 = 2,000 B, `tq` 197,080 B.

## 4–5. The assembled ledger and the residual

Allocator mechanics (from the shipped `libctru.a`, disassembled):
`linearAlloc(size)` is `linearMemAlign(size, 128)`;
`MemPool::Allocate` aligns the allocation's **start** up to the
128 B boundary inside the free block and stores the chunk at the
*requested* size — sizes are **not** rounded, there is no per-chunk
header in the pool (bookkeeping nodes are `malloc`'d), so each
allocation consumes `size + gap`, where `gap = (−running_position)
mod 128`. With no frees during the village2 load sequence
(geometry → texcache preload → cast, main.c load order), the pool
span is a deterministic function of the allocation order and sizes,
both of which the data fixes completely. 785 live allocations:
36 geometry + 737 texcache + 12 character.

| Step | Payload (B) | Gaps (B) | Span (B) | Predicted lfree |
|---|---:|---:|---:|---:|
| Entry (hardware) | | | | **31,660,032** |
| Geometry (18 ch) | 27,842,494 | 1,808 | 27,844,302 | 3,815,730 |
| Texcache (737) | 3,093,120 | 46,706 | 3,139,826 | 675,904 |
| Chars 0–3 | 583,072 | 1,000 | 584,072 | **91,832** |
| **Observed at warrior (hardware)** | | | | **91,776** |
| **Residual** | | | | **56 B** |

For reference, the payload-only ledger (stored texcache bytes, no
citro correction, no gaps) predicts 125,922 B — the prior
34,146 B remainder, which this census decomposes exactly:
**+49,514 B gaps − 15,424 B citro under-allocation = +34,090 B**,
leaving 56 B.

**The residual, named precisely: 56 B — one 128 B-alignment quantum
or less.** It is exactly the gap produced if the free block at
level entry began at offset 72 (mod 128) rather than the 0 this
simulation assumed: the entry block's alignment *phase* is set by
the pre-level boot allocations and is the one quantity the data
side cannot observe. Any alternative explanation must also sum to
exactly 56 B; no allocation in the load path is unaccounted for,
and no term larger than 56 B is available. **Ledger coverage:
31,568,200 of 31,568,256 B consumed = 99.9998%.**

Warrior's failure, in span terms: at his attempt the model pool
holds 91,832 B free in one block. His idx (gap 56 + 20,232) and pos
(gap 120 + 31,944) land, leaving 39,480 B; the sbuf then needs
53,240 B (+56 B alignment gap = 53,296 B effective) — **short by
13,816 B**. (Payload-only arithmetic says short by 13,640 B; the
difference is the two alignment gaps.) Chars 4–8 together need
367,276 B of payload, so the minimum reclaim before the character
phase is **275,500 B of payload** (367,276 − 91,776 observed free),
unchanged from the source-side figure.

## Verdict for the source-side ledger

- Geometry's true linear cost: **27,842,494 B payload /
  27,844,302 B span** (759,371 verts, 1,771,311 indices, 18
  chunks). "27.84 MB" was right in decimal MB; it is 26.55 MiB.
- Texcache payload destination: **linear** (`C3D_TexInit*`,
  `onVram=false` → `linearAlloc`), at citro3d's formula size
  **3,093,120 B**, not the stored/accounted 3,108,544 B.
- Failed sbuf: **53,240 B**. Four loaded chars: **583,072 B**.
- Residual for the source side to explain: **56 B** — the entry
  block's 128 B-alignment phase (or any single term of exactly
  56 B). Everything else — including the prior 34,146 B remainder —
  is accounted: 49,514 B of MemPool alignment gaps across 785
  allocations, offset by citro3d allocating 15,424 B *less* than
  the bundle's stored mip chains.
