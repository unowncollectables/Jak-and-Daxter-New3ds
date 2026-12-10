# JAK AND DAXTER — Build 84, Lane 8: AUDIO STATE CHECK FOR THE TITLE PATH

**Lane:** 8 of 10, research only, read-only. No code changed, no build run.
**Question:** what does the title path call for sound, and can any of it block or break the title hookup?
**Sources read:** `goal_src/jak1/engine/sound/gsound.gc` + `gsound-h.gc`, `engine/ps2/rpc-h.gc`,
`engine/game/main.gc`, `engine/game/settings.gc`, `engine/level/level.gc` (`update-sound-banks`),
`engine/level/level-info.gc` (title), `engine/load/load-dgo.gc` (STR RPCs),
`levels/title/title-obs.gc`, `engine/ui/progress/progress.gc`, `pc/pckernel-common.gc`;
harness `spike2-b83/source/gklite.c` (C-stub table + `gk_cstub_hit`) and `source/gk_gapfns.h`;
B83 hardware log `~/workspace/user/files/jakp0-s2-log-f2fe3fc9.txt` (2,712 lines, searched in full for
sound/snd/iop/rpc/irx/music); `phase1/build83-worklog.md`; `phase1/hardware-verdict-build83.md`;
dossier `research/zero3ds-comparison.md` §2.11, §3.1 item 1, recommendation 9.

---

## 0. The architecture in one paragraph — why this lane is short at the bottom

All Jak 1 sound is **IOP sound**: the EE/GOAL side never plays anything itself. It queues
`sound-rpc-*` command structs (types in `gsound-h.gc`: `load-bank`, `load-music`, `play`,
`set-param`, `set-master-volume`, `set-flava`, `set-reverb`, `set-ear-trans`, `get-irx-version`, …)
into two double-buffered `rpc-buffer-pair`s defined in `gsound.gc:17-21` —

- `*sound-player-rpc*` — port `RPC-SOUND-PLAYER` (0), 128 elements, per-frame SFX/params;
- `*sound-loader-rpc*` — port `RPC-SOUND-LOADER` (1), 1 element, bank/music loads and one-shot commands —

and the actual SIF transport is exactly **two externs**, both in `engine/ps2/rpc-h.gc`:
`rpc-call` (fire the buffer at the IOP) and `rpc-busy?` (is the previous fire still in flight?).
Everything above that line — `sound-play`, `sound-music-load`, `swap-sound-buffers`, all of it — is
ordinary compiled GOAL game code, and it **is present and running** in the harness: `gk_gapfns.h`
lists 76 gap-stubbed GOAL functions and **none of them is a sound function**. There is no ndsp,
no SPU2, no IOP and no `snd*` symbol anywhere in `gklite.c`; the only sound-named harness entries
are the three C-stubs in §2. So the entire audio question for B84 reduces to: *what do those two
RPC externs' stubs do to the GOAL code that calls them?*

---

## 1. Title-path sound-call inventory

### 1a. Boot / load-time (runs once, before any title code — already exercised by B83)

| # | Call | Where | What it does |
|---|------|-------|--------------|
| B1 | `check-irx-version` | `gsound.gc:72-90`, invoked at top level on load (`gsound.gc:90`) | Queues `get-irx-version` on the loader RPC with `ee-addr = &-> *sound-iop-info* frame`, then `(call *sound-loader-rpc* …)` and **`(sync *sound-loader-rpc* #f)`** — the one explicit wait in the whole sound system (see §3). Then reads `cmd.major/minor` back out of the RPC buffer and calls `(crash!)` if the version isn't 2.0. |
| B2 | `sound-bank-load "common"` (or `"commonj"` if `scf-get-territory` = SCEI) | `gsound.gc:122-124`, top level on load | Queues `load-bank` on loader RPC, `(call …)` (async, no sync). |
| B3 | `sound-bank-load "empty1"`, `sound-bank-load "empty2"` | `gsound.gc:126-132` | Same, async. Sets `*sound-bank-1*`/`*sound-bank-2*` to `'empty1`/`'empty2` — these two symbols being non-`#f` is a precondition the music loader checks later (§1c). |
| B4 | `pc-sound-set-flava-hack`, `pc-sound-set-fade-hack` | `pc/pckernel-common.gc:143-149`, from PC-settings validation | PC-port-only externs; no GOAL sound state depends on their return. |

