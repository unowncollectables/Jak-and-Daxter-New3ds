# Original Misty Island opening inputs

This is a preparation and verification tool checkpoint for the unified
New 3DS port. No original or generated game files are bundled, and this
is not a playable build. Earlier original engine B/C admission and Geyser
Rock continue unchanged.

Use only local originals for the following inputs:
* NTSC-U Jak original Misty and Intro OpenGOAL level export, from original
  MIS.DGO / INT.DGO with the common, kernel, and game groups.
* Original SIHISB.STR / SIHISC.STR (11 / 22 chunks), exact original linked
  data annotation per part, the private original J3CA camera tables, and
  already extracted original Jak/Daxter J3DA rigs. The DGO envelopes used
  by the extractor preserve raw STR objects and names exactly.
* `pack_village_sector.py` is in the earlier source-authored-geyser-background
  step. The camera test also uses the repository's `validate_hero_anim.py`
  and `build_workshop_camera.py`; add their source directories to PYTHONPATH.

`port-original-opening-cast.py game_dir annotations_dir model_export_dir
private_output_dir` emits original skinned meshes, texture sidecars,
and exact pose pieces. Five matched cast members were recovered in each
movie (165 total actor pieces). Original bone names, inverse binds,
joint indices, and weights were reconciled with the existing runtime
format. The Daxter human palette cross-check matched all 2,636 unique
positions and UVs in the prior model; GLB local joint numbers convert
to the native one-based palette. The texture sidecars carry base
materials only; face, eye, env-map and original particle effects are
separate work.

`pack-original-misty-cinema.py original_misty_background.glb private_b_c.j3dl`
kept 666,197 authentic original triangles, 63 spatial chunks, and 69
source images in the selected Misty scenery. Because C eventually cuts
outside those scene bounds, that final camera cue needs its actual
original backdrop rather than extending or substituting this pack.

`verify-source-opening-bc-camera.py private_camera_dir private_actor_dir`
validated both original channels across each source animation: 66
samples in B and 132 in C. Maximum difference was 0.06 mm in eye
position and 0.00000006 radians in the corrected projection, without
changing original shot framing or position. The historical camera
pack used a display projection factor two-thirds of the unified
runtime; the camera's tangent is corrected by 1.5 for that data.

These are original input/host checks, not an Azahar playback result
or a physical New 3DS test. C's original target clone still needs
runtime verification in the unified branch.

## Source renderer check

`enable-original-misty-presentation.py` overlays the rolled-up v123
game loop and source STR adapter. Put the generated main/STR adapter
and the two appended native includes beside the existing source. The
adapter binds the original logical voice stream start and its real
original time to the correct five private rigs and authored poses,
chooses the original camera eye, channels, FOV and orientation, and
uses conservative homogeneous clip bounds for the original world
chunks. This hook does not start or seek a video or spawn an actor.

The 29 MB whole-island draw shell exceeded the tested GPU allocation.
The source packer can use `--camera sihis-b-camera.j3ca --radius 48`:
an 11,073,508-byte private result retained all original Misty TFrag,
the authored camera-area TIE and shrubs, and 55 original images. Stage
it as `misty-intro-bc.j3dl` only in the private diagnostic asset set.
Actual v124 fresh-title Azahar playback showed original B characters,
sets, authored cameras and stock dialogue. Scene framing, effects and
the next scene transition are not complete; C's final original scene
has not been qualified, and the full first area is not a release.

## Native B reaches its original ending

`enable-original-cinematic-player-post.py` adds the original
no-move cinematic post path for the native player process during
the original opening stream, and leaves the actual level commands
to the original movie. It neither moves the player nor starts a
movie. The exact v126 Azahar fresh-title test rendered all eleven
original B parts and ended B's original voice stream without
restarting A. C was not yet playable: the original C entity still
pointed to a dead released process after the native B exit. Normal
first-area completion and handheld validation remain open.

## Original sky and remaining original Sage inputs

