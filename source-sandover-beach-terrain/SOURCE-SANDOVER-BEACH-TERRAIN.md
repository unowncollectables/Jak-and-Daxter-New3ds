# Draw the original beach approach while Jak is still in Sandover

Native physics already had the original path well past the visible
Sandover mesh. Because the renderer selected one scene mesh by current
native level, Jak visibly walked through the clear color where no
Sandover render geometry covered that part of the approach.

Append a supplemental render chunk to the existing Sandover pack. It
contains original Village TFrag, original Village scenery near the
two rope bridges, and the bounded connector from the previously
qualified original Beach render pack. Preserve the old texture slots
and old geometry chunk byte-for-byte. Omit the Beach sky, sea, wave
bank, and duplicate faces; do not change native collision, ownership,
checkpoints, input, or camera. This is a data-pack change in the same
port, not another executable or an alternate build.

Build privately with the existing `village-sector` and
`tools/jak-integrated-gameplay-checkpoint` directories on PYTHONPATH.
Run `pack-jak-integrated-approach.py ORIGINAL_VILLAGE_J3DL
PRIVATE_VILLAGE_GLB ORIGINAL_BEACH_J3DL OUTPUT`. Use the texture and
bounds validator before staging OUTPUT as the single Sandover gameplay
pack for the build. The qualified inputs, in that order, have SHA-256
`edea1e5e3c7211c1f9175dddb41d94e63a6258a719629feda0b6f6ad2d0552c6`,
`dd32a0d20a689267ebb31095e2fed624adb0b4004f84a05e4f146480bf6ea958`
and `287e16994897c8d84d488844af742bcf046d339db9ca2790a3e3f90e22ff2563`.
Generated assets, original data, saves, logs and outputs remain private.

Azahar on the exact same executable: both authored bridge decks and
the original descent remain traversable with ordinary controls from
the disposable Sandover save. The connector ground and cliffs now
draw at the matched playthrough waypoint; previously only the clear
color drew behind Jak. Geometry probes found matching visible floor
within 0.2 m at all 23 approach locations, compared with 7 with the
previous pack. Native Beach ownership still does not switch on that
tested route. Some background gaps, original sky, other directions
through the scene, and physical New 3DS remain unverified.

## Wider Village view

Extend the bounded original TFrag envelope and include original TIE
scenery around the bridges. The narrow connector is unchanged in
intent. The verification tool confirmed the pristine first chunk;
there are two supplemental chunks, with 82,292 vertices, 68,972
triangles, 125 draw ranges and 39 additional texture slots.
The private pack is 7,359,608 bytes, SHA-256
`595a604ab66195484ddf311691ae87edcf30a7db9042bb65a73beee73d88bcb0`.

The exact expanded pack loaded and rendered in Azahar. Both original
bridges still supported Jak using the stock controls, and he walked
past the approaches, through the coastal descent, and down the path.
The second bridge view adds original walls, roofs and props, but the
far scenery and sky are not a final visual match. This does not
establish a handheld performance result or a native level handoff.
