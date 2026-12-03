# Stream 5 — The 60 FPS Question, Head-On: A Quantitative Model

**Scope:** Jak 1 (OpenGOAL decomp) on New Nintendo 3DS. Nate's pass standard:
**60 fps MONO at 400×240**. Solid 30 = stop-and-decide, NOT a pass. This stream
builds the numbers model only; compiler, renderer-architecture and precedent
evidence live in the parallel streams. Inputs inherited from the fit deep-dive
(`jak1-new3ds-fit-deep-dive-20261203-0505/report.md`) and the Phase 0 scope
(`jak-phase0-scope.md` §2.6: **5.0 ms actor/logic reserve, 11.5 ms renderer
budget** inside the 16.67 ms frame).

**Labelling:** every load-bearing number is tagged **[SOURCED]** (public source,
URL in §7), **[ESTIMATE]** (my modelling assumption, stated so it can be
argued with), or **[CALC]** (arithmetic on sourced/estimated inputs).

**Headline finding, up front:** at 400×240 the two constraints the deep dive
flagged as binding — **fillrate and memory bandwidth — largely dissolve**,
because pixel count falls faster (×0.42 of a PS2 frame) than the hardware does.
The model instead lands on three different walls, in order: **(1) CPU cost of
draw submission + game logic on one ARM11 core, (2) PICA200 vertex throughput
at ~50% of a marketing peak before shader-complexity derating, (3) the
EE→ARM11 translation factor for VU-shaped vector code (skinning, collision,
animation math) that has no VU and no NEON to land on.** Bandwidth, modelled
honestly in §3, comes out at roughly **10–20% of the bus** — comfortable.

---

## 1. PIXELS — what Jak actually drew vs 96,000 pixels

### 1.1 Jak 1's PS2 render resolution

- **Frame buffer: 512×448, interlaced.** Evidence chain: Sony's PS4 PS2
  emulator up-renders every title by exactly 2× per axis; Jak 1 renders at
  **1024×448** on PS4 **[SOURCED — ResetEra thread quoting the emulator's
  doubling behaviour, §7]**, which inverts to **512×224 per field**, i.e. a
  512×448 interlaced frame. Digital Foundry's PS2-emulation analysis (quoted
  in the same threads) notes 512×448 and 640×448 were the commonplace PS2
  frame sizes **[SOURCED]**. PCSX2's wiki records Jak 1 *requires* interlaced
  mode in GSdx and that community "no-interlacing" patches exist — consistent
  with a native interlaced, non-progressive output **[SOURCED — PCSX2 Wiki]**.
  Confidence: **medium-high** for 512 wide × 448 tall; I found no Naughty Dog
  primary source stating the framebuffer size (see §6).
- Pixels per displayed frame: 512 × 448 = **229,376 [CALC]**.
- Pixels per field: 512 × 224 = **114,688 [CALC]**. This matters because
  interlaced PS2 games sit on a spectrum: *frame rendering* (draw the full
  512×448 every 1/60 s, display alternate fields) vs *field rendering* (draw
  only the 512×224 field each 1/60 s). Which one Jak 1 does is **not verified**
  (§6) — so PS2 per-refresh raster work is modelled as a **range**:
  114,688–229,376 pixels per 1/60 s.

### 1.2 The 3DS side

- Mono top screen: 400 × 240 = **96,000 pixels [CALC]**.
- vs PS2 frame: 96,000 / 229,376 = **0.42×** [CALC].
- vs PS2 field: 96,000 / 114,688 = **0.84×** [CALC].
- So the 3DS port rasterizes **16% fewer pixels per refresh than the cheapest
  possible reading of the original, and 58% fewer than the most expensive
  reading** — before overdraw. Resolution is the port's single biggest ally,
  and it is structural, not a fidelity knob Nate has to approve: 400×240 *is*
  the screen.

### 1.3 Overdraw — Jak's scene composition

No published per-pass fragment census for Jak 1 exists (§6). The model below
is **[ESTIMATE]**, built from the engine's known bucket list (tfrag, tie,
shrub, merc, ocean, sky, sprites, shadows — deep-dive §3, sourced there) and
standard PS2-era pass ordering. Expressed as full-screen-equivalent layers:

| Pass | Coverage model | Layers [ESTIMATE] |
|---|---|---|
| Sky (drawn early, fills screen, mostly overdrawn by terrain) | 1.00 × screen | 1.00 |
| Opaque terrain + tie + shrub (depth complexity of a vista scene) | 1.6–2.2 × screen | 1.90 (mid) |
| Ocean / water (transparent, huge screen share in hub/beach views) | 0.3–0.8 × screen | 0.50 |
| Trans-tfrag (waterfalls, foliage cutouts, eco vents) | 0.1–0.3 × screen | 0.20 |
| Sprites / particles (eco, dust, splashes) | 0.1–0.4 × screen | 0.25 |
| Shadow blobs / projected shadows | 0.05–0.15 × screen | 0.10 |
| Merc characters (small screen share, high depth complexity locally) | ~0.1 × screen | 0.10 |
| **Total fragment layers** | | **≈ 4.05 (range 3.2–5.0)** |

- 3DS fragments/frame = 96,000 × 4.05 ≈ **389,000** [CALC on ESTIMATE];
  range 307k–480k.
