# Missing original static scenery in the title flyover

The title water pack preserved the static geometry used by the gameplay
picture. A positional comparison against privately decoded original Village
geometry found complete opaque TFrag coverage in the bounded flyover sector,
but missing original static TIE scenery. In particular, the grass can sit
over the water without its original lower rock faces.

Copy the coast code and apply the coast patch first, then run
`patch -p1 --fuzz=0 < checkpoints/build-64865/native-startup-title-scenery.patch`
from the startup source folder. Build the augmented title pack privately:

```sh
python checkpoints/build-64865/append-owner-title-scenery.py \
  /private/title-water-only.j3dl /private/village1-background.glb \
  /private/expanded/title-village1-water.j3dl
```

Stage the augmented pack at the same title-side location in the same build.
It strictly appends 8,615 original cutout triangles, 8,462 vertices and 20
draw ranges from original Village TIE LOD0. The existing five scene chunks,
all textures and the ocean/sky patch are byte-exact. No new texture slots;
the additions reuse already resident original textures. No gameplay data,
cinematic framing, written save or original files are touched. This does not
add original animated waves, wind, or every distant asset.

Verification: ARM link succeeded. The conservative culling test under
address and undefined-behavior sanitizers passed with and without the
additional scene packet (leak sanitizer disabled under ptrace, no allocation
in the test). Exact expanded pack SHA-256
`cc60cdfeb74140dbd08e59fdbfb69f8b55cb931d571b8148a95a280cd866f15d`.
Cold Azahar boot of executable
`36f662b35c7176369b7df1101c8d5c16f1f6137486382773459219a2047e8a98`
drew the restored rock faces beneath the grass at the Sandover flyover.
No handheld performance or hardware parity claim.
