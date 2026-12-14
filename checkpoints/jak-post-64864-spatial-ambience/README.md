# Spatial loop updates after Build 64864 (source only)

The verified compact Build 64864 Azahar logs already show the two original
training-amb and three warpgate-loop tones launching. This change is about
following their positions and levels **after** launch, not adding samples,
starting music, or changing the frozen test package.

The baseline unconditionally skipped original Jak 1 SET_PARAM commands (7).
The pinned OpenGOAL source, commit
`acf0c39262c03b9df5f4e2b7ff377c593cd2ae88`, documents the RPC and uses it for
authored water sources, moving sound emitters and ambient volume:
- `game/overlord/common/srpc.h` and `ssound.h`: payload starts after the
  sound ID (packet offset 8), unlike PLAY.
- `game/overlord/jak1/srpc.cpp`: position flag 0x20, immediate volume flag
  0x01 without AUTO bit 0x10.
- `goal_src/jak1/engine/sound/gsound.gc`: ambient `update-trans!` and
  `update-vol!`; `goal_src/jak1/engine/common-obs/water-anim.gc` calls the
  position update while the native water actor moves.

Apply `spatial-ambient.patch` at a separately staged candidate root, where
`source/` contains the frozen C files; do not apply to the frozen test tree.
The change retains source parameters per active voice, updates only the
masked values, refreshes existing loops when the listener moves, and changes
mixer gain/pan rather than resetting the audio sample. It requires no new
assets, save change, code-generation step, or API.

Host test: `bash run-test.sh /path/to/patched/candidate/source`. It writes
only a temporary synthetic SBK (no PS2 data), feeds stock-layout opcodes
through the actual runtime player and pump, and mocks libctru NDSP and CSND.
The patched source passes on both mocks under ASan/UBSan. The same test on
unmodified Build 64864 fails at emitter-position pan, as expected. In addition
to direction change it checks independent gain/position masks, multiple tones
with one ID, unknown IDs, ignoring unsupported scheduled ramps, listener-only
attenuation to silence and back without restarting, repeated stationary
listener updates, and pause/continue/stop. No Azahar or hardware test of this
patch has run. The original cinematic ring, background score, pitch changes,
automation, and fallback spatial formula are not changed here.

Next emulator test on a separately staged successor: approach Geyser Rock's
portal, walk across it then away, verify both banks remain usable and no
extra backend launches occur; then exercise a moving water emitter on the
same baseline. Retest Fresh / cold Sandover before accepting it into a
deliverable.