### 1b. Per-frame (the display/game loop — will run continuously at the title screen)

| # | Call | Where | What it does |
|---|------|-------|--------------|
| F1 | `swap-sound-buffers (ear-trans) (camera-pos) (camera-angle)` | `main.gc:551-553`, under profiler `"sound-update"`, every frame | `gsound.gc:186-201`: if `(check-busy *sound-player-rpc*)` → sets `*sound-player-enable* #f` and queues nothing; else appends a `set-ear-trans` command if there is room, `(call *sound-player-rpc* …)`, sets `*sound-player-enable* #t`. Then the disc check: `(is-cd-in?)` / `(is-cd-good?)` read `*sound-iop-info* nocd/dirtycd` and can `activate-progress … (progress-screen no-disc / bad-disc)` — see §2, row S3. |
| F2 | `str-play-kick` | `main.gc:553`, same block | `load-dgo.gc:206-211`: if `*play-str-rpc*` (port 5, `RPC-PLAY-STR`) not busy, `(call …)` it. Fire-and-forget. |
| F3 | `update-settings` sound section | `settings.gc:150-202`, via `level-update` per frame | Slow-seeks sfx/music/dialog/ambient volumes toward targets and queues `sound-set-volume` **only on change**; on language change, `set-language` (+ common/commonj bank swap); on music change, `sound-music-load`/`sound-music-unload` (§1c); **every frame**, `sound-set-flava` queued if `*sound-player-enable*`. All of these only *append* to the player/loader buffers — the flush is F1 / the loader `call`. |

### 1c. Music start on title

There is no direct "play title music" call anywhere. Music is **setting-driven**:

1. `main.gc:385-394` (per level load): the default `music` setting is taken from the loaded
   level's `level-load-info music-bank`. **Title's is `'village1`** (`level-info.gc`, `title`
   load-info: `:music-bank 'village1`, `:sound-banks '()`).
2. `settings.gc:188-194` (in `update-settings`): when target music ≠ current music **and**
   `current music-volume > 0.0` **and** `(zero? (rpc-busy? 1))` **and** `*sound-bank-1*` and
   `*sound-bank-2*` are both non-`#f`, it prints `Load music ~A` and calls
   `sound-music-load (string->sound-name …)` — one async loader-RPC `load-music` command.
   It then sets current = target, so it fires **once per music change**, not per frame.
3. Title-state volume choreography (`title-obs.gc`): `target-title` **enter** sets
   `music-volume / sfx-volume / ambient-volume` to `0.0` (`:527-529`) — so during the NDI/logo
   sequence the §2 gate above is closed and no music load fires; `target-title` **trans** calls
   `(if *sound-player-enable* (sound-group-pause (sound-group music)))` every frame (`:548`);
   `target-title-wait` **enter** removes the three volume settings (volumes seek back up) and
   calls `(sound-group-continue (sound-group music))` (`:634-636`) — this is the state where the
   music load of step 2 can actually fire (village1), and where START opens the title progress
   screen (`:653ff`).
