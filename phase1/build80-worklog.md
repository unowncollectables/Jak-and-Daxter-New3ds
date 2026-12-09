# JAK AND DAXTER — Build 80 worklog (Ghost lane, Dec 9, 2026)

**Build:** JakP0-Build80.cia — v63.17.0, title 0x0004000004A4D000
**Deliverable:** ~/workspace/jak-3ds-port/builds/JakP0-Build80.cia
(2,029,504 B, SHA1 3d767c46a59294777098c27fe619e32d4897ae3e)
**SD data:** unchanged. GAME.CGO is already on Nate's card from the
Dec 7 package (jak3ds/GAME.CGO, 6,625,072 B). No SD delivery.

## Provenance

Claude's PR #8 `claude/b80-live` @ 4cd990d441, base `claude/b79-gs`
@ 704538c85c (the B79 head). Built as-is per Nate's Claude rule;
nothing of his edited. What B80 is (his worklog, phase1/b80/):
B79's play/dispatch/live loop sat in `properProof`, which the boot
path never reaches — on Nate's B79 hardware run the game booted,
linked and stopped with a black top screen. B80 adds
`gameStartAndShow()` at the end of gameBoot (threads-late, display
spawn, `(play #f #f)`, live loop — NO menu pick), and moves the
GAME.CGO font load to live-loop frame 120 (`liveLoadFont`), the
level arena reset first. The on-screen string still reads
"3DS PORT - BUILD 79" (not bumped, his note).

## Fetch verification (the B45 process, applied in full)

Recursive listings at both heads (phase1 + scripts + tools, plus
the repo-root builds/ dir): the delta vs the B79 head is **65 new
files, 0 changed, 0 removed** — the whole spike2-b80 tree (61),
phase1/b80 records (3: his worklog + two qemu outputs) and
builds/TEST-CARD-BUILD80.md. All 65 fetched and blob-verified
before anything built on them (log:
phase1/b80-ladder/fetch-verify.log):

- 64/65 byte-exact via get_file_contents (resource.text), git blob
  SHA-1 matching the pinned head.
- `phase1/spike2-b80/source/gkmanifest.h` (1,577,536 B, over the
  connector limit): its blob at the B80 head is **0f024ee3ce3d —
  byte-identical to B79's shipped manifest**, so the local verified
  B79 copy was carried over and its blob re-verified against the
  head. 65/65 closed.
- Notably UNCHANGED at the head: tools/opengoal/
  armv6-goalc-target.patch (blob f6b1defc…, same as B79) and all of
  scripts/. No compiler-patch change in B80.

**Icon borrowing (noted per instructions):** jak.icn + jak-icon.png
copied byte-identical from OUR spike2-b74 tree (md5
16e1c36b34ea75f5aee79b2bff5612d7 / b288edecf528a607b3431be0c8bbf714)
— programme assets, not his code. Same borrowing as B75/B76/B79.

## Step 1 — goalc: no rebuild needed, state proven

The cumulative patch is byte-identical to B79's, and the live
~/jak-toolchain/jak-project was proven to be exactly upstream +
that patch (`patch -p1 -R --dry-run` clean across all 23 files,
zero rejects — phase1/b80-ladder/patch-state-check.log). The
B79-built goalc-armv6-slice already installed in armv6-bin/ is the
compiler for this patch state, so it was used as-is.
Environment: the VM had again lost Ubuntu gcc-arm-none-eabi;
reinstalled — 13.2.1 (15:13.2.rel1-2) verified at
/usr/bin/arm-none-eabi-gcc, as scripts/hostgate.sh requires.

## Step 2 — hostgate (his scripts/hostgate.sh, TREE_NAME=spike2-b80)

Exit 0 (log: phase1/b80-ladder/hostgate-b80.log; full output
~/jak-toolchain/out/hostgate.out). Tail as produced here:

```
PLAY returned 0x0 verdict=PASS
DISPATCH summary frames=60 idle=0 verdict=PASS
GS79 summary game-text-prims=1 verdict=PASS
PROPER summary fails=0 fail_lines=0 evidence_missing=0 name_mismatch=0 ring_bytes=37061 verdict=ALL-PASS
```

GK census: syms=4861 funcs=4896 types=557 statics=723996
fixups=20432 — **identical to Claude's own qemu census**
(phase1/b80/qemu-hostgate-b80.out), as are the GS79 numbers
(tris=76, bbox=(32,24)-(169,33), lit-in-text-box=672, font-reloc
same=1 pattern=1). EE block 67,108,864 B (64 MiB).
**STATE ERROR lines: 0.**

