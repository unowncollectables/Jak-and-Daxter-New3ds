# JAK AND DAXTER — Build 84, Lane 3: TITLE-SCREEN PATH RECON (read-only)

**Question:** why does B83 sit on one line of boot text forever, and what is the
exact minimal hookup that gets the game to its title screen?
**Answer in one line:** the game is not stuck or waiting — it was never asked
to load the title level. The harness pre-spawns the display process before
calling `play`, which makes `play` skip its entire level-load block; `play`
is also called with `init-game = #f`, so no target is ever spawned; and the
title state's own code (`title-obs.gc`) is not in the ARM corpus at all.
Three independent cuts, any one of which alone prevents a title screen.
Below: the retail flow, our exact state, the ordered hookup, input, risks.

Trees read (all read-only): harness
`~/workspace/jak-proper-work/phase1/spike2-b83/` (`source/main.c`,
`source/gklite.c`, `source/gklite_dgo.c`, `source/gs_ps2.c`,
`gklite/corpus-b61.gc`, `tools/rung3/b79-gs-tests.gc` via
`~/workspace/jak-proper-work/tools/rung3/`); game source
`~/jak-toolchain/jak-project/goal_src/jak1/`. B83 state from
`phase1/build83-worklog.md` + `phase1/hardware-verdict-build83.md`.

---

## 1. RETAIL FLOW — kernel boot → title screen

### 1.1 `play` is the whole boot (level.gc:978, `engine/level/level.gc`)

The C kernel sets `*kernel-boot-message* = 'play` before calling in (the
in-tree proof of the calling convention is the `test-play` macro,
level.gc:1418: `(define *kernel-boot-message* 'play) (load-package "game"
global) (play #t #t)`). Retail therefore calls **`(play #t #t)`** —
use-vis `#t`, init-game `#t`. Then `play` does, in order:

1. `startup-level = (case *kernel-boot-message* (('play) (if
   *debug-segment* 'village1 'title)) (else 'demo))` — retail
   (`*debug-segment*` = `#f`) ⇒ **`'title`**.
2. `(stop 'play)`, sets `*level* play?/border?`, settings border-mode.
3. `(alloc-levels! *level* #f)` (level.gc:834): if `"game"` is in
   `*kernel-packages*`, conses `"art"`/`"common"` onto it, then
   `(load-package "art" global)` — gkernel.gc:75 `load-package` calls the
   C-kernel `(dgo-load "art" … execute-login …)` ⇒ **ART.CGO loads here**
   (font/texture-pool/common art). Then allocates the level heaps:
   `LEVEL_COUNT` heaps of `LEVEL_HEAP_SIZE_DEBUG` (25,600 KiB on PS2;
   PC_PORT redefines the constant to 10,416 KiB in the `#cond` above
   alloc-levels!) from `'global`.
4. `(set-blackout-frames 6)`.
5. **The load block — guarded by `(unless *dproc* …)`** (level.gc:1003):
   `(reset! *load-state*)`; `s4-1 = (level-get-for-use *level* 'title
   'active)` (level.gc:218: alloc-levels!, picks a disposable slot, sets
   info/name/load-name from `lookup-level-info 'title`, then
   `level-status-set! 'loading` → `load-begin` (level.gc:383), which
   builds `"TIT.DGO"` in `*temp-string*` from the level nickname `tit`
   and calls `(dgo-load-begin *temp-string* buf2 buf1 heap-current)`);
   `(load-state-want-levels 'title #f)`, `(load-state-want-display-level
   'title 'display)`, `(load-state-want-vis 'tit)`; then the spin:
   `(while (and s4-1 (or (= status 'loading) (= status 'loading-bt)
   (= status 'login))) (set-blackout-frames 6) (load-continue s4-1))`.
   `load-continue` (level.gc:317) is the OVERLORD-RPC state machine:
   `dgo-load-get-next` → `dgo-load-link` (→ C `link-begin`/`link-resume`)
   per object, `loading-bt` for the final BSP object, then
   `login-begin`/`level-update-after-load` (drawable/art-group login,
   `init-vis`, `load-required-packages`) → status `'loaded`; the
   `'loaded → 'alive/'active` step is `birth` + background-draw-engine
   connection in `level-status-set!` (level.gc:277), which **requires
   `*dproc*` to exist**.
6. `(level-status-set! (level-get *level* 'title) 'active)`.
7. `(on #t)` (main.gc, `on`): sets `*run* = #t`, spawns the display
   process (`process-spawn-function process display-loop :name 'display
   :from *4k-dead-pool* :to *display-pool*`, stored in `*dproc*`), then —
   because a level is now loaded/alive/active — `activate-levels!`;
   **else-branch: `(kill-by-name 'display *active-pool*)` and
   `*dproc* = #f`** (remember this branch; §2).
8. `(when init-game (initialize! *game-info* 'game #f #f))`.

### 1.2 `initialize!` → target → `target-title` (game-info.gc:147, logic-target.gc:1280)

`initialize!` with cause `'game` and no override picks the continue by
(game-info.gc:176-181): boot-message `'play`, not debug ⇒
**`"title-start"`**. It then (mode `'play` branch) spawns a
`process-spawn-function` lambda that does `(stop 'play) (reset-actors
'game) (set-continue! *game-info* <title-start>) (suspend) (start 'play
<continue>)`. `start` (logic-target.gc:1280) spawns the **target**
process (`init-target`); `init-target` sees the continue's
`(continue-flags title)` and does `(go target-title)`
(corpus-b61.gc line 95028 — this dispatch *is* in our corpus).

