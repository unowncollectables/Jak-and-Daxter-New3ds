# JAK AND DAXTER — Build 84, LANE 7: TITLE/MENU UX + BOTTOM SCREEN

Design lane, read-only. Everything below is a build-lane-ready change
list; no B83 tree file was edited by this lane. Evidence read:
`phase1/spike2-b83/source/{main.c,bottomui.c,bottomui.h,witness_jak.c,
witness_jak.h,gkmanifest.h}`, `scripts/hostgate.sh`,
`tools/rung3/b79-gs-tests.gc`, `programme-support/bottom-ui-spec.md`,
and `phase1/hardware-verdict-build83.md` (esp. §3).

## 0. Current-state facts the spec is built on

- Boot flow today (`main.c`): `bottomUiInit(BUILD_NUM)` → harness
  bottom UI in `BUI_BOOT`; on first launch `main()` auto-selects
  `SEL_BOOT` and calls `gameBoot()`; `gameBoot()` paints the boot
  ladder on the bottom screen (5% probe → 25% KERNEL/GAME/TITLE →
  40% walk → 60% `gk_init` → 75% ARM KERNEL → 95% TITLE.DGO), then
  `gameStartAndShow()` → `play` → `gameLiveLoop()` (the LIVE loop),
  which paints bottom state kicker `LIVE` / headline "The game is
  drawing" / status `LIVE`, and exits on a START press.
- Two defects in that tail, both fixed in §4 below: (a) just before
  `gameStartAndShow()`, `gameBoot()` paints headline "Need play" at
  **0.90 — a backwards step after the 0.95 TITLE.DGO stage**, with a
  stale message (play *is* linked and *is* called now); (b) the LIVE
  bottom state is a non-spec one-off (the shared spec has no LIVE
  state; §3.0 of the bottom-ui spec allows Boot / Loading / Menu-idle
  / In-game / Paused only).