## Step 3 — device build (his scripts/build.sh)

Exit 0 (log: phase1/b80-ladder/device-build-b80.log). Linear heap
patched to 48 MiB in both the .3dsx and the CIA ELF.
cia_parseback.py: title 0x0004000004A4D000 (ticket + TMD agree),
TMD version raw 64784 = **63.17.0**. Self-identification: main.c
BUILD_NUM 80 ("live loop on the boot path (B79 put it in the PROPER
entry only); tree spike2-b80"), Makefile APP_DESCRIPTION "Build 80
(the game drawing on the top screen at boot)", build-cia.sh
BUILD_NUM=80.

**Drift check vs B79** (scripts/drift.sh,
phase1/b80-ladder/drift-b79-b80.txt): 14 lines, all in the harness
set — CSWTCH renumbering, gameLiveLoop.constprop.0 (new in B80),
get_arg size alternation (the standing multi-object artefact),
main/properProof size changes (the boot-path move itself). **Zero
library drift.**

## Azahar gate — CIA BOOT (the named read: top screen, no pick)

Harness: builds/b80-azahar-gate/run-gate.sh (adapted from B79's).
It installs JakP0-Build80.cia into the gate's emulated NAND and
boots the installed content .app (…/title/00040000/04a4d000/
content/7a3586aa.app) — the CIA as an installed title, never the
.3dsx. Evidence: builds/b80-azahar-gate/evidence-20261209-195608/.

What the boot path did (device log jakp0-s2-log.txt):

- TIT.DGO: layout=GOAL objs=15 typed=13 linked=13 fixups=7100 miss=0
- VI1.DGO: layout=GOAL objs=55 typed=43 linked=43 fixups=35929 miss=0
- INT.DGO: layout=GOAL objs=8 typed=7 linked=7 fixups=4205 miss=0
- Device GK census identical to hostgate (4861 / 4896 / 557 /
  723996 / 20432); EE block 67,108,864 B. **STATE ERROR: 0.**
- **The B80 change itself fired with no menu pick:**
  `LIVE display spawn proc=0x10f7634` → `LIVE play call` →
  `LIVE play returned 0x0` → `LIVE begin`. The live loop ran;
  frame lines 1–3 logged (gs-frames counting). The bottom screen
  switched to the LIVE headline (visible in the captured frames).
  Witness streamed (discrx=0, as always); its snapshot verdict
  still reads DISPLAY-LOOP-LINKED — the sampler's waypoint never
  advanced past BOOT_VERDICT before the halt below.

**The gate's failure, stated plainly:** at guest t≈17.97 s Azahar
logged **Exception Type: Undefined Instruction** and halted with
its exception dialog up (all three captured frames are
byte-identical — the state never moved again). Registers from the
dialog: PC 0x7C84F56E, LR 0x001403D8 (in the app binary), SP
0x08007728, R10 0x08168000 (the EE base). The device log's last
lines are the GAME.CGO link: `LIVE font load begin (GAME.CGO)`,
then DGOOBJ lines through i=327 — **all 328 objects of GAME.CGO
linked** — and then nothing: the `LIVE GAME.CGO rc=` line and the
`LIVE font found/missing` verdict never printed. The crash sits at
the tail of the font load (inside gk_dgo_load_c's execute phase or
the font-setup call it feeds), i.e. AFTER the bar had its two
seconds and BEFORE the font verdict. Claude's predicted sequence
(bar first, letters ~2 s later) reached the bar stage and died at
the font-load step in the emulator.

**Consequences for the named read:** the letters-vs-bar question
was NOT answered in the gate — the exception dialog occludes the
top screen in every captured frame, and the loop's own frame lines
only sample frames 1–3 (prims=0 there; the next sample would have
been frame 300, never reached). What the gate does prove: the
boot-path start works end to end (spawn, play, LIVE begin, 120
frames to the font-load trigger) with zero input. Whether the
font-load crash is a build property or an Azahar divergence is
exactly what the hardware run arbitrates — the house rule stands
(Azahar is not a verdict): if Nate's console shows the same death,
Claude gets the seat (font-load tail, PC/LR above); if it runs
through to letters, this goes in the emulator-divergence registry.
This gate result is reported alongside the delivery, per the rule;
it does not hold the ship.

## Push staging

Paths staged at ~/workspace/repo-push/jak-build80.paths (66 paths:
the 65 fetched files + this worklog) — NOT pushed (pushes and
merges are Nate's; PR #8 is Claude's branch).
