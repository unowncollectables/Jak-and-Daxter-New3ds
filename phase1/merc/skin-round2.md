# Jak 1 New 3DS — merc skinning, round 2 (Lane C, night shift 1)

Dec 4, 2026. Lane tree: `phase1/spike2-b18-skin/` (copy of
spike2-b17; b17 untouched). Device build compiles and links clean
with devkitARM; banner bumped to 18 in the lane tree (the
coordinator assigns the converged number).

## 1. Cost decomposition (hardware evidence on record)

The harness's `skin_total_avg` is composeBonesFor + skinChar;
`anim_total_avg` is the composeBonesFor subset. Build 12 hardware
FINALs (hardware-verdict-build5.md) split per character:

| char | verts | bones | skin_total | anim (compose) | skinChar (fold+buckets+flush) | skinChar cycles/vert |
|---|---|---|---|---|---|---|
| sage-lod0 | 4,156 | 75 | 1.065 | 0.258 | ≈0.807 | ≈156 |
| eichar-lod0 | 3,328 | 84 | 0.928 | 0.284 | ≈0.644 | ≈156 |
| sidekick-lod0 | 1,311 | ~40 | 0.493 | 0.165 | ≈0.328 | ≈201 |

- **Anim evaluation is 24–34% of per-character cost** — too big to
  treat as a footnote; it scales with joint count K (tq blend with a
  sqrt + renormalise per joint, hierarchy walk of one 4×4 multiply
  per joint, palette compose of one 4×4 multiply per bone).
- **skinChar is ~156 cycles/vertex** for the two big characters —
  consistent with Build 10's recalibrated model; sidekick's higher
  per-vertex figure tracks its bucket-3 share (216/1,311 = 16% in
  the C bucket; sage's is 1.7%).
- Build 10's sage number (0.927, procedural pose, no clip) vs
  Build 12's skinChar-only ≈0.807: the fold/bucket/flush path did
  not regress when real clips landed.
- **Not separable from existing records:** the split *inside*
  compose (tq blend vs frame-matrix blend vs walk vs palette
  compose) and *inside* skinChar (palette fold vs buckets vs cache
  flush). Build 10's model prices fold ≈0.01–0.02 ms and flush
  ≈0.03–0.05 ms for sage (buckets the ≈0.75 ms residual), but that
  is a model, not a measurement. **This lane's build instruments
  exactly that split** (below) so the next hardware run prices it.

Build 14 scaling context: 13-char village1 cast ≈ **+13.98 ms**
over Build 12's 3-char frame (53.61 vs 39.63 ms total) — ≈1.1 ms
per added character all-in. The cast totals 31,654 skinned verts.

## 2. Instrumentation landed (so the next run prices everything)

Per-character sub-timers (svcGetSystemTick brackets, totals only),
appended as a second FINAL/STAT line per character — the original
A/B-comparable line is byte-stable:

```
FINAL merc=sage-lod0 sub_tq=… sub_walk=… sub_fold=… sub_bucket=… sub_flush=…
      evals=… skins=… skip_pose=… skip_rate=… rate_div=… b1_unit=…
```

- `sub_tq`: transformq blend loop only.
- `sub_walk`: frame-matrix blend + hierarchy walk + pal compose
  (composeBonesFor minus tq).
- `sub_fold`: skinopt_palette (Wf fold). `sub_bucket`: bucket loops.
  `sub_flush`: GSPGPU_FlushDataCache of the position buffer.
- `skip_pose` / `skip_rate`: frames skipped by the two mechanisms
  below; `skins` counts real skinChar calls vs `evals` anim evals.

## 3. Optimisations landed

### 3a. Unchanged-pose skip — bit-exact
skinChar is a pure function of (pal, Wf, layout). drawChar now
memcmps the composed palette (bones×16 floats) and Wf against the
last skinned frame; on a bit-identical match the palette fold,
bucket loops **and** the cache flush are all skipped — the buffer
already holds exactly what skinChar would write, already flushed.
Engages for bind-pose characters (no clip) and 1-frame-clip statues
(oracle). Cost of the check: ≤8 KB memcmp (~µs) vs ~0.8 ms saved.

Companion change: **1-frame clips evaluate at frac=0**
(composeBonesFor). A 1-frame clip blends its only frame with
itself; frac=0 reproduces the stored frame exactly and makes the
pose bit-stable so the skip can engage. Deviation vs the old
varying-frac blend, host-measured over 1.18M component samples of
random transformqs: **max 1.192e-07 (1 ULP)**, 10% of samples
nonzero — inside the Build 10 tolerance class (7.6e-06 m).

### 3b. Half-rate evaluation for background cast — tradeoff NAMED
Characters with `rate_div=2` evaluate anim + skin every other
frame (phase-staggered by character index); off frames reuse the
previous pose verbatim and are accounted as 0-cost samples, so
`skin_total_avg` becomes the honest amortised per-frame price.
Assignment (in drawAllChars, first frame): full rate for indices
0–2 (Samos/Jak/Daxter — the close-up subjects), any rider, and any
character a rider attaches to; half rate for everyone else.
**Tradeoff:** background idle motion updates at half the frame
rate (≈10–13 Hz at current frame times) — a slight stepping in
background characters' idle sway/breathing, in exchange for
~half their cost. Heroes are untouched. If Nate's eyes reject it,
`rate_div` is a one-line policy change; distant-only gating is the
obvious refinement (see §5).

### 3c. Bucket-1 unit-weight asm path — bit-exact
Census (host bench, every model in village1-merc, game-merc and
village2-merc J3DMs — 100+ models): **every bucket-1 weight in
every model is exactly 1.0f** (nonunit_b1=0 everywhere). The layout
builder now records this as `b1_unit`; skinChar then runs the new
`skinopt_bucket1_unit_asm` + `skinopt_bucket2_asm` split entries.
The unit loop is the original bucket-1 loop minus the weight load,
the weight-cursor advance, and the 3 multiplies by w: **23 vs 28
instructions per vertex (−18%)**. Multiplication by 1.0f is exact
in IEEE arithmetic, so output is bit-identical for all finite
inputs. Non-unit models (none on record) fall back to the original
combined entry automatically.

## 4. Correctness evidence

Host bench: `phase1/spike2-b18-skin/hostbench/bench_skin2.c`
(gcc -O2 -ffp-contract=off), run against the real bundles:

- **Census:** b1_unit=1 for every model in all three bundles; the
  flag agrees with an independent recount in every case.
- **Pose-skip simulation** over sage's full 90 s idle cycle
  (5,401 frames, Build 10 compose): reused buffer vs always-computed
  buffer — **0 differing frames**. Synthetic static segment (600
  frames, pose frozen): skip engaged 599 times, **0 diffs**.
- **frac=0:** max deviation 1.192e-07 (1 ULP) vs varying-frac
  self-blend (see 3a).
- **Unit path, C mirror:** unit-weight C bucket vs weighted C
  bucket over sage's full buffer: **0 differing floats**. (The x86
  host *timing* of the C mirror ran 1.22× the other way — an x86
  vectorisation artefact of the mirror, not device evidence; the
  device-relevant figure is the asm instruction count, §3c.)
