The original full Village backdrop can now be regenerated privately from six
exact local original containers with the official OpenGOAL 0.3.6 Linux
release, SHA-256 580005f837ecb151c26bb42af5281150721eae45e92206cbab5fb13dbd83e6e4.
Use village-sector/stage_original_village.py with the exact original data ZIP
and a new folder. Copy its generated open-goal-inputs.json into a private copy
of the official tooling under decompiler/config/jak1/ntsc_v1. Use the extractor
in folder and decompile mode (-f -d), point --proj-path at its private data
folder, set inputs_file to that generated relative config, set levels_extract,
rip_levels and optionally rip_collision true, and disable apply_patches,
dump_objs, disassemble_code, disassemble_data, decompile_code, process_game_text,
process_game_count, rip_streamed_audio, process_art_groups and
process_part_group_table. This input set does not require a full disc image.
The proved GLB is levels/village1/village1-background.glb. Do not redistribute
it, FR3, OBJ, source game containers, or derived textures/geometry.

The private first traversal sector uses original TFrag and static TIE only:
pack_village_sector.py GLB OUT --x -161 -83 --z 153 232 --y 17 76 --roots
tfrag-normal tfrag-dirt tie-0 tie-1 --texture-cap 128. check_sector.py
independently verifies the exact preview loader limits. It accepts only RGBA8
format 4, one bounded chunk, native Morton-tiled ABGR with original doubled
PS2 alpha, and the original U/V texture clamp bits. The raw converter passes
an asset-free fixture. Earlier different pixel format previews were rejected
by the loader and are not candidates. The candidate uses 37,732 original
triangles, 58 texture images and 91 draw groups; three color channels were
verified against matching original art in the old preview. Native play and
render for this wider sector are being verified separately, not inferred from
the offline gate. Collision, NPCs and translucent effects are separate work.

The native preview now passes original portal entry and draws the fuller hut
with native Jak and Daxter in Azahar. Five normal-input interior endpoints
agree with the original exported collision floor to within a millimeter, and
a sixth near a stepped boundary is within 7 cm. The floor comparator is
read-only, checks original collision OBJ triangles at recorded positions, and
does not replace simulation collision. This verifies neither full Village
traversal nor physical hardware.

A subsequent ordinary Azahar run passed the original western doorway onto
the outside balcony. Native ground agreed with the exported mesh at the
doorway (<1 mm) and on the later deck sample (~3 cm). The top screen was
entirely black farther along even with native movement and the bottom still
active. The read-only top-screen sampler helps separate that camera/render
problem from original collision and gameplay; outdoors does not yet mean
full Village coverage or hardware qualification.

The coherent v3 camera candidate corrects the over-100-m camera guard when a
valid native Sandover view reaches it: keep the original view direction, but
place the actual eye 18 m from Jak's real target. Training and broken vectors
retain the old rejection. Preserve the underlying gameplay state. The exact
registered VFP case, compact original actor selector and original decoder
handling have independent offline fixtures and fit together in one image.

An ordinary Azahar run crossed the same balcony, moved past the prior
black-screen segment, and retained original visible geometry while stopped
and while returning. Both original characters and native Village score
recovery were present. This does not mean the original sky, other Village
areas, continuous music, or physical hardware have been qualified.

The original fixed dawn roof rendered behind the wider balcony and did not
change the stock crossing or camera fix. Its texture is an exact RGB match to
the original Village snapshot zero. This is only the original dawn backdrop
in a small test region, not the dynamic sky, cloud layers, or the ocean lower
horizon. The recipe expects locally supplied data and ships none.

The fixed-dawn sector can also draw the shared original Village1/Beach sea
mesh at its authored sea level. Merge locally with
`merge_village_original_ocean.py SECTOR ORIGINAL_OCEAN OUTPUT --neutral-material`
and check the output with `check_sector.py`. The validated version appends
one unit-white material and uses the original ocean's vertex colors. A plain
untextured first pass made other materials go flat in Azahar; keep it only
as a comparison, not the default visual candidate.

The exact static-ocean candidate retained the original textured hut,
balcony, and fixed dawn sky through doorway crossing, five forward probes,
idle and return. The world and gameplay were not repositioned. This is
emulator-only; the added mesh does not implement waves, reflections, water
simulation or swimming. No ocean assets are included in this checkpoint.

The optional `run_sandover_sage_probe.py LANE` works against the private
emulator FIFO after a cold load of a disposable native bank with the four
Training rewards and all seven Scout Flies. It sends normal controls to
reach the stock gate, then reports the native approach distance and samples
the talk point before and after the original interact button. A normal
Azahar run reached the correct hut floor within 1.76 m of Sage's original
position. No Sage model, talk prompt, or cinematic request was verified
there. A clean runner exit means the probe finished, not that the NPC works.
This checkpoint does not contain a save, retail files, or rendered frames.
