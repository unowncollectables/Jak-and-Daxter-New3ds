# Exact original Geyser Rock effect inputs

This is a source-only checkpoint. It does not include the original files or
enable the effects renderer. The complete Training BSP has 20 particle
placements across nine groups. Original particle definitions for those groups
reference nine textures from GAME.CGO tpage-2 ("effects").

Extract your own GAME.CGO with the OpenGOAL v0.3.6 Jak 1 extractor. Set
`process_tpages: true` and `save_texture_pngs: true` in a private project.
Use the generated `textures/effects` folder as pack input. The audit reads the
extractor's Training actor JSON, stock `training-part.gc`, and the official
North American texture-ID table. The pack is generated on the owner's system.

```sh
python3 audit-original-geyser-emitter-sources.py training-actors.json training-part.gc tex-info.min.json
python3 pack-original-geyser-effect-textures.py path/to/textures/effects geyser-original-effects.j3fx
```

The nine decoded RGBA digests and native dimensions must match. Output
contains byte-exact original straight RGBA, including raw PS2 alpha; the
original GS drawing equations must be handled by the renderer, not baked in.
The exact verified local bundle is 86,168 bytes (SHA-256
`85f0e54078d93d6fe5e880aeedcc4bb0a18b8a34344839877eaa384aa12fba4a`).
The validator rejected truncation, added data, a changed entry ID and mutated
pixels. Do not put the generated J3FX file in Git or distribute it.

The live Azahar particle-state test and rendering comparison against the
original are separate requirements. Neither is satisfied by this asset audit.