### 1.3 The title state itself (levels/title/title-obs.gc)

`target-title` (defstate in title-obs.gc) is the title screen's director:

- `:enter` silences music/sfx, disables pause/progress, camera →
  `cam-fixed`.
- `:trans` spool-pushes `"ndi-intro"`.
- `:code`: waits for the memcard slot check; on a normal card it may
  `activate-progress` a memcard screen and waits for it to close; then
  spawns a `logo` process with mode `'ndi` (the Naughty Dog intro),
  waits for it to die, spawns `logo` again with mode `'logo`, then
  `(go target-title-play)`.
- `logo-init-by-other` (title-obs.gc): `'ndi` ⇒ next-anim `ndi-intro`
  (index 3) with command list `(0 want-levels title village1) (5
  want-vis vi1) (5 want-force-inside village1 #t) (6 save) (453
  send-event self blackout)`; `'logo` ⇒ `logo-intro` (index 5) with
  `(0 want-levels title village1) (5 display-level village1 special)
  (5 want-vis vi1) (5 want-force-inside village1 #t) (115
  display-level village1 display-self) (115 save) (115 kill …)` —
  i.e. **the title's backdrop is village1 (VI1.DGO), streamed in behind
  the logo by the art-control spool system**, not by the title level
  itself.
- `logo` `startup` state: waits for its spool anim to be `'active` in
  `*art-control*`, spawns `logo-slave`s (`logo-cam`, `logo-volumes`,
  `logo-black`) + an `othercam`, plays `logo-intro-2`, sends `'wait` to
  its parent (the target), deactivates volumes/black, loops
  `logo-intro`/`logo-loop`.
- On `'wait`, target goes `target-title-wait`. **That state is the
  visible title screen**: `:trans` (title-obs.gc, end of file) builds a
  `font-context` at (80,170) and, for 270 of every 300 frames,
  `print-game-text (lookup-text! *common-text* (text-id press-start)
  #f)` — the blinking **PRESS START** — and on `(cpad-pressed? 0 start)`
  calls `(activate-progress *dproc* (progress-screen title))`.

### 1.4 The menu is `progress`, and it is gated on `*target*`

`activate-progress` (engine/ui/progress/progress.gc:417) is wrapped in
`(when *target* …)`: it spawns the `progress` process `:to creator`,
sets `*master-mode* = 'progress`, `starting-state = (progress-screen
title)`. The title screen of progress (`*game-options*` remap,
progress-draw.gc) is the familiar Load Game / New Game / Options menu;
choosing New Game ends in `(initialize! *game-info* 'game #f
"intro-start")` + `(set-master-mode 'game)` (progress.gc memcard/title
paths). `set-master-mode 'progress` (main.gc) also routes through
`activate-progress … (progress-screen fuel-cell)` for the in-game pause
menu — same process, different screen.

**There is no separate "master process" object in Jak 1.** The
persistent processes at title are: display (`*dproc*`, runs
`display-loop`), target (in `target-title*`), camera (`*camera*` /
cam-master, spawned by `reset-actors`), time-of-day, and (on START)
progress. `*master-mode*` is a symbol (gkernel.gc:271, default `'game`)
plus `*setting-control*` process-masks, driven by `toggle-pause` /
`set-master-mode` in main.gc, both called from `display-loop`.

### 1.5 What the title screen renders

Three layers, all through `display-loop`'s normal frame
(display-frame-start → background/foreground draw engines →
display-frame-finish → `__send-gfx-dma-chain`):

1. **The `title` level's own BSP** — level-load-info `title`
   (level-info.gc:2308): index 24, nickname `tit`, visname `title-vis`,
   music-bank `village1`, mood `*village1-mood*`, sky `#f`, ocean `#f`.
   Its only continue is `title-start` (flags `(continue-flags title)`,
   trans ≈ (-635598.9, 222551.66, 710496.25), `lev0 'title disp0
   'special`, `lev1 'village1 disp1 #f`). Display mode starts as
   `'special`, i.e. the title BSP is the near geometry.
2. **village1 as backdrop** (per §1.3 command lists): VI1.DGO loaded as
   level slot 1, `display-self` from logo-intro frame 115 — Sandover
   village behind/around the logo camera.
3. **The logo drawables**: `logo`/`logo-slave` process-drawables with
   skelgroups `*logo-sg*`, `*logo-volumes-sg*`, `*logo-black-sg*`,
   `*logo-cam-sg*`, `*ndi-sg*` etc. (title-obs.gc top), animated by
   streamed spool-anims (`ndi-intro`, `logo-intro`, `logo-intro-2`,
   `logo-loop`) via `ja-play-spooled-anim` — these need the
   art-control/STR streaming path, and their art groups come from
   TIT.DGO (below). Plus font text (PRESS START) and, after START, the
   progress menu's sprites + font (progress-draw.gc).

So the title is **not** "sprites/font only": it is a real (small) 3D
level + a second streamed 3D level + skeletal logo animation + font.
That matters for scope (§5): our GS path today interprets only the
font/sprite buckets — VU1 MPG/UNPACK/MSCAL are counted and skipped in
gs_ps2.c — so even a perfect hookup will initially show the title's
**text layer** (PRESS START, then menu text) over black/partial
geometry. That is the honest first visible rung, and it is still a
different screen from B83's.

### 1.6 TIT.DGO — what is in it, who asked for it

