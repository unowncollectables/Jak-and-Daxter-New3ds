# Same source build: native Sandover view and the Field Journal

The new viewport reuses the port's existing 3DS geometry path but selects its
private J3DL from the active, originally owned GOAL level. It takes the eye and
forward vectors from the live original math camera. The existing title/engine
frame renderer still handles every frame where the level is not valid. No
position writes, scripted camera path, save mutation, forced area or test warp.
The artwork in the journal is the already approved authored Precursor art, not
a new skin. Its native level label and three totals are read directly from the
stock game-info. START no longer exits the software harness; HOME/APT is
unmodified and has not been verified on a physical 3DS by this test.

The existing publicly reproducible journal art recipe can produce
`journal_art.raw` without any original game data. It is 355970 bytes.
Use `enable-source-world-and-journal.py <v94 source dir> <journal_art.raw>`
to wire it into the combined source; the graphics and source build remain
owner-only and use the builder's existing privately obtained original assets.
No file here contains retail models, original textures, saves or binaries.

Evidence in Azahar: loaded the same disposable Sandover bank normally, rendered
57139 source mesh vertices with 62 matching tiled original textures and 127
draw groups. The lower screen displayed Sandover Village and live totals of
4 Power Cells, 0 Precursor Orbs, and 7 Scout Flies. The candidate was visibly
still missing the two gameplay hero rigs. Camera framing and full native jump
height, layer/actor/cutscene restoration, end-to-end zone handoff, and real
hardware remain open. This source checkpoint is not a user test release.
