# Build 25 worklog — fix-forward from B24: cmdbuf exhaustion, affinity mask, TEXPROBE

Dec 4, 2026. Tree: `phase1/spike2-b25/` (copied from `spike2-b24/`
source + Makefile + patch_linear_heap.py + build-cia.sh +
jak-178.rsf; BUILD_NUM 24 → 25 at the one-line define). Frozen
identity carries: UniqueId 0x4A4D0 / CTR-P-JAK1, title
0x0004000004A4D000, version 25.0.0 (TMD parse-back verified),
data root `sdmc:/jak3ds/`. Ground: the Build 24 hardware verdict
(hardware-verdict-build5.md, Build 24 section) — dump 00000031
convicted GPU command-buffer exhaustion, the loader core move
was proven a no-op (RSF affinity), and Nate's texture-colour
report ("rainbowy or dark or not right," second build running)
got its named discriminator, TEXPROBE.

Everything B24 shipped flies again unchanged: prefetch v2
(UNVERDICTED, not failed — its only proven element was the
negative affinity finding), skinning r3, the re-stated budgets.

## 1. Command buffer — the B24 killer, fixed three deep

**Mechanism (from the verdict):** the harness ran citro3d at
`C3D_DEFAULT_CMDBUF_SIZE` = 0x40000 B. citro3d word capacity is
bytes/4 (`C3D_Init`: `cmdBufSize = cmdBufSize/4`), so the frame
thread had **65,536 words**; the buffer resets per frame
(FrameEnd splits it off), so B24's death was single-frame
production exceeding 65,536 words — the panic fired mid-frame in
`C3Di_SetTex` on an ordinary textured draw, within ~30 frames
of lavatube flight with 40 tiles resident at frame 0.

**Sizing arithmetic:**
- Proven floor: production > 65,536 words/frame at 40 tiles.
- Draw volume: B23 hardware STAT lines read drawn_draws_avg
  637 → 826 and climbing as residency grew from 28 tiles; B24's
  frame-0 set (40 tiles, D_load 300 m, horizon 4–8 s) prices at
  ~900–1,200 draws in dense views.
- Per-draw emission: citro3d's UpdateContext + SetTex +
  DrawElements with Jak's texture/TEV/depth churn runs
  ~75–150 words/draw → a worst frame prices at **~90k–180k
  words**.
- **Shipped buffer: C3D_Init(0x400000) = 4 MiB = 1,048,576
  words** — 16× the killing size, ~6–12× the priced worst
  frame. The cmdbuf is one linearAlloc; 4 MiB against the CIA
  grant's ~83 MB level-entry lfree is 5%. (Sam's port runs
  262,144 words with a gauge; Jak takes a bigger buffer because
  its per-frame draw count at full residency is the larger
  known producer and the pool affords it.)

**Gauge (Jak never had one):** the STAT/FINAL line gains
`cmdbuf_hw` (window high-water), `cmdbuf_run` (flight
high-water), `cmdbuf_seg` (largest single segment),
`cmdbuf_splits`, `cmdbuf_cap=1048576`. The gauge reads libctru's
public `gpuCmdBufOffset` (the live fill, words): guard splits
bank their segment into a frame accumulator, flightLoop folds
the final segment in after sceneRender — so hw is total
per-frame production, honest across splits.

**Split: shipped.** `cmdbufGuard()` runs per chunk in
sceneRender (and once before the cast draws): at ≥75% of
capacity (786,432 words) it banks the segment and calls
`C3D_FrameSplit(0)` (Sam B18's pattern). Decision from the
numbers: the buffer alone covers every priced frame with
≥6× headroom, but the guard costs one integer compare per
chunk and makes the panic *structurally* unreachable — one
chunk emits ≤ ~200 draws ≈ ≤30k words, which cannot jump the
25% headroom (262,144 words) in a single step. `cmdbuf_splits`
on hardware will prove whether it ever has to fire; if B25's
hw reads far under the split threshold with splits=0, a future
build can argue for removing it from evidence, not vibes.

## 2. Affinity — prefetch v2's core move, made real

RSF `AffinityMask: 1 → 3` (cores 0+1), with the reason recorded
in the RSF itself. B24's log proved the refusal shape:
`threadCreate(core 1)` returned NULL under mask 1 and the
loader fell back to `thread_core=-2` placement — B24 flew with
B23's loader placement all along. Under mask 3 the create is
inside the process mask; the WINDOW line's `thread_core=` is
the on-log proof (expected: 1). Note the scope honestly: the
mask lives in the CIA's exheader — the .3dsx fallback runs
under the Homebrew Launcher's own mask and keeps the graceful
fallback there, as designed in B24.

## 3. TEXPROBE — the texture-colour discriminator

**Host side** (`phase1/textures/texprobe_gen.cpp`, new): eight
64×32 known-answer images — red/green/blue/magenta solids, a
hue ramp, a grey ramp, an 8 px checker, and colour bars under
an alpha ramp — each encoded as ETC1 **and** as ETC1A4 by the
converter's own codec (the encoder/tiler/pad/encode_level/
etc_rmse region is a verbatim extract of fr3_to_tex.cpp lines
54–561; the converter itself is untouched), written as a
16-record J3DT v1 bundle (`probe.j3dt`, 25,816 B). All
patterns vary along X only or are symmetric, so the reading is
invariant to texture V orientation. Encode RMSEs: solids 1.00–
1.15, checker 0.00, grey ramp 1.17–1.35, hue ramp 4.72–5.45,
bars+alpha 1.00/3.10 — all far under the converter's 10.0
escape threshold, so the shipped payloads are *good* encodes by
the pipeline's own metric.

