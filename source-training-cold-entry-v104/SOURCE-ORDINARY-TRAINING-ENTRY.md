# Cold load into playable Geyser Rock

The native new-game bank starts at the stock title entry marker. On a cold
load the original engine advances to `game-start`, adopts Geyser Rock, and
sets the original `training-start` continue point. Its next step attempted
the as-yet-unlinked `target-warp-in` state and dispatched through zero.

The narrowly guarded Training fallback uses the existing standard
target-dead landing sequence only when the original warp state is absent
and the requested and live typed continues match. It retains the already
chosen native checkpoint, positions, ownership, actor control and saves.
If the real warp state is linked, the original transition still wins.
The warp appearance itself remains unimplemented, and other levels were
not redirected.

Exact Azahar: a new emulator process loaded the native generation-1
save copied from stock New Game; moved laterally, rose about 0.82 m via
the ordinary jump button, and landed on the original terrain. The audio
backend and Field Journal remained in the same executable. The file SHA
remained byte-identical. Training rendering gaps, the full opening
cinematic, and physical console behavior remain separate issues.
