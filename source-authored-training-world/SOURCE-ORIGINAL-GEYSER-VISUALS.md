# Restore original Geyser Rock layers and live clouds

Keep one live world with the original sky fan and two original cloud
layers, the full gameplay TFrag, the original spawn TIE objects
(including the warp gate), the three authored sets of cliff walls,
and the original pond mesh. The water placement is read from the
actual Training level actor metadata, with exact native height and
rotation checks. Only the local water vertices are translated;
the authored surface texture and UVs are preserved. The packer
checks every original indexed source vertex during assembly.

The cloud layers read the original native sky data's two independent
scroll pairs. Update their original UVs after acquiring the GPU
frame and use the previous native additive cloud depth/blend behavior.
Near-camera obstruction checks use the actual rendered Geyser
triangles, batched once per level, to keep the gameplay view out
of authentic cliff surfaces. The authored camera and gameplay
control basis are otherwise unchanged; nothing changes player
position, inventory, saves, or collision.

Apply the existing native level boundary change, then
`source-live-scene-switch/enable-live-scene-fence.py` to the live world
and main source. That change drains the previous render target's
work before freeing its assets and keeps the last gameplay picture
visible while the next live world is loaded. The full warm Beach
route has not yet qualified the new render-swap path.
Next run `enable-authored-training-effects.py` and place its small
new source files beside the generated live-world source.

The private packer needs the existing `live_ocean_archive.py` on
PYTHONPATH and the approved original sky, terrain, TIE, three wall
chunks, lake, and original Training actor metadata, in that order.
Exact private pack SHA-256
`1b78b4f74e6190fcec1a01c20dfaedbdb02524e7a84782b7bc3ee473e76b3a0b`.
There are seven geometry chunks and 21 original texture payloads.
No generated scene, actor data dump, original game data, executable,
save or render log belongs in source control.

Azahar: from a disposable ordinary Training slot, the first gameplay
picture rendered; ordinary pad movement went 4.32 m and Jak jumped
and landed. The camera avoided the cliff that previously covered the
gameplay screen. The two native cloud offset pairs changed over time,
as did pixels in the captured sky while the bottom journal stayed
pixel-identical. This is a limited opening-area visual pass, not
proof of animated water, every effect/texture, full opening scenes,
the full tutorial run, or physical New 3DS.
