# Build 22 Lane E — Citadel cast audit: first-frame hang mechanism hunt

Dec 4, 2026. Host-side only. Sources: `phase1/citadel/` (conversion +
cast-integration spec + validator outputs), `phase1/spike2-b18-citadel/`
(origin of the cast), `phase1/spike2-b20/` vs `phase1/spike2-b21/`
`source/main.c` (full diff), the shipped Build 21 package staged at
`builds/sdcard-b21/jakp0/`, and the Build 20 hardware verdict
(`phase1/hardware-verdict-build5.md`).

## Verdict up front

**No non-termination mechanism was found in the citadel cast data or
in the loader / anim-evaluator / skinning paths that consume it.**
Every loop in the post-load path is bounded by a compile-time constant
or by a count that was host-verified against the shipped files. The
degenerate-clip candidate (0/1-frame clip → divide-by-zero or
non-advancing evaluator) is **affirmatively excluded** for the 14
placed rows. The first frame is expensive but finite (§4). The
linear pool *is* convicted — on size, by the recovered B21 log's
own HEAP telemetry — and the cast load itself hits that wall
(rows 10–14 predicted LOADFAIL/absent, §4), but every such failure
in this harness is graceful, so the wall explains a thinner cast,
not the hang. The hang locus the evidence supports is *at or
after* the first frame's submission (GPU/SYNCDRAW stall is the
remaining live suspect); it is not a cast-data mechanism (§5).

One evidentiary caveat that matters for reading the hardware run:
`loadProgress("Characters", 14, 14)` is called **unconditionally**
after the last `loadMercFor`/`loadAnimFor` pair returns, so the
on-screen 14/14 proves all 14 load pairs **returned** — it does not
by itself prove each one *succeeded*. And in this case the pool
arithmetic (§4) predicts several of them **did not**: the per-char
`merc model=…` / `merc FALLBACK:` lines that would settle it were
in the unflushed tail of the log (below).

**The Build 21 log exists** — `~/workspace/user/files/jakp0-s2-log-07a42407.txt`
(2,639 lines: village1 → village2 → lavatube → citadel, in that
order). Its citadel section records `HEAP level=citadel
lfree=31660032`, Geometry 17/17, and Textures progress — and then
the file ends **mid-line** at `LOADPROGRESS Textures 1104/1`.
That is the no-flush discipline made visible: the file on SD holds
only what the 32 KB stdio buffer had flushed when the machine was
power-held; everything after Textures ~1104 (the rest of the
texture lines, all 15 Characters LOADPROGRESS lines, the config
line and all 14 merc/FALLBACK lines, ≈5 KB of text) sat in the
buffer and is unrecoverable. The photo (Characters 14/14) proves
execution ran well past the file's last flushed byte. Same reason
no STAT/FINAL lines exist: the first STAT is only written after
30 presented frames.

## 1. The 14 rows

Order = load order in `setupCharsCitadel()` (spike2-b21 main.c).
Verts/tris parsed host-side from the **shipped** `citadel-merc.j3dm`
in `builds/sdcard-b21/` (file consumed byte-exact: 4,480,783 /
4,480,783 B, 94 models). Joints/K/frames/fps from
`measure_citadel_cast_output.txt` + `validate_citadel_cast_output.txt`
(PASS 14/14). **Every row: `apply_mtx=false`, `fold_invmain=false`,
`matrix_bits=0` (M0/M1 FIXED)** — citadel is the first cast with fold
OFF across the board.