- **Asm verification:** qemu-arm was present at shift start and
  then disappeared from the VM mid-task, so the qemu bit-exact run
  of the new entries could not be completed (test source kept at
  `hostbench/test_asm.c`, builds with arm-none-eabi-gcc -nostdlib).
  Substitute evidence: (1) **disassembly diff** — the unit loop's
  instruction sequence is exactly the proven bucket-1 loop minus
  the 5 removed instructions, in order; bucket-2 split entry is a
  verbatim copy of the proven bucket-2 half; (2) the C-mirror
  bit-exactness above; (3) the device ELF was checked to contain
  both new symbols with exactly one call site each in skinChar.
  The qemu run should be re-attempted at convergence; the hardware
  run is the final verdict either way.
- **Azahar smoke: BLOCKED in this lane's environment.** Azahar
  starts under Xvfb, but in two library configurations (glshim stub
  GL first / syslibs real GL first) the app produced no log within
  120 s and Azahar wrote no emulator log under the isolated XDG
  config. Not isolated further (time-box). The lane build adds a
  `autofirst=1` config hook (skip selector, fly first level once,
  exit) so the next Azahar attempt — whoever runs it — needs no
  input injection. Azahar timings would not have been performance
  evidence in any case (emulated tick ≠ hardware cycles).

## 5. Before / after (evidence classes kept separate)

| measure | before | after | class |
|---|---|---|---|
| sage skin_total | 1.065 ms | ≈1.03 ms (unit asm only; full rate kept) | before: **hardware** (B12); after: **modelled** (−5 instr × 2,538 b1 verts ≈ 0.03 ms) |
| background char (e.g. farmer, 3,220 v) | ≈1.1 ms/frame | ≈0.55 ms/frame amortised | before: modelled from B12 per-vert rates; after: **modelled** (half-rate arithmetic) |
| 13-char cast total | ≈13.98 ms over 3-char frame | ≈9.4 ms (**−33%**) | before: **hardware** (B14−B12 frame delta); after: **modelled** (half-rate ≈ −4.4 ms + unit asm ≈ −0.15 ms cast-wide) |
| frame total, village1 full cast | 53.61 ms (18.7 fps) | ≈49.0 ms (≈20.4 fps) | before: **hardware** (B14); after: **modelled** |
| statue/bind-pose char | full skin every frame | ≈0 after frame 1 (compose identity + memcmp only) | mechanism **host-proven bit-exact**; ms price awaits hardware sub-timers |

No after-number above is hardware. The next hardware run of the
converged build reads the truth directly off the new FINAL lines
(sub_* split, skip counters, amortised skin_total_avg).

## 6. What remains on the table

1. **Bucket-3 asm.** Yakow is 41% bucket-3 (958/2,325 verts) and
   bucket 3 still runs in C; sidekick 16%. A bucket-3 VFP loop in
   the style of buckets 1/2 is the largest single remaining
   per-vertex lever for the herd characters.
2. **Two vertices per loop iteration** in buckets 1/2 (Build 10's
   named residual lever) to widen the VFP interleave — the device
   ran ~2× the modelled stall rate, so this may matter more than
   instruction count suggests.
3. **Distance-based rate policy** instead of index-based: rate_div
   from camera distance (near = full, far = half, very far =
   quarter/static), plus LOD models that already exist in the
   bundles (lod1/lod2 layouts are built but unused for cast).
4. **Palette-fold fusion:** pal = world × invbind (in compose) and
   pal3x4 = Wf × pal are two full 4×4 passes per bone; fusing to
   one pass saves ~64 mults/bone/frame — small (~0.02 ms/char) and
   changes rounding (ULP-class, needs the bench treatment).
5. **Partial flush:** flush only the bucket ranges whose bones
   moved (palette-delta per bone → dirty vertex ranges). Priced
   once sub_flush is measured; if flush is ~0.04 ms/char this is
   worth ~0.5 ms across a cast.
6. **Anim sub-split:** if sub_tq dominates sub_walk on hardware,
   the tq blend's per-joint sqrt/renormalise is the target
   (fast-inverse-sqrt or precomputed per-frame tables for looping
   clips — loops repeat, so a per-clip evaluated-pose cache at
   60 Hz quantisation is possible with a named memory cost).
