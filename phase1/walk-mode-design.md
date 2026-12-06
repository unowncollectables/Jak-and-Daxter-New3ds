# Walk mode — design note (Jak harness, branch spike2-walk, base Build 27)

Nate's steer (Dec 4, 2026): "change up the test completely and try to
get me in the game." The harness stops being only a flyover bench: the
player spawns in a level ON FOOT and moves with the pad — Jak's model
at the player position, run/idle clips by movement state, a follow
camera, and ground collision. First level: village1 (Sandover). This
is a TEST-SHAPE change: tests become "play the level" — movement is
local and player-paced, which is the pattern VIS, the lavatube window
and the scoped texture streaming are built around; their numbers
under real movement are the readings that matter next.

Hard control requirement (Nate, Dec 4, 2026): the New 3DS C-stick is
the RIGHT stick (camera), the circle pad is the LEFT stick (movement)
— the PS2 dual-analog layout. See SS3.

## SS1. What ships in v1

- Selector gains a **WALK entry for village1 only** ("Sandover
  Village — WALK"), alongside the existing fly entries. No config
  swapping: the mode is chosen in the selector, in-harness.
- Jak (chars[1] from setupChars — the same eichar the cast flies)
  becomes the player; Daxter (chars[2], attach=1) rides his shoulder
  exactly as in the bench, so he comes along for free. The rest of
  the cast stays placed and playing its clips — the village is alive
  around the player.
- Spawn: the south path at (0, -30), support probed at y=1.849 on
  the flown B27 bundle (SS2) — open, flat, on the village↔fields
  path, with the farmer/yakow fields ahead and the village behind.
  NOT the retail hut start: the hut floors are interior layers in a
  stacked-surface area (SS2), a poor first ground test.
- Movement: walk/run by stick tilt, turn-toward movement, jump on A
  (gravity arc), follow camera (C-stick orbit, L/R fallback),
  START exits to the selector as today.
- The flyover benches are untouched and remain the measurement
  flights. Walk numbers are labelled so they never mix (SS6).

## SS2. GROUND — the data answer

**What the bundles carry:** no collision section. The J3DL geometry
bundles (and the J3DT/J3DM/J3DA family) contain render data only.
Jak's real collision — the collide mesh the game fills its
collide-cache from — lives in the level DGO data the current
converter pipeline never extracted (the soak re-derivation,
phase1/soak-rederived.md, documents the game's collide system from
the decomp; no extractor for it exists in this tree). Extracting it
is a converter project of its own and is the named long-term fix.

**What ships instead (the task's fallback, with precedent):** ground
sampled from the resident render mesh — the exact method Lane A used
to place the whole cast (phase1/population/analyze.py: ground_probe
over this same bundle reproduced every cast groundY; re-verified on
the flown B27 bundle in this lane: farmer 1.629, yakow-8 1.499,
yakow-10 0.752, all exact).

Three data facts the design is built on (all measured in
phase1/walk/ground_walk_test.py against the flown B27 bundle):

1. **Draw flags carry no category information** — every draw in the
   bundle is flags=0x2605. Water cannot be separated from ground by
   flags. Village1's sea level is y=0 (retail water-vol actors sit
   at y=0; sharkey's swim origin is y=0), so deep water is detected
   by height: support below SEA_Y-1.0 with the feet at the surface
   = a dunk (SS4).
2. **Winding is inconsistent across categories** (the farmer's field
   winds up, a yakow field winds down) — walkable uses |normal.y|,
   Lane A's convention.
3. **The village's houses are entities** (villagea-part) whose
   meshes are not in this bundle; the terrain has holes at their
   footprints (e.g. around (36.6, 20.8) there is no terrain at
   all). The grounded rule therefore treats "no support at the
   destination" as a WALL, never a fall (SS4) — a footprint behaves
   like the solid house it is. (The pre-reissue shrub bundle appears
   to cover some of these points, but that coverage is u16-wrap
   phantom triangles — 25,862 corrupt tris — not ground.)

**Sampling:** support(x, z, ref_y) = the highest triangle surface at
(x,z) with |normal.y| >= 0.50 and surface_y <= ref_y + STEP_UP.
Ref-relative is what makes stacked areas (hut floors, bridges, the
explorer's house) work: surfaces above the player's layer are
invisible to the query. On device the query runs over a uniform 4 m
XZ grid of triangle refs built at walk entry from the resident
chunks' index buffers as flat tri streams (the buffer's triangle
SET is identical with or without the cell partition's reordering,
so one code path serves both) — ~3 MB of regular memory for
village1's 508,695 tris, one grid cell per query, a few dozen
triangle tests per frame. The host gate (SS7) mirrors these rules
bit-for-bit in Python over the same bundle.

**Known v1 limits of render-mesh ground (documented, not hidden):**
no wall collision (vertical faces are excluded by the slope rule,
so a determined player can step through a wall onto the floor
beyond it where layers align — the collide mesh is the fix);
shrub/tree horizontal surfaces can read as ground (a bush top
within step range is steppable); roofs ditto. None of these can
lose the player: the grounded rule never leaves support, and the
airborne rules always land or respawn (SS4).

## SS3. CONTROL — dual analog, the PS2 layout

- **Circle pad (left stick) = movement.** hidCircleRead per frame.
  Deadzone 12 (of ~156 full scale); magnitude normalised to [0,1].
  Tilt < 0.45: walk (eichar-walk) up to 2.4 m/s. Tilt >= 0.45: run
  (eichar-run) up to 6.0 m/s. Movement is camera-relative; Jak turns
  toward the move direction at up to 12 rad/s and moves along his
  facing — the standard third-person scheme the game itself uses.
- **C-stick (right stick) = camera orbit. HARD REQUIREMENT.**
  Read through the proper HID path: the IRRST service —
  irrstInit() at walk entry, irrstScanInput() + irrstCstickRead()
  per frame (3ds/services/irrst.h; hidCstickRead is its macro
  alias). The KEY_CSTICK_* bits are NOT used for the camera — they
  are digital direction bits with no magnitude; the analog state is
  the irrst shared-memory read, and that is what walk mode uses.
  Response, chosen for a pressure nub (small throw, resting jitter,
  no return spring feel): **deadzone 28** (~18% of full scale —
  above the nub's resting noise, below any deliberate push), then
  the remaining deflection is normalised and passed through a
  **signed-square curve** (fine control near centre, full rate only
  at full push). Max rates: yaw 2.2 rad/s, pitch 1.4 rad/s; pitch
  clamps to [-10 deg, +55 deg] relative to the follow height.
  Constants are WALK_CSTICK_* in the source, tunable from hardware
  feel.
  **Proof line:** at walk entry the log records
  `WALK CSTICK irrstInit=<result> n3ds=<0/1>` (device presence via
  APT_CheckNew3DS), and the first frame the nub reads non-zero
  (post-deadzone) logs `WALK CSTICK first=(dx,dy)` — so a hardware
  log proves the nub is being read, not just that the code exists.
  IRRST stays initialised for the app session after first walk
  entry; irrstExit joins the teardown path.
- **L/R = fallback camera orbit** (Old 3DS has no nub): held L/R
  yaw the camera at 1.6 rad/s. ZL/ZR are not used.
- **A = jump** (grounded only). B is unused in v1. START = exit to
  selector (as every flight). D-Pad is unused in walk mode.
- Camera: follow distance 6.5 m, eye height follows pitch around a
  target at player + 1.5 m; the eye is ground-clamped (never below
  terrain + 0.5 m, sampled with the same support query). While the
  player moves and the camera has been idle > 2.5 s, cam yaw eases
  back behind the player's facing at 0.8 rad/s.
- One feel risk is named, not buried: left/right sign conventions
  in this engine have bitten before (the unmirror work). The move/
  camera signs follow the engine's own frustum convention
  (right = cross(fwd, +Y) as in frustumArm); if hardware shows
  mirrored steering it is the one-line WALK_RIGHT_SIGN flip, and
  Nate's first run is the verdict.

## SS4. MOVEMENT / PHYSICS RULES (device == host gate, verbatim)

Constants: SLOPE |ny| >= 0.50; STEP_UP 0.55 m; SNAP 0.90 m;
gravity -22 m/s^2; jump velocity 8.5 m/s (apex ~1.64 m, airtime
~0.77 s); kill plane y < -40; SEA_Y 0.0 (village1).

- Grounded step: try the full XZ step, then X-only, then Z-only
  (wall slide). A step lands only if support exists at the
  destination within [y-SNAP, y+STEP_UP]; then y := support.
  Otherwise the step is blocked (counted). **A grounded player
  never leaves support** — so v1 cannot walk off a >0.9 m drop;
  drops are entered from the air (jump) only. Named simplification
  vs the real game's ledge behaviour; slopes and stairs (drops
  under SNAP per 0.2 m step) follow normally.
- Airborne (after jump, or spawn-in-air which never happens):
  gravity integrates; XZ keeps takeoff velocity with 50% stick
  steering authority; landing when a support surface is at/above
  the feet within the snap band and vy <= 0.
- Respawn (logged `WALK RESPAWN reason=...`, counted): deep water
  (support < SEA_Y-1.0 while feet <= SEA_Y-0.9) or fell out
  (y < -40). Respawn returns to the spawn point, grounded.
- Clip state machine: grounded + speed < 0.1 -> stance; grounded
  moving -> walk/run bank by tilt band; airborne -> jump-loop
  bank. Banks are full AnimClip swaps (SS5); transitions are hard
  cuts at frame boundaries (v1 — no blend machinery exists in the
  harness; the cast's own clips already hard-cut by phase).

## SS5. ANIMATION — what the data supports

From phase1/walk/clip_probe.py over eichar-lod0.j3da (the file the
harness already loads; 95 clips in the art group):

- **eichar-run is IN-PLACE**: the main joint's translation
  oscillates (x ±0.05 m, y bob 0.81..1.17 m), z is exactly 0 at
  every frame, and the cyclic sum of per-frame deltas is exactly
  0. No root motion to compensate — kinematic drive + in-place
  clip is correct as-is.
- Banks: stance = eichar-stance-loop (11 f @ 7.41 fps — the clip
  the cast already plays), walk = eichar-walk (16 f @ 15 fps),
  run = eichar-run (16 f @ 15 fps, 1.067 s cycle), air =
  eichar-jump-loop (8 f, a held pose at constant offset — right
  for a 0.77 s arc; the 41-frame eichar-jump takeoff clip is NOT
  used in v1 because its authored Y arc would double the kinematic
  one).
- Phase locking: run/walk clip phase advances with DISTANCE, not
  wall time (phase = distance / cycle_dist * frames, via a per-char
  t_override in drawChar — the only touch to the shared draw path).
  cycle_dist = 4.27 m (two strides x ~2.13 m) is an estimate from
  the cycle time and Jak's proportions, exposed as
  WALK_RUN_CYCLE_DIST / WALK_WALK_CYCLE_DIST (2.6 m) — foot-slide
  tuning is a hardware-eyes item, stated as such.
- Placement invariant preserved: the player origin sits at
  ground + 1.033 m (the harness's measured eichar feet offset with
  the invmain fold, from the JAK_POS placement), and each bank
  carries its own invmain/fm state (loadAnimClip snapshots the
  full per-clip state loadAnimFor computes; playerSetClip commits
  it at a frame boundary).

## SS6. INTEGRATION (against Build 28's mainline)

Branch base is the B27 tree; B28 (vrun coalescing + stats fix) owns
the mainline. Walk mode's diff surface, kept minimal on purpose:

- runSelector: +1 entry kind (WALK, village1 only); return encoding
  extended (level + NUM_LEVELS for walk). Touches the selector list
  build + main()'s dispatch (flightLoop vs walkLoop).
- New code block (walk section): AnimClip + loadAnimClip +
  playerSetClip; walk grid build/free; walkSupport; walkLoop
  (a sibling of flightLoop reusing its frame scaffolding: input,
  window service call (inactive on village1), cmdbuf gauge,
  printStats cadence, FINAL); sceneRender gains ONE branch
  (walk camera via frustumArm) selected by a walk_active global.
- Char: +1 field (t_override, default -1 = use flight t); drawChar
  consults it. drawAllChars, composeBonesFor, skinChar untouched.
- printStats: the shared STAT/FINAL format gains `runmode=%s`
  (fly|walk). The existing `mode=` field is the data-bundle name
  (it has meant that since the early builds; every verdict parser
  keys on it), so the test-shape label takes a new field rather
  than overloading it — walk numbers can never be read as bench
  numbers.
- bench_seconds does NOT end a walk (walkLoop ignores it; START
  or HOME ends). TEXPROBE is lavatube-flight only; walk is
  village1, no interaction.
- Counters: WALK POS lines at 1 Hz (pos, yaw, cam, grounded, bank,
  support) — the streaming proof's ideal input: a real movement
  trace to replay demand against. WALK FINAL at exit (distance,
  respawns by reason, blocked steps, jumps, airtime).
- B28 merge points: flightLoop (untouched), printStats format
  (one added field), sceneRender camera branches (one added
  branch), the selector. No overlap with coalescing (submission
  path) or the stats-flush change (log discipline unchanged —
  WALK lines use logLine's flight regime, no per-line fflush).

## SS7. GATE

- Host (this note's evidence): clip_probe.py (clip census + root
  motion, above) and ground_walk_test.py — the SS4 rules simulated
  in Python over the flown B27 bundle. RESULTS (ground_walk_test
  .out / _v3.out in phase1/walk/):
  * Fields loop (spawn -> farmer -> yakow-9 -> spawn): COMPLETE,
    17.6 s at run speed, 0 blocked steps, 0 respawns, max ground
    step 0.295 m. The spawn's home territory is fully walkable.
  * Keira -> Samos hut on the correct layer (start ref = Keira's
    floor 34.14): COMPLETE, 0 blocked — the stacked-surface
    support rule picks the right layer.
  * Sea hazard, wade-in from the shore at (-80, 100.86): feet
    descend 1.53 -> 0.06 over ~18 m of seabed, then the
    deep-water respawn fires at (-100.2, 100.86) — wade, dunk,
    respawn, never a fall-through, 0 blocked.
  * NOT proven by auto-walk: the west legs (explorer house, hill
    climb). Both block at the stream channel band (x ~ -20..-30):
    the profiled channel floor sits 2.9-3.8 m below the approach
    layer with banks too steep for the slope rule — under v1
    rules the channel is crossed only where it shallows, or
    jumped into (and a jump-in can trap: exits exceed STEP_UP
    along the profiled stretch — a named v1 limit, SS8; the
    retail collide surface for the stream is shallower than the
    carved render bed, which is exactly the SS2 divergence the
    collide extractor retires). A human routes around this in
    seconds; the auto-walker's straight lines cannot, and the
    gate reports that rather than hiding it.
  * Hole census: 35.5% of 4 m grid points over the village core
    bbox have no support (building footprints + sea + off-terrain
    + steep banks) — all unreachable-by-design under the grounded
    rule (a hole blocks like a wall, SS4).
- Build: the branch compiles under the B27 Makefile/toolchain.
- Azahar: attempted via phase1/walk/azahar-walk.sh — the
  `autowalk=1` config hook (autofirst's sibling: enters WALK
  directly, since the emulator has no pad to inject) stands Jak
  at the spawn with banks/grid/IRRST initialised and the 1 Hz
  POS trace ticking. This VM's Azahar is unreliable for this
  programme (starved runs are the norm since B23) — the report
  states plainly what it did or didn't do. Hardware is the
  verdict, as always; the first hardware card asks for: spawn
  view, a run across the fields, C-stick orbit (the CSTICK
  first= line), a jump, a dunk, and the WALK FINAL line.

## SS8. NOT in v1 (named, not forgotten)

Other levels' walk entries (each needs its spawn + cast + ground
validation; lavatube additionally needs the window keyed to the
PLAYER, not the orbit — that is the streaming proof's build);
wall collision and step-up onto entity geometry; ledge drops while
grounded; swimming; the takeoff/land clips; clip blending; NPC
interaction of any kind. The stream channel can trap a player
who jumps in where its banks exceed STEP_UP on both sides (SS7) —
the v1 answers are walking the channel to a shallow exit or the
collide mesh's step semantics when it lands. The walk loop draws
no bottom-screen HUD in v1 (the shared bottom-UI adoption is its
own lane; the STAT console block still prints as in flights).
The collide-mesh extractor (SS2) retires most of the ground
limits when it lands.
