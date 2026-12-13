# Rebuild the original opening clips after a reset

This is a local owner-provided data recipe. It ships no game data,
native executable or replay. Start with the prior cumulative source
and compatible prior private camera tables and actor rigs.

1. Use pinned OpenGOAL 0.3.6 folder extraction on the original Misty
   and Intro containers with the original common/kernel/game groups.
   Keep the resulting Misty and Intro GLBs, misty-vis-alpha textures,
   and all proprietary inputs inside the private staging area.
2. Use the helper here to make a new private envelope from local
   SIHISB, SIHISC, SAISA, SAISD1, SAISD2 and SAISE STRs. Present
   its RECLIP.DGO as DGO/RECLIP.DGO to the same private project
   extractor. Override inputs_file to the generated config,
   obj_file_name_map_file to empty, and disassemble_data true.
   Do not extract levels, apply game patches, dump output or run
   code decompilation during this annotations-only pass. Expect 105
   separate original *-ag.asm chunks.
3. Run the existing port-original-opening-cast.py and
   port-original-sage-opening-cast.py against those annotations
   and the original extracted models. Recovered 165 B/C pose files
   plus five original mesh/atlas pairs, and 220 original D1/D2/E
   pose files plus the original fishing-boat mesh/atlas. The
   compatible prior Assistant rig can supply the unchanged basis.
4. For Sage A use the same independent original animation verifier
   with SCENE set to sage-intro-sequence-a, the artist master
   sage, and existing compatible sage-intro-a-chunk0.j3da for
   its inverse-bind data. Emit all 22 original per-chunk animations
   with their existing clip name. The actual cumulative loader
   expects **sage-live-a-0.j3da through sage-live-a-21.j3da** as
   its on-disk names, not the earlier diagnostic names.
5. pack-original-misty-cinema.py accepts the two current original
   J3CA camera files, with --radius 48 for B and --radius 38
   for C. The exact native sky wrapper takes the eight original
   Misty sky snapshots and original cloud texture using --clouds.
6. At artist frame 2536 the authored C camera is northeast of the
   actual playable Village and looking toward the original Intro
   shoreline. Use pack_village_sector.py on intro-background.glb
   selecting intro-tfrag-normal intro-tie-0 intro-shrub-0,
   --x -72 99 --y -16 39 --z 702 866 --texture-cap 64.
   Pass this original shoreline sector, the original C camera,
   the recovered C Misty pack, and the exact original shared sea
   to pack-original-c-closing-map.py. The old tool labels its
   second input "Village1"; the first 622 visible ocean faces and
   the 37,542 authentic Intro coastline faces are unchanged.
   The resulting private closing pack SHA-256 is
   2d6553d9efa2545b22bcaf476d314fba1bc665be2a309ec21d49323d51bd8dc3.

The envelope replay matched exactly, and the asset conversions and
bounds checks completed. Fresh title-to-Training playback on the
cumulative New 3DS target still needs a completed reproduction.
A standard New Game may create a fresh native bank in the disposable
VM; verify it is not reading a user-provided or prefilled save.
