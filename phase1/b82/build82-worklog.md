# Build 82 worklog — object logins

## B81 hardware result
- First pixels from the game on the top screen (the HUD line as a bar).
- play loaded all of ART.CGO (20 pages + art groups relocated), returned 0,
  live loop ran. At frame 120 `liveLoadFont` reset the level arena and
  re-read GAME.CGO (328 objs) over it; the crash came right after.
- Crash dump: prefetch abort, pc=0xaf6fcc0 = EE base + 0x2e08cc0 (arena),
  lr=0x2e6e94 in `gkfn_display_loop`: the `blx` through the symbol
  `depth-cue`. GAME.CGO's `depth-cue` code object (V3, MIPS) had logged in
  to that symbol, replacing the ARM function.

## Fixes
1. `gklite_dgo.c`: V3 code objects never write their name symbol (the PS2
   kernel doesn't either; checked against OpenGOAL klink/kdgo).
2. `gklite_dgo.c`: a data object only takes its name symbol when the symbol
   is new or empty. GAME.CGO/ART.CGO art groups are named money, crate,
   buzzer, fuel-cell... (game types).
3. `main.c` `liveLoadFont`: no arena reset and no GAME.CGO reload. The font
   page (#x4fe = tpage-1278) is in ART.CGO, which the game's play already
   loaded; only `setup-font-texture!` runs (skipped if the game set
   `*font-texture*` itself).

## Gate
- `mk_synth_dgo.py --b82` -> B82SYNTH.DGO (no disc data): the B78 object, a V3
  object named `depth-cue`, and a data object named `vector-dot`. Loaded after
  play, before the 60 dispatcher frames (display-loop calls depth-cue).
- With B81's gklite_dgo.c the gate reproduces the hardware crash (qemu
  SIGSEGV right after DISPATCH frame=0). With B82: ALL-PASS
  (`qemu-hostgate-b82.out`); boot-order gate fails=0.
- devkitARM device build compiles.
