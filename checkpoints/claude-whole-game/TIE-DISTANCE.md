# Scenery detail by distance (ties): what it needs

Status: planned, nothing written yet (Dec 29). Not in run 18.

## Why
On the PS2 the game draws each piece of placed scenery (a tie instance: rocks, huts, trees, fences) with one
of its prototype's four models, picked by the distance from the camera, and leaves it out past the farthest
one. geom 0 goes through `tie-near` close to the camera, geoms 1 to 3 through `tie` (see the game's own
`collect-stats` for `drawable-tree-instance-tie`). OpenGOAL's PC version draws every instance with its most
detailed model at every distance (`lod-force-tie 0` in its settings), and the port follows it, so far
scenery costs the 3DS's GPU the same as near scenery. The 3DS's GPU time is most of each frame (64951 on the
console: 59.79 of 86.89 ms), so this is the one change on the GPU side that is both the game's own behaviour
and large. How large is not known until it is counted (step 5).

## What the level files lack
The converter starts from OpenGOAL's `.fr3` files (tools/bg3). They hold all four tie geoms, but not what the
rule needs:
- each draw's groups name the BVH node of the instance's **parent**, not the instance:
  `extract_tie.cpp` replaces `vis_idx_in_pc_bvh` with `instance_parents[...]` before writing, and then merges
  groups of the same prototype under one parent, so the instances can no longer be told apart;
- the instance's bounding sphere is not written (leaf nodes have no `VisNode`);
- the prototype's `dists` (read by `BspHeader.cpp`, prototype-bucket-tie) are not written.

## The work
1. **Extractor patch** (tools/opengoal, against the pinned jak-project commit, OpenGOAL's own tool code only):
   for each tie tree and geom, write a side file next to the `.fr3`: per prototype its `dists`; per draw
   group the instance id, its bounding sphere and its prototype; groups not merged across instances.
2. **The rule**: read from the game's own instance-drawing code, `draw-inline-array-instance-tie`. OpenGOAL
   keeps it as an instruction-by-instruction translation (`game/mips2c/jak1_functions/tie_methods.cpp`) that
   its PC version never calls, so it can be read without his disc. Only the rule, in the port's own words and
   code, goes in the repo, never the game's code.
3. **Converter** (fr3_to_bg3.cpp): keep all four geoms; index runs per instance and geom; a new `.bg3`
   version, so old files are refused plainly.
4. **Runtime** (bg3_runtime.c, native-bg3.inc): per visible instance, pick its geom by the rule, or none;
   join the picked runs of one texture into one draw, so the draw count does not grow with the instances.
   Behind a switch until a run shows the same picture near the camera.
5. **Count first**: log tie triangles drawn per level with the rule worked out and not applied, against what
   is drawn now. That says the gain before anything changes the picture.

## What his PC must remake
- the level extractor (deleted with the Dec 25 disk clean-up): download the pinned jak-project again, apply
  the patch, build;
- extract every level again from his disc image (writes the `.fr3` files and the side files);
- every `.bg3` file (tools/bg3/make-bg3.sh), copied to `sdmc:/jak3ds/bg3/` on the card;
- nothing else on the card changes.
