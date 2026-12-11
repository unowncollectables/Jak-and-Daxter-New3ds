# Sequence E animation reader checkpoint

This is the unchanged original Sage introduction at Sandover (stream index 14), not a substitute from the earlier D2 scene. The owner-supplied NTSC-U SAISE.STR is not included. The inspector checks the complete input hash and all 13 sector-derived object bounds before interpretation.

Generate linked data annotations from the owner's own stream and the existing OpenGOAL extractor. Wrap each full sector slice unchanged as a standard DGO V2 object with its original Sequence E name, without the linker's added `-ag` suffix in the DGO header. Include all 13 file names in the object mapping, using the original name with `-ag` suffix, the new private DGO name as the container and the correct Jak 1 game version. Run with the custom inputs selecting only that DGO; set `disassemble_data` true and disable source decompilation, texture and level output, and ordinary art groups. OpenGOAL will produce one annotated .asm per authored chunk. The ordinary art-group exporter bails out for these animation-only objects; the data annotations do not.

Run `python3 inspect_sage_animation.py /private/SAISE.STR /private/asm /private/report.json`. Its raw-vs-linked check independently reconciles offsets, string types, relocation labels, and numerical literals against the original stream. It then decodes and consumes the original fixed and per-frame streams exactly (allowing only final quadword padding in the 16-bit stream). As well as actual transforms, it reads the original per-chunk artist origin and animation step. This is not a mesh or texture extractor.

Optionally supply `--rigs /private/known-compatible-rigs --out /private/clips` with one exact stock skeletal J3DA named after each actor. The inspector refuses to combine rigs unless their full ordered joint names match. Stock Sage, Jak/eichar and Daxter/sidekick skeletal tables all passed, giving 39 compatible original skeletal chunks. Fisherman's boat was structurally decoded too, but is not exported without its own verified rig. Facial controls and eye channels are detected, not emitted. All export bytes remain private.

For the author-only re-read, use the existing project `phase1/artgroup/validate_hero_anim.py` on PYTHONPATH. Run `python3 test_scene_e_export.py /private/clips /private/report.json --sage-model /private/sage-intro.j3dm`. The test verifies the full 30 fps artist timeline from 0 to 1530, repeated endpoint continuity, and actual stock Sage skin movement with the private model supplied. This does not imply runtime actor drawing is implemented.

## Render integration lead

At the current V3 baseline, the visible native Sandover scene calls a helper at 0x4b10c4 that is **only** the human Daxter table for stock B/C, not a general actor renderer. Its four stock entries are scene 2 or 3; the helper never returns this cast for scene 6. Early D2 model code at 0x4ad9e8 and 0x4adc8c is a separate path and must not be made to play D2 data on this scene. Reuse only its generic J3DM/J3DA loading and native skinning machinery, adding a scoped case for the true Sequence E artist clock. Preserve normal gameplay, the current V3 Field Journal, original Sage camera, and the stock APT path.

Original game script `levels/village1/sage.gc` selects the Beach backdrop at artist frame 937 and removes it at 1313. Use this timeline rather than inferring a blend from screenshots. Scene E currently draws the Sandover hut but still does not draw the cast or restore the full later beach visual. No hardware or test package was made.

Only authored scripts and this note are safe to add to Git. Do not check in linked disassembly, original STR, decoded output, visuals, retail data, test saves, or executables.

`test_scene_e_anchor.py` cross-checks real camera observations against the original authored Sage E skeleton's camera and cameraB joints. Pass the actor's original world translation from the private village entity dump. Both channels and the original Beach interval are verified: the cutscene uses a common stage origin added to the model's authored transforms, not an arbitrary scale, rotation or replacement pose.
