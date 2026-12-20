# Geyser Rock | terrain fetch and independent ownership

**Decision.** First-use remapping of complete 32-byte records is the more promising isolated experiment. It preserves the shader and all ordered inputs. It has no guaranteed effect for one-record fetches, or when memory locality is already captured. Leave both changes off. No new package, world replay, JQ2 run or change to the game.

## Input and traffic accounting

The read-only reader.py authenticates the exact 64945 Training J3DL in the existing private replay copy and FRAME120-WITNESS-METADATA.json. fetch_model.py checks the source and installed ELF hashes, every draw span against its descriptor and every selected subrun against its source boundary. The reference is the prior native camera at Training 120, with its 512 ordered terrain draws and 316912 triangles. It is different from movement frame 120. The original full command list was not retained and the witness lacks hardware VBO addresses. The earlier linked control identity and accepted camera/ranges are described in README.md. The new tests use the same SDK library hashes.

* main.c 4262-4270 reads separate linearAlloc vertex and U16 buffers. Native hot loading calls loadRealData. main.c 7999 binds stride 32 with three float attributes (XYZ at 0, UV at 12, RGB at 20), permutation 0x210. Lines 8183 and 8198 emit original U16 subranges and whole draws. Camera clipping in native-source-training-effects.inc reads the original indexed positions. Bounds and camera batches remain on that path. No actor, sky, cloud, pond, material, texture, blocker, collision or order edits.
* In the pinned installed ELF linearAlloc at 0x4d72a8 passes 128 to linearMemAlign. BufInfo_Add at 0x4d4cd0 converts the pointer and encodes the stride at bit 16. C3D_DrawElements at 0x4d4f00 converts the index pointer, checks the base and encodes the width at bit 31. Linear heap allocation and requested alignment are established. The SDK address base is not the allocation address. No runtime bank, bus width, burst size, cache configuration, transaction counter or effective bandwidth was recovered.
* Excluding the four sky/cloud/pond draws (1560 triangles), 32 of the 49 spatial chunks contributed **508 calls, 315352 triangles, 946056 index references and 310475 distinct (chunk, vertex) records**. The 1050 selected subruns do not overlap. U16 payload is 1892112 bytes. Draw-cold aligned IBO touches for hypothetical 32/64/128-byte lines are 59586/30036/15265. All variants preserve the same offsets and index payload size.
* Stock vertex payload is 30273792 bytes counting every reference or 9935200 counting each distinct referenced vertex once. Compact stride gives 22705344 or 7451400 respectively. These are logical accounting scenarios. Actual transfer volume can differ. The prior canonical proof already saved 3111768 resident bytes. This analysis reuses its exact byte-fraction eligibility and includes the fourth padding byte. Compact shaders require RGB decode. The earlier canonical path changed CPU accessors, so its single-owner saving cannot also be credited to a design that keeps every original CPU buffer.

## Sensitivity, independent of frame timing

For a line of L bytes, count a touch if the same line has not occurred within the previous W index positions of this submission. Count both lines for straddles. Assume aligned starts, cold draws and no knowledge of actual hardware replacement policy. Stock unique-index counts under W = 0/4/16/64/256 are 946056/466808/367312/316493/310849. A one-to-one permutation leaves every equal-index distance unchanged. It can only improve which different records share a line. Counts below are modeled vertex line touches.

| L / W | Stock | RGB8 only | First-use only | Both, exploratory |
|---|---:|---:|---:|---:|
| 32 / 64 | 316493 | 430848 | 316493 | 238993 |
| 64 / 16 | 354821 | 431401 | 201174 | 151940 |
| 64 / 64 | 287204 | 335204 | 159353 | 120394 |
| 128 / 64 | 261971 | 277572 | 80487 | 60679 |
| 64 / unlimited within draw | 158330 | 120728 | 155516 | 116893 |

At 64/64 full remapping saves 127851 modeled touches (44.52% of vertex touches, 8182464 nominal line bytes). At unlimited within-draw reuse that advantage drops to 1.78%. Compact stride alone has more straddles at finite windows. In a separate draw-cold LRU model with a 16-entry vertex prefilter and 128 lines of 64 bytes, 329474 references reach the model and stock/remap miss counts are 245079/155539. A 1024-line cache and 32-entry prefilter give 182499/155516. The 32-byte scenarios are neutral for remap. These percentages cannot be applied to the 167.708 ms residual fence.

## Multiple saved views

The prior jak-swarm-rgb8-motion A/B records supply 301 matching camera and actor rows (262 distinct eye/target pairs), plus equal total draw/triangle deltas for the 300 adjacent intervals. The packed-only counter excludes exactly 4 draws and 1560 triangles per interval. Spatial index counts span 60912-1091754. Only the separate frame-120 witness has an ordered draw trace. Motion results are **bounds conditioned on the recorded counts and the authored range path**, with no invented view matrices.

