# Jak 1 New 3DS — merc skinning optimisation (Build 10)

Dec 3, 2026. Build 9's hardware verdict falsified the animation
lane's cost model: skinning sage-lod0 (4,156 verts, 75 bones) costs
**2.237 ms/frame** on device vs 0.2–0.5 ms modelled — ~433 cycles per
vertex at the New 3DS's 804 MHz. Fine for one hero, unusable for a
populated village (~7 characters would cost ~16 ms). Build 10 is a
pure optimisation pass: same flight, same scene, same Samos, same
choreography, same log format — only the skinning implementation
changes, so Nate's run is a clean A/B on `skin_total_avg`.

## 1. Where Build 9's 2.24 ms goes (profile)

Evidence: the Build 9 loop cross-compiled with the device build's
exact flags (`-O2 -march=armv6k -mtune=mpcore -mfloat-abi=hard`) and
disassembled (`phase1/merc/skin/arm_count.c` reproduces this). The
timed region is `composeBones + skinMerc` (drawMerc's timer).

**Per influence (~37 instructions, avg 1.41 per vertex):**
- The zero-weight skip is a `vcmp.f32` + `vmrs` + branch **per
  influence**. `vmrs` (FPSCR → APSR) serialises the VFP and ARM
  pipelines; three of these per vertex, taken or not.
- The bone matrix is fetched as **12 individual `vldr`s** from a
  64 B 4x4 matrix (only 3 rows are used; the 4th row is never read
  but the matrix stride spreads the rows across cache lines).
- The blend itself is 15 VFP ops in three serial dependency chains
  (row sums), with the position components reloaded per influence
  from the AoS record.

**Per vertex (~45 further instructions):**
- The model→world matrix W is applied per vertex (12 VFP ops) —
  work that depends only on the bone, not the vertex.
- uv is copied and colour is re-derived **every frame** from data
  that never changes: per colour channel a byte load, `vcvt`, and a
  **`vdiv.f32`**. VFPv2 divides are multi-cycle and block the
  pipeline (~15–20+ cycles each); three per vertex is ~50–60 cycles
  of pure divide.
- Source stream: the 52 B AoS record × 4,156 verts = **216 KB read
  per frame** (of which ~25 B per record is padding/normals the
  flight shader never consumes), and a **133 KB** interleaved output
  buffer written and cache-flushed per frame.

**composeBones** (inside the same timer): the per-bone loop
recomputes `sway*rise` and `(sway*rise)*rock` for every applicable
bone — ~170 4x4 matmuls per frame where ~68 suffice. Host timing
puts compose at ~7% of the old path; on device it is an estimated
~0.1 ms of the 2.237.

Net: ~97 dynamic instructions/vertex at ~4.5 cycles each — a
latency/stall profile (dependent VFP chains, `vmrs` serialisation,
blocking divides, L2 streaming of a 216 KB record array), not a
flop-bound one. The design model's error was assuming memory-bound
streaming at near-peak rates for code that is actually stall-bound.

## 2. What Build 10 changes

All in the harness; **the J3DM bundle is untouched** (md5 identical
to Build 9's package; the validator's histogram agrees with the
layout builder's: {1: 2538, 2: 1547, 3: 71}).

1. **Load-time layout conversion** (`skin_opt.h`, shared verbatim
   between the device build and the host bench). The 52 B AoS source
   is converted once into bucket-ordered structure-of-arrays:
   vertices sorted by nonzero-influence count (influences kept in
   original k order, so accumulation order is preserved), bind
   positions in one tight float stream (48 KB total hot data vs
   216 KB), per-bucket bone-index/weight arrays. Vertex order is
   permuted to bucket order and the index buffer remapped with the
   same permutation, so reads and writes both stream linearly.
2. **Precomposed 3x4 palette.** `pal[i] = (W · B[i])` rows 0–2,
   composed once per frame (75 × 48 mults). The per-vertex W
   transform disappears; matrices are 48 B (whole palette 3.6 KB,
   L1-resident) instead of 64 B.
3. **Split vertex buffers.** Positions (12 B/vertex, 49.9 KB) in a
   dynamic buffer flushed per frame; uv+colour (20 B/vertex) written
   once at load into a static buffer with the *same expressions*
   Build 9 evaluated per frame (`rgba / 255.0f`), flushed once.
   Per-frame flush traffic drops 133 KB → 49.9 KB. No divides, no
   converts, no static-field writes in the frame loop.
4. **VFP assembly for buckets 1+2** (`skin_asm.s`, 98.3% of verts;
   bucket 3's 71 verts stay in C). The ARM11 has **no NEON** — VFPv2
   is all there is — so the loops batch-load each matrix with a
   single `vldmia`, load the position once, and interleave the three
   independent row chains to keep the VFP pipeline fed: ~27
   instructions per bucket-1 vertex, ~49 per bucket-2 vertex, vs
   ~64/~74 for GCC's compiled C (which reloads every element
   individually). No branches, no compares, no divides.
5. **composeBones hoisting.** `sway*rise` and `(sway*rise)*rock` are
   computed once, not per bone (~170 → ~68 matmuls). Same operations
   on the same values — bit-identical output (proven below).

## 3. Correctness evidence (host, pre-ship)

`phase1/merc/skin/bench_skin.c` runs Build 9's path (verbatim
extract) and Build 10's path over the **full 90 s idle cycle** at
60 steps/s against the real bundle — 5,401 frames, 67,339,668
position floats:

- **Bone palettes** (Build 10 compose vs Build 9 compose):
  6,481,200 floats compared, **0 differ** — the hoisting is
  bit-exact.
- **Assembly vs C buckets**: under `qemu-arm -cpu arm11mpcore`,
  67,339,668 floats compared, **0 differ** — the asm reproduces the
  C expression trees bit for bit (VFP `vmla` is a rounded multiply
  plus a rounded add on this core, not a fused op, so the trees are
  exact). The shipped ELF was checked to contain the asm symbol and
  exactly one call to it from the skinning path.
- **Build 10 vs Build 9 positions**: 75.95% bitwise identical; the
  rest differ only by the palette fold (W applied before the blend
  instead of after): **max absolute deviation 7.629e-06 m** over the
  whole cycle, **zero** floats off by more than 1e-5 m, max 16 ULP
  for values ≥ 0.05 m (the larger raw ULP figure is the near-zero
  artefact: a coordinate passing through ~0 spans many ULPs for a
  micrometre-scale absolute error). 7.6 µm on a ~3 m character is
  three orders of magnitude below a pixel at the close-up camera.

## 4. Expected device cost (model — Nate's run is the verdict)

Cycle model at 804 MHz from the instruction counts and VFPv2
latency behaviour: bucket loops ≈ 55 cycles/vertex weighted
(≈0.28 ms), hoisted compose ≈ 0.05 ms, palette ≈ 0.005 ms,
49.9 KB flush ≈ 0.04 ms → **total ≈ 0.37–0.45 ms**, inside the
0.5 ms target. Cross-check: the host (x86) ratio old/new is 2.40×,
but the host under-weights everything removed (divides are nearly
free on x86, its caches swallow the 216 KB stream), so a device
ratio near 5× is consistent. Honest floor: if VFP stall behaviour
runs 1.5× worse than modelled, expect ~0.55–0.6 ms — still a ~4×
improvement, and the remaining lever would be processing two
vertices per loop iteration to widen the interleave.

Frame-level expectation: Build 9's 38.51 ms total average should
drop by ~1.8 ms to ≈36.7 ms (~27 fps) if the model holds. At the
modelled ~0.45 ms per Samos-class character, a full Sandover cast
(~7 characters) prices at ~3 ms of skinning — inside the design
note's 5.0 ms actor reserve for the first time.
