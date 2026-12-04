# Build 22 — Lane C: line-flushed load-phase logging (design + patch spec)

Dec 4, 2026. Source: `phase1/spike2-b21/source/main.c` (3,647 lines,
`BUILD_NUM 21`). Evidence: Nate's Build 21 log
`~/workspace/user/files/jakp0-s2-log-07a42407.txt` (458,752 B, 2,639
lines + one truncated line) and `phase1/build22-citadel-audit.md`
(Lane B, §0/§4 I-1). **This is a spec, not an implementation** — the
Build 22 tree is owned by a separate lane.

## 1. Current state (measured, not assumed)

### 1.1 The sink

- There is **no `HLog` symbol** anywhere in the b21 tree (grep over
  `spike2-b21/` and `phase1/**/*.c/.h`: zero hits). The one and only
  file sink is:

  ```c
  // main.c:406-424
  static FILE* logFile = NULL;
  static void logLine(const char* s) { if (logFile) fputs(s, logFile); }
  ```

  Every file line in the harness goes through `logLine()` → `fputs()`
  (22 call sites, §1.3). Nothing else writes the log: `texcache.c`
  logs only via the progress callback into `loadProgress()`.
- `printf()` is a **different stream**: stdout → the bottom-screen
  console (`consoleInit(GFX_BOTTOM, NULL)`, `main.c:3557`). It never
  reaches the file. The two paths meet only where code explicitly
  does both — `loadProgress()` (`printf` to console row 21 +
  `snprintf`+`logLine` to file, `main.c:535-541`) and `printStats()`
  (console block + `snprintf`+`logLine`, `main.c:2628-2731`). This
  split is exactly why the screen knew citadel's cast finished
  (row 21 repainted by `printf`) while the file did not.

### 1.2 Open mode and buffering

```c
// main.c:3580-3582 (in main())
logFile = fopen("sdmc:/jakp0-s2-log.txt", "w");
if (logFile)
    setvbuf(logFile, NULL, _IOFBF, 32768); // all log writes stay in RAM until exit (hitch fix)
```

- Mode `"w"` (truncate/create), **full buffering, 32,768 B stdio
  buffer**, set once at boot. No other `setvbuf` in the file.
- `logLine()` deliberately never flushes — the Build 4 hitch fix
  (comment at `main.c:410-420`; full proof in
  `phase1/hitch/diagnosis.md`): a flush whose bytes cross a 512 B
  FatFs sector boundary does a physical SD write on the render
  thread, and at the clean 16.71 ms vs 16.67 ms vblank budget that
  costs exactly one dropped frame. The buffer is flushed only when
  it fills (auto-flush of exactly 32,768 B) or at `fclose(logFile)`
  in `main()` (`main.c:3640-3641`).
- Consequence, verified on the B21 log: the file is **exactly
  458,752 B = 14 × 32,768**, does **not** end in `\n`, and its last
  bytes are the truncated line `LOADPROGRESS Textures 1104/1`
  (of `1104/1216`). Everything generated after the last buffer-full
  flush — the rest of texture preload, all 14 citadel character
  attempts and their `merc LOADFAIL` lines, the config/merc header
  lines, and the death itself — sat in a partially-filled stdio
  buffer in RAM and was lost with the hang. The lost window is
  bounded above by 32,767 B (one partial buffer); the citadel tail
  itself is estimated at only ~5–7 KB (§1.4), i.e. it would have
  survived under *any* per-line flush regime. Build 20 froze at the
  identical byte count for the identical reason (per the brief).

### 1.3 Every `logLine()` call site (22)

| Line(s) | Emitter | Phase |
|---|---|---|
| 541 | `loadProgress()` — `LOADPROGRESS <stage> done/total` | load |
| 823 | `loadRealData()` — `CULL partition …` | load |
| 846 | `loadRealData()` fail block — `GEOFAIL after N chunks lfree=…` | load |
| 1304 | `mercLoadFail()` — `merc LOADFAIL: … stage=… lfree=…` | load |
| 2683, 2697, 2715, 2731 | `printStats()` — header `STAT`/`FINAL`, `FINAL texcache …`, per-char `STAT/FINAL merc=…` ×2 | flight (STAT) / post-flight (FINAL) |
| 3308, 3315 | `loadLevelData()` — `SELECT level=…`, `HEAP level=… lfree=…` | load |
| 3321 | `loadLevelData()` — `LOAD FAILED: …` | load |
| 3385, 3390, 3394 | `loadLevelData()` — `config mode=…`, `build15 level cfg …`, `textures FALLBACK: …` | load |
| 3410, 3416 | `loadLevelData()` — per-char `merc model=…` / `merc FALLBACK: …` | load |
| 3475 | `flightLoop()` — `SHOT … begins` | flight |
| 3586, 3588, 3593, 3595 | `main()` boot header — `JakP0-Build N`, `selector levels found=… (` + per-level fragments + `)\n` | boot |

