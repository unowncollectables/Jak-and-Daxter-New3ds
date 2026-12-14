# Rebuild the checked original Jak and Daxter locomotion bundles

This is one local conversion step for the New 3DS port. It reads the
two original joint groups and the original walk, run, standing and
jump-loop tracks from the owner's matching `GAME.CGO`. It compares
independent linked annotations to exact raw object data and uses the
original extracted hero skeletons, then checks each finished output
against the local builder manifest.

## Original inputs and command

Use the pinned OpenGOAL extractor with the matching local ISO. For the
annotations-only pass, point its input config to `DGO/GAME.CGO`,
restrict `allowed_objects` to `eichar-ag` and `sidekick-ag`, turn on
`disassemble_data`, and turn off code decompilation, patches, level/texture
extraction and raw object dumps. Keep the annotated assembly and original
CGO in private local storage. The matching GLBs come from the original
`levels/common` output; no previously converted J3DA is an input.

```text
python rebuild-jak-hero-motion.py LOCAL_GAME_CGO ANNOTATION_DIRECTORY LOCAL_COMMON_GLBS SOURCE_CHECKPOINT PRIVATE_ASSET_INDEX NEW_OUTPUT --index-sha256 EXPECTED_INDEX_HASH --check-only
```

Use the existing source checkpoint with the original rig readers. Run
with Python assertions enabled and NumPy/Pillow installed. Omit
`--check-only` to write both matched outputs to a new local folder.

Both outputs match the integrated build's bytes, 203,131 bytes for Jak
and 120,135 for Daxter. This raises repeatable local conversion coverage
to 828 of 884. It is packaging work, not a new runtime change or
evidence of handheld performance. No original assets are included.