- Per second at 60 fps: **≈ 23.3M fragments/s** (range 18–29M) [CALC].
- Against PICA200 peak fill **1.07 GPixel/s** [clock-scaled ESTIMATE from
  DMP's 800 Mpix/s @ 200 MHz, deep-dive §3]: utilisation ≈ **2.2%**. Even if
  the *textured, blended, depth-tested* sustained rate is only a quarter of
  peak (~270 Mpix/s, a harsh derating **[ESTIMATE]**), utilisation is ~9%.
  One full-screen layer costs 96,000 / (268 MHz × 4 pix/clk) ≈ **0.09 ms**
  [CALC]; the whole ~4-layer frame ≈ **0.36 ms** of pure fill.
- **The same math on PS2 is the tell:** 229,376 × 4.05 × 60 ≈ 55.7M frag/s
  vs the GS's 2.352 GPixel/s peak (1.176 G textured) — Jak used ~2–5% of GS
  fill too. **Jak 1 was never a fill-bound game on its home hardware.** It was
  geometry-, VU- and DMA-bound. Any argument that kills the 3DS port on
  fillrate is arguing against a bottleneck the original never had.
- One genuine fill-adjacent cost: Jak uses **motion blur** (PCSX2 wiki lists
  it as a known hardware-mode issue **[SOURCED]**) — a full-screen feedback/
  copy pass. On 3DS: +1 read + 1 write of 96k pixels ≈ +0.2 ms fill and
  +~0.8 MB/frame traffic (§3). Affordable; noted so it isn't forgotten.

**§1 verdict: pixels/fill — FOR, strongly.** The resolution cut does more work
than any optimisation in the project.

---

## 2. TRIANGLES — the 10M claim dissected, and what PICA200 really sustains

### 2.1 Dissecting "10 million polygons per second"

- Source quality: a **contemporary preview claim** (GameChronicles, via the
  deep dive) — marketing-era, engine "capable of", not a measured in-game
  average **[SOURCED as a claim; treat as order-of-magnitude]**.
- At 60 fps: 10,000,000 / 60 = **166,667 polys/frame [CALC]**.
- Plausibility check against the GS: Sony's own GS rates are 75M/s (small
  polys), 25M/s (48-px quad, Z+alpha+texture), ~16M/s (75-px textured tri)
  **[SOURCED — PSDevWiki via deep dive]**. 10M/s textured is **inside** the
  GS's realistic envelope (63% of the 16M/s large-tri case) — the claim is
  *not* absurd. Cross-check by screen: 166,667 tris over 229,376 pixels =
  average triangle area ≈ 1.4 px if there were zero overlap — i.e. the claim
  implies a scene dominated by **very small triangles**, which is exactly
  what tfrag's tessellation produces near the camera and exactly what a
  preview would quote from a worst-case vista. Working interpretation
  **[ESTIMATE]**: 10M/s is a **peak-vista** figure; typical gameplay is
  plausibly 40–70% of it (**~70k–120k tris/frame**), hub villages at the
  lower end, Misty Island / basin vistas at the top. The model below carries
  both: **typical 100k, peak 167k tris/frame**.

### 2.2 PICA200 throughput — the marketing number has a crack in it

DMP's published figures are **internally inconsistent**, and the dossier
should not paper over it:

- **15.3M polygons/s @ 200 MHz** (Siliconera/DMP announcement figure, used by
  the deep dive) **[SOURCED]**.
- **40M triangles/s @ 100 MHz** also appears in DMP's PICA200 specification
  material (reproduced on Wikipedia's PICA200 page alongside the 15.3M
  figure) **[SOURCED]**. These cannot both describe the same workload:
  40M @ 100 MHz would scale to 80M @ 200 MHz — 5.2× the other figure.

Reconciliation **[ESTIMATE, standard for this class of IP marketing]**: the
40M figure is a raw vertex-processor theoretical (4 VPs, minimal/no-op vertex
program, back-to-back identical triangles); the 15.3M figure is a *system*
number under a realistic lit/textured vertex program. For planning, the
15.3M lineage is the honest one — and even it assumes a **cheap vertex
shader**. PICA200 vertex throughput is instruction-count-sensitive: the VPs
execute the vertex program per vertex, so a Jak shader (world transform +
view transform + fog + time-of-day colour math) at, say, 25–40 instructions
vs the benchmark's presumed ~10–15 **[ESTIMATE]** derates throughput by
roughly the instruction ratio.

- Clock-scaled peak @ 268 MHz (GPU clock is 268 MHz on both old and New 3DS
  **[SOURCED — 3dbrew]**): 15.3M × 268/200 = **20.5M tri/s [CALC]** =
  **341,700 tris/frame at 60 fps**.
- Jak peak demand vs that peak: 166,667 / 341,700 = **49% of peak**.
  Typical demand: 100,000 / 341,700 = **29% of peak**.
- With a shader-complexity derating to 60% of peak sustained **[ESTIMATE]**:
  effective budget ≈ 205k tris/frame → peak vistas at **81% of effective**,
  typical frames at **49%**. Tight at the top end, workable in the middle —
  *before* the engine's own LOD/lowres knobs (Phase 0 scope §2.4), which act
  directly on this number and on nothing else.
- Vertex:triangle ratio: tfrag geometry is strip-organised; after the
  build-time strip→indexed conversion (Phase 0 §2.2), expect **1.15–1.35
  vertices per triangle [ESTIMATE]** → peak frame ≈ **190k–225k vertices**,
  typical ≈ **115k–135k vertices**. The VP array processes vertices, so this
  — not the triangle count — is the real load: peak ≈ 12.5M vertices/s vs a
  20.5M/s-class peak. Same conclusion, ~60% peak utilisation worst-case.

