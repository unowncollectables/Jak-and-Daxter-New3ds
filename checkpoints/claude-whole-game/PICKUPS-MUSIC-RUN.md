# Emulator tests for music, crates, Orbs, Scout Flies, eco, the HUD counts and the warp

For the PC runs in `PC-RUN.md`: same folders, SD set and harness
(`tools/title-replay-qa/play.c`). Everything is ordinary input from a New
Game; no save is edited. In run 7 Orbs counted, crates broke and the music
played; the rest has not run yet.

## Builds

- **T+** = build T (`PC-RUN.md`, it has the characters' bones) + `JAK_DIRECT=1 JAK_QA_PICKUPS=1`. Used for every pickup test.
- The music tests use T+ too: `JAK_MUSIC=1` is already in it.
- **A+** = build A + `JAK_QA_PICKUPS=1`, only when a pickup fails in T+: the port's old path at Geyser Rock, to tell a new fault from an old one.

`JAK_QA_PICKUPS` is for test builds only. Every 32 frames of play it logs,
for each kind of pickup, the nearest one still there and the stick that walks
Jak straight to it:

    QASEEK jak=(-335.2,16.1,1104.7)m
    QASEEK crate (crate) aid=17621 12.3m away +0.4m up born=1 axis=-11000 -30000

Loose eco is listed as `eco` with its kind in brackets once it is born
(`eco-blue`, `eco-yellow`, `eco-red`, `health` for green, `eco-pill`), blue vents as
`ecovent` (Geyser Rock's is AID 17716). Builds before Dec 24 looked for
`eco-blue` and `ventblue`, which the level files don't use, and listed none.
`yellow-eco` and `red-eco` are the nearest thing that holds that kind, loose, a
vent or a crate, read from the level file whether it is born or not. No such
line in a level means it has none.

## Steering

1. Start with `new-game-fast.keys` as the button file and a frame cap of
   11700, without `QA_AUTOCLOSE`, so the harness then waits on its `control`
   pipe with Jak at Geyser Rock (if a cutscene still plays, send `0 300 0`
   until `QASEEK` lines come).
2. Walk: send `0 60 0 AXISX AXISY` with the two numbers of the last `QASEEK`
   line for the pickup you want; read the log; repeat until it is under 2 m.
   The log is written within a few milliseconds.
   If the distance grows at the first step, the camera's left and right are
   the other way round: negate AXISX from then on and say so in the report.
3. Stuck against something for three steps: add a jump, `100 8 40 AXISX AXISY`.
4. Buttons (`gk-native-cpad.c`, first number of a `control` line): `100` jump
   (A), `2` punch (Y), `1` spin (B), `200` look or talk (X), `8` pause
   (START). A punch is `2 6 40`. An iron crate wants a dive: jump, then punch
   in the air (`100 6 6`, then `2 6 60`).

## Tests

At the start of every log, once: `SOURCE late states: N handlers linked, M
already right, 0 not found, of 54` and `SOURCE blue eco pull linked`. Any
`not linked` or `not found` line: bring it back, the test after it can fail
for that reason.

| # | Do | Passes when the log and picture show |
|---|---|---|
| 1 Orb | Walk to the nearest `money` | `PICKUP orbs=1 (+1) all-time=1`; the `QASEEK money` aid changes; the Orb is gone; the HUD slides in with 1. Again with a second Orb: `orbs=2` once, not twice |
| 2 Crate | Walk to the nearest `crate`, punch it | `PICKUP crates in training: 1 broken of N`; the crate bursts, its contents show; walking on them changes the Orb, eco or Scout Fly count |
| 3 Scout Fly | Break an iron crate (dive; at Geyser Rock AIDs 17627 to 17633 hold them) and touch the fly | `scout-flies=1 (+1)`; the HUD counts it; the fly model showed |
| 4 Eco | Touch a blue eco, then a yellow or red one, then green | `PICKUP eco now blue`, then `yellow` or `red`; Jak does the short power-up move when he picks it up standing; the dial shows. `eco now none` when it runs out |
| 5 Blue pull | With blue eco, stand 3 to 6 m from an Orb and from a crate, and wait 3 s | `SOURCE blue eco pulls money aid=...` and `... crate aid=...`; the Orb flies to Jak and counts; the crate shakes, then breaks close up |
| 5b Yellow and red eco (run 7 found none) | In each level the run reaches, look for `QASEEK yellow-eco` and `QASEEK red-eco` lines and go to one of each; a crate among them has to be broken first | `PICKUP eco now yellow`: Y then shoots a fireball. `PICKUP eco now red`: a punch breaks more. If no level the run reaches has one, say which levels had no line |
| 6 HUD text | Press the pause button, take a picture, go back | the game's own menu with its text and the counts of tests 1 to 3; `DIRECT ... no_tex=0 dropped=0`; the menu opens and closes without a jump in the picture |
| 7 Warp (once from a true New Game, not only from a save) | Finish Geyser Rock (4 cells) or use the save a run made there; walk to `warp-gate-switch`, press it, step in the gate | `SOURCE warp draw timer=..., counted down by the game's own draw` or `native warp draw started`; Jak stretches away, comes out at Sandover; `LEVELS` shows village1 active |
| 8 Sandover | Tests 1 to 4 again there | `SOURCE level actor born: village1 ...` for crate, money and others; `PICKUP crates in village1`; counts keep going from Geyser Rock's |
| 9 On foot | Walk from the hut down to the Beach, then back and to the Jungle | `SOURCE level actor born: beach ...`, `... jungle ...`, `PICKUP crates in beach`; the first Orb there counts; no hold in `TARGET in target-continue` |
| 10 Saved counts | Save, quit, load | the same `PICKUP` line after loading |

`SOURCE actor type not in this build: NAME` is expected until the levels' own
code is compiled in: bring the whole list back. The `(+N)` numbers after a
load or a New Game are the jump from the old game, not pickups.

## Music

The emulator's sound: Azahar's own DSP (HLE) needs no real firmware, but the
3DS library first looks for `sdmc:/3ds/dspfirm.cdc`. Without that file the
port now plays its music through CSND, so both ways can be heard:

- **M1, CSND:** no `dspfirm.cdc` in the profile. Run T+ from boot to the title
  and into Geyser Rock with `QA_WAV=RUN/logs/T/music-csnd.wav`.
- **M2, DSP:** put an empty 1 KB file of zeros at `sdmc/3ds/dspfirm.cdc` in
  the test profile only (Azahar's HLE should ignore what is in it; not
  checked yet), same run, other file name.

Pass, both: `MUSIC player ready`, `MUSIC ... loaded`, `MUSIC ... started`; every
ten seconds a `MUSIC <name> playing=1 ... out_rms=` line above 0 with
`underruns` not growing after the first; the harness prints `QA AUDIO to N s:
rms` above 0; the WAV sounds like the game. Then: pause menu (volume drops,
comes back after), walk Geyser Rock to Sandover (`MUSIC load village1`, one
fades out before the other starts), stand by the Sage's hut and the dock
(`flava` changes). `MUSIC ... missing on the SD card` = the set lacks that file.

**On the PC without the emulator** (WSL, about 3 minutes, needs g++ and the
OpenGOAL checkout of section 2):

    sh tools/music/check.sh
    JAK_PROJECT=<checkout> sh tools/music/compare.sh RUN/bg3-work/jak-project/iso_data/jak1 40 RUN/logs/music

The first tests the port's player and the code that feeds the console's sound
chip. The second plays each of the disc's own `.MUS` files through the port's
player and through OpenGOAL's, and says where they differ. Pass: every line
`ok`. The WAV files hold the game's music: they stay on the PC, never in Git.

**M3, music after loading a save** (run 7: Sandover stayed silent). Any build with
`JAK_MUSIC=1`. At the start of the log `SOUND banks at the start:` with two
numbers, neither of them `1000`. Load a save made at Sandover, press START on the
title as early as it takes it: once Jak stands there, `MUSIC load village1`,
`MUSIC village1 started` and `out_rms` above 0. Then the same with a save at
Geyser Rock and at the Beach.

Silence that is right: the opening (the game sets its music to 0 there, its
scenes carry their own), and Lava Tube's file in flava 0. In the game Lava Tube
starts in flava 1; `compare.sh` plays it in that one now, and the credits in 2.

**On the PC, no disc image** (as `tools/pause-menu/check.sh`):
`tools/music/check-requests.sh` runs the game's own code that asks for banks and
music, for a save at Sandover, the title, the opening and each level.

## Owners and properties

Build **O+** = T+ + `JAK_WIDE_ARGS=1`. It needs `source/gkslice-wide.s`:

    OUT=<sdmc/jak3ds> WORK=<folder> sh tools/level-code/make-level-code.sh
    WORK=<the same folder> sh tools/wide-args/make-slice.sh

The first makes the levels' own code twice, `LEVELS.GKM` without the repair and
`LEVELS-WIDE.GKM` with it: put both on the card. A build with `JAK_LEVEL_CODE`
takes the one that matches its `JAK_WIDE_ARGS` and refuses the other kind, or a
file made before Dec 24 (`LEVELCODE REFUSED`). The second prints which functions
it left because they carry hand patches. Bring that list back; a line with
`NOT KNOWN` most of all.

- **O1:** at Geyser Rock walk onto the blue vent (`QASEEK ecovent`): `PICKUP eco
  now blue`, and sparks fly from the vent to Jak. In T+ there are none.
- **O2:** swing on a pole, wherever the run comes past one: Jak stays on it and
  lets go as he should.
- **O3:** pick up a Power Cell: Jak's dance plays with the cell in his hand,
  not left on the ground.
- **O4:** with `JAK_LEVEL_CODE`, a scene with a villager (the Sage at Sandover): the
  other figures of the scene move with him.
- **O5:** play on for a few minutes and compare with T+: camera changes, moving
  platforms and enemies may differ, since their settings are now read right.
  Say what does.

**On the PC without the emulator** (needs `arm-linux-gnueabihf-gcc` and
`qemu-arm-static`): `tools/wide-args/test/check.sh`, pass: `wide arguments: PASS`.

## The seventh run's open questions

- The Scout Fly crate (17627) is iron: a punch or a spin only bounces it, as in
  the game. Set Jak down about 3 m beside it, not on it, and dive: jump, then punch in the air.
- The warp button (19015) at Geyser Rock refuses a press until the four Geyser
  Rock tasks are done, and plays a hint instead. That is the game.
- The music is silent in the opening because the game turns it off there
  (`sequence-a-village1.gc`); the scene's own stream has the music.

## Sound effects and spoken hints

Build **S+** = T+ + `JAK_SFX=1`. The SD set needs every `SBK\*.SBK`, and for
the hints `VAGWAD.ENG` (174 MB) and `VAGDIR.AYB` from the extractor's copy of
the disc, in `sdmc\jak3ds\VAG\`.

- Log at the start: `SFX bank ... COMMON.SBK loaded`, then a level's bank.
- **E1:** run, jump, spin, punch, break a crate, take an Orb. Each is heard as
  it happens (`QA_WAV`), and the first ones are in the log as `SFX play NAME`.
- **E2:** walk away from the sea or the warp gate and turn round: the sound
  fades and moves from one side to the other.
- **E3:** pause menu, sound options: effects volume to 0 (effects silent,
  music goes on), back up; dialogue volume the same for a hint.
- **E4:** a hint outside Geyser Rock (walk up to the Sage's hut, wait on the
  Beach): `VOICE NAME from ...`, heard to its end, and its text goes away with it.
- Every ten seconds a line `SFX banks=3 out_peak=... plays=...`. `not_found`
  counts sounds of levels whose bank is not in. `runaway`, `bad`, `unknown`,
  `decode_err`, `full` and `voice_starved` should stay 0. Bring back `noise`,
  `other_bank` and `steals` whatever they say.

**On the PC without the emulator:**

    JAK_PROJECT=<checkout> sh tools/music/sfx_compare.sh RUN/bg3-work/jak-project/iso_data/jak1/SBK 4

It plays every sound of every bank through the port's player and OpenGOAL's.
Pass: `every bank ok`; otherwise bring back the `DIFF` lines. The last line of
each bank lists which kinds of grain it uses.

## The menu

Build **P+** = O+ + `JAK_PS2_MENU=1` (`gk-native-options.c`). Everything else
here needs no switch. Press START in play for the game's menu, B for its
options. Take a picture of both screens each time.

| # | Do | Passes when |
|---|---|---|
| P1 | START at Geyser Rock, Sandover, the Beach and the Jungle; Y, A, X for its three pages, then START again | the bottom screen names the level and gives the counts in all four (before, nothing outside the first three), and the Field Journal comes back after it, with the Jungle's name |
| P2 | B, then through Game, Graphics and Sound options | the bottom screen has the same rows, chosen row and values as the top; log: `MENU drawn by the PS2 game's own handlers` |
| P2b | The menu's first pages, the Orb and Scout Fly pages, and Quit game | run 7's three faults: the percentage reads like `7%` (was `?D%`), Yes and No are words with the chosen one lit (was `?LNO ?OLO?L`), and the Orb pages count out of 50 at Geyser Rock and 2000 in all (were 1411808 and 22588928) |
| P3 | Graphics, Aspect ratio, right, A; go back to play | `MENU screen: PS2, HUD 16:9`; the HUD and menu reach the screen's edges and are not squeezed, the view is a quarter lower than before; back to 4:3 puts all of it back |
| P4 | Graphics, Center screen, A, hold right, then down | the whole top picture moves, black behind it, no garbage at the edges; Y puts it back. This is the one to watch on a console later: it draws with a moved viewport |
| P5 | Game, Language, A, right to French, A | with `1COMMON.TXT` on the card the menu turns French on both screens (accents only on top); a spoken hint and a cutscene speak French if `VAGWAD.FRE` is there, English otherwise. Without the file: `omitted absent or invalid original common text language=1` and nothing changes |
| P6 | Save game, file 1; then Load game | the file shows the level and percent below, and on top the counts taking turns with today's date and time (was 0/0/2000 00:00) |
| P7 | Quit game, right to No, then left to Yes | the chosen word is the marked one on both screens |
| P8 | Look around (X) in P+ | the PS2's first-person sprites at the sides |

The languages need the disc's own files beside the English ones: `1COMMON.TXT`
to `4COMMON.TXT` (French, German, Spanish, Italian), and `VAGWAD.FRE`, `.GER`,
`.SPA`, `.ITA` for speech.

Bench test, no disc image: `tools/pause-menu/check.sh` runs the game's own
menu code against the port's side.

## Bring back

The whole log, the `QA AUDIO` lines, pictures of each test named by its
number, `compare.sh`'s output.
