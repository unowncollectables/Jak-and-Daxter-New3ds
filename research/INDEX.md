# Jak 1 → New 3DS — Deep Research Dossier (Dec 3, 2026, night shift)

Coordinator's index. Six parallel research streams, each written to its own file,
plus the synthesis Nate reads first.

## Read this first
- **SYNTHESIS.md** — verdict, what changed, what Phase 0 should now be.

## The six streams
| File | Stream | One-line result |
|---|---|---|
| stream1-compiler-routes.md | Compiler routes, evidence-graded | Route A viable (only proven end-state), B best spike/worst certainty, C dead as a route; **no GOAL→C transpiler exists anywhere**; the "three ARM64 backends" are really one upstream backend + two patch shells |
| stream2-vector-math.md | Vector math reality | VFP11 is better than feared (1-cyc FMAC, 1.61 GFLOP/s peak, ~0.35 sustained est.); scope's ≤3×/6× bands realistic; the 4 ms soak is tight but plausible; short-vector mode is a trap |
| stream3-renderer-data.md | Renderer & data (FR3, buckets, village1) | FR3 draws are pre-batched StripDraws (batching must survive conversion); **Sandover is NOT a small level** (VI1.DGO 11.33 MB, top-tier); time-of-day → pre-bake 8–16 slices; no published per-bucket profiling exists anywhere |
| stream4-precedents.md | Precedents & neighbours | Vita collection ~20–30 fps on far stronger hardware; **zero** 60 fps PS2-era 3D ports on any 3DS; OpenGOAL's floor is Snapdragon 865-class; franchise-on-weak-hardware only ever worked by redesign, never by porting |
| stream5-60fps.md | The 60 fps question, modelled | Bandwidth/fill largely dissolve at 400×240 (~8–17% of bus budget); real walls are draw submission, vertex throughput, VFP penalty; probabilities: Sandover locked-60 ~40%, whole-game locked-60 ~15%, locked-30 ~80% |
| stream6-scope-stress-test.md | Phase 0 scope stress-test | 40 assumptions: 16 CONFIRMED / 15 WEAKENED / 5 BROKEN / 4 UNVERIFIABLE-OFFLINE; six amendments that matter (bit-exact gate, test slices, reserve, route characterisation, spike independence, 124 MB) |

## Downloads (pulled under Nate's explicit permission, Dec 3, 2026)
All under `downloads/`. Code only — **no game ISO was downloaded or used**; Nate
supplies his own disc if a project starts.
- `downloads/jak-project/` — open-goal/jak-project, depth-1 clone, HEAD `acf0c392`
  ("decompx: more files and fixes (#4488)"), ~771 MB. The OpenGOAL decomp + goalc +
  runtime source.
- `downloads/ottsel/` — chrissotraidis/ottsel, HEAD `028dc81`. iOS/macOS ARM64 AOT
  port; structured as a patch shell (`patches/ottsel-jak-project.patch`) over
  upstream jak-project.
- `downloads/citadel/` — soreySr/Citadel, HEAD `8a08b84`. iOS/Metal port; pins
  upstream via `OpenGOALUpstream.lock.json`.
- Precursor (Android) was **not** cloned; stream 1 covered it from its public repo
  (`thebardockgames/Precursor`, rev `8c6f2c6`, v0.2.1-beta) via the web.

Note on method: several stream agents checked `downloads/` while the jak-project
clone was still mid-download and reported it as a stub. The completed clone is
intact, and the coordinator spot-verified headline items against the real tree
(see SYNTHESIS §2, items marked COORDINATOR-VERIFIED).

## Prior documents this dossier builds on (not edited)
- `~/workspace/research_notes/jak1-new3ds-fit-deep-dive-20261203-0505/report.md`
- `~/workspace/jak-phase0-scope.md`
- `~/workspace/port-ideas-plan.md` (Jak section)