### 2.3 Measured PICA200 data points (thin, but real)

- **grass-test-3ds** (homebrew, real hardware, citro3d) **[SOURCED —
  GitHub README]**: original 3DS, 22,812 triangles/frame total (14,628 grass
  + 8,192 ground + cube), **GPU time 3.5 ms/frame**, CPU time 22.9 ms
  (per-frame CPU vertex bending — the scene is CPU-bound by construction).
  Caveat: at 29.4 fps the GPU was idle most of the frame, so 3.5 ms is an
  *upper bound on cost*, not a saturation measurement. It establishes only
  that ~23k simple tris cost **≤3.5 ms** GPU — consistent with, not proof of,
  the peak figures above.
- **F-Zero X native 3DS port (G-Diffuser)** **[SOURCED — project postmortem
  / HN dev comments]**: 59–60 fps **stereo** on New 3DS, 60 fps on Old 3DS
  with a native renderer. N64 geometry loads are far below Jak's (tens of
  thousands of tris/frame at most **[ESTIMATE]**), so this proves the
  *pipeline* can hit 60 on this GPU, not that Jak's triangle load fits. Its
  most transferable number is CPU-side (§4.3): bypassing citro3d for raw
  PICA200 command writes cut per-draw CPU cost **15×, from 11 µs to
  0.7 µs/draw**.
- **CitroWaker** (Wind Waker GC decomp port, New 3DS, real hardware)
  **[SOURCED — GitHub README]**: **15–25 fps**, with "CPU-side draw
  preparation and GX decoding both exceed the 33.33 ms frame budget in
  demanding tests." A GameCube title (486 MHz PowerPC, 162 MHz GPU, ~112
  MB/s-class… no — GC is a *stronger* host than PS2 in most respects) landing
  at half of 30 fps is the strongest *precedent-shaped* evidence AGAINST —
  though its cost is dominated by per-frame GX command *translation*, a cost
  a build-time-baked FR3-style pipeline (Phase 0 §2.2) is specifically
  designed not to pay.

**§2 verdict: triangles — genuinely marginal.** Typical frames fit with
headroom; peak vistas sit at ~50% of an unverified marketing peak and ~80%
of a plausibly-derated one. This is a *measurable* unknown, not a fatal one:
it is exactly what Spike 2's route exists to measure (Phase 0 §2.7 R1/R5).

---

## 3. BANDWIDTH MODEL — bytes/frame at 60 fps

### 3.1 The architecture fact that changes the model

The task asked whether PICA200 has on-chip framebuffer/tile memory. Findings:

- **PICA200 is an immediate-mode renderer, not a tiler.** A shipping 3DS
  port developer states it flatly: "The PICA200 is an immediate-mode GPU not
  a tiler" **[SOURCED — HN, F-Zero X port author]**. There is **no PowerVR-
  style on-chip tile buffer**; triangles are rasterized in submission order
  straight into the framebuffer. Any model that assumes tile-local colour/
  depth (and therefore near-zero FB bandwidth) is wrong.
- **But the framebuffer does not have to live on the shared bus.** The 3DS
  has **6 MB of dedicated VRAM inside the SoC, exclusively for the GPU**,
  described by Copetti as the "smaller but faster" store where programmers
  place "commands, buffers and recurrent textures", with a DMA unit moving
  data between FCRAM and VRAM **[SOURCED — Copetti 3DS architecture; 3dbrew
  Hardware: "VRAM 6 MB within SoC"]**. citro3d render targets can be placed
  in VRAM. So FB traffic crosses **VRAM's internal bandwidth (unpublished)**
  rather than the 6.4 GB/s FCRAM bus — *if* the port puts the targets there
  and accepts the capacity fight (§3.3). This is the correct version of the
  intuition behind the question: no tile buffer, but a dedicated fast FB
  store does exist.

### 3.2 The budget

- FCRAM bandwidth: **6.4 GB/s, shared CPU+GPU [SOURCED — deep dive/Copetti]**.
- Per-frame budget at 60 fps: 6.4 × 10⁹ / 60 = **106.7 MB/frame [CALC]**.

### 3.3 Line items (per frame, 60 fps, mono 400×240, peak-vista scene)

Vertex format per Phase 0 §2.2: position 3×f32 (12 B) + normal 3×i8 padded
(4 B) + colour RGBA8 (4 B) + UV 2×f16 (4 B) = **24 B/vertex**; indices 2 B
per vertex amortised → **26 B/vertex effective [from scope doc + CALC]**.
Merc (skinned) vertices carry bone weights/indices: **~36 B [ESTIMATE]**.

