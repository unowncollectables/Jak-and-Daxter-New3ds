# TEST CARD — JakP0 Build 22 (one launch, in this order)

Package: `jakp0-build22-sdcard.zip` — unzip to the SD root (it carries
`3ds/JakP0-Build22.3dsx` + the `jakp0/` data folder, byte-identical to
Build 21's data). Launch Build 22 once and visit the levels **in the
order below** — the order is the test: each stop answers a different
question, and Citadel comes last because it may still hang.

## 1. Rock Village (village2) FIRST, from cold boot

This is Fix A's verdict. Build 21 loaded only 6 of 9 villagers — the
linear pool ran dry mid-cast. Build 22 trims the texture budget 1 MiB
below full residency so the whole cast fits.

- **Eyes:** all 9 villagers present and moving (warrior included — he
  was one of the three missing in Build 21).
- **Log** (`jakp0-s2-log.txt`): look for
  - `TEXBUDGET total=3108544 budget=2059968 reserve=2073952`
  - `CAST loaded=9/9` ← **the Fix A verdict line**
  - `STAGE Characters done lfree=…` — expect roughly 773,076 B free
    (anything comfortably above 0 confirms the fit arithmetic)
  - any `merc LOADFAIL` line now also carries `lmax=` (largest free
    block) next to `lfree=`

## 2. Sandover (village1) — passing eyes checks

No fix targets Sandover; this is the regression pass.

- **Foliage alpha:** leaves/ foliage still render with proper
  transparency (no black boxes, no opaque quads).
- **Half-rate cast motion:** villagers on the half-rate skin path still
  animate smoothly at their authored cadence — no new judder, no
  frozen cast members.
- **Log:** `CAST loaded=13/13`, and the flight's `FINAL` block is in
  the file even though you visit more levels afterwards (Build 22
  flushes FINAL blocks so they survive a later hang).

## 3. Lavatube — GEOFAIL still expected

- **Expect the `GEOFAIL` line in the log and the level to refuse/fail
  its geometry load, same as Build 21.** That is NOT a Build 22
  failure: lavatube's residency fix is another crew's tree and has not
  landed here. Build 22 only guarantees the failure is *recorded*
  completely (the GEOFAIL line is flushed to the card the moment it is
  written).

## 4. Citadel LAST — hang protocol

Citadel's pool exhaustion is instrumented, not yet cured (the F-1
preload reserve now protects its cast, but geometry + textures still
exceed the pool — expect weirdness, possibly the hang).

- If it runs: check the log for `CAST loaded=n/14`, `TEX resident=r/1216`,
  `STAGE …` lines and `FRAME0/1/2/5/10 begin/rendered/end` brackets.
- **If it freezes:** take a **photo of the bottom screen** before
  powering off. Note from the photo:
  - the last `FBCK`/stage information visible, if any
  - the **Characters count** on the progress line (loaded vs attempted —
    Build 22 counts successes, so this number is now honest)
  - whether the rainbow **static is moving or frozen**
- **The log now survives:** Build 22 flushes every load-phase line as
  it is written, and if a run ends without a clean exit, your *next*
  launch automatically preserves its log as
  `jakp0-s2-log-crash.txt` on the card (the new log's header notes the
  preservation). So even if Citadel hangs, just relaunch once (any
  level, exit cleanly) before pulling the card — both log files are
  the evidence. Upload `jakp0-s2-log.txt` **and**
  `jakp0-s2-log-crash.txt` if it exists.

## Also in the log (no action needed)

- `INITSTEP pre/gfx/c3d/scan/bootgfx/texcache lfree=…` at boot — the
  Fix C series pricing where the linear pool goes before any level.
- `FB bottom=0x…` at boot + `FBCK <stage> sum=…` after each load stage
  — the framebuffer canary for the Citadel static hunt.
- `EXIT clean` as the last line of a normal session.