- The harness selector (`runSelector()`: D-Pad moves, A confirms,
  START exits the app) is a **harness** menu, reached only after a
  LIVE session ends. It is not, and must never be presented as, the
  game's title menu. B84's test is passed on the game's own screens
  only; the debug entries in the selector ("…(debug)", "Synthetic
  (debug)", "PROPER proof (debug)") play no part in it.
- The first-launch auto-select of `SEL_BOOT` is **not** an
  auto-launch bypass in the standing rule's sense: it starts the
  DiskBoot ladder whose destination in B84 is the game's own title
  screen, where the player takes over. It must never be extended to
  auto-pick a title-menu entry, auto-start a new game, or auto-load
  a level. Log line `BOOT run=1 trigger=auto-launch` stays as-is
  (it names the harness boot trigger, not a game start).

---

## 1. THE TITLE-PATH UX SPEC — screen by screen, power-on → title → menu

### Screen 0 — HOME menu (before launch)
- Top/bottom: the console's own UI. The title's icon is the Jak
  wordmark icon (unchanged); the banner/SMDH description reads
  Build 84 (labelling bump in §2.4). Nate's only action: launch.

### Screen 1 — Boot / DiskBoot ladder (existing, kept; one fix in §4)
- **Top screen:** the harness boot presentation (`uiPresent` bar
  panel) — never black, no text firehose. It is a loading surface,
  not a game screen, and it retires the moment the game draws.
- **Bottom screen:** shared-spec **Boot/Loading** composition
  (header `JAK AND DAXTER` + `B84` tag right, accent rule, state
  block, black status strip, dim reserved `KEYS` pill):
  - kicker `BOOT` then `LOADING`; headline = stage in plain words,
    in the order already implemented in `gameBoot()`:
    "Starting game" (5%, status `Looking for GAME.CGO`) →
    probe result (25%, counts KERNEL/GAME/TITLE = ok/missing) →
    "Walking CGO" (40%) → "Kernel online" (60%) →
    "ARM KERNEL" (75%) → "Loading TITLE.DGO" (95%).
  - Bar is monotonic within the whole ladder in B84: the current
    final 0.90 "Need play" paint is replaced (§4, item B-2) by a
    0.95 "Loading title" paint, so the bar never steps backwards
    and never shows a stale verdict as a stage name.
  - Failure states stay exactly as implemented (plain words, no
    codes on screen beyond the existing status token):
    "Need game data / Put GAME.CGO on the SD" (status
    `NEED-ISO-EXTRACT`), "No EE memory", "Need ARM objects".
    Full detail goes to the SD log / Witness only (quiet screens).
- **Player input:** none. **Duration expectation:** B83 measured
  boot → BOOT_VERDICT ≈ 5.9 s on hardware; B84 should be in that
  neighbourhood plus whatever the title hookup adds. A bottom
  screen parked on one stage with the bar frozen is a fail only if
  the log shows the ladder stopped — the stage line is truthful
  because it is painted by the step itself, per the spec's
  no-fake-percent rule.

### Screen 2 — LIVE pre-title drawing phase (renamed, see §4)
- **Top screen:** the game's own display loop is running
  (`kernel-dispatcher` per frame, GS rasterised by `gs_raster`).
  Until the title hookup presents the title, the only drawn content
  is the harness HUD line (§2) — in B84 reading
  `3DS PORT - BUILD 84` in the game's font. This phase should be
  **brief** in B84; it is a loading phase, not a destination.
- **Bottom screen:** **Loading** state, kicker `LOADING`, headline
  "Loading title", subline `TITLE.DGO`, bar held at 95% (no
  invented 100% until the title's first frame is actually
  presented), status `Loading title`.

### Screen 3 — THE TITLE SCREEN (B84's headline)
- **Top screen:** the game's own title presentation, drawn by the
  game's code through its own display loop — the title artwork /
  logo and its prompt/menu as the game itself composes them (from
  TITLE.DGO's `title-start` path). No harness-drawn substitute, no
  harness text over it: the `gk-b79-hud` overlay call (§2.3) must
  stop once the title's first frame is presented, or a stray
  harness line will sit across the game's title.
- **Bottom screen:** the new **BUI_TITLE** state (§4): header +
  `B84` tag + accent rule, state block **empty** (the shared spec's
  Menu/idle quiet zone), status strip reading `Title`. Nothing
  else. No counters, no frame numbers, no log lines — if Nate has
  to read the bottom screen to know the title works, the title
  doesn't work.
- **What "arrived" means, mechanically:** the bottom status flips
  `Loading title` → `Title` in the same frame window as the first
  title frame on top. That flip is the build lane's receipt that
  the title-presented signal exists and is wired (see §4, item B-3).

### Screen 4 — The title menu (player navigates)
- **Top screen:** the game's own menu, selection highlight owned by
  the game. The bottom status changes to `Main menu` on the first
  accepted menu input (state stays BUI_TITLE; status line only).
- **Inputs the menu needs — this is a hard requirement, not a
  hope:** the game's pad path (`service-cpads` inside the display
  loop) must receive, from the 3DS pad, at minimum:
  1. **Move** — D-Pad up/down (and/or left stick): highlight moves
     one entry per press, visibly, on the top screen.
  2. **Confirm** — the button the title lane maps to the PS2 pad's
     confirm (Cross equivalent; on the 3DS pad this is the A button
     position in the harness's existing convention — the title lane
     owns the exact mapping, this lane owns the requirement):
     activates the highlighted entry and the game advances to its
     own next screen (options screen, new-game start, etc.).
  3. **Back/cancel**, if the opened sub-screen offers one in the
     original game: returns to the title menu.
  If Move or Confirm does not reach the game, B84 has not met its
  headline no matter how good the title looks — a title you can
  only watch is B83 again with better art.
- **The START conflict — must be resolved by the build lane:**
  `gameLiveLoop()` currently breaks out of the loop on *any* START
  press (`hidKeysDown() & KEY_START`). If the game's title uses
  START (the classic press-start prompt, or a menu confirm), the
  harness will eat the press and exit LIVE before the game sees it.
  Required behaviour for B84:
  - While the title/menu is up, START belongs to the **game**.
  - The harness exit becomes **hold START for ~1 s** (≥60
    consecutive frames with KEY_START held in `gameLiveLoop()`),
    which no normal menu press resembles. Bottom subline/status
    wording for the exit is therefore "Hold START: back to menu"
    — and it appears **only** in the pre-title Loading state, not
    on the title screen itself (quiet zone rule).
  - Nate's test card must say exactly this: *tap* START = the
    game's; *hold* START ≈1 s = back to the harness selector.

### Screen 5 — Leaving the title (into a game load, if the title lane lands it)
- Confirming the game's start entry transitions the bottom screen
  to the existing **Loading** state via the existing helper
  (`loadProgress()` in `main.c` already paints
  `LOADING / Loading level` + stage + bar through
  `bottomUiSetLoad`); top screen shows whatever the game draws
  during its load. If B84's title lane stops at the menu (no level
  load wired), this screen is out of scope and the test ends at
  Screen 4 — say so on the test card rather than implying more.

