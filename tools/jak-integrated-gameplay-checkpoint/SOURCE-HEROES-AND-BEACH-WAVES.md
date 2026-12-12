# Same executable: Sandover and Sentinel Beach, Jak, Daxter, moving waves

The combined source renderer uses the native Jak target's position and
quaternion. It draws the original hero meshes and authored stance clips.
Daxter is visible only when the original typed sidekick process is present
through the target's own process pointer. The global used by cinematics is
not a substitute for that ownership. The original material draw/index lists
are compared before rebasing local texture IDs. Stance clips are not yet
proof of native animation transitions or matching gameplay facial animation.

The original active level and game-info play state select the actual world.
The current camera reads the native heading and eye. When the original eye
is out of range or awaiting initial load, a target-relative follow view uses
the native heading and player location without changing the game camera,
collision, controls, or save. This is not claimed as exact PS2 camera behavior.

In the private known-format Beach mesh, the reserved final draw metadata
part is an archive, not geometry to draw. After validating all the indexes,
the source skips that archive record and uses only one original 1,152-index
wave phase. Azahar logs showed phases 0, 16, 32 and 48 with the expected
different offsets. No CPU geometry rewrite was needed.

Native tests loaded the Sandover copy and the Sentinel Beach checkpoint copy
through ordinary title and Load Game menus in the same source lineage. Jak
rendered in Sandover and both original heroes were visible in the Beach
test, with the correct Field Journal area and existing totals. The isolated
Beach save is intentionally not evidence of gameplay crossing the border.
The Beach ground still visually reads wrong at the spawn despite authored
geometry being present in the asset. Jump elevation, normal level handoff,
full original movement animation, effects and console testing remain open.
No original game assets, binary, or save are included here.