Call-graph facts the design relies on (all verified in source):

- `loadRealData()`, `loadTextureBundle()`, `texcache_activate()` and
  all four `setupChars*()` are called **only** from
  `loadLevelData()` (`main.c:3304`), which is called from exactly
  one place: the selector loop in `main()` (`main.c:3630`).
- Therefore **every load-phase and every failure-marker line**
  (`SELECT`, `HEAP`, `LOADPROGRESS`, `CULL`, `GEOFAIL`,
  `merc LOADFAIL`, `LOAD FAILED`, `config`, `build15`,
  `textures FALLBACK`, `merc model/FALLBACK`) is emitted inside the
  dynamic extent of that single `main.c:3630` call. `FINAL` lines
  are emitted by `printStats(draws, true)` at `main.c:3487`, after
  the flight loop has broken — outside every timed frame.
- `mercLoadFail()` is **not** throttled and not routed through
  `loadProgress()`: one line per failed character, direct `logLine`.

### 1.4 What one level load actually emits (B21 log counts)

`loadProgress()` call sites vs lines that survive the ~120 ms
present throttle (`main.c:521-533`: first/final of a stage always
emit; mid-stage emits at most one per ~120 ms). Emitted counts below
are counted from the B21 log file itself:

| Level | Geometry calls → emitted | Textures calls → emitted | Characters calls → emitted |
|---|---|---|---|
| village1 (legacy textures) | 18 (0/17 + 17) → **15** | 1,014 (0 + 1,013) → **2** (0 and final only — conversion outruns the throttle) | 15 (0/13 + 13) → **14** |
| village2 (texcache, 737) | 19 → **17** | 93 callbacks (1 per 8 entries + final, `texcache.c:475-484`) → **23** | 10 (0/9 + 9) → **10** |
| lavatube (failed) | 35 → **15** (0…20/34, then `GEOFAIL`) | — | — |
| citadel (texcache, 1,216) | 18 → **15** | 153 callbacks → **56 emitted before the file froze** (last complete: `1088/1216`; truncated: `1104/1…`) | 15 (0/14 + 14) → **0 in file — all lost** |

Notes on the brief's "17 + ~76 + 14" for citadel: geometry is 17
chunks (18 calls incl. the 0-line, 15 emitted); characters are 14
steps (15 calls incl. the 0-line); textures have no fixed emitted
count — it is throttle- and load-speed-dependent (56 emitted by
entry 1104 of 1216; a completed citadel preload projects to ~60).
Any costing must use emitted lines, not raw call sites, for
`LOADPROGRESS`, and raw call sites for the unthrottled markers.

**Citadel load total (worst case, completed):** `SELECT` 1 + `HEAP` 1
+ Geometry 15 + Textures ~60 + Characters 15 + `merc LOADFAIL` up to
14 + `config`/`build15` 2 + `merc model/FALLBACK` 14 ≈ **122 lines,
≈7–8 KB** (LOADPROGRESS ≈28–31 B/line; LOADFAIL ≈95 B; merc ≈230 B).
Lane B's independent estimate was ~110 lines/load
(`build22-citadel-audit.md` §4 I-1) — same order, same conclusion.

### 1.5 Flight-phase volume (the thing that must stay free)

- `flightLoop()` calls `printStats(draws, false)` every **30 frames**
  (`main.c:3479-3480`) and `printStats(draws, true)` once at exit
  (`main.c:3487`).
- Per `printStats` call: 1 header line + **2 lines per loaded
  character** (+1 `FINAL texcache` line on the final call in
  texcache mode). Worst observed cast (village1, 13 loaded):
  **27 lines ≈ 4.9 KB per call** (measured: village1 segment flight
  bytes ≈ 298 KB over 61 calls). B21 village1 flight: 60 STAT calls
  + 1 FINAL = 1,647 lines. Village2 (6 loaded): 13 lines/call,
  59 STAT + 1 FINAL.