### What "WORKING" looks like for Nate's test (pass definition)
Nate does nothing but install, launch, and use the pad:
1. Launch → bottom ladder runs, bar never goes backwards, no
   screen is ever black or filled with scrolling text.
2. Within a short wait the top screen shows the **game's own
   title** (not the yellow HUD line alone, not the harness
   selector). The HUD line, if still visible anywhere, reads
   **BUILD 84**.
3. Bottom screen at that moment: header + `B84`, empty middle,
   status `Title`.
4. Nate presses D-Pad: the **game's** menu highlight moves.
   Status line becomes `Main menu`.
5. Nate presses Confirm on a non-destructive entry (e.g. an
   options/language screen if the game offers one): the game
   changes screen; Back returns him to the title menu.
   (If the title's only entry is game-start, he confirms it and
   Screen 5's loading state is the pass evidence.)
6. Nate **holds** START ~1 s: LIVE ends cleanly, harness selector
   returns; a short START tap at the title must **not** do this.
7. Logs returned: `jakp0-s2-log.txt` (console log; `LIVE end
   frames=…` + `EXIT clean` expected) and `jak-84-witness.log`
   (§3's acceptance checks run on it).
Any of 2/4/5 failing = B84's headline fails, regardless of gate
results. A static title that never responds is the B83 verdict
("it never seemed to move from here") in a new costume.

---

## 2. THE BUILD-STRING BUMP — "3DS PORT - BUILD 79" → "BUILD 84"

### 2.1 Source of the string (found, exact)
- **The literal lives in one place only:**
  `~/workspace/jak-proper-work/tools/rung3/b79-gs-tests.gc`, line 10,
  inside `(defun gk-b79-hud () …)`:
  ```lisp
  (draw-string-xy "3DS PORT - BUILD 79" buf 32 24 (font-color yellow) (font-flags shadow kerning))
  ```
  A tree-wide + repo-wide search for `3DS PORT` / `BUILD 79`
  returns only this file and the generated manifest comment below.
  It is **not** in any `gklite/*.gc` in the tree, and **not** in C.
- How it reaches the screen: `scripts/hostgate.sh` appends this
  file to the gate corpus when the tree carries the marker
  `gensrc/.b79-gs` (the B83 tree does; the B84 tree must keep it):
  it is catted into `$OUT/regen/corpus-gate.gc` after the ladder
  corpus + `w64-tests.gc` + `a8-tests.gc`. `goalc-armv6-slice`
  compiles the corpus and emits the string as a GOAL static —
  recorded in the generated manifest as
  `image static 8921: offset 723968 (3DS PORT - BUILD 79)`
  (`source/gkmanifest.h`, comment block). `gameLiveLoop()` calls
  `gk-b79-hud` every frame, so the game's own font code
  (`draw-string-xy`) renders it into the frame's debug bucket.

### 2.2 The exact change (build lane)
1. In `tools/rung3/b79-gs-tests.gc`, change the literal only:
   `"3DS PORT - BUILD 79"` → `"3DS PORT - BUILD 84"`.
2. **Do not rename anything.** The function name `gk-b79-hud` is
   referenced by name from `source/main.c` (`gk_func_value("gk-b79-hud")`
   in `gameLiveLoop()`) and from `gensrc/hostgate.c` (the GS79 gate
   check). The "b79" in the name is a birth-build label, like
   `gk-b79-font-setup` beside it; renaming breaks both call sites
   and the gate. Same for the file name and the `.b79-gs` marker.
3. **Do not hand-edit the generated files.** `source/gkmanifest.h`
   is headed "generated by goalc-armv6-slice; do not edit", and
   `source/gkslice.s` is regenerated with it. The rebuild path is
   the normal one:
   - `scripts/hostgate.sh` (with `scripts/common.sh` TREE pointed
     at `spike2-b84`): rebuilds `corpus-gate.gc` (now containing
     BUILD 84), runs
     `goalc-armv6-slice --corpus … --out-slice gkslice.s
     --out-manifest gkmanifest.h --seed-symbols
     tools/opengoal/seed-symbols-b35.txt`, legalises the slice
     (`tools/opengoal/legalize_slice.py`), and copies both outputs
     into `$TREE/source/` (with the existing `*/`-escaping sed on
     the manifest's static previews). It also deletes the stale
     `build/{gklite,gkslice,gmath}.o` so the device build cannot
     link a stale slice (the B59 lesson, already in the script).
   - Then `scripts/build.sh` / `build.ps1` as usual.
4. Verification greps for the build lane, in order:
   - `grep '3DS PORT' $OUT/regen/corpus-gate.gc` → BUILD 84.
   - `grep 'image static' $TREE/source/gkmanifest.h | grep '3DS PORT'`
     → `(3DS PORT - BUILD 84)`.
   - Hostgate tail still `verdict=ALL-PASS`, including the GS79
     summary line (it exercises `gk-b79-hud`).

### 2.3 Is the string load-bearing anywhere else? No — with two notes
- The replacement is the **same length** (two digits → two digits;
  the string is 19 chars either way), so the static's size and the
  statics layout do not move: expect image static index **8921**
  and offset **723968** unchanged, and the GK census **identical
  to B83** (`syms=4866 funcs=4901 types=557 statics=724084
  fixups=20438`). If the B84 census differs, the drift came from
  something else — flag it, don't attribute it to this change.
- The manifest line is a **comment preview**; nothing in C parses
  it. `gk_static_8921` in `gkslice.s` is a different artefact of
  the slice numbering (a numeric static) — do not "fix" it by
  hand; it regenerates.
- HUD-over-title note (also §1 Screen 3): `gk-b79-hud` is called
  unconditionally at the top of every `gameLiveLoop()` iteration.
  For B84 the build lane must gate that call on "title not yet
  presented" (flag/signal owned by the title lane) so the BUILD 84
  line is the pre-title drawing phase's content and does not
  overlay the game's title once it exists. The string bump itself
  is independent of that gating.

### 2.4 Labelling bumps that ride along (standing three-places rule)
Per `docs/LOCAL-SETUP.md` §4, in the new `spike2-b84` tree:
`BUILD_NUM 83 → 84` in `source/main.c` (line ~383),
`APP_DESCRIPTION := Build 84 (…)` in `Makefile`,
`BUILD_NUM=84` in `build-cia.sh`. These drive the bottom-screen
`B84` tag (`bottomUiInit(BUILD_NUM)`), the log banner
(`JakP0-Build 84 …`), the Witness tag/file (`JAK/84`,
`jak-84-witness.log`) and the CIA version — all already
parameterised; no code change beyond the three numbers.

---

## 3. THE WITNESS LIVE-STAMP FIX — closing the B83 §3 gap

### 3.1 The gap, precisely
B83 verdict §3: during the entire LIVE phase the Witness snapshot
cell parked at `wp=BOOT_VERDICT(25)` — 6,096 samples, all
`frames=0 draws=0 live=STILL` — because **nothing in the LIVE loop
ever stamps the cell**. Confirmed in the B83 source: the only
`JakWitnessStamp` call sites are the flight/walk loop
(`main.c` ~9955–9993), `texcache.c` (UPLOAD), and
`JakWitnessStamp(JAK_WP_BOOT)` in `main()`. `gameLiveLoop()`
(`source/main.c`, ~11367–11415) contains **zero** stamp calls,
while it is the loop that actually ran for 94,169 hardware frames.

The cell's semantics already fit: in `witness_jak.c`,
`jakw_stamp()` increments `iFrames` on `JAK_WP_SWAP_RET` and
`iDraws` on `JAK_WP_SUBMIT`, sets the engine waypoint/dwell, and
bumps `ulSeq` last. The sampler (250 ms wake) then reports
`live=FLOW` whenever `iFrames` advanced. No witness-side change
is needed — only a stamp site in the LIVE loop.

### 3.2 The exact hook (build lane)
In `source/main.c`, function **`gameLiveLoop()`**, immediately
**after** the successful present and the existing counter
increment — i.e. directly after the lines

```c
        gspWaitForVBlank();
        frames++;
```

insert (throttled to 1 Hz at the loop's ~60 fps, so the cell is
stamped at low rate and the sampler's FLOW/STILL discrimination
gets a clean 1-per-second heartbeat):

```c
        if ((frames % 60) == 0)
        {
            JakWitnessStamp(JAK_WP_SUBMIT);   /* draws: one submitted frame batch */
            JakWitnessStamp(JAK_WP_SWAP_RET); /* frames: one presented frame     */
        }
```

- Order matters: SUBMIT first, SWAP_RET second, so each ring entry
  and snapshot that carries the new `frames` value also carries
  the matching `draws` value (both counters advance together,
  1 per 60 real frames).
- Placement matters: after `gfxScreenSwapBuffers(GFX_TOP, …)` +
  `gspWaitForVBlank()` the frame is genuinely presented — this is
  a swap-*return* stamp, not a hope. Do not move it next to the
  existing `frames % 300` log stamp; the log cadence (5 s) is too
  slow to prove advance on the sampler's dwell maths, and the two
  instruments stay independent.
- Cost: two plain volatile stores + a sequence bump, 60× less
  often than the per-frame stamps the flight loop already pays.
  No allocation, no formatting, no I/O — inside the Witness
  design's stamp contract (`witness_jak.h`: "plain stores; safe
  at every named site"). `witness_jak.h` is already included by
  `main.c` (the BOOT stamp compiles today), so no include change.
- Semantics to state on the test card / in the worklog: Witness
  `frames=`/`draws=` in LIVE are **stamp counts = real LIVE
  frames ÷ 60**, by design of the throttle. The console log's
  `LIVE frame=` / `LIVE end frames=` remains the true frame count.
- Do **not** use the reserved `JAK_WP_DISPLAY_CALL` (26) for this:
  it does not advance `iFrames`/`iDraws`, so the sampler would
  still read `frames=0 draws=0`. (If the title lane wants a K7
  stamp at the `play` call in `gameStartAndShow()`, that is an
  addition, not a substitute.)

### 3.3 Acceptance (next hardware run, `jak-84-witness.log`)
- W31 lines during LIVE no longer park: `wp=SWAP_RET(5)`,
  `engdwell` stays < 1000 ms, `live=FLOW` on the emitted
  heartbeats (sampler emits ~every 5 s while flowing).
- `frames=` and `draws=` are equal and increase by ~5 per emitted
  W31 heartbeat (~1 stamp/s × 5 s), monotonically, for the whole
  session — including while the title/menu is on screen, which is
  exactly the phase B83 could not prove was alive.
- Cross-check: final Witness `frames=` ≈ console log
  `LIVE end frames=` ÷ 60 (±1 for the partial first minute).
- `W31RING` park dumps stop appearing for the LIVE phase
  (they fire at 2 s of engine stillness; a stamping loop never
  parks). Their reappearance in a future run = the loop really
  stopped, which is the discrimination this fix buys.

---

## 4. BOTTOM-UI TITLE STATE — exact changes to `bottomui.c/.h` + call sites

Spec basis: bottom-ui spec §3.0 "Menu / idle" (header present,
state block EMPTY, status strip = one live line) and §5 redraw
discipline (redraw on change only — already honoured by
`bottomUiPresent()`'s dirty flag; no change needed there).

### B-1. New state (`source/bottomui.h`)
Append to the `BottomUiState` enum (append, don't insert — the
existing values' numbering is untouched):
```c
    BUI_PAUSED,
    BUI_TITLE   /* Build 84: game's own title/menu on top; quiet zone below */
```
No new API functions are needed: the state is driven entirely by
the existing `bottomUiSetState` / `bottomUiSetStatus`.

### B-2. Fix the boot-ladder tail (`source/main.c`, `gameBoot()`)
Replace the stale pre-`gameStartAndShow()` paint
(headline "Need play", status `NEED-PLAY`, load 0.90) with:
```c
    bottomUiSetHeadline("LOADING", "Loading title", "TITLE.DGO");
    bottomUiSetStatus("Loading title");
    bottomUiSetLoad(0.95f, "STEP", "title", "PLAY", "ok", "KDISP", "ok");
    bottomUiPresent();
    uiPresent(0.95f, 0.0f);
```
(`bottomUiSetLoad` sets the state to `BUI_LOADING` itself.)
The log lines around it are untouched — `NEED-PLAY` remains a
*verdict* the boot can print in the DGO-failure branch above; it
just stops being painted as the success path's final stage.

### B-3. Title state entry (`source/main.c`, `gameLiveLoop()` + title hookup)
- At `gameLiveLoop()` entry, replace the non-spec LIVE paint
  ```c
  bottomUiSetHeadline("LIVE", "The game is drawing", "START: back to menu");
  bottomUiSetStatus("LIVE");
  bottomUiPresent();
  ```
  with the Loading state of §1 Screen 2:
  ```c
  bottomUiSetHeadline("LOADING", "Loading title", "TITLE.DGO");
  bottomUiSetStatus("Loading title");
  bottomUiPresent();
  ```
  (State is already `BUI_LOADING` from B-2; the headline/status
  calls mark dirty and repaint once.)
- At the title lane's **title-presented** point (the first frame
  in which the game's title is presented — the title lane names
  the exact site; this lane names the required call):
  ```c
  bottomUiSetState(BUI_TITLE);
  bottomUiSetStatus("Title");
  bottomUiPresent();
  ```
- On the first accepted menu input (title lane's input receipt):
  `bottomUiSetStatus("Main menu"); bottomUiPresent();`
  — status line only, state unchanged.
- On return from a sub-screen to the title menu: status back to
  `Main menu` (or `Title` if no input has been accepted yet).
- The Witness stamp of §3.2 lands in the same loop, a few lines
  away; the two changes are independent and commute.

### B-4. Rendering branch (`source/bottomui.c`, `bottomUiPresent()`)
Today every non-`BUI_INGAME` state draws kicker/headline/subline
unconditionally. For `BUI_TITLE` the state block must be empty:
- In the `if (g_st != BUI_INGAME)` block, keep header wordmark,
  `B84` tag and accent rule as-is for all states.
- Wrap the three state-block text draws
  (`drawText(…, g_kicker …)`, `g_head`, `g_sub`) in
  `if (g_st != BUI_TITLE) { … }`.
- No other branch fires for `BUI_TITLE`: it is not `BUI_LOADING`
  (no bar/counters), not `BUI_SELECT` (no item list — the game's
  menu lives on the **top** screen; the bottom never mirrors it),
  not `BUI_PAUSED`.
- Resulting title-state frame: gradient bg, header, rule, empty
  state block, black status strip with accent dot + `Title`
  (later `Main menu`), dim reserved `KEYS` pill — pixel-for-pixel
  the shared spec's Menu/idle composition in Jak colours
  (`#042829 → #065442` bg, `#FF8A2A`/`#FFD23E` accents — the
  constants already in this file).
- Steady-state cost: `bottomUiPresent()` early-outs on
  `!g_dirty`, and nothing in the title state sets dirty per
  frame — zero bottom redraws while the title idles, per spec §5.
  The status changes in B-3 are the only repaints.

### B-5. What does NOT change
- `BUI_INGAME` (status line only), `BUI_PAUSED`, `BUI_SELECT`
  (harness selector only), the `KEYS` pill (drawn dim/inert,
  reserved — spec §4 for Jak), all colour tokens, the 5×7 font,
  and the load-progress helper's existing Loading paints.

---

## 5. Consolidated build-lane change list (headlines)

1. `tools/rung3/b79-gs-tests.gc`: literal `BUILD 79` → `BUILD 84`
   (only edit; no renames); regenerate via `scripts/hostgate.sh`,
   verify manifest static preview + ALL-PASS + unchanged census.
2. Three labelling bumps in the new `spike2-b84` tree:
   `main.c` `BUILD_NUM`, `Makefile` `APP_DESCRIPTION`,
   `build-cia.sh` `BUILD_NUM` — all 83 → 84.
3. `source/main.c` `gameLiveLoop()`: after `frames++`, stamp
   `JakWitnessStamp(JAK_WP_SUBMIT)` + `JakWitnessStamp(JAK_WP_SWAP_RET)`
   every 60 frames (Witness LIVE proof; §3).
4. `source/main.c` `gameLiveLoop()`: START-exit becomes
   hold-START ≥60 frames while the title/menu is up (tap = the
   game's input); gate the `gk-b79-hud` call off once the title
   is presented (title lane supplies the flag).
5. `source/bottomui.h`: append `BUI_TITLE` to the enum.
   `source/bottomui.c`: title state = header + rule + status
   strip only (skip kicker/headline/subline draws).
6. `source/main.c` `gameBoot()` tail + `gameLiveLoop()` entry:
   replace "Need play"/0.90 and the "LIVE / The game is drawing"
   paints with `LOADING / Loading title` at 0.95; on
   title-presented, `BUI_TITLE` + status `Title`; on first menu
   input, status `Main menu`.
7. Test card states the pass definition of §1 verbatim in plain
   words: tap START = game, hold START ≈1 s = exit; logs to
   return are the console log + `jak-84-witness.log`, with §3.3's
   checks named.