| # | row | model | clip | frames @fps | joints / K | palette (loader) | verts | tris |
|---|---|---|---|---|---|---|---|---|
| 1–5 | babak ×5 (391/392/393/394/396) | babak-lod0 | babak-idle | 15 @9.546 | 47 / 45 | 48 | 3,545 ea | 3,078 ea |
| 6 | Keira (assistant-lavatube-end-3) | assistant-lavatube-end-lod0 | assistant-lavatube-end-idle | 8 @3.750 | 94 / 92 | 95 | 3,880 | 5,156 |
| 7 | cage (blue) | citb-sagecage-lod0 | citb-sagecage-bluesage-idle | 151 @15 | 3 / 1 | 4 | 887 | 488 |
| 8 | blue sage | bluesage-lod0 | bluesage-bluesage-idle | 151 @15 | 92 / 90 | 93 | 3,431 | 3,203 |
| 9 | cage (red) | citb-sagecage-lod0 | citb-sagecage-redsage-idle | 151 @15 | 3 / 1 | 4 | 887 | 488 |
| 10 | red sage | redsage-lod0 | redsage-redsage-idle | 151 @15 | 69 / 67 | 70 | 4,329 | 3,183 |
| 11 | cage (yellow) | citb-sagecage-lod0 | citb-sagecage-yellowsage-idle | 151 @15 | 3 / 1 | 4 | 887 | 488 |
| 12 | yellow sage | yellowsage-lod0 | yellowsage-yellowsage-idle | 151 @15 | 79 / 77 | 80 | 4,326 | 3,457 |
| 13 | cage (green) | citb-sagecage-lod0 | citb-sagecage-green-sagecage-idle | 92 @15 | 3 / 1 | 4 | 887 | 488 |
| 14 | green sage | green-sagecage-lod0 | green-sagecage-green-sagecage-idle | 92 @15 | 74 / 72 | 75 | 4,156 | 5,163 |

Cast totals: **41,395 verts / 37,504 tris** skinned per full-rate
frame; tq storage ≈ 1.87 MB on the malloc heap (largest single:
bluesage 151 f × K 90 × 40 B = 543.6 KB).

### First-of-kind flags (vs the village casts, which fly)

- **Cage rows (7/9/11/13)** — the smallest rigs ever loaded by the
  harness: 3 joints, **K=1** (only the main joint is animated) driving
  151/92-frame clips. Nothing in either village cast has K=1 with a
  long clip (the oracle is K-small but its clip is 1 frame). Checked
  against the evaluator in §2: the K=1 path is sound.
- **Sage+cage pairs at identical transforms** — 8 rows sharing 4
  positions (cage trans verbatim, sage at the same trans, yaw-only
  correction). First time two chars occupy the exact same origin.
  Consequence is visual (co-planar overlap), not structural.
- **151-frame clips** — the longest clips in any cast; they make the
  three coloured sages' tq allocations the largest single anim
  allocations the harness has taken. Finite, malloc-heap, succeeded.