- Cadence: at B21's measured ~50 ms/frame, a STAT call lands every
  ~1.5 s (≈18 lines/s); at a clean 60 fps it would land every 0.5 s
  (**54 lines/s, ~9.8 KB/s**). Plus ≤4 `SHOT` lines per village1
  flight (0 on generic-orbit levels).
- Today's flight cost is already not literally zero: the 32 KB
  buffer auto-flushes roughly every ~7 STAT calls (~210 windows,
  per the hitch doc) — one physical write burst per ~32 KB, the
  accepted B4+ behaviour. Any option that flushes *per line* in
  flight multiplies that by ~27× per call and re-creates the
  convicted Build 2 hitch (§2).

### 1.6 Per-flush cost evidence — what the repo does and does not have

- **No direct per-flush millisecond measurement exists anywhere in
  `phase1/`** (searched: hitch, streaming, build17, citadel lanes).
  Say so plainly; do not invent one.
- What exists: (a) the hitch diagnosis's exact byte-offset model —
  an `fflush` costs a physical SD write **only when the bytes it
  pushes cross a 512 B FatFs sector boundary**; non-crossing
  flushes were unmeasurable in frame times; a crossing write on the
  render thread cost one full vblank (frame went 16.71 → 33.4 ms),
  i.e. the write itself is ≪16.7 ms but >0 ms of margin;
  (b) Lane B's planning estimate of **1–5 ms per small SD write** on
  Nate's card (`build22-citadel-audit.md` §4 I-1) — an estimate,
  not a measurement.
- All costs below are therefore bounded as: *flush calls* (exact,
  counted) × *physical writes* (bytes ÷ 512, from the proven FatFs
  model), priced at the stated 1–5 ms/write range, with a worst-case
  column that (pessimistically) prices **every** flush as physical.

## 2. The three options, costed (citadel load = worst case)

### (a) Line-buffered for the whole run — `setvbuf(…, _IOLBF, …)` at `main.c:3582`

- Load: ~122 flushes/load; physical writes ≈ 7.5 KB ÷ 512 ≈ **15
  sector writes** → 15–75 ms per load (range per §1.6); worst case
  122 × 1–5 ms = **0.12–0.61 s** per load. Fine.
- Flight: **not fine.** Every STAT burst becomes 27 flushes and
  ~4.9 KB ÷ 512 ≈ **10 physical writes charged to the frame after
  `printStats`** (it runs after the timing snapshot — the hitch
  mechanism verbatim): 10–50 ms of SD work per burst, every 30
  frames. At B21's ~50 ms/frame that is a visible MAX spike and a
  +0.3–1.7 ms AVG pollution on every window; on any level that
  reaches clean 60 fps it is 1–3 dropped frames per STAT call,
  forever — the Build 2 bug reintroduced at ~10× the write count.
  FINAL/SHOT flushes under (a) are harmless; the STAT path alone
  disqualifies it.
- Diff: 1 line. Cheapest to write, most expensive to fly.

### (b) Unbuffered during load phases only — `_IONBF` in, `_IOFBF` out

- Load: one `f_write` per `fputs` ≈ 122 writes/load (plus the 3
  boot-header fragments if toggled early — they are not in the load
  window). Physical writes still ≈15 by the FatFs sector model;
  same 15–75 ms expected, same 0.12–0.61 s worst case as (a)/(c).
  No load-cost advantage over (c) — unbuffered stdio does not force
  FatFs→card per call; it only removes the stdio layer (c) keeps.
- Flight: zero cost **if** the restore happens. But the toggle has
  two exit paths in `loadLevelData()` (success return and the
  `LOAD FAILED` return, `main.c:3320-3324` vs the tail return) plus
  the synthetic-selector path to not touch — a missed restore
  silently degrades the whole session to option (a)'s flight cost.
- Portability risk (deciding): the C standard permits `setvbuf()`
  only before any I/O on the stream; newlib's behaviour when
  re-buffering a stream that has already been written to (and whose
  buffer holds unflushed data) is not something this harness has
  ever exercised — a failed/ignored re-buffer would either lose the
  header bytes or silently keep the old mode, and the failure would
  only be discoverable on hardware. The spec would have to mandate
  `fflush` before each toggle anyway, at which point (b) is (c)
  with extra undefined behaviour.

### (c) RECOMMENDED — `fflush` per line while a load-phase flag is set; markers always covered; buffered otherwise

