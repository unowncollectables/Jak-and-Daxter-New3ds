# JAK AND DAXTER — Build 81 worklog (Ghost lane, Dec 9, 2026)

**Build:** JakP0-Build81.cia — v63.18.0, title 0x0004000004A4D000
**Deliverable:** ~/workspace/jak-3ds-port/builds/JakP0-Build81.cia
(2,030,528 B, SHA1 0d7bb4ef7bcc72ecc9892811bf2b4e64b0bd63e5)
**SD data:** unchanged. No SD delivery.

## Provenance

Claude's PR #9 `claude/b81-symstr` @ cafe3736b9, base `claude/b80-live`
@ 4cd990d441 (the B80 head). Built as-is per Nate's Claude rule;
nothing of his edited. What B81 is (his worklog, phase1/b81/): B80
started the game on hardware, then crashed in `gkfn_name_eq` from
`file-info-correct-version?` during `(method relocate texture-page)`
on `tpage-463` in ART.CGO — `(symbol->string sym)` reads the word at
sym+0x20000, where gk-lite kept no name table, so a statics word was
used as a string. B81 adds the table: hostgate.sh rewrites
SYM_TO_STRING_OFFSET to #x1ef000 for trees carrying
`gensrc/.b81-symstr`; gk-lite gains GK_SYMSTR_DELTA 0x1EF000 with a
GOAL string per cell for #f, #t, every manifest symbol and every
DGO-interned symbol; gk_init stamps the symbol type word across the
symtab tail.

## Fetch verification (the B45 process, applied in full)

Targeted delta (shallow listings of phase1/scripts/tools/builds at
both heads + full walk of the new subtrees; log:
phase1/b81-ladder/delta-targeted.log): **68 files** — the whole
spike2-b81 tree (62) + phase1/b81 records (3) +
builds/TEST-CARD-BUILD81.md + tools/rung3/b81-symstr-tests.gc (new)
+ **scripts/hostgate.sh CHANGED** (c8d79554 → e3fb0e10, the B81
symstr gate checks; the local copy was replaced with the head bytes
and the build used his script as shipped). All 68 fetched and
blob-verified before anything built on them (log:
phase1/b81-ladder/fetch-verify.log):

- 67/68 byte-exact via get_file_contents (resource.text), git blob
  SHA-1 + size matching the pinned head.
- `phase1/spike2-b81/source/gkmanifest.h` (1,578,085 B, over the
  connector limit): closed by **reproduction** — the hostgate run
  regenerated it byte-identical to the head blob 58be684c58f2
  (size 1,578,085). 68/68 closed.
- UNCHANGED at the head: tools/opengoal/armv6-goalc-target.patch
  (blob f6b1defc…, same as B79/B80) — no compiler-patch change.

**Icon borrowing (noted per instructions):** jak.icn + jak-icon.png
copied byte-identical from OUR spike2-b74 tree (md5
16e1c36b34ea75f5aee79b2bff5612d7 / b288edecf528a607b3431be0c8bbf714)
— programme assets, not his code. Same borrowing as B75–B80.

## Step 1 — goalc: no rebuild needed, state proven

The cumulative patch is byte-identical to B80's, and the live
~/jak-toolchain/jak-project was proven to be exactly upstream +
that patch (`patch -p1 -R --dry-run` clean, zero rejects —
phase1/b81-ladder/patch-state-check.log). The B80-built
goalc-armv6-slice is the compiler for this patch state and was used
as-is. Environment: the VM lost Ubuntu gcc-arm-none-eabi twice
during this lane (the recurring package loss); reinstalled —
13.2.1 (15:13.2.rel1-2) verified at /usr/bin/arm-none-eabi-gcc
before the gate compile. (The first hostgate attempt died at the
gate compile on the missing binary; nothing else was affected —
the re-run below is the gate of record.)

## Step 2 — hostgate (his scripts/hostgate.sh, TREE_NAME=spike2-b81)

Exit 0 (log: phase1/b81-ladder/hostgate-b81.log; full output
~/jak-toolchain/out/hostgate.out). Required lines as produced here:

```
PLAY returned 0x0 verdict=PASS
DISPATCH summary frames=60 idle=0 verdict=PASS
GS79 summary game-text-prims=1 verdict=PASS
B81 symstr table cell=0x8208 str=0x18d4b4 chars=texture-page verdict=PASS
B81 summary symstr=1 verdict=PASS
PROPER summary fails=0 fail_lines=0 evidence_missing=0 name_mismatch=0 ring_bytes=37962 verdict=ALL-PASS
```

GK census: syms=4865 funcs=4900 types=557 statics=724084
fixups=20438 — **identical to Claude's own qemu census**
(phase1/b81/qemu-hostgate-b81.out), as is the symstr line
(names=4867 bytes=163931 delta=0x1ef000 overflow=0). EE block
67,108,864 B (64 MiB). **STATE ERROR lines: 0.**

