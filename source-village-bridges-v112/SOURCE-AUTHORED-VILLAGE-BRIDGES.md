# Restore authored collision on the Sandover rope bridges

The rendered bridge decks are separate from their collision. The normal
Sandover approach reached the visible first deck, but there was no active
ropebridge process. Jak fell under the original boards.

Use the stock entity lookup and birth for the two original Village
ropebridge definitions (AIDs 764 and 765), only as Jak approaches them in
the original active level. Keep the original collider, skeleton group,
board meshes, and draw pieces. The narrowly scoped GOAL ABI adapters
cover the two prevalidated birth values and bridge skeleton name and
restore stock entries immediately after birth. Call the original joint
callback and collider transform update once with the actual bridge as
the native process. Without this step, the collision spheres had NaN
world coordinates.

The ARM generator repair extends the previous 26-operation cache fix
to six additional packed stack reloads in the original collision
primitive-group methods. Run it once in place of the old cache-only
repair, then apply the ordinary Training landing repair as before.
Use enable-source-bridge-birth.py on the existing main source and
include the source and adapter assembly alongside it. The repair
matches exact method names and count, register-width, and write ranges;
it refuses altered or partially patched input. The ROM-free tests
exercise those guards. No flat collision planes, warps, movement
tuning, or writes to player saves are introduced by this change.

Azahar: a normal-controls route from a disposable Sandover save
reached the first bridge. The original first bridge process held its
16 original board primitives, and the world collision coordinates
became finite. At x=-111.68, z=163.79, Jak stayed at y=19.53 m, on
the original deck instead of falling through. This checkpoint is not
physical New 3DS proof, complete Sentinel Beach progression, or a
promise that all streaming geometry is visible.