- Mechanism: one `static bool` consulted inside `logLine()`; set for
  the dynamic extent of the `loadLevelData()` call, and for the
  duration of a `final=true` `printStats()` call. No `setvbuf`
  change (the 32 KB `_IOFBF` stays), no call-site changes anywhere
  else — §1.3's call-graph facts guarantee `HEAP`, `GEOFAIL`,
  `merc LOADFAIL`, `LOAD FAILED`, `config`, `merc model/FALLBACK`
  all fall inside the load window automatically, and `FINAL` is
  covered by the printStats toggle. The boot header gets one
  explicit `fflush` (§3, item 4).
- Load cost: **122 `fflush` calls per citadel load** (fewer for
  every other level: village2 ≈85, lavatube-fail ≈18, village1 ≈47
  by the same counting). Physical writes ≈15/load → **expected
  added load time 15–75 ms**; pessimistic every-flush-physical
  bound **0.12–0.61 s**, against a multi-second citadel preload
  (1,216 texture installs + 30.6 MB geometry reads) — under 1% in
  expectation, and loads are not a timed measurement. Flushes land
  between work units (after a chunk/texture/character completes),
  never inside one.
- Flight cost: **exactly B21's** — flag is off, `logLine()` is
  byte-for-byte today's `fputs`, STAT bursts pay nothing, the
  ~32 KB auto-flush cadence is unchanged. The `final=true` toggle
  adds ≤28 flushes once per flight, after the last timed frame:
  zero measurement impact, and it guarantees a completed flight's
  FINAL block survives a later hang (in B21, village2's FINAL only
  reached the card because later loads pushed the buffer past a
  boundary — luck, not design).
- Selector/idle cost: zero (flag off; header flush is once at boot).

## 3. Failure-mode argument (why (c) is the requirement, not a nicety)

After a hard hang there is no `fclose`, no atexit, no crash handler
that flushes — B20 and B21 both prove the process simply stops.
Survival of a line is therefore decided **at the moment the line is
emitted**, by whether a flush follows it. Under (c):

- Every load-phase line is flushed by the `logLine()` call that
  emits it, so the file on the card contains **everything up to the
  last completed stage line** — the exact evidence whose absence
  made the citadel death un-diagnosable from the log (the 14
  `merc LOADFAIL`/model lines and the true last texture count).
- A hang *inside* a stage loses at most the in-flight unit's own
  not-yet-emitted line — which is correct: that unit never
  completed. The last line in the file names the last thing that
  finished; the stage that never prints is the suspect. That is
  precisely the discriminator Lane B's I-1/I-5 instrumentation
  (§4 of the citadel audit) is designed around.
- Residual exposure, stated honestly: `fflush` pushes stdio→FatFs;
  under the repo's proven sector model the card receives every full
  512 B sector, so at most a **<512 B tail** (the last 1–2 short
  lines) could still sit in FatFs's sector window at hang time.
  The verification in §4 tests this empirically; if a kill test
  ever shows a flushed line missing, the escalation is to add
  `fsync(fileno(logFile))` after marker lines only (LOADFAIL /
  GEOFAIL / FINAL / HEAP) — ~17 syncs per load, flight still
  untouched. Do **not** pre-emptively fsync per line.

## 4. Exact patch spec (against `spike2-b21/source/main.c`)

Headline size: **~14 lines of code changed/added across 4 touch
points in one function cluster + 2 toggle sites, plus comments.**
No signature changes, no call-site changes, no `texcache.*` changes,
no `setvbuf` change.

1. **`logLine()` — `main.c:406-424`.** Add the flag next to
   `logFile` and the conditional flush; replace the stale
   "NO fflush here" comment with the two-regime explanation (flight
   discipline unchanged; load regime new):

   ```c
   static FILE* logFile = NULL;
   // Build 22 (flush spec): true only inside loadLevelData()'s
   // dynamic extent and during printStats(final=true) -- see the
   // toggles in main() and printStats(). While true, logLine
   // flushes per line so a hard hang during a load cannot take
   // the evidence with it (Builds 20/21 both froze at exactly
   // 14 x 32768 B, losing the whole citadel cast + death).
   static bool log_flush_load = false;

   static void logLine(const char* s)
   {
       // Flight regime (flag false) is the Build 4 hitch fix,
       // unchanged: no fflush, 32 KB buffer, fclose at exit --
       // a sector-crossing flush on the render thread costs a
       // dropped frame (phase1/hitch/diagnosis.md).
       // Load regime (flag true): loads are not timed and a hang
       // loses everything unflushed, so flush per line; cost is
       // ~122 flushes / ~15 physical sector writes per citadel
       // load (phase1/build22-flush-spec.md).
       if (logFile)
       {
           fputs(s, logFile);
           if (log_flush_load)
               fflush(logFile);
       }
   }
   ```