**Reference decode** (`phase1/texprobe-reference.png` +
`texprobe-map.txt`): the same payloads detiled and decoded
with the converter's own `decode_etc1_block` plus the B19-fixed
A4 alpha convention, composited over magenta (the harness
backdrop). Verified programmatically before shipping:
primaries decode to (253,0,0)/(0,253,0)/(0,0,255), magenta
(255,2,255); the grey ramp is monotonic 0→255; the checker
alternates exactly; bars+alpha fades to the magenta composite
at the low-alpha end. If the hardware photo matches this sheet,
the whole converter+upload path is exonerated and the scene
defect lives elsewhere (scene TEV/lighting); any divergence
names its layer by shape (see the verdict's decision table).

**Harness side** (`probeStage()` in main.c, runs after the log
header, before the selector, iff `sdmc:/jak3ds/probe.j3dt`
exists): loads the bundle through the same J3DT parse + level-
copy code as the level bundles, logs one TEXPROBE census line
per texture (name, declared format, the GPU_TEXCOLOR actually
passed, dims, mips, converter RMSE), then presents the 16
textures 1:1 (NEAREST, clamp — the probe isolates decode +
upload + format flag; the level path's LINEAR/mip filtering is
a separate suspect) as 64×32 quads in record order over a
magenta backdrop with blending on, so the A4 alpha ramp
composites exactly as the reference sheet does. The bottom
screen names every panel. Holds until A/START (~180 s
failsafe; 120 frames under autofirst so emulator runs pass
through). State hygiene: probe textures are deleted on exit
and sceneInitFlight re-applies flight state as it already does
after the boot UI.

**Upload census for the level bundles** (the verdict's second
ask): `loadTextureBundle` now logs one TEXUP line per texture
(bundle, index, record name, declared vs passed format, padded
dims, mips), and the texcache path logs the same line per
install via a new census callback (texcache.h/c — same pattern
as the existing progress callback; the bundle's basename rides
along for the line). Declared and passed are the same variable
today — the census exists so that claim is *on record* per
texture on hardware, not assumed.

## 4. Package + verification

- Build clean (devkitARM; only the pre-existing strncpy
  warnings + the linker GNU-stack note). CIA ELF heap words
  25,165,824 / 50,331,648 verified; TMD parse-back: title
  0x0004000004A4D000, version 25600 = 25.0.0. The shipped
  CIA's SMDH extracted and byte-compared: identical to the
  icon pass's jak.icn (md5 16e1c36b34ea75f5aee79b2bff5612d7,
  same as B24).
- INITSTEP note: the 4 MiB cmdbuf is linear-allocated at
  C3D_Init, so `INITSTEP c3d lfree` will read ~3.75 MiB lower
  than B24's — expected, priced, not a leak.
- `builds/jakp0-build25-sdcard.zip` (59,151,973 B; B24:
  59,144,286): CRC-diff vs B24 — **42 data files
  byte-identical**, only `jak3ds/config.txt` differs (Build 25
  header line), CIA/.3dsx renamed to Build 25, and
  `jak3ds/probe.j3dt` added.
- **Azahar smoke attempted once (lavatube, 30 s bench, 500 s
  wall): no harness log produced** — the emulator was killed
  at the wall with the evidence dir holding only its own
  stdout. Third consecutive starved-VM smoke (B23 ×2 attempts,
  B24 ×1). Not retried; B25 is hardware-verdict-only, like
  B23/B24. Consequence, stated plainly: the affinity fix's
  `thread_core=` proof and the cmdbuf gauge's first numbers
  are both hardware reads — the .3dsx under the launcher could
  not have proven the affinity item anyway (its mask is the
  launcher's, not the RSF's).
- Push staged, NOT pushed: repo-push/jak-build25.paths-nul.

**Open after B25**: Nate's hardware verdict (lavatube survival
past frame ~30 = the crash verdict; GEOMISS under the strict
counters, first run; cmdbuf_hw/splits; thread_core=1; the
TEXPROBE photo vs texprobe-reference.png; skin timers, still
owed their first hardware read; CAST counts; foliage eyes,
still open), the class-44 parked-exit branch (untested; the
card folds it into any stop), VIS (the scoped next big
lever), and Nate's Phase 0 gate decision (still owed, no
clock).