| # | Traffic | Arithmetic | MB/frame | MB/s @60 |
|---|---|---|---|---|
| 1 | Vertex reads, tfrag/tie/shrub (if in FCRAM) | 200k verts × 26 B | 5.20 | 312 |
| 2 | Vertex reads, merc (~15k verts [EST]) | 15k × 36 B | 0.54 | 32 |
| 3 | Index reads | included in #1–2 effective size | — | — |
| 4 | Texture fetches, ETC1 4bpp + full mip chain, cache-adjusted | 389k frags × 0.5–2.0 B effective [EST] | 0.19–0.78 | 12–47 |
| 5 | FB colour+depth traffic **if FB in FCRAM** | 389k frags × (4 B depth read + 4 B depth write + 4 B colour write + ~2 B blend read avg) ≈ 14 B | 5.45 | 327 |
| 5′ | Same, **FB in VRAM** (planned config) | crosses FCRAM bus: **0** | 0 | 0 |
| 6 | Display copy: VRAM FB → FCRAM LCD framebuffer (GX DMA, RGB565) | 96k px × 2 B write + 2 B read | 0.38 | 23 |
| 7 | Motion-blur pass (if kept) | 96k × (4 B read + 4 B write) | 0.77 | 46 |
| 8 | CPU logic traffic: code fetch, GOAL heap/stack, collision, animation state [EST] | working-set churn | 1.0–3.0 | 60–180 |
| 9 | Level streaming, amortised (DGO chunks crossing boundaries) [EST] | bursty; averaged | 0.2–1.0 | 12–60 |
| 10 | Audio: sample banks resident; streamed voice/Foley bursts [EST] | | 0.05–0.3 | 3–18 |
| 11 | Command buffers (CPU writes, GPU reads) | ~2–4k draws, est. 0.3–1.0 MB | 0.3–1.0 | 18–60 |

**Totals [CALC]:**
- **Planned config (FB in VRAM, items 1–4, 6–11): ≈ 8.1–12.6 MB/frame →
  0.49–0.76 GB/s → 8–12% of the 6.4 GB/s bus.**
- **Worst config (FB in FCRAM, +item 5): ≈ 13.6–18.1 MB/frame →
  0.82–1.08 GB/s → 13–17% of bus.**
- Even doubling every estimate for cache inefficiency and misalignment:
  **≤ ~35% of bus.** The bus is not the wall. (Caveat: 6.4 GB/s is a peak;
  FCRAM sustained efficiency of 50–60% **[ESTIMATE]** still leaves the model
  at ≤ ~⅓ of *effective* bandwidth.)

**VRAM capacity check for the planned config [CALC]:** colour target
96,000 × 4 B (RGBA8) = 0.38 MB; depth D24S8 96,000 × 4 B = 0.38 MB;
double-buffered colour = ×2 → **~1.15 MB of 6 MB**, leaving ~4.8 MB for the
hottest textures/command buffers in VRAM, remainder of textures in FCRAM.
Comfortable. (Bottom screen, if used for stats only, adds a small target —
Phase 0 puts its readout there; ~0.3 MB more if rendered as a 3D target,
less as a text console.)

### 3.4 Why the deep dive's "bandwidth is binding" framing overstates it

The deep dive compared **48 GB/s (GS eDRAM) vs 6.4 GB/s (FCRAM)** — a 7.5×
gap — and stopped there. But demand scales too: the GS's framebuffer
bandwidth is spent per *fragment*, and the port has 0.42× the pixels and a
comparable overdraw factor, so FB-class demand falls ~2.4× while the bus
falls 7.5×… that still sounds bad — until you price what the GS was actually
*doing* with 38.4 GB/s of FB bandwidth: at Jak's modelled fragment rate it
needed only ~0.8–1.5 GB/s of it (§1.3, §3.3 item 5 scaled to PS2 pixels ≈
13 MB/frame ≈ 0.78 GB/s **[CALC]**). The eDRAM's 48 GB/s was headroom the
original barely touched, not a requirement the port must match. **The honest
statement is: bandwidth demand at 240p is ~0.5–1.1 GB/s against a 6.4 GB/s
bus — comfortable — and the deep dive's §3 verdict should be revised from
"hardest bottleneck: bandwidth" to "bandwidth: not binding at mono 240p;
revisit only for stereo (×2 FB/vertex traffic, still ≤ ~35% modelled) or
if textures are left uncompressed in FCRAM with pathological cache
behaviour."** Texture *uploads* are the one bandwidth-adjacent trap: PS2 Jak
streams textures through its 4 MB eDRAM constantly; the port must instead
keep a level's texture set **resident** (it has the RAM: deep dive §2) —
any design that re-uploads textures per frame re-opens this section's math
at 10–50× the line-4 figure. Phase 0 §2.5 already treats per-frame texture
uploads as an automatic finding; the model endorses that.

**§3 verdict: bandwidth — FOR, comfortably, in the planned configuration.**
The model's centre of gravity moves to CPU and vertex throughput.

---

## 4. CPU LOGIC AT 60 Hz — the honest fight

### 4.1 The two processors, without marketing

| | PS2 Emotion Engine (EE core) | New 3DS ARM11 core |
|---|---|---|
| Clock | 294.912 MHz **[SOURCED]** | 804 MHz **[SOURCED — 3dbrew]** |
| Issue | 2-wide superscalar, in-order, dual integer pipes **[SOURCED — EE architecture literature via Copetti PS2]** | Single-issue, in-order, 8-stage **[SOURCED — ARM11 TRM/Copetti]** |
| Integer rating | ~6,000 MIPS claimed (≈2.0/clk, i.e. peak dual-issue restated) **[SOURCED — Sony figure via secondary sources]** | 1.25 DMIPS/MHz (ARM1136-class figure; MPCore per-core similar) **[SOURCED — ARM published DMIPS/MHz range 1.18–1.25 for ARM11]** → **~1,005 DMIPS/core @ 804 MHz [CALC]** |
| Scalar FPU | 32-bit FPU, ~1 FLOP/clk class | VFPv2: scalar, FMAC-class ops multi-cycle; **no NEON** **[SOURCED]** |
| Vector help | **VU0** (in the EE pipeline, macro-mode assists game code) + **VU1** (owns vertex transform/lighting for rendering) — EE system total quoted 6.2 GFLOPS, the bulk from the VUs **[SOURCED]** | **None.** VFP is scalar. The PICA200's 4 vertex processors are the only vector engine, and they only run vertex programs |
| Caches | 16 KB I / 8 KB D + scratchpad | 16 KB I / 16 KB D per core + 2 MB L2 (New 3DS) **[SOURCED — 3dbrew/Copetti]** |

