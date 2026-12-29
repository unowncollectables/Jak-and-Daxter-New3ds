# Speed on the processor: what is new for run 18

Branch `claude/jak-wg-speed-u72y0w`, merged onto `510bd3b` of the whole-game branch. Nothing here has run in the
emulator or on a console. Every piece gives the same result as what it replaces in its test, but for `JAK_REAL_CLOCK`,
which changes how the game keeps time (below). The gains are ARM instructions counted in those tests; the emulator's
time follows them closely, a console's less.

**Add to FULL:** `JAK_BG3_LAMPS=1 JAK_VRAM_KEEP=1 JAK_REAL_CLOCK=1 JAK_MIPS2C_FAST=1 JAK_C3D_AGAIN=1 JAK_BONES_KEEP=1
JAK_SHORT_CODE=1` (the last is the newest, added after `PC-RUN.md` listed the other six)

**Make one more file again:** `libmips2c_gk.a`, by `tools/mips2c-gk/check.sh` with devkitARM's `ARM_CXX` and `ARM_AR`,
as run 17's step 3.3. A build with `JAK_MIPS2C_FAST=1` and run 17's library does not link (`gk_m2c_fast` missing). No
`.bg3`, `.GKM` or other card file changes.

| Switch | What it does | Counted | Test |
|---|---|---|---|
| `JAK_BG3_LAMPS` (needs `JAK_BG3_FAST`, `JAK_FAST_CHAIN`) | the villages' and the Beach's lamps flicker every frame, and the port then made every palette and every visible vertex colour again; now only the colours that a lamp reaches | the ground 31.0M to 17.8M over 16 frames | `ground_check.sh`: every GPU command and colour the same |
| `JAK_VRAM_KEEP` (needs `JAK_LAZY_UPLOAD`) | the sky's blends, the eyes and the sea's source texture are made again only when something they come from changed | bucket 69, 9 to 19 ms in run 17, is mostly these | `vram_test.c`, `eye_keep_test.c`: the same bytes |
| `JAK_REAL_CLOCK` | the game's clock counts the screen's refreshes, as the PS2's timer does. It read 0 before, so the game went on 1/60 second for every picture drawn: at 12 fps everything moved at a fifth of its speed. The game's own limit is 4 refreshes a frame, so under 15 fps it still slows | no time saved: it changes speed of play | `game_clock_test.c` |
| `JAK_MIPS2C_FAST` (needs `JAK_MIPS2C`) | the port's own code for moving the particles and for the far sea's squares, in place of OpenGOAL's translations | particles 3.1 times less, sea squares 4.9 times less (4.7 and 4.1 ms at Geyser Rock in run 17, the calls back into the game's code included) | `fast_test.cpp`: every byte, result and call the same |
| `JAK_C3D_AGAIN` (needs `JAK_FAST_C3D`) | ground draws that follow one another with only other indices copy the last one's commands | about 530 a draw | `ground_check.sh`: every command word the same |
| `JAK_BONES_KEEP` (needs `JAK_MERC`) | a character's batch sends the GPU only the bones the last batch did not | depends on the model | `merc_bones_test.c`: the same constants |
| `JAK_SHORT_CODE` (needs `JAK_WIDE_ARGS`) | the game's own compiled code with the steps that do nothing taken out: numbers and copies kept in registers for one use, true and false built and then tested, the same address worked out for every field. This is the largest cost in every level | 827,039 instructions to 600,517 (27% fewer); 23% fewer run in the test; 1 MB less memory for code | `shorten_test.py`: all 4,961 functions before and after, see below |
| (none) | the shadow program finds its points with one matrix; the sea texture's triangles; vertex colours | shadows 2.2 times less | `shadow_frame_test.cpp`, `otex_build_test.c`, `tod_test.c` |

**`JAK_SHORT_CODE` needs no step of its own:** the Makefile makes `source/gkslice-short.s` from the `gkslice-wide.s` it
finds (python3, under a minute; it prints `4961 functions, 0 left as they were: ...`), and again whenever that file or
the tool changes. `gkslice-wide.s` itself is only read. Without the switch the build is as before, so if a crash or odd
behaviour in the game's own code turns up, one build without `JAK_SHORT_CODE` says whether it is the cause.

The test puts both versions at the same addresses in an ARM processor in software and starts every function at its
beginning and at every place a jump goes to, 31,136 places, with nine sets of made-up registers and memory: 280,224 runs,
13.2 million reads, writes and calls in the same order with the same values, the same registers and stack at every call
and at the end, 0 differ (558 runs were cut short where a made-up address fell into the code or the function's own
frame); 544,643 of the 600,517 new instructions were run. With one instruction taken out of each of 884
functions, a single set of the nine already found 709 of them. That is the engine code made here from the pinned
OpenGOAL source with the port's tools (253 functions replaced, as on the PC); parts of `gkslice.s` changed by hand on the
PC would not be in it. The port's own level test (`tools/level-code/test/check.sh`, `WIDE=1`) also ran the real engine
with all 183 level files, once as it was and once with `SHORT=1`: PASS both times, and all 46 logs are the same line for
line (199 processes over 79,868 turns, every level's actors born and drawn, the collision and vector tests).
**With `JAK_REAL_CLOCK` a scripted walk goes up to four times as far in the same number of frames.** Walks counted in
frames need to be shortened, or counted in seconds. If Jak falls through something, misses jumps he made before or a
scene comes apart, one more build without this one switch says whether it is the cause; the others stay.
The game also steps Jak's own movement once for every refresh that passed, up to four times a frame, as it does on the
PS2 when it runs slowly. That keeps his jumps right and costs some processor time below 60 fps.

Log lines to bring back, the last two of each place:
- `WORLDPERF <place> us per frame`, `... draw_lists ...`, `... processes ...` and the new `... inside those ...`
  (the sea's texture and corners, the ground's colours, the characters' eyes, bones and shapes)
- `WORLDPERF <place> made/kept in 120 frames`: kept should be well above made while Jak stands still
- `GAMECLOCK <place> frames= real_ms= game_ms=`: the two should be close wherever it runs at 15 fps or more
- `MIPS2CPERF` and `MIPS2C ready ... fast=1`; `BG3 ... calls_per_frame=`

**For the build after run 18, not for run 18:** the levels' own code can be made the same way, `SHORT=1 WIDE_ARGS=1 ... sh
tools/level-code/make-level-code.sh`: 675,434 instructions to 515,705 (24% fewer), `LEVELS-WIDE.GKM` 5.06 to 4.33 MB, the
same format, no switch in the build. `shorten_test.py` on each of the 183 files: 3,779 functions from 20,096 places, 80,384
runs, 0 differ. The level test passes with it; its log line `LEVELCODE village-obs words ...` looks at
two fixed places in the old layout and shows other numbers then, which means nothing.
