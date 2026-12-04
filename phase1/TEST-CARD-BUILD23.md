# TEST CARD — JakP0 Build 23 (one launch, in this order)

**Build 23 supersedes Build 22** — same fixes (village2 budget
trim, cast reserve, negative cache, flush gating, log retention,
class-38) **plus lavatube residency** and **CIA packaging**. Do
not fly Build 22's card.

Package: `jakp0-build23-sdcard.zip` — unzip to the SD root. It
carries three things:

- `JakP0-Build23.cia` — **install it with FBI**, then launch
  **"Jak and Daxter 3DS" from the HOME menu**. This is the port's
  first CIA: frozen title (UniqueId 0x4A4D0 / CTR-P-JAK1), and
  the title declares its own 178 MB memory spec instead of
  inheriting the Homebrew Launcher's.
- `jak3ds/` — the data folder, at the card root. **The data
  moved: it is no longer `jakp0/`.** The old `jakp0/` folder can
  be deleted. The log now lands in `jak3ds/jakp0-s2-log.txt`.
- `3ds/JakP0-Build23.3dsx` — fallback only, same data folder.
  Use it only if the CIA install itself misbehaves.

## The headline measurement (needs nothing extra from you)

Build 22's pool mystery: the harness asked for a 48 MiB linear
heap and the free pool at level entry read **31,660,032** every
time — the grant was clamped somewhere below the harness, and
the .3dsx loader is the prime suspect. The CIA declares its own
memory spec, so this run answers it. Just upload the log as
usual; the lines that decide it are the `INITSTEP … lfree=` boot
series and the `STAGE … lfree=` lines at each level entry. If
they read materially higher than 31,660,032, the clamp was the
.3dsx grant and every budget in the harness gets re-stated
against the bigger pool in the next build.

## 1. Lavatube FIRST — the residency verdict

Lavatube refused its geometry load in every build so far
(48.43 MiB whole-level against the pool). Build 23 streams it:
the level was re-tiled into 78 spatial tiles and loads through
a 20 MiB residency window (budget-checked against the real
31.66 MB pool: arena 20 MiB + ~1.4 MB textures + ≤1 MB cast
≈ 23.4 MB, ~8.3 MB headroom).

- **Eyes:** the level **loads and flies** — no GEOFAIL, the
  tube streams in as the orbit carries you, no visible holes
  after the opening seconds.
- **Log** (`jak3ds/jakp0-s2-log.txt`): look for
  - `WINDOW open tiles=78 arena=20480 KiB far=600 …`
  - `WINDOW drain wanted=… resident_tiles=…` before frame 1
  - the flight's `FINAL` block carries a window line:
    resident/peak KiB (peak should stay ≤ ~20,480 KiB),
    loads/evicts, streamed MiB, and **GEOMISS counters —
    small after the first seconds**
  - `CAST loaded=5/5` (lavatube's cast is one character plus
    the energy-hub set — the loaded count is what matters)
  - drawn share: `cull=on drawn_tris_avg` should sit near
    **335k (≈30.8% of the 1,087,696-tri soup)** at the 600 m
    far clamp
- **Optional A/B (second launch, only if you feel like it):**
  add `cull=0` to `jak3ds/config.txt` and fly Lavatube again —
  same far-600 clamp, culling off. Delete the line afterwards.

## 2. Rock Village (village2) — regression check only

Closed on Build 22 hardware (CAST 9/9); Build 23 just has to
not break it.

- **Eyes:** all 9 villagers present and moving.
- **Log:** `CAST loaded=9/9`, plus the
  `TEXBUDGET total=3108544 budget=2059968 reserve=2073952` line.

## 3. Sandover (village1) — passing eyes checks

- **Foliage alpha:** leaves still render with proper
  transparency (the ETC1A4 fix — no black boxes, no opaque
  quads). This verdict is still open; a word either way closes
  it.
- **Log:** `CAST loaded=13/13`.

## 4. Citadel LAST — expect 8/14 and a clean flight

Build 22 already cured the Citadel death (1,129 frames, EXIT
clean) with **CAST 8/14**. Build 23 promises the same, **not
14/14**: the remaining six characters fail on *geometry*
residency (citadel's 30.65 MB geometry leaves ~1 MB), and
citadel geometry streaming is a future lane — the lavatube
window does not apply to it.

- **Eyes:** the level flies, 8 of 14 cast members present,
  clean exit back to the selector / out.
- **Log:** `CAST loaded=8/14`, `FRAME0/1/2/5/10` brackets,
  `EXIT clean` at the very end.
- **If it freezes anyway:** photo of the bottom screen before
  powering off (last `FBCK`/stage line, Characters count,
  whether the static moves). Logs survive better than ever:
  Build 23 writes `TEARDOWN begin / appExit done / C3D_Fini
  done / gfxExit done` brackets before `EXIT clean`, and a run
  that ends without the marker is preserved on next launch as
  `jak3ds/jakp0-s2-log-crash.txt`. Upload both log files if the
  crash one exists.

## Also new in the log (no action needed)

- **Exit tail:** a normal START exit now ends
  `TEARDOWN begin → … → gfxExit done → EXIT clean` — the
  marker is written *after* the teardown it certifies
  (class 44 fix). A HOME-button exit instead logs
  `TEARDOWN SKIPPED … (parked)` lines and still ends clean.
- **Bench default:** flights auto-exit at 90 s even without a
  config file now (class 59 fix — the compiled default matches
  what the cards always promised). START still exits early.