Clock ratio: 804 / 294.912 = **2.73× [CALC]** in the ARM11's favour.
Per-clock integer throughput: EE's dual issue gives it up to ~2× the ARM11's
1.25 DMIPS/MHz-class efficiency — call the honest scalar-integer translation
factor **ARM11 ≈ 1.0–1.7× one EE core, central estimate ~1.35× [ESTIMATE]**.
That is the whole good news, and it is real: *scalar* GOAL code (game state,
AI, process scheduling, level logic) plausibly runs at EE speed or better on
one 804 MHz core.

### 4.2 Where the VU-shaped work lands

Three bodies of work did **not** run on the EE scalar core in 2001:

1. **Vertex transform + lighting for rendering** → ran on VU1. On 3DS this
   maps to the PICA200 vertex processors. **Clean offload — not a CPU cost.**
   (This is §2's problem, not §4's.)
2. **Merc skinning + animation blending.** On PS2, merc's bone-matrix work
   fed VU1 microprograms. On 3DS there is no skinning hardware block;
   options are (a) CPU skinning into a dynamic vertex buffer, or (b) a PICA
   vertex program doing limited bone work from uniform matrices (uniform
   count and per-vertex bone indices make this painful for multi-bone
   models). Model the CPU path **[ESTIMATE]**: ~15k skinned verts/frame
   (Jak ~3–5k [character counts of 3,000–5,000 polys are cited for Jak 1-era
   ND characters in Jak II retrospective material — treat as rough],
   Daxter, NPCs, enemies) × ~80–120 flops/vertex (2–4 bone blend + normal)
   ≈ **1.2–1.8 MFLOP/frame → 72–108 MFLOPS sustained**. VFP scalar peak at
   804 MHz ≈ 0.8 GFLOPS theoretical, 0.25–0.4 GFLOPS realistic sustained
   **[ESTIMATE]** → skinning alone could consume **20–40% of one core's FPU
   capacity**, i.e. **~1.5–3.5 ms/frame** if scheduled naively on the logic
   core. This is a first-class line item, not a rounding error.
3. **GOAL-side vector math in physics/collision/animation logic.** OpenGOAL's
   own FAQ: AVX is used "for basically all vector math computations used in
   rendering, **collision detection, and other game logic**" **[SOURCED —
   opengoal.dev FAQ]**. On x86 that math is 4-wide; on ARM11 it is 4 scalar
   VFP ops plus load/store overhead — a **~3–5× slowdown factor on that
   fraction of the code [ESTIMATE]**, applied to however much of the frame
   is vector-shaped. Nobody has published what fraction that is for Jak 1
   (§6) — it is Spike 1's U3 measurement.

### 4.3 The submission tax — the best-measured number in this whole report

Jak's drawable system submits **thousands of tfragments per frame**
(OpenGOAL porting docs: "there are thousands of these fragments" per level
**[SOURCED — opengoal.dev porting_tfrag]**; VIS decides which are drawn).
Say VIS passes **800–2,500 draws/frame [ESTIMATE]** after culling and the
Phase 0 §2.2 tie batching.

- Via citro3d at the F-Zero port's measured **11 µs/draw** (their pre-native-
  renderer figure) **[SOURCED]**: 800–2,500 × 11 µs = **8.8–27.5 ms. Dead on
  arrival.** (Their 11 µs includes interpreter overhead citro3d alone may
  not share — treat as an upper bound, not a citro3d benchmark. §6.)
- Via raw PICA200 command writing at their measured **0.7 µs/draw**
  **[SOURCED]**: **0.6–1.8 ms. Fine.**
- The truth for a purpose-built FR3-baked renderer with per-tfragment
  prebuilt command blocks sits between, plausibly **1–3 µs/draw [ESTIMATE]**
  → **0.8–7.5 ms** — a range wide enough to decide the project by itself.
  **This is Phase 0 unknown R6, and the model says it deserves its priority.**

### 4.4 The frame-budget ledger (the 5.0 ms reserve, audited)

Phase 0 §2.6 reserves **5.0 ms** for actors + logic + collision + audio and
gives the renderer **11.5 ms**. Audit that reserve against this model:

Original-side anchor **[ESTIMATE, no published profile exists — §6]**:
Naughty Dog targeted 60 Hz with the EE doing logic + DMA-list building while
VU1 rendered in parallel; a well-tuned 2001 title plausibly spent **6–11 ms
of EE time per frame** on everything the EE owned. Translate at §4.1's
factors:

| Component | Modelled ARM11 cost [ESTIMATE] |
|---|---|
| Scalar game logic (processes, AI, state) — EE share ~4–7 ms ÷ 1.35× | 3.0–5.2 ms |
| Vector-shaped logic (collision, physics, anim math) — EE/VU0 share ~1–2 ms, ×3–5 scalar penalty, partially offset by 2.73× clock | 1.5–4.0 ms |
| Merc skinning (if CPU path, §4.2.2) | 1.5–3.5 ms |
| Draw submission (§4.3, mid case) | 0.8–7.5 ms (renderer-side, but same core) |
| Streaming/DMA management, audio sequencing (DSP does mixing; CPU does sequencing) | 0.3–0.8 ms |
| **Total CPU demand** | **~7–21 ms vs a 16.67 ms frame that also owes GPU-feed latency** |

