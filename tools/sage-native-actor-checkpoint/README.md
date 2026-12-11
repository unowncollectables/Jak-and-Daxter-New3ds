# Native Sage actor, Sequence E private emulator bridge

Sage now renders in his original Sandover hut in the original cutscene
with his original skeletal animation. The cast adapter runs only in scene
slot 6, alongside the original textured environment and voice. The authored
camera moves and original playback/portal/controls remain intact. It changes
neither the bottom-screen journal nor any input, game state, or save format.
This first in-game bridge draws only Sage. Eye/blend-shape anims, the other
cast members, and the original Beach scenery route remain separate work.

The official linked-data approach and private compatible bone export are
described in the companion `sage-cast-animation-checkpoint`. Use the exact
V3 runtime named in the patcher. Keep all of the supplied private retail
assets and resulting screenshots/outputs out of Git. This is a test tool,
not a hardware release.

1. Build the exact fragments with `bash build_sage_e.sh /path/to/arm-none-eabi`.
2. Run `python3 test_sage_bridge_arm.py .` with Unicorn for the ROM-free ARM
   positives and controls. The test checks normal stock draw arguments/results,
   animation alias and seek times, and material/clip failure modes.
3. Run `python3 make_scene_e_actor.py <exact V3 CXI> . <private test CXI>`.
   The original code and journal are protected by an inverse byte check.
4. Run only privately with the locally owned original Sage mesh/material
   files plus the 13 verified, locally generated original E skeletal clips.
   The in-game proof used the cold, genuinely earned fixture and its original
   portal, not a forced title jump.

Native scope: Azahar exercised all thirteen original streamed cutscene assets
and verified the full Sage skeletal clip path, visible authored poses, and
native movement after the scene. A 460-frame START hold did not quit. One
recoverable audio buffer underrun was logged during the scene. Physical
New 3DS behavior, voice timing under hardware I/O and face animation were not
verified. This private bridge retains its actor arena for the process; a
conventional production source integration should manage the allocation and
clip lifetime with the scene resource lifecycle. No assembly output, backup
saves, screenshots, or game data belong in the source tree.