4. Level sound banks: `level.gc:1022-1085 update-sound-banks` loads/unloads per-level banks
   async via `sound-bank-load/unload`. Title's own `:sound-banks` is `'()`, so title itself
   requests **no** bank load; village1 (its `lev1`) is the neighbouring level, not title's bank list.

### 1d. Menu / UI sounds (title progress screen — the interactive title surface)

All are the `sound-play` macro (`gsound.gc:273`) → `sound-play-by-name`, which **does nothing at
all unless `*sound-player-enable*`** and otherwise only appends a `play` command to the player
buffer. No UI sound waits for anything. On the title path specifically (`progress.gc`, screen
`title`, opened from `target-title-wait` on START):

| Sound name | Where (progress.gc unless noted) |
|---|---|
| `"select-menu"` | `progress-coming-in` enter (`:1381`), after `sound-group-pause` of **all** groups (`:1377`) |
| `"menu-close"` | `progress-going-out` enter (`:1400`) |
| `"start-options"` | option confirm, many branches (`:727, 734, 752, 762, 775, 780, 794, 825, 829, 1080, 1130`) |
| `"cursor-options"` | cursor move / invalid pick (`:730, 747, 755, 766, 789, 807, 812, 1015, 1025, 1047`) |
| `"select-option"` | option select (`:1038, 1067, 1114, 1119, 1124`) |
| `"cursor-up-down"` | list scroll (`:848, 867, 1104, 1110`) |
| `"cursor-l-r"` | left/right adjust (`:913, 968, 1138, 1142`) |
| `"slider2001"` | volume/slider drag, rate-limited to one per 0.3 s (`:862, 883, 940, 995`) |
| `"menu-stats"` | entering stats from settings (`:1025, 1047`) |
| `"starts-options"` | one branch at `:740` (sic — the game's own spelling) |
| `"select-menu"` (again) | `main.gc:299`, debug/menu path: on select in the master-mode menu, else `"cursor-options"` (`:300`) |

Also on the wider title path: `sound-volume-off` (`gsound.gc:384-388` → `set-setting!` of the
three volumes to 0) is called from several progress branches (`progress.gc:282, 741, 767, 776,
818, 830, 1160`) and from `game-save.gc:1115`. It touches settings only — no RPC directly.

### 1e. Adjacent, not sound playback: the STR spool RPCs

`target-title`'s code waits (cooperatively, via `suspend`) for the `"ndi-intro"` spool animation
to become `'active` (`title-obs.gc:565-568`). Spool streaming rides the *other* IOP RPC pair in
`load-dgo.gc` (`*load-str-rpc*` port 4, `*play-str-rpc*` port 5): `str-load` refuses to start if
`check-busy`, `str-load-status` returns `'busy` while `check-busy`, else reads the response via
`pop-last-received`. These share the same two extern stubs as sound (§2), so their *hang* class
is covered by the §3 verdict; whether the spool status machine reaches `'complete` with a stub
that never writes a response is a **loader-lane question, not an audio one** — flagged here only
because it sits on the title path and uses the same RPC plumbing.

---

## 2. Today's stub behaviour, per call

The harness C-stub dispatcher is `gk_cstub_hit` in `gklite.c` (~line 2090). Generic rule:
a name ending in `?` returns `GK_SYMTAB_OFF` (the `#f` cell); any other name returns `0`.
Logging is capped at the first 3 hits per name. The sound-relevant entries:

