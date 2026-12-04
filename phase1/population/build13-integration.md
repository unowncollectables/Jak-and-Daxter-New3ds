# Build 13 integration — lanes A + B converged

Dec 4, 2026. How `lane-a-placements.md` and `lane-b-clips.md` were
combined in `phase1/spike2-b13/source/main.c`. The lanes' documents
are the evidence; this is the wiring record.

## Final character table (harness order)

| # | label | pos3 (x, y, z) | yaw | clip | apply_mtx | fold | notes |
|---|---|---|---|---|---|---|---|
| 0 | sage-lod0 | (−132.659, 46.203, 213.468) | 0.0000 | sage-idle-ecorocks-breathe | ident | ON | sage-23 real trans; y = support surface |
| 1 | eichar-lod0 | (−131.169, 47.236, 213.318) | 2.4249 | eichar-stance-loop | **FULL** | ON | Samos + (1.49, −0.15); y = 46.203 + 1.033 invariant |
| 2 | sidekick-lod0 | = Jak (fallback) | 2.4249 | sidekick-stance-loop | ident | ON | attach Jak bone 14, offset (−0.108, +0.003, +0.026) — unchanged from B12 |
| 3 | assistant-lod0 | (−139.057, 34.173, 206.058) | +1.5893 | assistant-idle-leaning-right | ident | **OFF** | origin/yaw are the feet-corrected values: actor (−134.468, 202.410) yaw 0, feet (3.563, 4.656), auth −91.06°; y = 34.141 + 0.032 |
| 4 | explorer-lod0 | (−51.511, 11.016, 30.798) | −3.1329 | explorer-idle | ident | **OFF** | actor (−58.901, 33.158) yaw 0, feet (7.410, −2.295), auth +179.50°; y = 11.000 + 0.016 |
| 5 | farmer-lod0 | (−4.160, 2.676, −66.099) | −0.0002 | farmer-sitting-cycle | ident | ON | y = ground 1.629 + 1.047 sitting offset |
| 6–10 | yakow-lod0(8..12) | Lane A table (ground = support surface) | Lane A table | yakow-idle | ident | **OFF** | 104.6° pitch main; no horizontal correction |
| 11 | sharkey-lod0 | (−221.194, 0.000, 58.491) | 0.0000 | sharkey-idle | ident | ON | swim origin verbatim; loop seam pop is in the source data |
| 12 | evilplant-lod0 | (−137.789, 47.030, 215.282) | +1.5800 | evilplant-idle | ident | ON | M1 diag(6) trap stays OFF |

Oracle: not placed (Lane A §5 — dummy-quad logic point; statue is
baked tfrag already in the scene).

## Harness deltas vs spike2-b12

- `MAX_CHARS` 3 → 13; `Char.fold_invmain` + `Char.feet_corr` /
  `feet_cx` / `feet_cz` / `auth_face` added.
- `loadAnimFor` folds `inv(main frame-0)` only when `fold_invmain`.
- `applyFeetCorr()` computes corrected origin/yaw in code (the
  table above shows its outputs for Keira/explorer, hand-verified:
  Ry(1.58933)·(3.563, 4.656) = (4.589, −3.648); Ry(−3.13287)·
  (7.410, −2.295) = (−7.390, 2.360)).
- Camera: two-phase A/B replaced by the 5-shot tour (`shotPose` /
  `shotAt`, 2.5 s smoothstep blends at 23/46/61/76 s). STAT phase
  letter is now 'A' + shot index. Frame cost is camera-independent
  (no culling), so FINAL totals compare with Build 12's 39.63 ms.
- Boot per-char log line gains `fold=invmain|OFF` and the tour
  summary; per-char STAT/FINAL lines unchanged in format otherwise
  (yakow lines carry distinct labels (8)..(12)).

## Verification before packaging

- Build clean under devkitARM (only pre-existing warnings).
- BUILD_NUM=13 in the ELF at both banner sites: `mov r1, #13`
  feeding the console-banner printf in printStats; `mov r3, #13`
  feeding the log-header snprintf ("JakP0-Build %d\n").
- Hut floor probe (`probe_jak_hut.py`): the 46.203 plane is
  present at Jak's (x,z); his B12 feet invariant (+1.033) is
  preserved against it.
- Package `builds/jakp0-build13-sdcard.zip` is the complete
  sdcard tree (15 files) — no partial deliveries.