- **Green sage (row 14)** — the Samos trap's third instance: M0 = M1
  = diag(1.5,1.5,1.5) FIXED, 74 joints. Treatment is the established
  one (`apply_mtx=false`, same as village2's sage-bluehut); with
  `matrix_bits=0` the 1.5× matrices are never even read into the
  walk (bones 1/2 are identity under treatment (a)). Not a new
  mechanism, and not a hang candidate: FULL vs ident changes scale,
  not termination.
- **Babak ×5** — same model+clip loaded five times; village1's
  yakow ×5 is the direct precedent. Not first-of-kind.
- **Keira at the exit (row 6)** — 94 joints is *not* a citadel
  record: village2's Keira (hut) is 96 joints, exactly at
  ANIM_MAX_JOINTS, and flies. Her clip is the shortest in the cast
  (8 f) — see §2.
- **`num_chars=14`** — largest cast yet (village1 13, village2 9),
  inside MAX_CHARS 16 (raised in Build 18). `drawAllChars`' stack
  arrays are sized MAX_CHARS. No row has `attach ≥ 0`, so the
  rider/parent path is unused by this cast.

## 2. Data integrity vs the loader caps (all verified host-side)

- **Joint cap (ANIM_MAX_JOINTS = 96):** citadel max is the assistant
  at **94** — 2 spare, and *below* village2's at-cap 96. `loadAnimFor`
  rejects `jc == 0 || jc > 96` and `sel_K > 96` before any allocation;
  all 14 rows pass with margin (next highest: bluesage 92).
- **Palette cap (MERC_MAX_BONES = 128):** loader palette =
  max(merc `max_bones`+1, joints+1), clamped at 128. Citadel max is
  the assistant at **95** — 33 spare. The villages never approached
  this cap either, and citadel doesn't come closer than they did in
  any way that matters (village2 Keira's palette is 97).
- **Clip frame counts — the degenerate-clip hunt:** the 14 clips are
  15 / 8 / 151 / 151 / 151 / 151 / 151 / 151 / 92 / 92 frames (per
  model). **No 0-frame and no 1-frame clip exists in the placed
  set.** The 1-frame clips in citadel's data (evilbro, evilsis,
  citb-robotboss — all 1 f, bind-pose class) belong to models that
  are **not placed and never loaded** (cast-integration.md §2:
  cutscene spawns / boss assembly, excluded by name).
- **Evaluator arithmetic** (`composeBonesFor`, spike2-b21 main.c):
  `phase = fmodf(t * fps, frames)`; `n1 = (n0 + 1) % frames`. With
  every placed clip at frames ≥ 8 and fps finite/positive
  (3.750–15.000), there is no zero modulus, no NaN phase, and the
  blend indices are in-range by construction. The `frames == 1`
  special case (frac forced to 0, the oracle treatment) exists but
  no citadel row reaches it. A hypothetical frames==0 exact-name
  match *would* be hazardous (fmodf by zero → NaN → UB int cast),
  but no such clip is in the set and the fallback selector requires
  `nf > 0` anyway.
- **matrix_bits / frame-matrix treatment:** all 14 rows have
  `matrix_bits = 0` — both frame matrices FIXED, and with
  `apply_mtx=false` on every row, `extractFrameMats`' per-frame
  allocation path (`fm_frame`) is never taken and bones 1/2 are
  identity in the walk. The only per-frame-matrix clip in citadel's
  data (citb-bunny, mbits=2) is not placed. The green sage's 1.5×
  FIXED matrices are stored in `fm_fixed` and never applied.
- **Shipped-file integrity:** all 7 cast `.j3da` files in
  `builds/sdcard-b21/jakp0/` are **byte-identical** to the validated
  `phase1/citadel/artgroup/` files (cmp, 7/7). `citadel-merc.j3dm`
  parses exactly (above). The B21 test card records the data side as
  byte-identical to B20 (CRC-verified 44/44 zip entries).

## 3. Loop-by-loop termination check of the post-load path

Everything that runs between `loadProgress("Characters", 14, 14)`
and the first presented frame was read in spike2-b21:

- `loadLevelData` tail: two fixed `snprintf`/`logLine` calls + a
  `for i < num_chars` merc-line loop. Bounded by 14. `logLine` is a
  bare `fputs` into the 32 KB buffer — no flush, no wait.
- `sceneInitFlight`: no loops over data.
- `flightLoop` frame 1: `C3D_FrameBegin(SYNCDRAW)` →
  `sceneRender` → static draws (`for rep < cfg_repeat` ×
  `for c < num_chunks` × `for d < ch->dcount` — all load-time counts,
  citadel cull=0 so the cell path is inert) → `drawAllChars(t)`.
- `drawAllChars`: bounded by num_chars (14); the rider branch is
  dead for this cast (all attach = −1); rate_div assignment is a
  14×14 scan, once.
- `composeBonesFor` per char: tq blend loop `k < K` (≤ 92), walk
  loop `b ≤ joints && b < MERC_MAX_BONES` (≤ 96) with the parent
  index **clamped by check** (`par <= 0 || par >= MERC_MAX_BONES`
  → local used directly; no parent-chain walking, no recursion —
  a corrupt parent value cannot loop this, it can only misplace a
  bone), palette loop `b < bones` (≤ 95).
- `skinChar` / skin_opt buckets: bucket loops bounded by layout
  counts n1/n2/n3 computed at load from the vertex records; they
  partition vcount (≤ 4,329/row). `GSPGPU_FlushDataCache` is a
  fixed-size flush.
- `bindDrawTexture` → `texcache_bind`: the only `for(;;)` in the
  renderer is inside texcache `enforce_budget`, and it terminates —
  each iteration either returns (resident ≤ budget, or no evictable
  candidate → `best < 0` → return) or evicts one entry, strictly
  shrinking the resident set. It also ran 1,216 times during the
  preload that completed on hardware.

No loop bound in this path is taken from an unverified citadel
value: the counts that bound the frame loops (dcount, vcount,
joints, K, bones, frames) are exactly the numbers in §1/§2, all
host-verified against the shipped files.

## 4. First-frame price (cost, not a hang)

- Static scene: 666,996 tris / 832,704 verts / 17 chunks
  (conversion.md census-exact) — 1.13× village2's 590,437 tris,
  which flies at ~50 ms AVG. Scaling by tris: ~56 ms class.
- Cast: 37,504 tris / 41,395 verts skinned on top. Village2's B20
  FINAL prices 6 chars at ~4.04 ms of skin_total; citadel's 14 rows
  at full rate for indices 0–2 and half rate (rate_div=2) for the
  other 11 price out at roughly **+5–9 ms/frame** amortised.
- Expected first frame: **~60–65 ms** — an ~15 fps flight, ugly but
  finite. Per the brief's rule, this is reported as cost only: no
  term in it grows, repeats, or waits. A slow frame is not the hang.

### The resource wall, priced exactly — the cast load itself hits it

The B21 log's own telemetry settles the Build 21 lane question and
re-prices this section. `HEAP level=citadel lfree=31660032`: the
runtime linear pool is **31,660,032 B (30.2 MiB)** — the 48 MiB
header patch never took effect under the loader (village1's cold
entry reads 31,676,416; every later entry reads exactly
31,660,032, so `unloadLevel` restores the pool in full each time).
Citadel's geometry consumption, parsed from the shipped bundle
(17 chunks, consumed byte-exact): 832,704 verts × 32 B +
2,000,988 indices × 2 B = **30,648,504 B**. Free after geometry:
**1,011,528 B (~988 KiB)**.

Cast linear demand (pos 12 B/v + sbuf 20 B/v + idx 2 B/ic), in
load order, against that remainder:

| after row | cumulative free |
|---|---|
| babak ×5 (131,908 B ea) | 351,988 |
| assistant (155,096) | 196,892 |
| cage-blue (31,312) | 165,580 |
| bluesage (129,010) | 36,570 |
| cage-red (31,312) | 5,258 |
| **redsage (157,626)** | **−152,368 — cannot fit** |
| cage-yellow / yellowsage / cage-green / green sage | also cannot fit (each failure frees its partials, so free stays ~5,258 against requests of 31,312–163,970) |

**Prediction: rows 10–14 (redsage, cage-yellow, yellowsage,
cage-green, green sage) LOADFAILed at a linear alloc stage
(`alloc-src-idx-draws` / `alloc-pos` / `alloc-sbuf`) and were
absent (FALLBACK) in the B21 flight** — with fragmentation risk
starting earlier: this same log shows village2's warrior failing
at `alloc-sbuf` with `lfree=91776`, i.e. requests in this heap
start failing while total free is still ~92 KB, which citadel
crosses during bluesage/cage-red. Rows 1–5 (the Babaks) and the
assistant are safe by a wide margin; bluesage and cage-red are in
the grey zone. The confirming merc/FALLBACK lines are in the
log's unflushed tail and cannot be read back — but the on-screen
14/14 is fully consistent with this outcome, since the progress
call is unconditional (§0 caveat).

This does **not** convert the wall into a hang mechanism: every
one of these failures is graceful by construction (partial
allocations freed, `loaded=false`, char skipped in
`drawAllChars`, flight continues) — village2 flew a full 1,791-frame
FINAL in this very log with three such failures in it. What the
wall does mean: the B21 citadel flight, had it run, would have
shown at most 9 of the 14 rows, and the hang struck a machine
whose linear pool was at its tightest-ever margin (≤5 KB free) —
context for the first-frame suspects in §5, not a cast-data
defect. (The flight path itself allocates no linear memory per
frame.)

## 5. The moving death point — what the B20→B21 diff actually says

Full `diff spike2-b20/source/main.c spike2-b21/source/main.c`
(3,587 → 3,647 lines). The complete change set:

1. `BUILD_NUM` 20 → 21.
2. `loadRealData` failure path: free the in-flight chunk before
   returning + a `GEOFAIL … lfree=` log line. **Failure path only.**
3. `mercLoadFail`: `lfree=` appended to the log format. **Log only.**
4. `loadMercFor`: the combined `alloc-pos-sbuf` failure check split
   into `alloc-pos` / `alloc-sbuf` / `alloc-newslot`, each with
   cleanup identical in effect to B20's combined branch.
   **Failure paths only — the success path is byte-identical.**
5. `loadLevelData`: a `HEAP level=… lfree=…` log line at entry.
   **Log only.**

`texcache.c`, `skin_opt.h`, `skin_asm.s`: **zero diff.** Nothing —
not one line — changed in `setupCharsCitadel`, `loadAnimFor`,
`extractFrameMats`, `composeBonesFor`, `skinChar`, `drawAllChars`,
`loadProgress`/`uiPresent`, `sceneRender`, or `flightLoop`. The
data side is byte-identical (B21 card: CRC 44/44).

**Conclusion: the diff cannot explain a moved death point, because
the premise is partly an artefact.** Per the Build 20 verdict doc's
own citadel section, B20's citadel capture was **not a recorded
hang**: geometry 17/17 and textures 1216/1216 loaded, the cast load
began (Characters 1/14), and the log file *ends mid-line* on the
partial word "LOAD" — judged at the time as "a truncated capture
during the cast load, not a recorded failure… the flight is
unmeasured and needs a re-fly whose log is allowed to close."
Given `logLine`'s no-flush discipline, a captured log's tail is
wherever the stdio buffer happened to be when the capture was
taken, not where execution stopped. B20 and B21 are therefore
consistent with **one** hang located anywhere at/after the cast
load in both builds: B20's evidence simply stops earlier because
the capture did. (Session order also differed in effect if not in
code: in B20 citadel was the 4th level of the launch, after
village1 + village2 + a lavatube attempt — maximum pool residue;
the B21 card likewise flew citadel last.)

What the diff *does* say: B21 was deliberately a measurement build
for the **linear-pool** question, and its instruments worked — the
recovered log (§0/§4) convicts the pool size outright (30.2 MiB
effective, not 48 MiB) and records village2's three failures at
the new split stage name (`alloc-sbuf`, `lfree=91776`) plus
lavatube's `GEOFAIL after 20 chunks lfree=291456`. Its one
functional change — plugging the failed-geometry-load chunk leak —
also did its job in this very run: after lavatube's failed load,
citadel still entered at the full 31,660,032. What the log cannot
show, because of the unflushed tail, is the citadel cast's own
LOADFAIL lines and anything from the flight. A one-line flush
after the cast load in a diagnostic build (or an `fflush` on the
merc-line loop) would put the cast verdict on disk next time a
hang eats the flight; per Nate's no-retest rule that folds into
the next build, not a re-run of 21.

## Bottom line for the parent

- 14-row table: outliers are the **cages** (3 joints / K=1 /
  151-frame clips — smallest rigs, longest clips), **bluesage**
  (largest tq allocation, 543.6 KB), and the **green sage** (1.5×
  trap, correctly treated, inert under apply_mtx=false). No row is
  at or over any loader cap; the assistant's 94 joints are *under*
  village2's at-cap 96.
- Non-termination mechanism in the cast data / evaluator /
  skinning / texcache paths: **none found** — explicitly. The
  degenerate-clip theory is excluded by the data (min 8 frames;
  the 1-frame clips belong to non-placed models).
- B20→B21 diff: failure-path cleanup + telemetry only; success
  path and data byte-identical. The "moving death point" is best
  explained by B20's citadel evidence being a truncated log
  capture (the B20 verdict doc's own judgement), not a hang at
  1–2/14 — one hang, at/after cast load, in both builds.
- The linear pool is **convicted on size, cleared on the hang**:
  the B21 log's HEAP lines prove the effective pool is 30.2 MiB
  (the 48 MiB header patch never took effect), citadel's geometry
  leaves only 1,011,528 B, and the cast arithmetic predicts rows
  10–14 (redsage, both remaining cages' partners — cage-yellow,
  yellowsage, cage-green — and the green sage) LOADFAILed and were
  absent, with bluesage/cage-red in the fragmentation grey zone.
  Those failures are graceful everywhere else in this harness
  (village2 flew 1,791 frames with three in the same log), so the
  wall explains a *thinner cast*, not the hang. Its confirming
  lines are in the log's unflushed tail
  (`~/workspace/user/files/jakp0-s2-log-07a42407.txt`, ends
  mid-line at Textures 1104/1216).
- Remaining live hang suspect: GPU/SYNCDRAW stall on the first
  frame of the largest scene yet (666,996 static + up to 37,504
  skinned tris, submitted after a UI-mode present, with the linear
  pool at ≤5 KB free). It is not in Lane E's cast data.
