# First higher-ceiling candidate if the coverage contrast is positive

## Selective alpha-test removal on proven opaque RGB8 draws

Prefer the existing per-material approach in the private jak-swarm-opaque-alpha experiment over a texture-12-only special case. It is worth testing only if the matched mask shortens the pre-P3D interval. No alpha state, render order or game effect was changed here.

The supplied 64945 handheld means span six adjacent 120-sample windows ending at 1606 through 2206. Mean cadence was 194.954 ms. Acquisition was 175.953 ms, including 8.245 ms Sync and 167.708 ms residual Begin, about 86.0% of cadence. The 189.346 ms previous queue overlaps other work. There is no per-generation P3D or PPF timestamp in that log. These are supplied measurements, not a fresh extraction. The moving log cannot be joined to the exact frame-120 view.

Twice the older 4.85 FPS baseline corresponds to a 103.093 ms budget. Relative to the supplied 194.954 ms mean the gap is 91.861 ms, or 54.8% of the residual Begin if everything else stayed fixed. The baseline is not a matched scene. Endpoint and refined endpoint removed 4.17% and 7.25% of submitted terrain triangles at one exact view, with an extra 2,039 CPU triangle checks for refinement. Even a thought experiment assigning the entire residual to that terrain at uniform cost gives only 7.0 or 12.2 ms of scale. Neither is a timing estimate or a bound on real costs.

## New offline evidence

The model projects the pinned 64945 original geometry through the held effective frame-120 matrices and processes 508 sparse submissions, 315,352 triangles in draw order. It excludes sky, cloud, pond and non-terrain actors. Reversed depth is approximated by reciprocal eye distance. The model clips to the 0.5 to 900 near/far range and counts covered pixel centers in the 240 by 400 viewport with a consistent edge tie rule. It assumes a prior depth writer for fully passing alpha or unconditional solid material, and compares an alternate case treating even cutouts as solid. It does not model device quantization, fragment quads, cache behavior, actual alpha sampling or PICA scheduling.

| Frame-120 scope | Calls | Projected center samples | Behind earlier solid depth | Behind even with a 5% reciprocal-depth margin |
|---|---:|---:|---:|---:|
| All sparse terrain | 508 | 665,985 | 441,769 | 388,734 |
| Eligible opaque materials | 253 | 463,991 | 334,175 | 296,437 |
| Texture 12 only | 73 | 318,785 | 256,607 | 224,997 |

Only 4,197 modeled samples lie inside the 16 by 16 mask. The 334,175 figure represents 50.2% of modeled sample attempts, not a share of GPU time or guaranteed saved work. Treating cutouts as fully opaque raises the eligible behind-depth count to 346,180. A large population of hidden samples survives the conservative depth margin. Separately, the current applied-state key would have 47 runs among sparse draws. The all-eligible simplification models 79 runs, fewer than 87 for texture 12 alone. These are state key counts, not new draws or actual register-write counts.

The archived A log records 33 opaque RGB8 conversions. native-source-world.inc verifies every alpha byte before conversion and retains RGBA8 on allocation failure. terrain_sparse.v.pica emits primary alpha one. The original terrain TEV modulates texture and primary alpha. main.c uses strict greater depth and full writes on the eligible flags. The prior patch checks actual resident RGB8, no mip levels, no blend or color-only state, reference below 255, and excludes cloud and lake materials. It leaves original draw flags, order and geometry intact. Never infer eligibility from a texture number alone.

The hypothesis is that dropping a provably redundant alpha test could let depth reject more hidden fragments before texture work or avoid per-fragment testing. It is unknown whether this GPU takes advantage of that state. The installed headers label early-depth controls unknown. A clear register write alone does not establish early rejection. If the device already rejects those samples, or the extra state changes dominate, this candidate can lose. No raw early-depth register change, global alpha disable or extra depth pass is justified. The existing private patch digest is cbdab4b56d126f7e38fe336e63e76ecf8e1a449851fb155261888dfa5598fd68. Its earlier link and predicate tests supply feasibility evidence only. Any future acceptance needs independent fidelity and physical cost evidence for the alpha change itself. The trim parity receipt cannot transfer to it.
