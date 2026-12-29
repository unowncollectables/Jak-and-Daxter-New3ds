# Scenery detail by distance (ties)

Status (Dec 29): written and host-tested on branch `claude/jak-tie-distance`; nothing of it has run in the emulator
or on a console, and it needs every level file made again (below). Not in run 18. Old level files (BG3 version 10)
still load and draw exactly as before.

## Why
On the PS2 each piece of placed scenery (a tie instance: rocks, huts, trees, fences) is drawn with one of its
prototype's four models, picked every frame by the game's `draw-inline-array-instance-tie`. OpenGOAL's PC version
draws model 0, the most detailed, everywhere (`lod-force-tie 0`), and the port followed it, so far scenery cost the
3DS's GPU as much as near scenery. The GPU was most of each frame on the console (64951: 59.79 of 86.89 ms).

## The game's rule, in the port's words (`bg3_tie_geom`, tools/bg3/bg3_runtime.c)
Read from OpenGOAL's instruction-by-instruction translation of the game's function
(`game/mips2c/jak1_functions/tie_methods.cpp`, which its PC version never calls). With `d` the near edge of the
instance's sphere along the camera's view axis (its centre through `*math-camera*` camera-rot, z, less the radius):
- a prototype with flag 1 is not drawn;
- a shiny prototype (flag 2) whose shine has not faded out, `(envmap-fade-far + radius - distance to the centre) *
  envmap-rfade` of 1 or more (clamped at 128), goes to generic: model 3 past far-plane, 2 past mid-plane, else 1;
- otherwise model 0 (drawn by tie-near) when `d` is nearer than `*instance-tie-work*` hmge-d z (32 times the camera's
  near distance) or the sphere is not wholly inside the four guard planes (the view's sides widened four times);
- else model 3 when `d` is past far-plane, 2 past mid-plane, else 1.

Each instance is also tested against the view and against its own bit in the level's visibility string, as the game
tests each instance. The camera values are read each frame from the game's own memory, as its camera code
(`cam-update.gc`) leaves them; if they cannot be read the log says so once and every instance takes model 0.

## What changed
- `tools/bg3/tie-lod.patch`: the port's one change to OpenGOAL's extractor. Beside each `.fr3` it writes a `.tlod`:
  per tie tree and model, the prototypes' flags and distances (and it reads the two envmap fade values the extractor
  skipped), the instances' ids, prototypes and spheres, and each draw's groups with the instance they belong to (the
  `.fr3` moves them to the instance's parent node and merges them, which loses that). `make-bg3.sh` applies it. The
  patched extractor builds at the pinned commit.
- `fr3_to_bg3`: with a `.tlod` beside the `.fr3` (it finds it by itself; `--no-tlod` leaves it out) it keeps all four
  models of every static tie, each group naming its instance, and one table of instances and prototypes per tie
  tree. It checks the `.tlod` against the `.fr3`: its groups moved to their parent nodes and merged as OpenGOAL merges
  them must be the `.fr3`'s own, exactly, or it stops. BG3 version 11.
- `native-bg3.inc`: each frame, per tie tree, the model of each instance in view (`bg3_tie_choose`), and each model's
  tree draws only its own instances (`bg3_group_on`). New log line every 120 frames:
  `BG3 <level> tie instances per frame by model: 0= 1= 2= 3= hidden=`.

## Tests (all on the host; no game data)
- `tools/bg3/tie_rule_test.sh`: `bg3_tie_geom` against the game's own function, compiled from the pinned checkout,
  on random cameras, guard planes, prototypes and spheres, and on whole numbers right at each edge: 49,446 instances,
  0 differ. Moving any of its comparisons by a hair (`>=` for `>`, the near test, the fade test) makes it fail.
- `fr3_to_bg3 --self-test`: a made-up level with four models: every triangle in its model's tree and in its
  instance's group, one shared table, each instance drawn once in its model; a `.tlod` that is not the `.fr3`'s is
  refused.
- `tools/speed/tie_lod_check.sh`: the game tree's `native-bg3.inc` with the real citro3d, for ARM, on Unicorn: a
  40-frame walk through 600 instances, with and without `JAK_BG3_FAST`, every triangle the GPU gets traced to its
  instance and model. Every instance in view is drawn whole in the model the rule gives it, by that model alone, and a
  hidden one not at all. In that made-up level it draws 4,946 triangles a frame against 18,856 with model 0
  everywhere, in 187 draws against 166; the real numbers depend on the game's own models.
- `tools/speed/ground_check.sh` (a level without models 1 to 3): the same GPU commands as before.

## What is not done
- Swaying scenery (wind ties, a few trees and plants) keeps model 0 everywhere, as now.
- The shine on shiny scenery is drawn at full strength; on the PS2 it fades with distance (the same fade value).
- How large the new level files get is not known without his disc: models 1 to 3 are added to every level, so each
  file grows by its scenery's three smaller models, and by their vertex colours (4 bytes a vertex). `budget.py`
  takes the new sizes into account, so neighbouring levels still fit together by giving their textures less room:
  more textures get compressed (a small look loss). A pair that would not fit even with every texture at its smallest
  is reported by `make-bg3.sh` (`DOES NOT FIT` or `not held together`), and such files must not be used until it is
  looked at. The `--report` lines (`tree geo=1..3 kind=tie-...`) give each model's triangles.

## What his PC must do for it (one run, when this branch is taken)
1. `tools/bg3/make-bg3.sh` again with his disc image: it downloads jak-project at the pinned commit (the extractor
   was deleted in the Dec 25 clean-up), applies `tie-lod.patch`, builds the extractor, extracts every level (`.fr3`
   and `.tlod`), and makes every `.bg3` (version 11). About 15 GB of work space, deleted afterwards.
2. Bring back: the `== texture bytes` list, every `fits` / `DOES NOT FIT` line, and for Sandover, the Beach and Jungle
   the `tree geo=` lines and `file_bytes=`.
3. Copy the new `bg3/*.bg3` to the card's `jak3ds/bg3/`. Nothing else on the card changes.
4. In the short check: the `BG3 <level> tie instances per frame by model` lines at Sandover, the Beach and Jungle,
   and pictures of far scenery: it must look as the PS2 draws it at a distance, with nothing missing or doubled.
