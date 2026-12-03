# Task 6 — citro3d Reality Check (Hands-On)

Round 2, Jak 1 (OpenGOAL) New 3DS port investigation. Scope read first:
the Spike 2 section (§2, plus the §3.0 P0 skeleton) of
`~/workspace/jak-phase0-scope.md`.

**Honesty box, up front:** no 3DS hardware was available to this task.
Everything below proves the *toolchain* and produces *compiling code*.
Nothing here is a hardware performance measurement, and nothing in this
file claims one. The FPS numbers this skeleton exists to produce can
only come from Nate running the protocol in §5 on his New 3DS.

---

## 1. Toolchain install — what actually happened

**Headline: devkitPro was already installed on this VM.** A fresh
install was therefore not needed and not performed; instead the existing
install was verified end-to-end (compiler runs, headers/libs present,
examples build, original code builds). Claiming a fresh-install success
story would be inventing one.

### 1.1 What was found

- `/opt/devkitpro/` present (dated Nov 24), containing `devkitARM/`,
  `libctru/`, `examples/`, `tools/bin/` (picasso, tex3ds, 3dsxtool,
  smdhtool, …) and the devkitPro pacman (`/opt/devkitpro/pacman/bin/`).
- Package database (`pacman -Q`) confirms the official packages:

  | Package | Version |
  |---|---|
  | devkitARM | r68-1 |
  | devkitarm-gcc | 16.1.0-1 |
  | devkitarm-binutils | 2.46.0-1 |
  | devkitarm-rules | 1.6.0-4 |
  | devkitarm-newlib | 4.6.0.20260123-5 |
  | libctru | 2.7.0-1 |
  | citro3d | 1.7.1-2 |
  | citro2d | 1.7.0-1 |
  | 3ds-examples | 20240917-1 |

