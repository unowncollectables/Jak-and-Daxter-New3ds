# Restore Beach actors without spawning debug viewers

Apply these three authored diffs after `source-only-native-beach-live-props`.
The existing trained contact path still sends and clears its original
touching list only in Training. The additional Beach actor update uses
the original level group, visibility, persistence and timing. Before
allocating a process, it verifies the active Beach actor/link and allows
only supported stock crate, Eco and Orb types. It suppresses the generic
debug viewer fallback only in this scope; there are no forced actors,
portal warps, changes to stock saves, or replacement art in the patch.

The previous test's raw controller fed the game, but the target stopped
reading it while the display clock continued. That test had 62–65 live
debug viewer threads after the switch, versus 18 in the earlier moving
baseline.

## Exact integrated emulator run

- ARM binary SHA-256: `99ce247acffe12370ba82fe4af9408cfb7cf3fbc8db6f99d37135511122b5b17`
- Cold stock title and Load Game of the disposable earned bank; stock
  Training warp opened and was used with ordinary controls.
- Continued from that exact executable through both Sandover bridges and
  across the real Sentinel Beach VIS boundary without a cheat warp.
- Verified active Beach rendering and both native hero eye bindings.
- Naturally instantiated crate/Blue Eco processes: `{14480: 17933028, 14465: 17914356}`.
- Live thread census after crossing: 18 debug viewers, 28 crates.
- After normal Circle Pad input in the active Beach owner, Jak moved
  **1.0795 m**, not zero.
- The first ordinary crate attack has not been signed off.

This is Azahar verification only. Not a distributable build or device
claim. No raw assets, executable, original game data, or save files.