Mitigations that are real, not hope: **(a)** New 3DS cores 2–3 are largely
free (Copetti: one core is the app core, syscore lends ~30%, one New-3DS
core is largely idle **[SOURCED via deep dive]**) — streaming, audio
sequencing and possibly skinning can leave the logic core, recovering
perhaps **2–4 ms [ESTIMATE]**; GOAL's process system itself is
single-threaded and cannot split. **(b)** The renderer budget and the logic
reserve are not independent: GPU work overlaps CPU work for the *next*
frame in a pipelined design (the PS2 original did exactly this — two frames
in progress at once **[SOURCED — porting_tfrag]**), so the binding number
is **max(CPU total, GPU total) + sync**, not the sum. **(c)** Spike 1's
≤4 ms math-soak criterion (Phase 0 §1.5) directly measures the two scariest
rows of this table before any of it is believed.

**Honest read of the ledger:** the 5.0 ms reserve is **optimistic by roughly
1.5–2×** against this model's central estimates for logic+actors alone
(~6–9 ms before submission). That does not kill 60 fps — the *total* CPU
ledger (~11–14 ms central, with offload and pipelining) can still fit a
16.67 ms frame — but it means the Phase 0 pass band (renderer ≤11.5 ms
**and** reserve 5.0 ms) is really one joint budget of 16.5 ms with almost
no slack, and the exit report should re-derive the split from Spike 1's
measured numbers exactly as §2.6 instructs.

### 4.5 The OpenGOAL PC anchor — and its limits

OpenGOAL's FAQ says the game has "a very small CPU footprint" on PC
**[SOURCED]**, and it demonstrably holds 60 fps on hardware as weak as a
Snapdragon 8 Gen 2 through *x86 emulation* (Winlator/Box64 reports, Jak II
25–31 → 60 fps after dynarec fixes **[SOURCED — secondary]**) and natively
on Apple M2 at 60 fps (Ottsel, via deep dive). **No published per-system
profile (collision vs animation vs AI percentages) exists** (§6), so no
honest percentage breakdown can be anchored — anyone quoting one is
inventing it. What the PC evidence *does* bound: the game's total CPU work
is small enough that a ~10–20× stronger core runs it at a fraction of one
core. Scaled to an ARM11 (~1.35× an EE that *just* held 60), that is
consistent with §4.4's "fits, barely, with engineering" — and with nothing
stronger.

**§4 verdict: CPU — the true centre of risk.** Scalar logic: fine.
Vector-shaped logic + skinning + submission: three stacked unknowns, each
individually capable of eating the reserve.

---

## 5. THE CASES, AT FULL STRENGTH

### 5.1 FOR — the strongest honest case that 60 fps mono happens

1. **The screen does the hardest work for free.** 96k pixels is 42% of a PS2
   frame and 84% of a PS2 field. Fill utilisation ~2% of peak; a full extra
   screen pass (motion blur) costs ~0.2 ms. The original was never fill-bound
   and neither is the port.
2. **Bandwidth, properly modelled, is a non-issue:** 8–17% of the bus in
   every configuration priced in §3, ≤ ~35% with every estimate doubled. The
   7.5× eDRAM gap frightens only until demand is priced per-fragment.
3. **Triangle demand sits at 29% (typical) of even the conservative PICA
   peak**, and the engine ships its own pressure valves: tfrag LOD groups,
   a lowres tree, VIS culling — all build-time/knob-time, all engine-native
   (Phase 0 §2.4). The port doesn't need new art or a new engine, it needs
   the dials turned.
4. **The CPU is, on scalar code, faster than the original's.** 2.73× clock
   vs ~2× per-clock deficit ≈ 1.35× net, plus a 2 MB L2 the EE never had,
   plus two spare cores for streaming/audio/skinning, plus the GPU absorbing
   all vertex transform/lighting that VU1 did. The 2001 frame was built to
   fit 16.67 ms on *that* machine; the shape of the fit is not exotic.
5. **The data side is solved** (deep dive: storage YES, RAM YES with 4–5×
   headroom, audio YES) — nothing in this fight is about fitting, only
   about rate.
6. **Precedent direction:** a native-renderer N64 port holds 60 fps *stereo*
   on this exact GPU; the failure-mode precedent (CitroWaker) pays a
   per-frame command-*translation* tax that a baked pipeline structurally
   avoids.

### 5.2 AGAINST — the strongest honest case that it doesn't

1. **The triangle margin is borrowed from a marketing number.** 15.3M tri/s
   is a vendor figure contradicted elsewhere in DMP's own material (40M @
   100 MHz), never independently benchmarked at Jak-like shader complexity,
   and the GPU clock does **not** improve on New 3DS — 268 MHz is 268 MHz.
   Derate for a real vertex program and peak vistas are at ~80% of
   effective throughput *before* shrub/merc/ocean buckets are added to
   Spike 2's tfrag+tie-only scene.
2. **The CPU ledger doesn't close at central estimates.** §4.4: logic +
   vector penalty + skinning + submission ≈ 11–14 ms central on the critical
   core, against a frame that must *also* feed the GPU. Every row of that
   ledger is an estimate with a fat right tail; they don't all get to be
   optimistic at once. The Phase 0 reserve (5.0 ms) is ~half the modelled
   central cost of the things it reserves for.