Contents (authoritative list: `goal_src/jak1/dgos/tit.gd`; sizes from
the B70 gate log quoted in `phase1/dgo-linker-report.md:219`):

| # | object | class in retail file | what it is |
|---|--------|----------------------|------------|
| 0 | static-screen | V3-CODE (3,760 B) | code: static-screen.gc (demo) |
| 1 | title-obs | V3-CODE (22,288 B) | code: title-obs.gc (§1.3) |
| 2 | tpage-1609 | V4-DATA (459,312 B) | texture page |
| 3 | tpage-416 | V4-DATA | texture page |
| 4 | tpage-415 | V4-DATA | texture page |
| 5 | tpage-397 | V4-DATA | texture page |
| 6 | tpage-1499 | V4-DATA | texture page |
| 7 | logo | V4-DATA (352,928 B) | art group (`logo-ag`) |
| 8 | logo-black | V4-DATA | art group |
| 9 | logo-cam | V4-DATA | art group |
| 10 | logo-volumes | V4-DATA | art group |
| 11 | ndi | V4-DATA | art group |
| 12 | ndi-cam | V4-DATA | art group |
| 13 | ndi-volumes | V4-DATA | art group |
| 14 | title-vis | V4-DATA (187,056 B) | title BSP visibility data |

**Who asked for it in retail:** nobody at boot, by name. `play`'s load
block asks for *level* `'title`; `load-begin` derives the filename
`"TIT.DGO"` from the nickname. **Who asked for it in our port:** the
harness itself — `gameBoot()` in main.c (Build 69 block, main.c:11243)
calls `gk_dgo_load_c("TITLE.DGO", GK_DGO_FLAG_OUTPUT_LOAD |
GK_DGO_FLAG_OUTPUT_LOAD_TRUE, &dgo_res)` from C, into the gk-lite
**level arena** (`gk_dgo_arena_init`, GK_DGO_LEVEL_OFF), purely as a
link proof. Receipt in every B69+ log: `BOOT dgo TITLE rc=0 linked=13
partial=0 code=2`. Per gklite_dgo.c's execution policy, the 13 data
objects are linked (and, only under the EXECUTE flag — not set here —
would texture-page relocate run), the 2 code objects are
`CODE-MIPS-NOT-EXEC`, and **no top-level of any object is executed and
nothing registers the load with the game's `*level*`/`*load-state*`**.
The game has never heard of this load. VI1.DGO and INT.DGO receipts in
the same logs are the same kind of harness probe (main.c:11290,
11315).

---

## 2. OUR STATE at B83 — what the LIVE loop actually is

### 2.1 The boot path, step by step (main.c `gameBoot` → `gameStartAndShow` → `gameLiveLoop`)

1. `gameBoot()` (main.c:11030): probes KERNEL.CGO/GAME.CGO/TITLE.DGO,
   `gk_init()`, `gk_run_top_level()` (the ARM corpus top-level: KERNEL +
   GAME.CGO's 328 objects' defines), census (syms=4866 funcs=4901
   types=557), the harness DGO probes of §1.6 (TIT/VI1/INT into the
   arena), then `gameStartAndShow()`.
2. `gameStartAndShow()` (main.c:11448):
   ```c
   gk_threads_late();
   uint32_t dp = gk_spawn_display();            // sets *dproc* + *run*
   …
   uint32_t pr = gk_call2(play, ee, 0, symtab, symtab, symtab);  // (play #f #f)
   gameLiveLoop(kdisp, ee, symtab);
   ```
3. `gameLiveLoop()` (main.c:11368): the LIVE loop. Per iteration:
   `hidScanInput()`; break on `hidKeysDown() & KEY_START`; call
   `gk-b79-hud` (if linked); call `kernel-dispatcher` once;
   `gs_raster_frame(gs_last_frame())`; blit to top screen; VBlank wait.
   At frame 120, `liveLoadFont()` (font setup only, since B82).

### 2.2 The three cuts (each independently fatal to a title screen)

