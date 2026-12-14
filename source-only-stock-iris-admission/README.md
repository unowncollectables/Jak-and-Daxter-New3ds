# Restore the original Geyser Rock iris type

This source-only checkpoint does not contain the original game files, a
compiled build, or an installer. It appends the original door's type,
art-group definition and two overrides to the existing combined source.
The original parent still handles the charge query, animation, collision
and task status. The build does not move Jak or force an actor to spawn.

A real Azahar run reached the entrance with Blue Eco still active. Its
visible original entity had fallen back to a debug viewer, not the real
`tra-iris-door` process. The original type was missing from the native
compiled table; the parent `eco-door` was already present.

## Build from local inputs

- Use the pinned OpenGOAL project and the existing append-only GOAL
  compiler. Extract the four original forms with
  `stage-original-training-iris.py --extract <training-obs.gc> --out <forms.gc>`.
  It refuses a changed original input.
- Use the existing authoring corpus as front-end context only. Keep the
  cumulative build's ordered symbol seed and set the aligned appendix
  base to its real static image end. On this exact base that is
  `0xf4bb0`.
- Compile the extracted forms to `iris-appendix.s` and `iris-appendix.h`.
  Run `stage-original-training-iris.py --base <cumulative build folder>
  --appendix <generated folder> --merge prepare-appendix-boundary.py
  --out <fresh build folder>`. The new tree is physically separate so edits cannot affect
  the prior build. Use the existing assembly legalizer on
  `iris-distinct.s` only, with its output named
  `source/goalc_training_iris_appendix.s` in that fresh folder.
- Link with the same toolchain and `make NO_SMDH=1`. The existing local
  iris mesh, textures, and animation stay separate from source.

The checked appendix preserves existing symbol order and adds only the
original door type, two symbols, three functions (including its
initialization), 104 bytes of static data and three fixups. The exact
candidate builds. Its end-to-end door, portal, and handheld tests are
not yet signed off.