3. **The vector cliff is architectural, not tunable.** VU/AVX-shaped math
   is *the* idiom of this codebase (OpenGOAL's FAQ says so). VFP scalar
   lowers it 3–5×. No compiler cleverness recovers a 4-wide FMA the
   hardware doesn't have; hand-optimisation buys back fractions, scene by
   scene, forever.
4. **Draw submission is a demonstrated project-killer on this platform.**
   The only measured per-draw numbers on real 3DS hardware span 0.7–11 µs —
   a 15× range whose top end, at Jak's fragment counts, is 27 ms of CPU.
   Jak's renderer is *unusually* draw-call-shaped (thousands of small
   fragments, by design, for VIS granularity) — the worst possible profile
   for this specific weakness.
5. **Spike 2's scene is the easy part of the game.** Sandover is a small
   hub. The whole-game question adds Boggy Swamp (alpha, particles), Misty
   Island (vista + ocean), Lost Precursor City, zoomer/flut-flut sections
   (streaming + speed), boss arenas (merc-heavy) — each attacking a
   different row of the ledger. A Sandover pass is necessary and nowhere
   near sufficient.
6. **Precedent weight:** no 60 fps PS2 3D platformer exists on 3DS, official
   or homebrew; the flagship commercial PS2 port (MGS3) ran 15–20 fps on
   weaker-but-comparable hardware (deep dive §4); the one GameCube decomp
   port on New 3DS runs 15–25 fps. The base rate for "big-console 3D decomp
   port hits its original frame rate on 3DS" is currently **zero for one**
   at this weight class.

### 5.3 VERDICT — probability-graded

Probabilities are judgement on the model above, stated so Phase 0 can grade
them. "Locked 60" = ≥99% of frames ≤16.7 ms distinct-frame accounting
(Phase 0 §2.6 standard), at fidelity Nate accepts.

| Claim | Probability |
|---|---|
| Sandover-class hub scenes (village1 + beach-class neighbours), full game systems running, locked 60 mono | **~40%** (defensible range 30–50%) |
| 60 fps mono in *most* areas with occasional vista/boss drops (not locked) | **~60%** |
| **Whole game at locked 60 mono, all levels, Nate-acceptable fidelity** | **~15%** (range 10–20%) |
| Solid locked 30 mono whole game (the stop-and-decide band) | **~80%** |

**The 2–3 variables that move these numbers most, and the measurement that
resolves each:**

1. **Sustained PICA200 vertex throughput under a real tfrag shader.**
   Swings §2 between "49% of peak" and "over budget". *Resolved by:* Spike 2
   route at `lod_bias 0`, full VIS depth — GPU ms/segment vs triangles
   submitted (Phase 0 §2.5 counters). One hardware run converts this from
   marketing arithmetic to a measured slope.
2. **Per-draw CPU submission cost × post-VIS draw count.** Swings §4.3
   between 0.6 ms and 27 ms — the widest error bar in the model. *Resolved
   by:* Spike 2's CPU traversal+submission ms line, plus a deliberate
   A/B of prebuilt command blocks vs citro3d calls (the F-Zero port's 15×
   delta says the implementation choice *is* the variable).
3. **The EE→ARM11 logic translation factor, vector fraction included.**
   Swings §4.4's total by ~2×. *Resolved by:* Spike 1's math soak (call-mix
   calibrated from PC OpenGOAL profiling in Sandover, Phase 0 §1.5) **plus**
   one merc skinning microbenchmark (CPU vs VP-uniform path) — the soak
   alone under-prices skinning, which is why it is named separately here.

If all three resolve favourably, the Sandover number rises to ~65–70% and
whole-game locked 60 to ~30%. If any one resolves at its bad end, locked 60
anywhere actor-heavy falls below ~20% and the project is a 30 fps
conversation. **That asymmetry — three independent chances to lose, needing
roughly all three to win — is the real shape of the 60 fps question.** The
good news is that all three are cheap to measure, all three measurements
already exist in the Phase 0 scope, and none of them requires building the
port first.

---

## 6. What I could not verify

- **Jak 1's exact framebuffer mode (frame vs field rendering)** and any
  Naughty Dog primary statement of its resolution. The 512×448 figure is
  inferred from the PS4 emulator's verified 2× up-render to 1024×448 plus
  PCSX2's interlacing requirement — strong circumstantial evidence, not a
  primary source. If Jak field-renders, §1's PS2 baseline halves and the
  port's pixel advantage shrinks to 0.84× (the conclusions survive; the
  margin narrows).
- **Any measured in-game triangle/fragment census for Jak 1** (per level or
  per frame). OpenGOAL exposes `tfrag-stats` with `tris`/`tfrags` fields in
  the decomp, so this is *measurable on PC in an afternoon* — it simply has
  not been published. The 10M polys/s figure remains a preview claim; §2.1's
  typical/peak split is my estimate.
- **PICA200 sustained (non-peak) triangle/fill rates**, from any source.
  DMP's two published figures (15.3M @ 200 MHz; 40M @ 100 MHz) are
  mutually inconsistent, and no independent benchmark of a Jak-complexity
  vertex program exists. grass-test-3ds is the only real-hardware GPU-time
  datapoint found, and its GPU was not saturated.
- **VRAM internal bandwidth** (the bus the framebuffer actually crosses in
  the planned config). Nintendo/DMP do not publish it; §3 assumes VRAM
  placement removes FB traffic from the FCRAM bus, which is the documented
  *purpose* of VRAM, but its bandwidth ceiling is unmeasured.
