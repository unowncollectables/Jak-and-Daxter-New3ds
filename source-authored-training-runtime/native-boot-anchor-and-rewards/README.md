# Jak's native Geyser Rock floor anchor

The live renderer was retaining the generic inverse pelvis placement used by
some cinematic previews. Training's native target root is already the floor
anchor. With the original PS2 clip and mesh, the old placement puts the lowest
boot point 1.03247–1.03356 m below that root across all 11 stance keys. Keeping
the authored stance without the extra fold puts it 0.00917–0.01021 m below.
Near the reported ledge, vertical samples of the shipped render mesh and
native target floor agree to about 8 mm at the sampled standing locations.
The gameplay-only fix changes neither terrain nor collision nor cinema setup.

The v167 ARM candidate is compiled. Live Azahar ledge verification, stock
saving, and handheld checks are not yet qualified. v164 separately verified
original lifetime, spendable, and exact Geyser Orb count all rose by one.
Fresh v164 still stopped at the original target-continue visibility wait
even though the suspended code retained the correct level row. The v165
internal observer can distinguish rereads from a nonresumed continuation.

Original wood/iron crate art and common shared crate idle are packed from
validated GAME data, along with the private original Power Cell and Scout Fly
assets for follow-up. Native crate rendering uses the original live actor's
look and transform. It is not a new actor or gameplay rewrite. The isolated
Geyser callback tests passed; their native launch bindings aren't enabled.

Only new source and test code are here. No original assets, saves, or
executables are included.