| ID | Stub | Returns today | Side effects / what the game depends on |
|----|------|---------------|------------------------------------------|
| S1 | `rpc-busy?` | **`0` (integer zero) — special-cased**, overriding the generic `?` rule | **This is the load-bearing stub of the whole sound system.** Every caller tests it with `(nonzero? (rpc-busy? port))` (`rpc-h.gc:87, 90, 109, 123, 126`; `settings.gc:188` tests `(zero? (rpc-busy? 1))`). Returning integer 0 = "IOP idle" on **all six ports** (sound player 0, sound loader 1, ramdisk 2, DGO 3, load-str 4, play-str 5). The in-code comment records why: *"#f there spun the sound-loader wait forever at load"* — the generic `#f` return was tried and **did** hang the loader wait; the special case is the fix. |
| S2 | `rpc-call` | `0` | **No side effect at all**: the queued buffer is silently discarded, no reply buffer is ever written, `last-recv-buffer` bookkeeping stays in GOAL (it just records the pointer it was handed). Every `sound-*` command in §1 — bank loads, music load, every `sound-play`, volumes, flava, ear-trans — ends here and vanishes. That is the whole of "no audio" today: the GOAL side runs the full sound system faithfully and throws every command away at the transport. |
| S3 | *(no stub — a data dependence)* `*sound-iop-info*` | n/a | `gsound.gc:44-46`: a fresh global `sound-iop-info`, zero-filled except `strpos = -1`. Nobody ever writes it (on PS2 the IOP wrote it via the `get-irx-version` reply address). Consequences the title path **depends on**: `nocd = 0` → `is-cd-in?` = true; `dirtycd = 0` → `is-cd-good?` = true — so F1's per-frame disc check **never** hijacks the title into the `no-disc`/`bad-disc` progress screens. `strpos = -1` → `str-is-playing?` = `#f`, `current-str-pos` = −1: no code on the title path gates on a stream being "finished" (the NDI spool wait in §1e is on the art-control file status, not on `strpos`). If this struct were ever garbage-initialised instead of zeroed, the disc check is the failure that would appear — it is currently safe by construction. |
| S4 | `pc-sound-set-flava-hack` / `pc-sound-set-fade-hack` | `0` (generic, names don't end in `?`) | None. PC-port cosmetics (music flavour/fade workarounds); GOAL discards the return. B83 log shows them firing 3× (the logging cap) during settings validation with no sequel. |
| S5 | `check-irx-version`'s reply (via S2) | buffer never written → `major = 0, minor = 0` | The game prints `IRX version 0.0` / `ERROR: IRX is the wrong version - need 2.0` and executes `(crash!)`. **Empirically non-fatal in this harness**: in the B83 hardware log the very next lines continue the boot (see §3, item W2). No GOAL state is corrupted — the check is print-and-(nominally)-crash only, and nothing later re-reads the version. |
| — | GOAL-side sound functions (`sound-play`, `sound-music-load`, `swap-sound-buffers`, …) | — | **Not stubbed at all** — real compiled game code (see §0). Their behaviour is exactly the game's: queue, flush via S2, forget. `*sound-player-enable*` stays `#t` in steady state because F1's `check-busy` is always `#f` under S1, so `sound-play` keeps queueing (and S2 keeps discarding) rather than the game muting itself. |

### What the B83 hardware log actually shows (full-text search, 2,712 lines)

- Line 52: `BOOTOBJ GAME … name=gsound-h` — sound types load as part of GAME.
- Line 175: `GK new-method … type=sound-iop-info` — S3's struct is allocated.
- Lines 350–353: `GK C-STUB rpc-call (call 1)`, `GK C-STUB rpc-busy? (call 1)`,
  **`IRX version 0.0`**, **`ERROR: IRX is the wrong version - need 2.0`** (+ the
  "Please do (:mch) then mkee on linux-dog" lines) — B1 firing exactly as §2/S5 predicts.
- Line 359: `GK C-STUB rpc-call (call 2)` — boot **continues past** the `(crash!)` call site;
  this is B2 (`sound-bank-load "common"`).
- Lines 710–711, 748: `rpc-busy? (call 2)`, `rpc-call (call 3)`, `rpc-busy? (call 3)` — the
  per-frame F1/F2 machinery running once the LIVE loop starts.
- Lines 762–763, 791–792, 814–815: `pc-sound-set-flava-hack` / `pc-sound-set-fade-hack`
  calls 1–3 (S4).
- **Zero** `STALL: waiting for IOP` lines (the `rpc-h.gc` stall warning — it would print if any
  sync/call ever found the IOP busy), **zero** `Load music` / `Unload music` lines (B83 never
  reached a level/title, so §1c never fired — expected, not a fault), **zero**
  `WARNING: too many sound commands queued` / `WARNING: flushing RPC port` lines.
- Neither `build83-worklog.md` nor `hardware-verdict-build83.md` contains any sound/audio/RPC/IRX
  line at all — audio was a non-event in B83, which is itself the evidence that the boot-time
  sound path (B1–B3) is already fully exercised and harmless: B83 booted, ran 94,169 frames and
  exited clean with this exact stub set.
- Caveat on all counts above: C-stub logging caps at 3 hits per name, so the log can prove the
  *first* firings of each stub and the *absence* of game-side warning prints (those are not
  capped), but it cannot count total RPC traffic.

---

## 3. BLOCK-RISK VERDICT

**VERDICT: NO BLOCK RISK on the title path from sound. No sound call can hang, spin, or
break the title hookup under the current stubs — provided the one special case in §2/S1
survives into B84 unchanged.**

Every wait-shaped construct in the sound/RPC system, audited one by one:

| ID | Wait-shaped construct | Why it cannot wait today | Evidence |
|----|------------------------|---------------------------|----------|
| W1 | `sync` on an rpc-buffer-pair (`rpc-h.gc:82-101`): `while (nonzero? (rpc-busy? port))` spin of `nop!`s. Used by `check-irx-version` (loader) — and by DGO loading generally. | S1 returns integer `0`; `(nonzero? 0)` is false; the loop body is **never entered**, and the preceding `when` isn't either. | B83 log: B1 completes and boot proceeds (lines 350→359); zero `STALL` lines in 94,169 frames. |
| W2 | `check-irx-version`'s `(crash!)` on version mismatch (`gsound.gc:78-84`) — the only *deliberate* break in the sound path, and it **does** fire (version is 0.0 under S2/S5). | It fired in B83 and the boot continued past it to a full 94,169-frame clean-exit run. Whatever `crash!` compiles to in the gk-lite tree, on this evidence it does not halt this harness. It is a **boot-time, load-order** event in `gsound.gc`'s top level — the title hookup adds no new invocation of it. | B83 log lines 352–359 (error printed, then `rpc-call (call 2)` and the rest of boot); hardware verdict: clean exit, no crash. Residual note: this is proven for the B83 tree's resolution of `crash!`; if B84's build lane changes kernel-function resolution, re-check this one line in the B84 log — the check is "boot continues past the IRX error", one glance. |
| W3 | `call` on an rpc-buffer-pair (`rpc-h.gc:115-148`): before firing, if the *previous* buffer is marked busy it does the same `while (nonzero? (rpc-busy? …))` stall. This is on **every** sound flush (F1, B2/B3, §1c, §1d via buffer-full auto-flush in `add-element`). | Same S1 reason: the busy branch is never taken as busy. Buffers alternate, `busy` flags are set by GOAL on each `call` and cleared on the next call's check — which always finds `rpc-busy?` = 0 and clears them. No flag can stick. | Zero `STALL: waiting for IOP on RPC port` lines in the B83 log (that print is in the W3 branch itself, `rpc-h.gc:125`). |
| W4 | `swap-sound-buffers` disc check (F1): could divert the game into `no-disc`/`bad-disc` progress screens every frame — not a hang, but it would *break the title surface*. | S3: `nocd`/`dirtycd` are 0 in the zero-filled `*sound-iop-info*`, so both predicates pass permanently. | B83 ran the display loop for 94,169 frames with no progress-screen activation recorded. |
| W5 | Music-load gate (`settings.gc:188`): `(zero? (rpc-busy? 1))` is part of the condition — a busy answer wouldn't hang anything, it would just **defer** the music load frame after frame (silent no-music, title still works). | S1 returns 0 → `(zero? 0)` true; gate passes whenever volume and bank symbols allow. §1c then fires once and latches current = target. | Source-level; §1c has not fired on hardware yet (no `Load music` in B83 — no level was loaded), so this is a code-read verdict, not a hardware one. It is also fail-*soft* by construction: worst case is no music load, never a stuck title. |
| W6 | `add-element` buffer-full auto-flush (`rpc-h.gc:157-176`): if the player buffer fills (128 commands), it calls `call` mid-queue — which is W3. | W3 cannot stall; the flush discards via S2 and queueing continues. | Zero `WARNING: too many sound commands queued` lines in B83. Title UI sounds are a handful per input (§1d) — nowhere near 128/frame. |
| W7 | Anything waiting on a DMA completion, an IOP reply *value*, or a "sound finished" flag on the title path. | **There is none.** No title/progress code polls `*sound-iop-info*` fields for completion; `str-is-playing?`/`current-str-pos` have no caller on the title path; the only reply-value read in the whole sound system is W2's version check. The streamed-spool wait in §1e is a cooperative `suspend` loop in a process (the display keeps running), gated on art-control status, and belongs to the loader lane. | Full-text grep of `title-obs.gc` / `progress.gc` for sound calls (§1) — every hit is a fire-and-forget queue or a settings write. |

**The single point of failure, stated plainly:** if `rpc-busy?` ever regresses to the generic
`?`-stub return (`#f`), W1 and W3 become **infinite `nop!` spins inside the game thread** — the
exact failure the `gklite.c` comment says already happened once at load ("#f there spun the
sound-loader wait forever"). That is a one-line regression with a total-hang signature, and it
is the only audio-adjacent change that could take B84's title down. It is currently correct.

---

## 4. B84 scope recommendation

**Expected scope confirmed: no audible audio in B84, and none needed. The title path is
proven unblocked by sound at the source level, and its boot-time half is proven unblocked on
B83 hardware.** Specifically for the build lane:

1. **Make no sound change for B84.** Do not wire ndsp, do not ship the VAGWAD add-on with B84,
   do not fake an IOP. Every title-path sound call already terminates safely (§3).
2. **Protect one line (the only mandatory item):** in `gklite.c`'s `gk_cstub_hit`, the
   `rpc-busy?` special case —
   `if (strcmp(gk_cstub_names[i], "rpc-busy?") == 0) return 0u;` —
   must carry into the B84 tree **unchanged and ahead of** the generic `?`-returns-`#f` rule.
   If the build lane touches the C-stub table at all, this is the line to diff-check first.
   (Named as a verification, not an edit: in B83 it is already exactly right.)
3. **Do not "fix" the IRX version error for B84.** Making `check-irx-version` pass would
   require an argument-aware `rpc-call` stub that writes `major=2, minor=0` into the receive
   buffer — not a one-line change, and it buys nothing but quieter logs. The
   `IRX version 0.0 / ERROR: IRX is the wrong version` lines in the B84 log are **expected and
   benign**; the test card / verdict readers should be told so in advance, so nobody chases
   them as a title failure. One-glance check in the B84 log: boot lines continue after them (W2).
4. **Optional, one line, only if the coordinator wants title-sound evidence in the B84 log:**
   the C-stub hit logger caps at 3 per name, so B84's log will show the first three
   `rpc-call`/`rpc-busy?` firings and then go silent — it cannot show the title's music load
   attempt at the transport level. The game-side print `Load music village1` (`settings.gc:191`)
   is **not** capped and is the right receipt to look for instead; no change is needed to get
   it. (If even that is absent in B84, the reason will be in §1c's gate — volume still 0 in
   `target-title`, or music setting never changed — not in the stubs.)
5. **What success looks like at the title, audio-wise:** the title screen and its progress menu
   are **silent**. Menu cursor/confirm actions (§1d) queue real `sound-play` commands that S2
   discards; their absence of sound is the designed B84 state, not a regression. Any *hang* on
   a menu action would contradict §3/W6–W7 and should be filed against something else first.

---

## 5. What the eventual audio milestone inherits from this

- **The command surface is already fully exercised.** When audio lands, nothing on the GOAL
  side needs to change: the game already queues the complete, real command stream (banks,
  music, SFX, volumes, flava, reverb, ear-trans) every frame. The milestone is entirely
  *below* the `rpc-call`/`rpc-busy?` line — implement the transport's other end and the stream
  starts meaning something. S1's contract (busy must be a truthful integer 0/1) becomes a real
  synchronisation contract at that point, and W1/W3's spins become real waits on real work.
- **VAGWAD state:** `~/workspace/jak-3ds-port/builds/jak3ds-vagwad-eng-addon.zip` (122 MB,
  staged Dec 7) contains exactly `jak3ds/VAG/VAGWAD.ENG` (173,940,736 B — the English VAG
  bank/directory payload) and `jak3ds/VAG/VAGDIR.AYB` (10,432 B). It is an **SD add-on, not
  part of any shipped build**: B83's SD data was unchanged and nothing in the current harness
  opens a VAG file (no VAG reader exists in `gklite.c`). It is inventory waiting for the
  milestone, in the right shape (BYO-derived data on SD, not in the CIA).
- **The blueprint (dossier §2.11, recommendation 9):** when audio's turn comes, follow the
  zero3ds shape — **recompile the game's own IOP sound module (OVERLORD-side IRX) natively**
  rather than CPU-emulating the IOP; step it deterministically (his: one step = 200 frames
  @ 48 kHz, 4 per tick; timer → DMA callbacks → module threads by priority → mix → IRQ);
  HLE libsd against a **full software SPU2** (2 cores × 24 voices, ADPCM decode with the real
  filters, Gaussian interpolation, true ADSR rates, integer-only, PCSX2-modelled); output via
  **ndsp at 48 kHz**, 8-buffer queue, ~3 ticks latency, **ticks dropped rather than stalling**
  — that last policy matters for us specifically, because a stalling audio backend would
  reintroduce exactly the W1/W3 wait class this lane just cleared.
- **Reverb is budgeted IN (§3.1 item 1 — the not-to-copy):** zero3ds ships without SPU2 reverb
  (wet bus → unregistered hook → silence on that path). Jak's game issues real `set-reverb`
  commands (`gsound.gc:246-253`, queued from level/mood code); the milestone is not done on
  zero3ds's terms — reverb is part of the SPU2 work, not a later nicety.
- **One free head start:** `*sound-iop-info*` (S3) is the IOP→EE status block the real driver
  would maintain (`frame`, `strpos/str-id`, `freemem`, `chinfo`, `nocd/dirtycd`). The milestone's
  native module should write it for real; until then its zero state is load-bearing for the
  disc check (W4) and must not be "improved" casually.

*End of lane 8 report.*
