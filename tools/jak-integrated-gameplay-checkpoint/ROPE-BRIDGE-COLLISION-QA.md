# Original Sandover rope bridge collision audit

Experimental source and offline checks only. Not a release, and not evidence
of a complete Sandover to Sentinel Beach transition. Use an offline
disposable Azahar copy. Do not run these fixed-address diagnostics on a
different executable; they intentionally fail closed on a different digest.

## Separate original data from runtime admission

`inspect-original-rope-collider.py` bounds-checks the user-supplied original
VI1.DGO container and verifies pointer and symbol relocations of the original
ropebridge-32 art object. It finds five authored collision meshes. Mesh 3 has
20 vertices, 24 faces, and original surface values 832 and 840. The port must
not treat the drawable deck as a flat, invisible platform.

`check-original-rope-collider.py` reads the first tuning's actual mesh list,
transforms the 16 copies through the authored spring rest chain for each of
the two original placements, and checks positive centre and negative
off-board rays. 32 centre tests and 32 negatives passed (768 original
transformed faces). This is an offline rigid-rest witness; it does not supply
or verify a spring tick, riders, foreground collision registration, or
crossing. The 1,492 additional original TIE faces from
`restore-last-village-beach-path.py` only extend the visible final approach.

## Native readback

With ordinary analog movement from stock Sandover, typed diagnostic admission
creates the true first ropebridge process plus 16 native mesh primitives
(transforms 4–19), but the by-name skeleton route leaves the meshes unset.
The original V4 art object is already present in the loaded Village data.
A direct admission to the stock skeleton initializer using the existing
authored group links all 16 primitives to the original mesh. With that step
alone the world centers are NaN, so Jak still falls under the first deck.
`check-native-rope-colliders.py` separates these conditions; finite world
centers alone would still not establish safe walking.

The additional QA callback diagnostic runs both original joint and collision
transforms after the original rest-state initialization, not after the GPU
draw. It does not write the player, warp markers, saves, retail source files,
or unrelated actors. Keep these diagnostics out of packaged release builds.

## Local reproduction

Use an ARM GNU as, ld, and objcopy. Assemble
`ropebridge-native-validate-qa.S`, then link with
`ropebridge-native-validate-qa.ld`. Extract the text and gate separately with
`objcopy -O binary -j .text` and `objcopy -O binary -j .gate`. Feed those
two raw sections and the exact private v81 base into
`build-ropebridge-admission-qa.py`. Output SHA-256:
`c91f8e7d59edb6d342f673c918ec69ace2f9d19500ef57ae49f6236ab674b9b6`.

Assemble `ropebridge-bind-original-qa.S`, extract just its `.text`, and use
`patch-jak-direct-hook.py BASE RAW OUT SHA CALL_VA HOOK_VA` with the
admission output as base, the SHA above, and addresses `0x2d16e0 0x5a03c8`.
Actual expected output SHA:
`c402de31b3751c5669e2c0cf3e9213813a24fc7953cf554a0e2cab5b7ae5faff`.
The follow-up rest hook is built the same way from that base, using
`ropebridge-refresh-authored-rest-qa.S` and `0x2d18d4 0x5a0680`.

Source only. Assets, generated ROM data, executables, logs, and saves are
not included. Supply the existing Village-sector helper directory on
PYTHONPATH when checking the offline rest chain and packing the TIE scenery.

The exact rest diagnostic reproduced SHA-256
`21df2af5af36454feac23f80cdc32445ae6a027ef5d782bfa873c7bcdc3fa443`.
Cold stock Sandover with ordinary controls produced finite, separate world
centers for all 16 original first-bridge boards in Azahar. It still did not
support Jak: he reached y=21.15 m at z=171.41 m, then fell to y=16.20 m at
z=169.07 m under the deck. Player floor probes then reported zero foreground
primitives. Next, connect that original board geometry to the native
foreground collision cache; do not add a substitute flat floor.