- **citro3d's own per-draw CPU cost**, isolated. The 11 µs figure is the
  F-Zero port's *interpreter-path* cost reported by its author; attributing
  it to citro3d alone would be wrong, and §4.3 uses it only as an upper
  bound.
- **OpenGOAL per-system CPU profiling for Jak 1** (collision/animation/AI
  split, % of a PC core at 60 fps). Not published anywhere found; §4.4's
  EE-utilisation anchor (6–11 ms) is an engineering estimate from the
  60 Hz design target, not a measurement.
- **Jak 1 character polygon counts** from a primary source (the 3–5k range
  circulates in Jak II retrospective material about the sequel's *increase*
  to 12–15k, implying the Jak 1 baseline — inference, flagged where used).
- **Whether the New 3DS's extra cores can be used for GOAL-adjacent work**
  at the assumed efficiency; core availability is sourced (Copetti/3dbrew),
  the 2–4 ms recovery figure is my estimate.

---

## 7. Sources

All accessed 2026-12-03. Inherited sources (deep-dive report, Phase 0 scope)
are cited by document, not re-listed.

- PS4 PS2-emulator 2× up-render; Jak 1 at 1024×448 on PS4 ⇒ 512×224/field on
  PS2; DF on common 512×448/640×448 PS2 frames —
  https://www.resetera.com/threads/why-is-ps4-pro-outside-of-boost-mode-doing-nothing-for-ps2-titles.116528/
  and https://www.neogaf.com/threads/jak-daxter-the-precursor-legacy-ps4-vs-ps3-graphics-comparison.1422346/page-2
- PCSX2 Wiki, Jak and Daxter: The Precursor Legacy — interlaced requirement,
  no-interlacing patches, motion-blur note, mipmapping —
  https://wiki.pcsx2.net/Jak_and_Daxter:_The_Precursor_Legacy
- PICA200 specifications incl. the conflicting 15.3M @ 200 MHz and
  40M tri/s @ 100 MHz figures; 4 vertex processors; immediate pipeline
  description — https://en.wikipedia.org/wiki/PICA200
- PICA200 is immediate-mode, not a tiler; per-draw CPU cost 11 µs → 0.7 µs
  bypassing citro3d — Hacker News, F-Zero X 3DS port author —
  https://news.ycombinator.com/item?id=50238656 ; port postmortem —
  https://hypnotize.works/gdx-3ds/postmortem/native.html and
  https://cruxxxxxx.github.io/gdx-3ds/postmortem/G-Diffuser-3DS-postmortem.pdf
- grass-test-3ds measured hardware numbers (22,812 tris, GPU 3.5 ms,
  CPU 22.9 ms, Old 3DS) — https://github.com/jesusthecreator017/grass-test-3ds
- CitroWaker — 15–25 fps on New 3DS, CPU draw prep/GX decode exceeding
  33.33 ms budget — https://github.com/AureoLightz/CitroWaker
- 3dbrew Hardware — GPU 268 MHz, VRAM 6 MB within SoC, ARM11 4× up to
  804 MHz, 2 MB L2 — https://www.3dbrew.org/wiki/Hardware
- Copetti, Nintendo 3DS Architecture — VRAM as the GPU's fast store for
  buffers/recurrent textures, FCRAM↔VRAM DMA, core roles —
  https://www.copetti.org/writings/consoles/nintendo-3ds
- OpenGOAL FAQ — AVX used for "basically all vector math… collision
  detection, and other game logic"; "very small CPU footprint"; x86-64-only
  compiler — https://www.opengoal.dev/docs/faq/
- OpenGOAL porting docs — tfrag thousands of fragments per level, two frames
  in progress, bucket/DMA structure —
  https://www.opengoal.dev/docs/porting-info/drawable_and_tfrag/porting_tfrag/
- ARM11 performance — ARM1136-class 1.25 DMIPS/MHz (ARM published range
  1.18–1.54 across ARM11 variants) —
  https://www.design-reuse.com/news/202508697-mips-technologies-and-virage-logic-announce-lowest-cost-lowest-power-highest-performance-333-mhz-embedded-processor/
  and ARM11 MPCore TRM (VFP divide/sqrt latencies) —
  https://developer.arm.com/documentation/ddi0360/f/ch16s04s02
- Emotion Engine — 294.912 MHz, ~6,000 MIPS, 6.2 GFLOPS system figure —
  https://www.vintageisthenewold.com/faq/what-is-the-processing-speed-of-the-ps2
- Stephen White postmortem / GDC 2003 "The Technology of Jak & Daxter" —
  seamless world, LOD schemes, level streaming design —
  https://www.gamedeveloper.com/design/postmortem-naughty-dog-s-i-jak-and-daxter-the-precursor-legacy-i-
  and http://www.codersnotes.com/notes/disassembling-jak/
- Inherited (not re-derived): GS 48 GB/s eDRAM / 2.352 GPixel/s; PICA200
  15.3M tri/s & 800 Mpix/s @ 200 MHz (DMP via Siliconera); Jak "~10M
  polys/s" preview claim (GameChronicles); FCRAM 6.4 GB/s; 124/176 MB app
  memory — `~/workspace/research_notes/jak1-new3ds-fit-deep-dive-20261203-0505/report.md`
- Inherited: 5.0 ms actor/logic reserve, 11.5 ms renderer budget, vertex
  format (24 B), knob set, Spike 1/2 measurement plans —
  `~/workspace/jak-phase0-scope.md` §1.5, §2.2, §2.4–§2.7
