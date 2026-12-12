# One native scene candidate for Training, Sandover, and Sentinel Beach

Keep a single executable, the original native progression, and a separate
gameplay Beach pack. Do not use the isolated stock-continue relocations,
forced actor probes, or temporary render copies from previous diagnostics
as normal gameplay paths. Known places select by live level name, status,
and display state rather than by an address shared with another level.
The older borrow-the-actor-rig path is preserved. Terrain headers swap
ownership; no scene switch frees a GPU handle that may still be in flight.

## Verified in Azahar

* Base candidate SHA-256
  `f50537d0b8d6e0b2470547668a04c04882f44aafd8bb452ac517c4e175c0184a`:
  same executable cold-loaded stock disposable Training and Sandover
  checkpoints and walked 3.86 m and 7.64 m, respectively. In the stock
  Beach checkpoint load it switched from original Sandover terrain
  (57,968 vertices) to 47,584-vertex original Beach terrain in one boot
  and continued 51.81 m on ordinary analog input.
* With the integrated camera alignment applied (same router and no fixture
  embedded in the executable), SHA-256
  `5f3b39299f3c628a856558578e265bc422187f4c95758618cd9a7b86df129eca`
  retained both meshes and walked 51.88 m with live Beach views.
* Stage the private live corridor with its original sky texture/roof and
  still original mid-ocean mesh, keeping the existing flyby asset separate.
  Exact private pack SHA-256
  `f98e48fc66fb1999257a89fc5fe5c669b8a35bb26423546cf779053712dea778`.
  With the aligned executable, 49,729 rendered vertices and live static
  sky and water were observed on the playable shore, not just a cutscene.
  A 52 m walk and normal controller input passed with the layers present.
  This is not original moving water, sky/weather, reflections, effects,
  enemies, actual pickups, end-to-end progression, or hardware proof.

## Reproduce with authorized original private inputs

- Compile and run `test_live_scene_router.c` with a C11 host compiler.
- Build `make_integrated_scene.py BASE_CXI OUT_CXI` with devkitARM.
  Use `--align-beach-camera` for the second variant.
- Stage the previous original gameplay corridor under
  `sentinel-beach-live.j3dl` inside a disposable emulator installation.
  Do not replace `beach-original-cut.j3dl` with its gameplay equivalent.
  Use the previous native frontend and title/load harness. For each
  cold-entry fixture change only the original continue name in a copy
  of the bank and regenerate the checksum; do not use user live data.
- To add the original flat sea and sky layer, use the prior
  `merge_scene_e_beach_layers.py CORRIDOR ORIGINAL_SKY ORIGINAL_MID_OCEAN OUT`
  and stage OUT at the same gameplay-only name. The prior merge validates
  exact terrain geometry, indices and texture retention.
- `check_scene_switch.py LANE CXI` qualifies the base two-bank run.
  `integrated_cold_select.py LANE LEVEL STOCK_CONTINUE` qualifies separate
  cold entries. `beach_cold_live_layers.py` performs the longer analog route
  with native captures; keep all owner data and emulator output private.
- The thermal/performance effect of retaining two banks is unknown on
  New 3DS. Do not ship before evaluating the memory budget there.

## Original transition still missing

The baseline deliberately skips load-boundary template construction
because its compiled quoted pairs were invalid on ARMv6. Native traces
also show the original active Village, resident but undisplayed Beach,
and an empty list even after an ordinary crossing. The QA position seed
and unsuccessful direct constructor test are not included here.
`export_typed_level_boundaries.py` converts the original local template
source into explicit commands, points and named parameters without storing
original static pointers. The original list yields 168 rows in native source
order, including two reversed authored height intervals, which stay intact.
The exporter is not yet a native runtime importer or handoff fix.