**Cut A — the display pre-spawn disables `play`'s load block.**
`gk_spawn_display()` (gklite.c:2385) is a faithful re-implementation of
what `on` does: get-process from `*4k-dead-pool*`, activate into
`*display-pool*` as `'display`, `set-to-run` its main thread to
`display-loop`, **write the proc into the `*dproc*` symbol cell and set
`*run* = #t`** (gklite.c:2443-2450). It is called *before* `play`
deliberately (Build 77 comment, main.c:12235: "the display process
first, so play skips its level-wait loop (no level DGO loads yet)").
Consequence, by construction of level.gc:1003: `play`'s
`(unless *dproc* …)` body never runs ⇒ `*load-state*` is never reset,
`'title` is never passed to `level-get-for-use`, `load-begin` never
runs, TIT.DGO is never requested through the game's path, and the
load spin is never entered. This is why `play` *returns* on our build
instead of hanging (see Cut C).

**Cut B — `play` then executes its own kill branch, and init-game is
`#f`.** Inside `play`, after the skipped block:
`(level-status-set! (level-get *level* 'title) 'active)` — `level-get`
returns `#f` for a never-loaded level, so this is a no-op. Then
`(on #t)`: `*dproc*` is already set, so `on` does not respawn; its
cond finds **no level with status loaded/alive/active**, so it runs
`(kill-by-name 'display *active-pool*)` and sets `*dproc* = #f`
(main.gc `on`). Whether gk-lite's `kill-by-name` actually deactivated
the harness-spawned display process is *not* established by the B83
log (see receipt R0 in §3.0 — the build lane should read `*dproc*` and
the process census after `play` returns); either way the outcome is
the same: no level, and `*target*` is never created because the call
was **`gk_call2(…, symtab, symtab)` = `(play #f #f)`** — the second
argument (init-game) is the `#f` symbol cell (GK_SYMTAB_OFF), so
`initialize!` never runs, `*game-info* current-continue` stays at
`*default-continue*`, and no `start`/target/camera spawn ever happens.
(No ARM override of `play` exists: corpus-b61.gc's `play` at line
43314/164390 is retail level.gc verbatim; the "ARM override" wording
in older main.c comments is stale.)

What *does* run inside our `play`: `(stop 'play)`, and
`alloc-levels!` — proven by the B83 receipt `ART.CGO: objs=21 typed=20
linked=20 miss=0`: the only caller of `load-package "art"` on this
path is alloc-levels! (level.gc:842), and `load-package` reaches our
registered synchronous bridge `bridge_dgo_load` (gklite_dgo.c), which
loads ART.CGO into the global heap. Level heaps are likewise allocated
inside the EE image. So `play` runs, allocates, loads ART — and then
has nothing to load the title *into the game* with, per Cut A/C.

**Cut C — even un-skipped, the game's load transport is not wired.**
`load-continue` depends on the OVERLORD IOP RPC protocol
(load-dgo.gc:220-285): `dgo-load-begin` does `(call *load-dgo-rpc* …)`,
`dgo-load-get-next` polls `(check-busy *load-dgo-rpc*)` /
`pop-last-received`, and linking is the C-kernel pair
`link-begin`/`link-resume`. In gk-lite, `link-begin` and `link-resume`
are in `gk_cstub_names[]` (gklite.c:1963-1964) — logging stubs that
return 0 — and there is no OVERLORD emulation behind the rpc-buffer
`call`/`check-busy` methods at all; the only functioning DGO path in
the tree is the *synchronous, whole-file* `bridge_dgo_load` /
`gk_dgo_load_file` (gklite_dgo.c), which speaks the `dgo-load`
one-shot protocol (gkernel.gc:75), not the incremental
begin/get-next/link/continue protocol `load-continue` drives. If Cut A
were simply removed, `play` would enter its while loop with the title
level stuck at status `'loading` forever (`dgo-load-get-next` would
never produce an object) — a hang inside `play`, before the LIVE loop.
**Do not ship Cut A's removal without Cut C's fix in the same build.**

### 2.3 So what state is the game in during LIVE?

- `*master-mode*` = `'game` (gkernel default; nothing ever changes it).
- `*dproc*`: set by the harness, then (per retail `on`) cleared by
  `play` itself; display process alive-or-killed is unverified (R0).
- `*target*` = `#f`; `*progress-process*` = `#f`; `*level*` level0/1
  status = `'inactive`, display? = `#f`; `*load-state*` wants = none;
  current-continue = `*default-continue*`.
- The processes the dispatcher can run each LIVE iteration are the
  boot-time set only (display-loop if it survived, time-of-day if its
  top-level spawned it, listener stubs). `display-loop` itself is
  healthy: it runs its `(while *run* …)` body — settings update,
  camera update (no camera target), `level-update` over zero active
  levels, depth-cue, swap-display — and submits an essentially empty
  frame every iteration. **It is not waiting on anything.** There is no
  pending load request, no frozen state, no deadlocked process. The
  world is simply empty, correctly, at ~59.3 fps for 94,169 frames
  (hardware verdict §3).

### 2.4 Who draws the boot text — harness substitution, game's font

The text is **ours**, drawn with the game's own font machinery:

- `gk-b79-hud` is a harness-authored test function
  (`tools/rung3/b79-gs-tests.gc:8`, appended to the gate corpus only
  when `gensrc/.b79-gs` exists; hostgate.sh layers it in):
  ```lisp
  (defun gk-b79-hud ()
    (with-dma-buffer-add-bucket ((buf (-> (current-frame) global-buf))
                                 (bucket-id debug-no-zbuf))
      (draw-string-xy "3DS PORT - BUILD 79" buf 32 24
                      (font-color yellow) (font-flags shadow kerning)))
    0)
  ```
  The string literal is image static 8921 in gkmanifest.h ("3DS PORT -
  BUILD 79", offset 723968) — which is why B83 still says 79.
- `gameLiveLoop` calls it **directly from C, once per iteration,
  before the dispatcher call** (main.c:11391). No game process ever
  requests it. It lands in the current frame's `debug-no-zbuf` bucket;
  the frame is then submitted through the game's
  display-frame-finish → `__send-gfx-dma-chain` → gs_ps2.c path and
  software-rasterised — hence the invariant B83 counters
  `prims=76 verts=228 draws=1`, `tags=398 qw=1245`, byte-identical for
  94,169 frames.
- If the harness stopped calling it, the screen would go black (the
  display loop's own frame has no visible content in an empty world).
  If the game were unblocked (§3), the same bucket/font path would
  instead carry what the game itself queues: `*stdcon*` console text
  and pause text from display-loop, PRESS START from
  `target-title-wait`, and progress menu text — the hud call should be
  retired at that point (§3, step 6), because it would overdraw the
  title.

---

## 3. THE GAP — minimal hookup, in execution order

### 3.0 Step 0 (diagnostic, hostgate-only, ship first in the same build)

Before changing behaviour, add receipts so every later step is
falsifiable from the log. In `gameStartAndShow()` (main.c:11448),
after the `play` call, log: `*dproc*`, `*target*`, `*master-mode*`,
`*kernel-boot-message*`, `*game-info* current-continue` name,
level0/level1 status + display?, and a process census (name/state of
every non-empty gk-lite proc). Receipt **R0**: one line
`TITLECHK post-play dproc=… target=… mode=… bootmsg=… cont=… lev0=…`.
This settles the two open questions from §2 (did `on` kill the display
process? is `*kernel-boot-message*` actually `'play` in our corpus
top-level — if it is anything else, `play`'s startup-level is `'demo`
and step 2 must also set the symbol cell to the `'play` symbol before
calling `play`, from C in `gameStartAndShow`).

### 3.1 Step 1 — compile the title code for ARM (corpus/ladder work)

`title-obs.gc` is **not in the ARM corpus**: in corpus-b61.gc the only
occurrences of `target-title` are the state-name list in the `target`
type declaration (lines 22672-22674) and the `(go target-title)`
dispatch in `init-target` (line 95028); there is no `defstate
target-title`, no `logo` type methods, no `logo-init-by-other`. The
retail TIT.DGO copies are MIPS and will never execute (gklite_dgo.c
policy). Without this step, `init-target`'s `(go target-title)` has no
state to go to.

- Add to the game ladder (tools/rung3/game_ladder.py inputs /
  mkcorpus_game.py layering, same mechanism that layered GAME.CGO to
  main.o): `goal_src/jak1/levels/demo/static-screen.gc` and
  `goal_src/jak1/levels/title/title-obs.gc` (title-obs `(bundles
  "TIT.DGO")`, requires `pc/progress-pc.gc`, `engine/target/logic-target.gc`,
  `levels/demo/static-screen.gc` — all but static-screen already in
  corpus).
- Expected new gap-fns to triage in gk_gapfns.h generation: spool/anim
  helpers (`ja-play-spooled-anim`, `spool-push`, `file-status` on
  `*art-control*`), `othercam` behaviours, `static-screen-spawn`,
  memcard (`mc-get-slot-info` is already a C stub — see §5 risk 3).
  Each unbound name must land as a named gap-stub, never EE+0.
- Receipt **R1** (hostgate): census grows; `gk_func_value` nonzero for
  the title-obs entry points — probe from C in `gameBoot`'s BOOTARM
  list: add `"logo-init-by-other"` is a defbehavior (not a plain
  func) — instead probe type/state presence via the manifest: new
  syms `target-title-wait`, `logo`, `ndi` as *states/types*, and host
  test: `(go target-title)` no longer STATE-ERRORs in a harness test
  proc. Minimum bar: hostgate ALL-PASS with the enlarged corpus and
  zero STATE ERROR lines.

### 3.2 Step 2 — call `play` the retail way (main.c `gameStartAndShow`)

Exact changes, all inside `gameStartAndShow()` (main.c:11448-11477):

1. **Delete the pre-spawn**: remove `gk_spawn_display()` before the
   `play` call (keep the function; step 4 uses its logic as reference).
   `play`/`on` will spawn display itself — *after* the level exists,
   which is also what `birth` requires (`level-status-set!` checks
   `*dproc*` only for loaded→active, and `on`'s activate path runs
   after its own spawn).
2. **Call `(play #t #t)`**: change the `gk_call2` arguments from
   `(symtab, symtab)` to the `#t` symbol cell for both args
   (GK_SYMTAB_OFF + GK_SYM_SLOT, the same cell gk-lite uses for `#t`
   in `gk_spawn_display`'s `*run*` write). This flips two switches at
   once: use-vis `#t` (retail) and init-game `#t` ⇒ `initialize!`
   runs ⇒ target spawns at title-start (given step 1 + step 3).
3. If R0 showed `*kernel-boot-message* ≠ 'play`, set it to the
   `'play` symbol value before the call (C write to its sym cell,
   pattern as in `gk_spawn_display` for `*run*`).
4. Keep `gk_threads_late()` before the call (unchanged).

Receipt **R2**: log gains `(play :use-vis #t :init-game #t)` format
output + `*kernel-boot-message*: play` (level.gc:981-983 prints both
to console 0 — confirm gk-lite's format-0 sink surfaces them; if not,
the R0 TITLECHK line is the receipt).

### 3.3 Step 3 — give `load-continue` a transport: synchronous OVERLORD emulation in gklite (the one real piece of new code)

This is the heart of B84. Two viable implementations; **3.3a is
recommended** (smaller, reuses the proven linker):

**3.3a — RPC shim over the existing whole-file loader (recommended).**
Implement, in `source/gklite.c` (registration in `gk_init` next to
`gk_dgo_register()`, gklite.c:2622), the three C-kernel names
`link-begin`, `link-resume` plus the rpc-buffer-pair transport used
by `*load-dgo-rpc*`, with this semantics:

- Intercept the DGO RPC `call` for RPC-DGO (the method the
  rpc-buffer-pair `call` resolves to; if it is currently a gap-stub,
  bind it here): on `dgo-load-begin`'s call (function 0), read the
  `load-dgo-msg` (name chars at +16, buffers b1/b2/bt), and
  **synchronously** run the existing `gk_dgo_load_file` machinery
  (gklite_dgo.c) for `sdmc:/jak3ds/<NAME>` — but targeted at the
  *level heap the game passed* (bt = heap current), object by object,
  recording the object list (name, placed address, size, last?) in a
  small static table. Do **not** mark the RPC complete yet.
- `check-busy` for this pair returns not-busy once the shim has an
  object queued; `pop-last-received` returns a fabricated
  `load-dgo-msg` with `result = more` (or `done` for the final
  object), `b1 = placed address of the next object`. This makes
  retail `dgo-load-get-next` hand each object to `dgo-load-link` in
  order, exactly as OVERLORD did.
- `dgo-load-link` then calls **our** `link-begin(obj-data, name, len,
  heap, flags)`: implement it as a no-op-success **if** the shim
  already linked the object during the synchronous load (objects
  arrive pre-linked from `gk_dgo_load_file`; return nonzero so
  `dgo-load-link` returns true and `load-continue` advances), and
  `link-resume` likewise returns nonzero. Careful with the one
  deviation: retail loads the *last* object (the BSP) at the heap
  **top** (`loading-bt` path, level.gc:368: heap top reset to
  top-base, object linked at heap current with last-object=#t).
  `gk_dgo_load_file` allocates strictly bottom-up. For the title DGO
  the BSP-ish final object is `title-vis` (a V4-DATA vis object, not
  the BSP itself — the title BSP header object is inside the level's
  object stream as delivered by the file; the game's `load-begin`
  expects the generic DGO object sequence, and `login-begin` finds
  `-> this bsp` set by the BSP object's login during linking). If
  bottom-up placement breaks the BSP login (watch for `login-begin`
  taking its else branch → level killed to `'inactive`), fall back to
  3.3b for the last object only.
- The existing EXECUTE-flag behaviour must be **on** for this path:
  texture-page / texture-page-dir relocate (method 7) must run during
  the shim load, as retail `link-begin` with `execute-login` does —
  `gk_dgo_load_file` already implements this under
  `GK_DGO_FLAG_EXECUTE` (gklite_dgo.c load_object). Pass that flag.
  (The harness's B69 TIT probe used no EXECUTE; the game's path must.)
- Also bind `dgo-load`'s existing bridge consistently: `alloc-levels!`
  already works through it for ART.CGO — leave it.

Receipt **R3**: during `play`, log shows the game's own format lines
`-----------> begin load title-vis [TIT.DGO]` (load-begin,
level.gc:406) followed by per-object `DGOOBJ TIT.DGO … verdict=LINKED`
lines **from inside the play call** (today they only appear in the
harness probe, before `LIVE play call`), then `Elapsed time for level
= …` (dgo-load-get-next) and the TITLECHK line (R0) showing
`lev0` status `'active` (or at minimum `'loaded`), display? =
`'special`/`'display`.

**3.3b — Full incremental link-begin (fallback, bigger).** Port
`link-begin`/`link-resume` semantics onto gklite_dgo.c's `link_table`
so objects are linked from the game's own 2 MiB staging buffers as
OVERLORD delivers them, and emulate OVERLORD delivery by file reads
into those buffers. This is the faithful design and the eventual
right answer for streaming levels, but it is strictly more code than
3.3a and B84 does not need it if 3.3a's receipts pass.

**Explicitly not acceptable:** leaving `play`'s spin to "work" via the
harness arena loads of §1.6 — the game's level object, heap, login and
birth never see those bytes.

### 3.4 Step 4 — village1 backdrop (only after R3 passes; may slip to B85 without invalidating B84)

Once title loads through the game path, `logo-intro`'s command list
will request village1 via `*load-state*` wants, serviced by
`level-update` → `update! *load-state*` → `level-get-for-use …
'loaded` → the same shim (VI1.DGO). No new code expected; the risks
are heap size (two level heaps + title + village1 in the EE image;
LEVEL_HEAP_SIZE_DEBUG allocation in alloc-levels! is `'global` —
watch the global heap census) and spool streaming (risk 4).
Receipt **R4**: `Adding level village1` (load-state update!,
level.gc:1124) and VI1 DGOOBJ lines from inside dispatcher frames,
lev1 status `'loaded`/`'active`.

### 3.5 Step 5 — target/title state entry (no new code if steps 1-3 land)

With `(play #t #t)`: `initialize!` spawns its lambda; the LIVE loop's
dispatcher runs it: `stop 'play` → `reset-actors` (spawns camera,
time-of-day) → `set-continue!` title-start → suspend → `start 'play`
→ target proc → `init-target` → `(go target-title)`.
Receipt **R5**: TITLECHK-after-N-frames line (add a second TITLECHK
sample at LIVE frame 300, in `gameLiveLoop` next to the frame-120
font hook): `target≠#f`, target state name = `target-title` (or
`target-title-wait` once the logo sequence completes), a `logo`
process present in the census.

### 3.6 Step 6 — retire the hud, keep the loop (main.c `gameLiveLoop`)

- Remove (or gate behind a config flag defaulting off) the per-frame
  `gk-b79-hud` call: with a live title, the game's own buckets carry
  the frame; the hud string would overdraw at (32,24) forever.
- Keep everything else: dispatcher-per-iteration, gs_raster, blit,
  frame-120 font hook (now a no-op check — ART is loaded by play, and
  `*font-texture*` should already be set; keep the log line as a
  receipt).
- Receipt **R6**: LIVE frame counters change character — `prims`
  stops being pinned at 76; GS frame stamps vary frame to frame;
  `draws > 1` on frames where the title BSP/logo submit geometry
  (even if VU1 geometry is skipped by gs_ps2.c, the sprite/font
  buckets from progress/PRESS START change the counts).

---

## 4. INPUT — what reaches the game today, and what the menu needs

**Today: no game-visible input at all.** The B83 START exit was purely
harness C: `gameLiveLoop` (main.c:11386-11388) does
`hidScanInput(); if (hidKeysDown() & KEY_START) break;` — libctru HID
read by the harness process; it never writes any GOAL-visible state.
Clean `EXIT clean` proves only that this C loop was alive.

The game's pad path is: hardware → C-kernel `cpad-get-data` →
`cpad-info` fields → GOAL `service-cpads()` (engine/ps2/pad.gc:272;
called once per frame from drawable.gc:1083/1159, i.e. inside the
draw/display path) → `button0-abs/rel` history → `cpad-pressed? /
cpad-hold?` macros used by `target-title-wait` (START), `toggle-pause`,
and all of progress (`respond-common`/`respond-progress`/
`respond-memcard`: up/down/left/right, x/circle confirm, square/
triangle back).

In gk-lite, `cpad-open` and `cpad-get-data` are entries in
`gk_cstub_names[]` (gklite.c:1983-1984): they log-thrice and return 0,
leaving every `cpad-info` permanently at its `cpad-invalid!` state —
no buttons, ever. (`service-cpads` itself is GOAL and compiled; it
faithfully processes zeros.)

**Menu navigation therefore needs exactly one new bridge**, in
`source/gklite.c` (bind in `gk_init` in place of the cstubs, same
pattern as `bridge_dgo_load`):

- `cpad-get-data(pad)`: called with the `cpad-info` EE offset; the
  harness's current libctru state must be shared with gklite — the
  LIVE loop already calls `hidScanInput()` once per iteration
  (main.c:11386); expose the last `hidKeysDown()/hidKeysHeld()` mask
  via a harness global (new small function in main.c, declared in
  gklite.h) and have the bridge translate: 3DS START→pad `start`,
  A→`circle` (PS2 confirm is circle in NTSC GOAL menus; progress also
  accepts `x` — map B→`x`, Y→`square`, X→`triangle` so both confirm
  and back exist), D-Pad + circle-pad→`up/down/left/right`, L/R→
  `l1/r1`, ZL/ZR or L2/R2 approximations→`l2/r2` (only cheats/debug
  need them). Write into the exact fields `service-cpads` reads:
  `button0` (the raw current mask it copies to `button0-shadow-abs`)
  and the analog bytes (`leftx/lefty/rightx/righty`, centre 128 ±
  circle-pad), and set the `valid` byte so `(logand (-> pad valid)
  128)` reads as a connected DualShock-class pad and `status` high
  nibble = 7 (service-cpads' dualshock check `(= (shr (-> pad status)
  4) 7)`). Field offsets: take them from the `cpad-info` deftype in
  pad.gc:94 — do not guess; add a hostgate assertion that writes a
  known mask through the bridge and reads `cpad-pressed?` true in
  GOAL the next frame.
- `cpad-open`: return success (nonzero handle semantics as the stub's
  callers expect; `cpad-info`'s `new` method calls it at top-level
  when `*cpad-list*` is built).
- Timing: `service-cpads` runs inside the dispatcher-driven draw
  path, so one HID scan per LIVE iteration (already happening) is
  exactly one pad sample per game frame — correct cadence. Keep the
  harness's own START-exit check as the escape hatch, but note it
  will now race the game's START (title-wait opens progress on the
  same press): **change the harness exit to START+SELECT held, or
  SELECT alone, in the same build that lands the pad bridge** —
  otherwise Nate's first START at the title both opens the menu and
  kills the app. Receipt **R7**: hostgate pad test PASS; on device,
  log line from a new one-shot probe in `gameLiveLoop` (frame 600:
  log `*cpad-list* cpads 0 button0-rel` after a prompted press is too
  interactive for a gate — instead log the raw bridge mask each time
  it changes: `PAD mask=0x…` transitions; the B84 test card asks Nate
  to press START once at PRESS START and D-Pad in the menu, and the
  log must show both transitions plus `*master-mode*` becoming
  `'progress` in a TITLECHK sample).

---

## 5. RISKS + the furthest-honest-step ladder

### Risks (ordered by likelihood of eating the build)

1. **RPC shim edge cases (step 3).** `load-continue`'s state machine
   has three object regimes (normal, linking-resume, last-object/BSP
   at heap top). 3.3a collapses them; the BSP login is the most
   likely break (symptom: `login-begin` else-branch, level →
   `'inactive`, R3 shows lev0 inactive). Mitigation: R3 receipt is
   checked in hostgate *before* device build; fallback 3.3b scoped
   to the last object only.
2. **title-obs compile gaps (step 1).** The ladder has never compiled
   a level-obs file with spool-anim/othercam/static-screen
   dependencies. Each gap becomes a named stub; a stubbed
   `ja-play-spooled-anim` or `file-status` will stall `logo startup`
   in its `(while (!= (file-status …) 'active) (suspend))` wait —
   visible as target stuck in `target-title`, logo never spawning
   (R5 partial). That state is still honest progress (ladder rung 3).
3. **Memcard gate in `target-title`.** Its `:code` calls
   `mc-get-slot-info` (C stub, returns 0) and loops until
   `known ≠ 0`… reading the decomp: it loops while `(zero? (-> s5-2
   known))` *or* the static-screen handle is alive, suspending each
   iteration — with a permanently-zero stub this is an infinite
   suspend loop *inside* target-title. The PC port's own note (in
   display-loop, main.gc) says mc checks were dropped for the port
   for exactly this reason. B84 must give `mc-get-slot-info` a real
   bridge (fill `mc-slot-info` with known=1, handle=1, formatted=1,
   inited=1, mem-actual ≥ mem-required — field layout from
   game-save.gc's `mc-slot-info` deftype) **or** accept rung 3 as the
   landing. Put this bridge in the same gklite.c change as the pad
   bridge; receipt: `known` field nonzero in a hostgate probe.
4. **Spool/STR streaming for logo anims + village1.** `logo` waits on
   `*art-control*` file-status for `ndi-intro`/`logo-intro`, which in
   retail stream from STR files via `str-load` RPC — same OVERLORD
   problem as risk 1, second instance. If `*art-control*` update
   (level-update calls `(update *art-control* #t)`) never marks them
   active, title parks at blackout (logo `startup` sets blackout
   frames every suspend). A shim analogous to 3.3a (synchronous
   file load on spool-push) may be needed; scope it only if R5 shows
   the stall — do not pre-build it.
5. **Rendering ceiling.** gs_ps2.c skips VU1 programs (MPG/UNPACK/
   MSCAL counted, not executed): title BSP tfrag/tie and logo merc
   geometry will not rasterise in B84 regardless of hookup. The
   visible win is the font/sprite layer (PRESS START, progress menu)
   + changing frame counters. Do not let the build chase geometry;
   that is the translator programme behind this one (B83 verdict §5).
6. **Heap pressure.** alloc-levels! takes 2× LEVEL_HEAP_SIZE from
   `'global` inside a 64 MiB EE image that also holds the corpus
   statics (724,084 B), the arena loads from the harness probes
   (TIT+VI1+INT ≈ several MB at GK_DGO_LEVEL_OFF — separate region,
   but the game's heaps are not), and ART.CGO. Watch R3-run census:
   global heap largest-free must stay positive after alloc-levels!;
   if it doesn't, the harness's own VI1/INT arena probes are the
   first thing to drop in B84 (they are proofs, not product).
7. **Double TIT load.** Harness probe (arena, no EXECUTE) + game load
   (level heap, EXECUTE) will both link TIT's tpages; only the game's
   copy relocates/registers, so this should be benign, but if
   texture-page registration complains about duplicates, drop the
   harness TIT probe in the same build (keep VI1/INT probes only if
   heap allows — see risk 6).

### The ladder (each rung is a distinct, Nate-visible or log-provable state)

| Rung | State | Evidence | Counts as |
|------|-------|----------|-----------|
| 0 | B83: hud line forever | prims=76 constant | — (baseline) |
| 1 | `play` called retail-style; title load *attempted* through the game's own path | `begin load title-vis [TIT.DGO]` inside play; DGOOBJ lines inside play | log-only progress; screen may hang at blackout if shim incomplete — **do not ship a hang**: gate on hostgate first |
| 2 | Title level loaded + active; display-loop drawing the title world (empty-ish geometry, but real buckets) | R3 TITLECHK lev0='active; LIVE prims/draws vary; blackout lifts | first honest "the game is somewhere new" — screen changes from B83 are subtle (dark scene + stdcon), Nate-visible mainly as *change* |
| 3 | Target spawned, in `target-title`; logo process spawned (may stall at mc/spool gates) | R5 TITLECHK target≠#f, state=target-title | log-provable; screen likely black (blackout frames) — honest but not yet a *show* |
| 4 | **`target-title-wait` reached: PRESS START blinking on the top screen in the game's font** | R5 state=target-title-wait; frame stamps show the 270/300 blink cadence in prim counts | **minimum that honestly counts as "the title screen" for Nate** — first new words the game itself puts on screen, interactive prompt included |
| 5 | START opens progress title menu; D-Pad moves the cursor; menu text renders | R7 PAD transitions; *master-mode*='progress; progress process in census | the full B84 headline: title screen *and* its menu, navigable |
| 6 | village1 backdrop active behind the logo (R4) + logo anim playing | lev1 active; spool anims active | stretch — B85 material if spool shim (risk 4) is needed |

**Recommended B84 scope: steps 0-3 + 5-6-as-written (hud retirement,
mc + pad bridges), targeting rung 5, with rung 4 as the ship floor.**
Step 4 (village1) rides along only if it comes free from the step-3
shim; do not let it gate the build. If the hostgate cannot reach R3
cleanly, ship nothing and report rung 1's log evidence — a build that
hangs inside `play` is worse than B83's stable line, because it burns
Nate's one run per build (no-retest rule).

### Verification receipts summary (for the build lane's gate script)

- R0 TITLECHK post-play line (new, main.c gameStartAndShow).
- R1 hostgate census growth + zero STATE ERROR with title-obs in corpus.
- R2 `(play :use-vis #t :init-game #t)` / bootmsg=play.
- R3 `begin load title-vis [TIT.DGO]` + DGOOBJ LINKED lines *inside*
  the play call; TITLECHK lev0='active (fallback 'loaded).
- R4 `Adding level village1` (stretch).
- R5 TITLECHK@300: target≠#f, state target-title → target-title-wait.
- R6 LIVE prims no longer pinned at 76; draws vary.
- R7 PAD mask transition lines; *master-mode* → 'progress on START.
- Carried B83 receipts must not regress: zero `GK new-method OOM`,
  font relocates known=1, `LIVE end` + `EXIT clean` on exit combo.

*Lane 3 recon ends. No files outside this report were modified.*
