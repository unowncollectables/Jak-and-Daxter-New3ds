# Frame 120 producer depth and planar surface decision

**Retire both CPU occlusion variants.** Neither precision-guarded rasterization nor a bounded selection of exact planar patches removed a single group by depth. Keep the simpler endpoint trim as the private reference. Leave PICA early depth disabled. No skip prototype or title setting was made.

## What caused the earlier discrepancies

One disposable File1 checkpoint resolved an uncertainty the final image alone could not answer. The simulation stopped at frame 120. The diagnostic recorded the live stock list, 16 isolated producer depth images, one merged producer image and a byte-identical stock rollback. The isolated commands retained the original state packets through the producer, omitted other primitive blocks, and ended with the original finalization sequence. Where alignment required two more words, the last alpha state was repeated after the primitive. inner_audit.py reconstructed each list independently, checked the GX submissions and all 512 terrain associations, and compared the frozen camera and phase. The output of all 16 producers together equals the per-pixel maximum of their individually cleared D24 buffers. Both stock returns match including Journal, raw color and D24S8. Stock D24S8 also matches view-6 by SHA-256. The individual images were measurement controls only.

| Model X,Y | Producer ordinal | Chunk, draw, local triangle | Predicted D24 | Isolated, merged and final D24 | Distance to nearest edge in pixels |
|---|---:|---|---:|---:|---:|
| 97,364 | 121 | 19, 5, 170 | 165159 | 165030 | 0.00471 |
| 81,394 | 122 | 19, 6, 189 | 313319 | 313086 | 0.03330 |

Both errors arise by the individual producer draw. The ideal projected depth gradients are about 107227 and 194530 D24 units per pixel. A hypothetical 1/256-pixel vertex snap predicts 165031 and 313097. This demonstrates sensitivity to edge placement. It does not identify the actual quantization, tie rule or winning primitive. Among 108107 modeled per-producer locations, six had no corresponding depth, seven had depth farther by over 128 units and four additional locations appeared only in the capture. The merged model still has a hole and four deficits over 128. A constant bias cannot repair false coverage. See inner-proof.json and inner-isolation.txt.

## Why the guarded versions have no yield

The sparse shader forms camera-space coordinates by dot products, then scales X and Y and negates view Z for W. The 1/4096 guard uses the sum of absolute terms plus one. Cancellation of large world coordinates against camera translation makes that sum large compared with the resulting camera-space position. Propagating through division gave about 0.788 median W uncertainty and 2.445 pixels median projected uncertainty across planar candidate vertices before the half-pixel guard. These are conservative model allowances, not measured PICA errors.

inner_host.c rejects clip-uncertain producers, requires all three projected edge determinants to survive endpoint perturbation and uses the farthest possible vertex for a lower depth bound. It rounds that bound down in a 16-bit shadow and subtracts two units. Later ranges use the nearest transformed box corner with a 5% approach allowance, round up plus two units, expand by two pixels and require strict separation at every covered pixel. Producer order is fixed and each shadow update is checked against the isolated prefix maximum. Captured final depth is never used for decisions.

| 128-triangle range model | Guarded pixels | Hidden triangles | Mean host CPU ms |
|---|---:|---:|---:|
| Bounds alone | 0 | 0 | 0.380 |
| Measured producer prefixes, unattainable runtime reference | 62968 | 120771 | 2.484 |
| Unguarded arithmetic, rejected | 52758 | 54390 | 5.589 |
| 1/4096 plus 1/16 pixel | 173 | 0 | 2.853 |
| 1/4096 plus 1/2 pixel | 10 | 0 | 2.723 |

The half-pixel case tested 37169 source triangles, rejected 13759 for clipping or edge uncertainty, visited 385600 candidate pixels and tested 2437 range boxes. The 192000-byte 16-bit grid is extra working memory. The fixed input fixture stores 8885 static 32-triangle boxes occupying 213240 bytes, before metadata, if separately materialized. The 6144000-byte reference images are test-only. Five batches of ten host C scans exclude setup and native validation. These costs do not predict ARM time.

