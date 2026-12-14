# Sandover's normal approach to Sentinel Beach

This checkpoint covers original indexed terrain and a visual rest-pose
candidate. It does not restore bridge physics or deliver a playable build.
No generated data, extracts, screenshots, save banks or binaries are included.

1. The earlier live Village pack did not draw the original beach approach.
   Extend it with the authentic village TFrag and dirt against the authorized
   original Village background using `extend-village-beach-route.py`.
   Exact duplicate material payloads and vertices share slots. Verify every
   earlier draw's original indexed vertex payload, material, flags and
   within-draw order before emitting the appended region. Preserve the
   separately ordered sky and sea layers. Default uses a small overlap with
   the previous ground; `--z-high 151` reproduces the first narrower pass.
2. The narrower pass cold-loaded the stock Sandover checkpoint and walked
   about 33 m in ordinary Azahar input, from the lower hut to the edge
   before the actual bridge route. It did not get to Sentinel Beach.
3. Two original rope bridge actors share the authored 32 m board rig. Read
   their original positions, quaternions, and rest spring points locally.
   `bake-original-village-bridges.py` applies the original per-board rest
   transforms, two authored actor placements and the original weighted
   vertices. No simulated motion or collision is asserted. This prepends
   nothing to cold boot and changes no player starts. It takes the private
   original GLB, Village entity export and ropebridge GOAL source.
4. The live view accepts only its wrap-state bits. Both bridge textures
   decode to fully opaque texels; disabling the redundant alpha>0 test
   causes no transparency change. The first two experimental packs with
   that unsupported flag were rejected. The final 57,139-vertex, 127-draw
   candidate loads with old textures and geometry verified.
5. An unseeded native stock-continue analog run reached the original first
   bridge, then dropped underneath it. Two early samples matched the deck
   surface near its entrance across 0.89 m but there was no support across
   the span. The current collision loader does not treat visible board
   triangles alone as standable. Use `check-village-bridge-walk.py` to
   monitor real floor samples. Fix original board collision and verify
   transitions in both directions before reporting either bridge playable.

Supply `tools/village-sector-checkpoint` and this directory via
`PYTHONPATH` for the packers. Use `plan-original-village-approach.py` to
propose route points from the original mesh, never as proof of collision
or control. The remaining near-Beach path requires original TIE scenery
as well as TFrag; do not bypass it with artificial floor planes.
