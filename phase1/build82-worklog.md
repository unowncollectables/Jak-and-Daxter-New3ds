# JAK AND DAXTER — Build 82 worklog (Ghost lane, Dec 9, 2026)

**Build:** JakP0-Build82.cia — v63.19.0, title 0x0004000004A4D000
**Deliverable:** ~/workspace/jak-3ds-port/builds/JakP0-Build82.cia
(2,030,528 B, SHA1 304a1b382fd66fe553e2beae2b20d99562a3dd0b)
**SD data:** unchanged. No SD delivery.

## Provenance

Claude's PR #10 `claude/b82-codelogin` @ 916311ee84, base
`claude/b81-symstr` @ cafe3736b9 (one commit, 69 files). Built
as-is per Nate's Claude rule; nothing of his edited. What B82 is
(his worklog, phase1/b82/): Nate's B81 hardware run put the game's
first picture on the top screen (the HUD line as a bar), then
crashed ~2 s in — at live-loop frame 120 `liveLoadFont` reset the
level arena and re-read GAME.CGO; its `depth-cue` V3 code object
(MIPS) had logged in over the ARM function the display loop calls
every frame (prefetch abort, blx through `depth-cue`), and the
reload landed on top of ART.CGO's just-loaded textures. B82:
(1) V3 code objects never write their name symbol (the PS2 kernel
doesn't either — checked against OpenGOAL klink/kdgo); (2) a data
object takes its name symbol only if the symbol is new or empty;
(3) `liveLoadFont` no longer resets the arena or reloads GAME.CGO
— the font page (#x4fe = tpage-1278) is in ART.CGO, so only
`setup-font-texture!` runs. His gate proof is a new synthetic
B82SYNTH.DGO (a V3 object named `depth-cue`, a data object named
`vector-dot`): with B81's loader the gate segfaults right after
DISPATCH frame 0, with B82 it is ALL-PASS.

## Fetch verification (the B45 process, applied in full)

Delta taken from PR #10's own file list (69 files: the whole
spike2-b82 tree, 63 + phase1/b82 records, 3 + builds/TEST-CARD-
BUILD82.md + scripts/hostgate.sh MODIFIED + tools/rung3/
mk_synth_dgo.py MODIFIED), every file fetched at the pinned head
916311ee (logs: phase1/b82-ladder/fetch-verify.log +
anchor-verify.log):

- 64/69 byte-exact via get_file_contents (resource.text), git
  blob SHA-1 matching the fetch's own head SHA; a second pass
  anchored 68/69 against the head's directory listings
  (sha + size), zero mismatches.
- 4/69 are the empty gensrc markers (.b78-dgo, .b79-gs,
  .b81-symstr, .b82-codelogin): the head confirms the empty blob
  e69de29b…; created empty locally.
- `phase1/spike2-b82/source/gkmanifest.h` (1,578,085 B, over the
  connector limit): closed by **reproduction** — after the
  hostgate run the local file's blob is 58be684c58f2, byte-
  identical to the head blob (and to B81's; the manifest did not
  change in B82). 69/69 closed.
- UNCHANGED at the head: tools/opengoal/armv6-goalc-target.patch
  (blob f6b1defc…, same as B79–B81) — no compiler-patch change.

**Icon borrowing (noted per instructions):** jak.icn + jak-icon.png
copied byte-identical from OUR spike2-b74 tree (md5
16e1c36b34ea75f5aee79b2bff5612d7 / b288edecf528a607b3431be0c8bbf714)
— programme assets, not his code. Same borrowing as B75–B81
(Claude's PR tree carries no binaries).

## Step 1 — goalc: no rebuild needed, state proven

The cumulative patch is byte-identical to B81's, and the live
~/jak-toolchain/jak-project was proven to be exactly upstream +
that patch (`patch -p1 -R --dry-run` clean, zero rejects —
phase1/b82-ladder/patch-state-check.log). The existing
goalc-armv6-slice is the compiler for this patch state and was
used as-is. Environment: the VM had lost Ubuntu gcc-arm-none-eabi
again (the recurring package loss); reinstalled — 13.2.1
(15:13.2.rel1-2) verified at /usr/bin/arm-none-eabi-gcc before
the gate compile.

## Step 2 — hostgate (his scripts/hostgate.sh, TREE_NAME=spike2-b82)

Exit 0 (log: phase1/b82-ladder/hostgate-b82.log; full output
~/jak-toolchain/out/hostgate.out). Required lines as produced here:

```
PLAY returned 0x0 verdict=PASS
B81 summary symstr=1 verdict=PASS
B82 object login rc=0 objs=3 code=1 depth-cue before=0xffc36f18 after=0xffc36f18 fn=0xffc36f18 vector-dot 0xff9e7b80->0xff9e7b80 verdict=PASS
DISPATCH summary frames=60 idle=0 verdict=PASS
GS79 summary game-text-prims=1 verdict=PASS
PROPER summary fails=0 fail_lines=0 evidence_missing=0 name_mismatch=0 ring_bytes=38736 verdict=ALL-PASS
```

The B82 object-login line is **identical to Claude's own qemu
run, addresses included** (depth-cue's function cell untouched by
the login: before = after = fn). GK census: syms=4865 funcs=4900
types=557 statics=724084 fixups=20438 — **identical to Claude's
qemu census** and to B81's. EE block 67,108,864 B (64 MiB).
**STATE ERROR lines: 0.** (Ring bytes 38,736 here vs 38,734 in
his qemu output — a 2-byte ring-content difference; every verdict
line matches.)

## Step 3 — device build (his scripts/build.sh)

Exit 0 (log: phase1/b82-ladder/device-build-b82.log). Linear heap
patched to 48 MiB in both the .3dsx and the CIA ELF.
cia_parseback.py: title 0x0004000004A4D000 (ticket + TMD agree),
TMD version raw 64816 = **63.19.0**. Self-identification: main.c
BUILD_NUM 82, Makefile "Build 82", build-cia.sh BUILD_NUM=82.

**Drift check vs B81** (scripts/drift.sh,
phase1/b82-ladder/drift-b81-b82.txt): 14 lines, all in the
GK/harness set — CSWTCH renumbering and the standing get_arg
alternation, `gameLiveLoop.constprop.0` smaller (the GAME.CGO
reload is gone), `gk_dgo_load_file` 8 bytes smaller (the login
rules). **Zero library drift.**

## Azahar gate — CIA BOOT (the named reads: past B81's halt? letters?)

Harness: builds/b82-azahar-gate/run-gate.sh (adapted from B81's;
same SD set — the full CGO/DGO package so ART.CGO is present,
mirroring Nate's card). It installs JakP0-Build82.cia into the
gate's emulated NAND and boots the installed content .app
(…/title/00040000/04a4d000/content/b45720b5.app) — the CIA as an
installed title, never the .3dsx. Evidence:
builds/b82-azahar-gate/evidence-20261210-001909/.

What the boot path did (device log jakp0-s2-log.txt):

- TIT.DGO / VI1.DGO / INT.DGO receipts clean; device GK census
  identical to hostgate (4865 / 4900 / 557 / 724084 / 20438);
  **STATE ERROR: 0.**
- `DGO verdict ART.CGO … objs=21 typed=20 linked=20 miss=0` —
  the texture pages link, as in B81.
- `LIVE begin` → **font verdict at the first poll**: `LIVE font
  found (text uses your font) (from ART.CGO, set up here)` —
  B82's new wording; no GAME.CGO reload anywhere in the log.
- **The B81 halt point, passed and left far behind:** B81's gate
  died after LIVE frame 3 + one `GK new-method` (Undefined
  Instruction in EE code). B82's LIVE frame counter advanced
  monotonically at every poll for the full dwell — 1,500 →
  3,900 → 6,300 → 9,000 → 11,700 → 14,400 → 17,100 → 19,800 —
  with prims rising 76 → 108 and draws 1 → 9 after the font
  setup, Azahar at 99–100% speed / ~60 FPS throughout, and
  **no exception of any kind** (exc_seen=0; the run ended by the
  dwell rule, not by a halt). The bottom screen shows the clean
  B82 LIVE UI ("THE GAME IS DRAWING", STEP PLAY / KDISP / ID all
  OK). The Witness streamed the whole run (discrx=0).
- **The letters read, stated plainly:** the top screen shows the
  yellow line for the entire run, but in every sampled frame
  (t=45 s, 225 s, 360 s; pixel-profiled, not eyeballed) it is
  the **solid bar form** — a full-width band with a block under
  its left end, no glyph gaps. So in Azahar the line does NOT
  resolve into letters even though the font verdict is `found`
  and the hostgate's GS79 check proves the text prims carry the
  font pattern (font-reloc decode/pattern pass). This is the
  same Azahar top-screen limitation that dogged B79–B81 (where
  hardware and gate repeatedly parted ways at exactly this
  surface); the letters verdict belongs to Nate's hardware run,
  where Claude's card predicts bar → letters ~2 s after the font
  is set up and the game keeping on running. Reported alongside
  the delivery per the rule; it does not hold the ship.

**Gate vs B81's gate, in one line:** B81 travelled one step past
its font load and halted inside EE code; B82 passes the font
setup in its new form and runs ~19,800 frames past it with no
halt — the depth-cue seat is closed in the gate, and the only
read left open (letters) is the one Azahar has never been able
to give.

## Push staging

Paths staged at ~/workspace/repo-push/jak-build82.paths (70 paths:
the 69 fetched files + this worklog) — NOT pushed (pushes and
merges are Nate's; PR #10 is Claude's branch).