## Step 3 — device build (his scripts/build.sh)

Exit 0 (log: phase1/b81-ladder/device-build-b81.log). Linear heap
patched to 48 MiB in both the .3dsx and the CIA ELF.
cia_parseback.py: title 0x0004000004A4D000 (ticket + TMD agree),
TMD version raw 64800 = **63.18.0**. Self-identification: main.c
BUILD_NUM 81, Makefile "Build 81", build-cia.sh BUILD_NUM=81.

**Drift check vs B80** (scripts/drift.sh,
phase1/b81-ladder/drift-b80-b81.txt): 19 lines, all in the
GK/harness set — CSWTCH renumbering, the standing get_arg
alternation, gk_fixups/gk_func_names/gk_sym_names growth (the
symstr table itself), gk_init growth, and B81's new symbols
(gk_symstr_set, symstr_cur, symstr_overflow). **Zero library
drift.**

## Azahar gate — CIA BOOT (the named reads: font load, texture pages, top screen)

Harness: builds/b81-azahar-gate/run-gate.sh (adapted from B80's;
SD set extended with the full CGO/DGO set from the Dec 7 package so
ART.CGO is present, mirroring Nate's card). It installs
JakP0-Build81.cia into the gate's emulated NAND and boots the
installed content .app (…/title/00040000/04a4d000/content/
ba4bd23e.app) — the CIA as an installed title, never the .3dsx.
Evidence: builds/b81-azahar-gate/evidence-20261209-215253/.

What the boot path did (device log jakp0-s2-log.txt, 1,915 lines):

- GK init with the symstr table live on device: `GK symstr
  names=4867 bytes=163931 delta=0x1ef000 overflow=0`; device GK
  census identical to hostgate (4865 / 4900 / 557 / 724084 /
  20438); **STATE ERROR: 0.**
- TIT.DGO 15/13 fixups=7100 miss=0 · VI1.DGO 55/43 fixups=35929
  miss=0 · INT.DGO 8/7 fixups=4205 miss=0.
- **The B81 fix target, exercised and passed:** `DGO open ART.CGO
  objs=21` during play → `DGO verdict ART.CGO … objs=21 typed=20
  linked=20 miss=0` (texture-page objects tpage-* LINKED
  throughout the boot DGOs as well) → `LIVE play returned 0x0`.
  The load that killed B80 on hardware completes here.
- `LIVE begin`; frames 1–3 logged; the bottom screen switched to
  the LIVE headline (visible at the bottom of the captured
  frames).
- **The B80 gate crash point, passed:** at live-loop frame 120,
  `LIVE font load begin (GAME.CGO)` → all 328 objects linked
  (DGO verdict GAME.CGO miss=0) → `LIVE GAME.CGO rc=0 objs=328
  linked=20 relocated=9 code=308` → GS texture-relocate lines →
  `LIVE font found (text uses your font)`. B80's gate printed
  none of these lines — it died at this load's tail. (One engine
  line rides along: `ERROR: could not resize heap to remove
  gamefont.` — non-fatal; the font verdict still reads found.)
- One step further: `GK new-method size=88 -> off=0x2a343d4` —
  the game kept executing past the font load.

**The gate's failure, stated plainly:** after that line Azahar
halted on **Undefined Instruction** (azahar_log.txt, wall
t≈23.9 s) with its exception dialog up; both captured frames are
byte-identical (dialog state, frozen). Registers: PC 0x0AF70CD0 —
inside the EE block (base 0x08168000), i.e. in GOAL-compiled code,
not the app binary — LR 0x002E6E94 (app binary), R12 0x0AF70CC0,
SP 0x0C607FE8, R10 0x08168000 (EE base). The Witness streamed the
whole run (discrx=0); its sampler verdict stayed
DISPLAY-LOOP-LINKED, as in B80.

**Consequences for the named reads:** B81's gate travels strictly
further than B80's — the texture-page load (its fix) and the font
load (B80's gate crash) both complete — and dies one step later,
inside EE code after a `GK new-method`. The letters-vs-bar visual
read was again NOT obtained: the exception dialog occludes the
top screen in every frame (the device log's own verdict is `LIVE
font found`, so on hardware the text should draw as letters if
the run gets that far). Whether this new halt is a build property
or an Azahar divergence is the hardware run's call, as before:
if Nate's console dies at the same place, Claude gets a clean new
seat (post-font-load, first new-method after LIVE font found,
registers above); if it runs on, this goes in the
emulator-divergence registry. Reported alongside the delivery
per the rule; it does not hold the ship.

## Push staging

Paths staged at ~/workspace/repo-push/jak-build81.paths (69 paths:
the 68 fetched files + this worklog) — NOT pushed (pushes and
merges are Nate's; PR #9 is Claude's branch).
