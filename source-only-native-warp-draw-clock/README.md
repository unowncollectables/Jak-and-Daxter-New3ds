# Drive the original warp-out clock from the native renderer

Apply submit-original-warp-clock.diff on top of the original warp switch
joint patch, and put native-source-warp-draw-clock.inc in source/.

The real Geyser Rock switch spawned its original warp actor. Normal controller
confirmation entered original target-warp-out and installed the stock effect
0x29. The engine's remaining draw timer stayed 31/31 across an additional
184 unpaused Azahar frames because the PS2 draw-bones call is not part of
the C3D rendering path.

The native renderer now services that existing clock once per successful
world draw. It verifies target, stock state, draw type, owner, and authored
effect; uses the live game pause predicate and event dispatcher; and emits
the original one-argument death-end event when the native clock expires.
It does not set the destination, set process state, or change the clock's
authored duration. The stock hidden flag is bit index 1 (mask 2), matching
the compiled event handler. An earlier candidate that selected the first
manifest dispatcher instead of the game's live replacement decremented
the clock but did not advance the warp.

Host smoke: cc -O2 -std=c11 -Wall -Wextra -Werror -fsanitize=undefined
test-warp-draw-clock.c -o test-warp-draw-clock; ./test-warp-draw-clock.
Checks typed owner, immutable paused/unrelated cases, allocation failure,
callback ABI, and the end event.

Exact linked Azahar candidate: 3fd4922b067f38213fd6b1d23218c4ef48f34fa9b31c401a8b5169f00f5b07c2.

Azahar: cold title and real Load Game with the copied legitimately earned
slot (4 Power Cells, 7 Scout Flies), ordinary approach, original plate and
gate, and two normal B presses. Stock teleport audio queued three original
grains. The authored timer hit 1, the real death-end callback returned
0x82, and the original gate advanced into Sandover. Sandover rendered
at frame 9540; ordinary Circle Pad input then moved Jak approximately
0.75 m at floor height 46.2461 m. Emulator and route exited cleanly.
No test warp, direct state writes, or changes to the user's save.
The original visual dissolve and the warp selector presentation are not
verified; neither is physical New 3DS or the whole first area.