Misty uses eight unique original 32×32 images on page 520 of MIS.DGO.
Run `pack-misty-native-sky.py` with the authenticated extracted sky
directory and stage the format-1 output as `misty-native-opening-sky.j3sk`.
The source sky overlay uses the original camera orientation and
the game's own current mood weights, or evaluates the exact native
mood interpolation table with the original clock if display-mode
updates have not populated those weights. The exact v130 Azahar
run showed the original 23:34 Misty sky; the first weights were
226/255 on snapshot 6 and 29/255 on snapshot 7. The missing
cloud, reflection, and cinematic light/particle stages are not
claimed by this test.

`port-original-sage-opening-cast.py` prepares all original D1, D2
and E skeletal files. Input linked original artifacts consist
of 17, 20 and 13 source animation chunks, respectively. All
220 original pose pieces matched their original cast rigs and
the original skinned fisherman's boat was also recovered.
Both cameras were cross-checked against the original pose
tracks at 300 samples across D1, D2 and E (eye positions within
0.016 mm; stock lens scale unchanged). Those later clips are
prepared; they are not yet part of a validated title-to-Geyser run.

### Original B-to-C sequence handoff

After enable-original-cinematic-player-post.py, place
native-source-opening-c-release.inc and gk-source-opening-c-release.s
in the native source directory and transform main.c using
enable-original-sequence-c-handoff.py. The native dispatch temporarily
repairs one stale released process link only when the original Misty intro
actor requests the exact C entity. It does not send an event, spawn C
independently, alter a save, or skip original scenes.

A fresh New Game in Azahar played B to its original stop, then played C
with original dialogue, actors, geometry, and camera alignment through
the recorded sample window. The final shore camera and the later Sage
scenes still require separate validation within the same boot. This is
not a physical 3DS proof or a test package.

### Closing shoreline camera and Sage update

The original C camera at artist frame 2536 is on the Village coast and looks
across the shared ocean at Misty. The private asset recipe
pack-original-c-closing-map.py selects exact original triangles from both
levels and the existing original ocean model, preserving each selected
vertex, UV, index order, and material. The closing shot rendered from the
original cue in Azahar. The ocean is still static and the original
cutscene effect layers are not complete.

The original Village intro reset directly requests Sage. Reinstating its
stock admission reaches Sage's normal idle update, which exposed an ARM
translation error in the shared random number function. The generated
multiply saved two registers without restoring them and lost the original
seed pointer. repair-original-rand-uint31-arm.py is narrowly guarded to
replace that generated routine. Its fixture checks the assembled
instructions, the original arithmetic for 100,006 seeds, and 65,536
consecutive authored draws. The whole-boot run of this repair is not yet
qualified; the checkpoint supplies no media, binaries, or test package.

### Original eye tracks and complete opening evidence

The original Misty B and C eye tracks are now seen in Azahar on their
correct material slots. pack-original-misty-eyes.py uses original MERC
texture IDs, original BSP remapped lids and original authored track bytes.
It needs the existing eye tile baker and STR annotation inspector.
native-original-misty-eyes.inc adds only the two original eye draw materials
per known actor. The example camera wrapper matches the additive Sage
presentation candidate. It has no retail textures in source control.

A fresh v136 worked through the original D1 and D2 Sage streams, with
both dialogues reaching their normal original stop. Some interior views
still clip. The original Beach cutaway in D2 and the separate E scene
are not qualified.

The separate cold-boot Training blocker is the exact original type budget:
the compiled native manifest has 572 types. Native room for 620 objects
leaves 48 entries, all already in use before the opening completes.
Authenticated DGO link tables need 55 runtime types through Training.
The retail Training stage needs 8,828 type fixups; the affected Azahar
boot only linked 5,617 and entered a load retry. The source repair reassigns
unused room in the existing EE memory region, keeps type base/stride and
the symbol pointer table fixed, and checks every adjacent arena at build
time. This change still needs its fresh replay; no test installer is
published here.