The original host harness initialized range extrema inside the viewport. That made its outside-only branch unreachable. inner-cost-first.txt preserves the initial measurements. inner-cost.txt corrects the extrema and handles nonfinite bounds. Both runs agree on zero guarded depth benefit. Corrected 128-wide outside-only endpoints save 7882 triangles. At width 32, keeping one triangle per fully rejected draw yields 14258, just 1029 above the simpler verified 13229 trim. The 32-wide bounds-only scan averaged 0.951 ms, versus 3.379 ms with the half-pixel raster. This uses different ranges and five producer draws overlap the prior trim. Savings cannot be summed. Splitting at every outside gap would require 141 additional runs, at least 4230 command words before accounting for removal of two entire calls and any state changes. No such edits were submitted.

## Bounded planar alternative

patch_surface.py reconstructs the exact dyadic XYZ values of the authored indexed triangles using integers scaled by 2^26 and checks every conversion. Within each actual producer draw it joins only opposite complete edges of exactly coplanar faces. Strict convexity and an exterior third vertex exclude overlaps, concavity and holes. It found 71 two-face patches and 37027 singletons. No cross-material or cross-draw seam was bridged. A continuous geometric union alone cannot guarantee raster continuity.

The same W, edge, and depth guards apply to the expanded polygon. At frame 120, 31 pairs failed the clipping guard and 40 failed the orientation or edge guard. Only one isolated triangle survived with four covered pixels. Those four lower bounds agreed with the isolated producer. The bounded evaluation fixed the eight largest pairs by projected center attempts plus that singleton. It projects 35 vertex references and cost about 0.31 ms per projection and footprint pass in host Python, excluding offline selection, generation checks and range scans. Nine records could use 35 vertex references plus draw and face identities. No full grid is necessary for this tiny footprint. Comparing those times to compiled ARM would be misleading.

No whole draw, endpoint or interior group qualified by depth in 8885 tests at the original pose or any of six synthetic perturbations, plus or minus 0.5 view units horizontally or vertically and plus or minus two degrees yaw. Footprints held three to five pixels. No additional commands or calls were issued for culling. Near/far, behind-camera, nonplanar, degenerate, overlapping, missing-pixel, equal-depth and later-producer controls passed. See patch-results.txt. No guard was relaxed to obtain a live candidate.

A valid future path would have to rebuild coverage for each camera and generation from admitted, earlier draws only, recheck exact index spans, transforms, owner lifetime, shader, alpha, stencil, scissor, late depth and writes, and invalidate on loss of any invariant. A previous camera footprint, a changed producer, uncertain edge rounding or missing data must keep the original draw. These are host experiments. No on-device motion guard, precision proof or CPU budget was earned.

## Priority now

Use the existing phase discriminator in PHASE-DECISION.md. The supplied 64945 moving-camera mean residual Begin is 167.708 ms. No per-generation render or transfer attribution exists there. The pinned 70-event A receipt still decodes as WIRING_ONLY. test_phase.py again rejected 895 corruptions, including controls for unidentifiable same-type substitution. See inner-phase-tests.txt.

The first discriminating observation is how much of the following Begin precedes the same generation's P3D relay, versus the P3D-to-PPF and publication intervals. Treat timing as indeterminate without event ownership and overhead bounds. Only then use the matched full/masked/full contrast with fixed inputs, matched guards and a null-spread calibration. A real reduction in exposed pre-P3D wait would justify coverage work. Otherwise reassess transfer, publication or vertex cost from observed intervals. An emulator timing or triangle ratio cannot establish a speedup.

## Receipts

view-7.txt and inner-source.txt pin the bounded measurement. inner_cleanup.ps1 verified the private inventory, seed and all 19 command and depth hashes before removing the disposable capture and build trees. inner-cleanup.txt confirms cleanup. No user profile, shared checkout, delivered files, collision, camera blockers or original effects were changed. Python -B inner_audit.py rechecks retained metadata. Python -B patch_eval.py recomputes the mesh and movement study without raw capture comparisons. The temporary depth images are required for the original per-pixel checks.