For each possible authored subrun compute the paired difference in cost, once from cold and once continued from the preceding subrun. native-source-training-background.inc limits each eligible draw to eight subruns, with at least 288 indices in any nonterminal subrun. W of 16 or 64 cannot see farther than that predecessor. An ordinary whole draw is covered by selecting all of its parts. Take the smaller difference per part and fill the exact requested count from the cheapest differences per index, allowing fractional parts. This relaxes visibility, contiguity and draw-count constraints and gives a lower bound. Negating costs yields the opposite bound. The exact F120 difference is checked inside each interval. fetch-bounds.json stores all frame bounds in index order.

Full remap gives strictly positive lower bounds in all 301 rows for L of 64 and 128 and both W values. Worst lower bounds in that order are 6698/3488 and 9032/3156 touches at W of 16/64. At 32 bytes every difference is zero. There is no positive guarantee for packing alone across the same rows. The combined model has upside but combines new shader and layout risks.

## Private implementation and costs

fetch_remap.h stages one fresh render-only pair using a reusable U16 old-to-new map. It never writes through the source and refuses aliasing, malformed sizes, alignment, out-of-range indices or incomplete coverage. Callers must authenticate the asset, validate full descriptor extents, provide fresh disjoint allocations across all chunks and discard failed unpublished outputs. No welding. 388310 of 388971 vertex IDs move. All 1937 byte-duplicate records stay distinct. Every one of 1181592 indexed corners was compared byte for byte, including the unused-by-camera geometry.

The full copy adds 14810256 raw bytes or 14815488 with 128-byte rounding, plus up to 73506 temporary map bytes and allocation/owner metadata. Staging costs one map initialization per chunk, one index pass and one 32-byte copy per distinct vertex. fetch-host.txt records an optimized 16-run warm mean of 3.871 ms on the host, excluding allocation, I/O, external verification and flushing. This is not an ARM cost. Reuse the immutable copy across frames. Require successful physical binding and cache visibility before publication. There is no second rendering pass or change in draw/packet count.

A 4 KiB-quantized subset search maximizes summed conservative savings over the entire asset at 64/64, without tuning to this camera. The following are payload caps, excluding map and allocator overhead.

| Cap | Rounded bytes | F120 calls covered | F120 modeled reduction | Motion rows with positive lower bound |
|---|---:|---:|---:|---:|
| 2 MiB | 2091648 | 34 | 6.19% | 27 |
| 4 MiB | 4182656 | 75 | 10.59% | 166 |
| 8 MiB | 8370432 | 232 | 26.29% | 211 |
| Full | 14815488 | 508 | 44.52% | 301 |

## Linked tests and release boundary

* fetch_draw.c ran the actual remap on all 49 chunks under ARM1176 emulation. It then fed all 508 ordered recorded ranges through linked BufInfo_Add and C3D_DrawElements on stock and remapped copies. Both VBO configurations matched stride, format and permutation. Within each 30-word index packet only word 4 changed, exactly the predicted U16 address. VBO binding addresses necessarily differ as well. Physical mapping was simulated and C3Di_UpdateContext was stubbed. This checks isolated packet construction, without a full frame or pixels.
* fetch_fence.c separately runs the linked SDK through two clear/list/top cycles with synthetic relay events, platform calls and tiny command lists. The actual zero-time gxCmdQueueWait returned true for an unrelated queue inside the swap callback. The linked code at 0x4d9568 tests global running state. This rejects a tempting shortcut for early release. Test-only polls and waits have no production call site.
* fetch_lease.h models one independently owned render copy on the submission thread. Register a fresh queue epoch and copy ID, mark before recording any reference, and require the actual matching submission. Seal at detach, keep the copy outside unloadLevel, and take it once only after independent CPU release and a successful subsequent Begin on the same queue, entry array and epoch. Busy Begin and LCD sync supply no release. Missing submission, changed identity or wrap pin the copy. This trusts the SDK acquisition contract. It cannot authenticate IRQ origin, and it requires all recording paths to be tracked. No game hook is installed.
* This resolves the isolated render-copy lifetime in the test only. The earlier whole-generation blocker still applies. In native-source-world.inc 609-618 the old camera/effects/pond are cleared and unloadLevel releases the atlas and original geometry before the real acquisition at 717. An extra render copy cannot authorize those releases. No measured largest-block margin exists for a transition. A return of false also enters the alternate raster path, so deferral cannot be silently substituted there.

**Next decision.** The 4 MiB, six-chunk subset (5, 12, 17, 25, 32, 46) merits a private allocation and rollback feasibility check only if the whole old scene can be retained through acquisition. No full-bank integration is justified. If the actual working set already fits or fetches are single-record, this lever offers little. The evidence does not establish a speedup or a route to doubling frame rate.

## Reproduction

Use the existing private E: directory and empty tmp with TEMP, TMP and TMPDIR there. Python assertions must be enabled. Run fetch_model.py, fetch_subset.py, fetch_run.py, fetch_draw.py with Python -B, then fetch_arm.ps1. Each reads local Jak material only. No copied game data is retained. Receipts are fetch-results.txt, fetch-bounds.json, fetch-subset.txt, fetch-host.txt, fetch-draw.txt and fetch-arm.txt. The queue test's initial mock event-array overrun and the draw harness's initial context-prefix offset were corrected before the passing runs. Temporary artifacts were removed.

