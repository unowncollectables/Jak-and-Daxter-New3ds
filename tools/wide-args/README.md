# Wide arguments

The PS2's registers are 64 bits wide and more; the 3DS's are 32. The port's
compiler (`../opengoal/armv6-goalc-target.patch`) keeps both halves of a
64-bit value inside a function, but a call passes and returns the lower half
only. Most 64-bit values fit in it. These don't:

- **A handle** is a process's place and its number. Without the number the
  game takes the process for dead. Whoever touched an eco vent, the periscope,
  the pole Jak holds, the actor a cutscene copies its movement from, the
  platform under Jak, a shot's target: all of them were lost.
- **The pair of places `lookup-tag-idx` finds** for an object's property. The
  second one came out as 0, the object's first property, and the game mixed
  the two. If the first property is a number too, the game got minus infinity
  or nonsense for the one it asked for; a property that changes over time
  never changed.

- **A value of 8 bytes that is only copied**, inside a function, came out with
  its upper half 0. The game swaps two of a see-through model's parts that way
  when it loads one, so half of their pointers were lost: in run 8 the Jungle's
  river and Sandover's water then read far outside the memory and the game
  stopped (`ripple-apply-wave-table`). So was the upper half of -1 stored as
  "all 64 bits": each particle system could use half of its particles.

- **The signs of a vector's numbers.** The game moves a whole vector into a
  64-bit register and looks at bit 63, the sign of y. The port's compiler moved x
  alone, so the test looked at x. `closest-pt-in-triangle` was wrong in one case
  of five, and with it what Jak stands on and which ledges he can grab.

`goalc-wide-args.patch` repairs all of it when `GOALC_WIDE_ARGS=1` is set, without
changing how calls work, so old and new code can call each other:

- a function reads the number of a handle argument, or of a handle a call
  returned, from the process itself, at the moment it is given. A dead process
  stays dead.
- a handle made on the spot for a one-argument call had its number mixed into
  its place. It stays in two words now.
- `lookup-tag-idx` leaves its pair in `gk_tag_pair`, where
  `make-property-data` takes the second place from.

`GOALC_HI_AUDIT=1` lists every call and return that drops an upper half. Read
in full on Dec 24 for the engine (1,194 lines) and the level files: what is
left are times, sizes, colours and pointers, which fit, 64-bit numbers that are
only printed, and the random seed of the PC settings.

| File | What it is |
| --- | --- |
| `goalc-wide-args.patch` | on top of `../opengoal/armv6-goalc-target.patch` and `../level-code/goalc-level.patch` |
| `make-slice.sh` | compiles the engine twice and writes `gkslice-wide.s` beside the owner's `gkslice.s`; run `../level-code/make-level-code.sh` first |
| `game_math.py` | the port's first builds rewrote six of the game's vector, turning and collision functions, with other results (a fourth number in a bone's axes: the Jungle's stretched snake; wrong signs in one turn after another: Jak lying on his side); `make-slice.sh` compiles them with the game's results |
| `merge_slice.py` | puts the changed functions (253: 231 for whole 8-byte values, 21 for vectors' signs, 6 from `game_math.py`, some of them twice) into a copy of `gkslice.s`, hand patches kept; refuses what it doesn't know |
| `test/check.sh` | boots the engine under qemu: properties, a platform's rider, and a vent that is touched |

`make-level-code.sh` compiles the levels' code both ways: `LEVELS-WIDE.GKM` with
the repair, `LEVELS.GKM` without. A `JAK_WIDE_ARGS=1` build uses `gkslice-wide.s`
and takes only the first; any other build takes only the second. `JAK_MIPS2C_RIPPLE` with `JAK_MERC` must have `JAK_WIDE_ARGS`: without it the first moving water stops the game. All of them are the game's code and stay on the owner's machine.

Checked Dec 24 with the rebuilt Build 84 engine code: `test/check.sh` passes
with the wide code. With the old code the same test reads a property of 42 as
minus infinity, the platform doesn't know its rider, and the vent makes no
sparks. `../level-code/test/check.sh` passes with `LEVELS-WIDE.GKM`: all 245
actor types as before. Not run on a console or in the emulator yet.

`make-slice.sh` also runs `../opengoal/repair_lanes.py` over `gkslice-wide.s`
(functions that compare four numbers at once, and numbers lost by rounding them down) and prints what it repaired; a
build without `JAK_WIDE_ARGS` gets the same with `JAK_LANES=1`.