- Verification commands and results:
  - `arm-none-eabi-gcc --version` (devkitARM's) →
    `arm-none-eabi-gcc (devkitARM) 16.1.0`. **Runs.**
  - `libctru/include/citro3d.h` and the full `c3d/*.h` header set
    (texture, texenv, uniforms, renderqueue, …) present.
  - `libctru/lib/` contains `libcitro3d.a`, `libcitro3dd.a`,
    `libcitro2d.a`, `libctru.a`. **Present and linkable** (proven by
    §2/§3 builds, not just by listing).

### 1.2 The steps a fresh install would take (for the record)

The official route, which the found install matches package-for-package:
install the devkitPro pacman via the official installer from
devkitpro.org (the `devkitpro-pacman-installer` / apt repo route on
Debian/Ubuntu), then `dkp-pacman -S 3ds-dev`, set
`DEVKITPRO=/opt/devkitpro` and `DEVKITARM=/opt/devkitpro/devkitARM`.
This VM (Ubuntu 24.04, root, ~207 GB free disk) presents no obstacle to
that route — but per the honesty box, it was not re-run over a working
install just to generate a log.

### 1.3 Friction actually encountered (all of it)

1. **A second, wrong `arm-none-eabi-gcc` is on PATH.** The distro ships
   gcc 13.2.1 (`15:13.2.rel1-2`) at the default PATH location. Using it
   instead of devkitARM's 16.1.0 would silently build against the wrong
   newlib/specs. Every build in this task explicitly used
   `DEVKITARM=/opt/devkitpro/devkitARM`, whose `3ds_rules` invoke the
   correct compiler. Anyone reproducing this must do the same.
2. **`/opt/devkitpro` is root-owned.** This session runs as root, so
   builds were unaffected. The examples tree is not writable in place
   for a normal user; examples were copied to `/tmp` before building
   (§2) rather than built inside `/opt`.
3. **No network friction:** a shallow `git clone` of
   `github.com/devkitPro/3ds-examples` succeeded in ~8 s and its
   `textured_cube` built to a byte-identical-size `.3dsx` (101,828 B)
   as the packaged copy — the clone route works as a fallback to the
   `3ds-examples` package.
4. Nothing else. No missing system deps, no sandbox/permission blocks,
   no workarounds beyond the two notes above.

---

## 2. Stock citro3d examples — build results

Built from the installed `3ds-examples` package
(`/opt/devkitpro/examples/3ds/graphics/gpu/`, copied to `/tmp` first),
standard `make`, no source changes. All four succeeded first try:

| Example | Why chosen | .elf (bytes) | .3dsx (bytes) | Result |
|---|---|---|---|---|
| `simple_tri` | minimal citro3d baseline | 1,056,080 | 82,168 | ✅ built |
| `textured_cube` | textured geometry + tex3ds texture | 1,164,644 | 101,828 | ✅ built |
| `mipmap_fog` | textured + mipmaps + fog (scope §2.3/§2.4 territory) | 1,385,648 | 269,592 | ✅ built |
| `gpusprites` | many textured quads, batching-adjacent | 1,429,608 | 325,792 | ✅ built |

Failures: **none.** The GitHub-cloned `textured_cube` also built clean
(same `.3dsx` size), confirming both example sources work.

Takeaway: the standard devkitPro Makefile flow (`3ds_rules`, picasso
shader assembly, tex3ds texture conversion, 3dsxtool packaging) is fully
functional on this VM. The toolchain is not a risk item for Phase 0.

---

## 3. The real deliverable — Spike 2 skeleton

Source: [`spike2-skeleton/`](spike2-skeleton/)
(`source/main.c`, `source/vshader.v.pica`, `Makefile`, `config.txt`,
`README.md`). Original code written for this task, structured after the
`textured_cube` example's citro3d idioms. **Zero game assets** — the
texture is a procedurally generated checker, the geometry is synthesized
ribbons. It is the §3.0/§2.1.4 harness shape in miniature, **not** the
Sandover renderer: no FR3 data, no VIS tree, no LOD — those need the
extraction/conversion work items (2.1.1–2.1.3) that this task does not
touch.

### 3.1 What it does

- **Pre-batched static geometry (FR3 batching model).** At load, 2,000
  batches are generated into **one** `linearAlloc` VBO
  (2,000 × 14 verts × 32 B = **896,000 bytes**), world transforms baked
  into the vertices (the scope §2.2 static-batching rule). Per-frame CPU
  vertex work: **none**. The CPU's per-frame job is submission only —
  which is exactly the cost scope unknown **R6** (citro3d submission
  overhead at tfragment-scale draw counts) asks about.
- **One draw per batch, textured triangle strips.** Each batch is a
  6-segment ribbon strip (14 vertices, 12 triangles) drawn with
  `C3D_DrawArrays(GPU_TRIANGLE_STRIP, …)` — a small tfragment stand-in,
  deliberately draw-call-bound rather than vertex-bound.
- **Texture × vertex colour on TEV 0** (`GPU_MODULATE`,
  `GPU_TEXTURE0` × `GPU_PRIMARY_COLOR`): tfrag's entire fragment feature
  set under the baked-midday policy (scope §2.4 knob 6). One 64×64
  RGBA8 texture, generated at boot directly in the PICA's 8×8-tiled
  Morton layout, bound once, never re-uploaded.
- **Free camera, one uniform update per frame.** A scripted slow orbit
  (no input needed); `Mtx_LookAt` rebuilt per frame and uploaded as the
  single `projection` × `modelView` uniform pair all draws share.
  Mono 400×240 top screen — the scope's pass-bar configuration.
  `osSetSpeedupEnable(true)` requests the New 3DS 804 MHz profile.
- **House-style stats.** Bottom-screen console + SD log report
  **FPS / AVG ms / MAX ms over distinct presented frames only** (each
  loop iteration presents exactly one new frame under
  `C3D_FRAME_SYNCDRAW`; re-shown frames are never counted — Nate's B2W2
  rule). Log at `sdmc:/jakp0-s2-log.txt`: build number on line 1
  (`JakP0-Build 1`), config on line 2, one STAT line per 30-frame
  window, flushed every window so a crash still leaves a measurement,
  FINAL line on exit.
- **Config-driven draw load.** `sdmc:/jakp0/config.txt` → `draws=N`
  (clamped 1–2000; tiers **200 / 600 / 2000**) and `bench_seconds=N`
  (0 = run until START). D-Pad Up/Down adjusts draws live in ±50 steps,
  so a tier can be changed mid-run without touching the SD card.

### 3.2 Build result

```
$ export DEVKITPRO=/opt/devkitpro DEVKITARM=/opt/devkitpro/devkitARM
$ make        # in spike2-skeleton/
vshader.v.pica / vshader.shbin / main.c
linking spike2-skeleton.elf
built ... spike2-skeleton.3dsx
```

- **Clean build, zero warnings** under `-Wall` (verified on a
  from-`make clean` rebuild; rebuild is byte-size deterministic).
- `spike2-skeleton.elf` — **1,278,364 bytes** (ELF32 ARM EABI5,
  statically linked, debug info present).
- `spike2-skeleton.3dsx` — **216,024 bytes**; `.smdh` 14,016 bytes.
  Built artifacts are left in `spike2-skeleton/` alongside the source.
- Two compile errors were hit and fixed during development, recorded
  honestly: (1) picasso requires a 4-component `.constf` — the first
  shader draft used 2; (2) a file-scope `FILE* logf` collided with
  newlib's `logf(float)` from `<math.h>` — renamed to `logFile`.
  Neither indicates a toolchain problem; both were caught instantly by
  the build, which is the toolchain working as intended.

### 3.3 What the skeleton deliberately does *not* establish

- It has **not run anywhere** — no hardware, and no emulator run was
  attempted (per Nate's delivery law, emulator verdicts aren't the
  gate; hardware is). Compile-clean is the only claim.
- Its strips are 12 triangles each; real tfragments vary and are often
  larger. The skeleton isolates *draw-call/submission* cost, not
  vertex/fill cost. A tier result must be read that way (§5.3).
- Frame time is measured across the whole loop iteration (submit +
  sync/present) with `svcGetSystemTick` at 268,123,480 Hz. There is no
  CPU/GPU split (scope §2.5's full harness adds citro3d frame timing);
  attribution is future work, stated here so nobody over-reads the log.

---

## 4. Files delivered

| File | What |
|---|---|
| `task6-citro3d.md` | this report |
| `spike2-skeleton/source/main.c` | skeleton source (C, libctru/citro3d) |
| `spike2-skeleton/source/vshader.v.pica` | PICA vertex shader (transform + colour/UV pass-through) |
| `spike2-skeleton/Makefile` | standard devkitPro 3DS Makefile (`-lcitro3d -lctru -lm`) |
| `spike2-skeleton/config.txt` | sample config (copy to `sdmc:/jakp0/config.txt`) |
| `spike2-skeleton/README.md` | build/run notes |
| `spike2-skeleton/spike2-skeleton.3dsx` / `.elf` / `.smdh` | prebuilt artifacts from the verified build |

---

## 5. Hardware test protocol (for Nate — ~2 minutes per tier)

### 5.1 Setup (once, ~1 minute)

1. Copy `spike2-skeleton.3dsx` to `sdmc:/3ds/`.
2. Create folder `sdmc:/jakp0/` and copy `config.txt` into it
   (so the path is `sdmc:/jakp0/config.txt`).
3. Launch **Spike2 Skeleton** from the Homebrew Launcher.

### 5.2 The run (per tier, ~2 minutes)

1. Set `draws=` in `config.txt` to the tier (**200**, then **600**,
   then **2000**), relaunch, and just watch: the top screen shows the
   orbiting camera over the ribbon field; the bottom screen shows the
   live stats block. No input is needed.
   - Shortcut: skip the file editing — launch once at any tier and use
     **D-Pad Up/Down** (±50 draws) to walk the load up live; the bottom
     screen and log track the current value.
2. Let it run ~30–60 seconds (the log gains one STAT line per 30
   frames, so even 30 s at a bad frame rate is plenty of data).
3. Press **START**. The app writes a FINAL line and exits; the log is
   at `sdmc:/jakp0-s2-log.txt`. Send that file back — that's the whole
   deliverable of the test.
4. If it crashes: the log up to the last 30-frame window is already on
   SD (flushed per window). Send it anyway — a crashed run is still a
   measurement.

### 5.3 What the log shows, and what each tier would prove

Log format:

```
JakP0-Build 1
config draws=600 bench_seconds=0 max_batches=2000 tris_per_batch=12 vbo_bytes=896000
STAT  draws=600 win_frames=30 FPS=… AVG=… MAX=… total_frames=… total_AVG=… total_MAX=…
FINAL draws=600 …
```

- **200 draws (2,400 tris/frame):** the sanity tier. If this is not a
  locked 60 FPS / AVG ≤ 16.7 ms, something is wrong with the harness or
  the profile (e.g. speedup not engaged) — *not* with the renderer
  concept. This tier validates the measuring instrument.
- **600 draws (7,200 tris/frame):** the tfrag-plausible tier — the
  order of magnitude of per-frame tfragment draws a VIS-culled hub
  level might submit. Holding 60 here says citro3d submission overhead
  (unknown R6) is *not* the wall at realistic draw counts, and the
  FR3-preserved-batching architecture survives contact with hardware.
- **2000 draws (24,000 tris/frame):** the stress tier — every batch in
  the buffer, far beyond any plausible VIS output. Where this lands
  (and the AVG/MAX shape as it degrades) brackets the submission-cost
  curve: FPS at 200/600/2000 together give a per-draw cost slope that
  extrapolates to *any* draw count the real converter produces. If 2000
  still holds 60, draw calls are simply not the problem and attention
  moves to fill/bandwidth (the deep dive's suspected wall); if it falls
  off a cliff between 600 and 2000, batching/coarser VIS traversal
  (scope knob 1) becomes a Phase-1 requirement, measured rather than
  guessed.

**What no tier proves:** real tfrag cost. These strips carry 12
triangles and one tiny texture; they isolate the *submission* axis
only. Vertex, fill, and bandwidth axes wait for the real Sandover pack
(work items 2.1.1–2.1.4). This skeleton's job — per the task — was to
prove the toolchain and stand up the harness shape. Both are done;
the numbers are Nate's to collect.