2. **Load-phase boundary — the single call site in `main()`,
   `main.c:3630`.** Toggle around the existing call (covers both
   `loadLevelData()` returns and every emitter in §1.3; the
   synthetic path at `main.c:3622-3628` is deliberately outside):

   ```c
   const LevelDef* lv = &LEVELS[sel];
   applyLevel(lv);
   log_flush_load = true;               // Build 22: load window opens
   bool loaded = loadLevelData(lv);
   log_flush_load = false;              // Build 22: flight stays buffered
   if (!loaded)
   ```

   (Adjust to the exact surrounding `if (!loadLevelData(lv)) { … }`
   shape: hoist the call into `loaded`, keep the existing
   `unloadLevel(); continue;` body.)

3. **`FINAL` coverage — `printStats()`, `main.c:2624`.** At function
   entry/exit, only for the final call (emits at `main.c:3487`,
   after the flight loop breaks; no timed frame follows):

   ```c
   // first lines of printStats():
   bool saved_flush = log_flush_load;
   if (final)
       log_flush_load = true;  // FINAL block must survive a later hang
   // …and as the last statement before the closing brace,
   // after the win_* resets:
   log_flush_load = saved_flush;
   ```

4. **Boot header — `main()`, after the header block ending at
   `main.c:3595`** (`logLine(")\n");` / closing brace of the header
   block): add one line so the banner survives even a hang in the
   first selector/load:

   ```c
   if (logFile)
       fflush(logFile); // Build 22: banner on card before any load
   ```

Explicitly **not** in this patch: `setvbuf` line 3582 (keep
`_IOFBF, 32768`), all 22 `logLine` call sites, `loadProgress()`'s
throttle, `texcache.c` (its progress callback lands inside the load
window via `loadLevelData` → `texcache_activate`), and any fsync
(§3 escalation only, gated on §5 evidence).

## 5. Verification (must prove the tail survives a mid-load kill)

Host/Azahar (primary — no hardware round-trip needed):

1. Setup: SD image with **only** the citadel bundle set present
   (worst case, longest load), `config.txt` with `autofirst=1`,
   `bench_seconds=90`. Run the B22 build under Azahar.
2. **Kill test A (mid-textures):** watch the bottom console; the
   moment row 21 shows `Textures` past ~50%, `kill -9` the Azahar
   process (simulated hard hang — no cleanup runs). Inspect
   `sdmc:/jakp0-s2-log.txt`:
   - file size is **not** a multiple of 32,768;
   - file ends with `\n` (last line complete);
   - the file's last `LOADPROGRESS Textures d/1216` has `d` equal
     to (within one throttled emit of) the value on screen at kill;
   - no `STAT`/`FINAL` lines exist (flight never started).
3. **Kill test B (mid-characters):** repeat, killing while row 21
   shows `Characters k/14`. The file must contain `Characters`
   progress through ≥ k−1, every `merc LOADFAIL` for characters
   attempted before the kill, and (post-cast kill variant) all 14
   attempts plus the `config mode=…` and `merc model/FALLBACK`
   lines — the exact block B21 lost.
4. **Negative control:** run kill test A against the **B21** binary
   on the same image: file size is a multiple of 32,768 and the
   tail lags the screen — confirms the test can actually detect
   the bug it claims to fix.
5. **Flight regression:** full village1 90 s bench to clean exit on
   B22. The log must contain the complete FINAL block after exit,
   and STAT windows must show B21's pattern (no new periodic
   MAX spikes at STAT cadence — i.e. no ~27-flush bursts in the
   timed loop). Compare `total_AVG`/`total_MAX` against the B21
   village1 FINAL (`total_AVG=50.01`, `total_MAX=162.26`, noting
   B21's MAX is a transition outlier) — any new repeating hitch
   signature fails the build.
6. **Load-time check:** time selector→flight-start for citadel on
   B21 vs B22 (console timestamps / wall clock): delta must be
   < 0.65 s (the §2 worst-case bound); expected < 0.1 s.

Hardware spot-check (one line for the test card): one citadel
attempt on Nate's unit; if it hangs again, the returned log's tail
— not the photo — must name the last completed stage.
