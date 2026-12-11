# JAK AND DAXTER — Build 76 worklog (Ghost lane, Dec 8, 2026)

**Build:** JakP0-Build76.cia — v63.13.0, title 0x0004000004A4D000
**Deliverable:** ~/workspace/jak-3ds-port/builds/JakP0-Build76.cia
(1,888,192 B, SHA1 31e92571d9ba7ec8d8032ef34121a7a626a37c16)
**SD data:** unchanged (Claude's statement; the gate ran on the B73 SD
set as-is).

## Provenance

Claude's PR #4 (branch claude/b76-play, head
a1081847d06d641acbaaacf9e4a10bb6afbab64a), a single commit stacked on
the B75 head b401d56e that Nate approved for B75. Built as-is per
Nate's Claude rule: no line of his code edited; the Azahar gate ran
alongside and is reported with the delivery.

## Fetch verification (the B45 process fix, applied in full)

All 57 files of the PR delta were fetched through the GitHub
connector and verified before anything built on them
(log: phase1/b76-ladder/fetch-verify.log):

- 56 files via get_file_contents: the bytes written hash (git blob
  SHA-1) to the blob SHA the connector reported for the pinned head —
  56/56 exact.
- phase1/spike2-b76/source/gkmanifest.h (1,545,102 B) exceeds the
  connector's text limit; it was fetched from the raw URL at the
  pinned commit that the connector itself supplied, and its blob
  SHA-1 matches the head's (ad0a67a65e…) — verified, not assumed.
- **57/57 verified. Zero mismatches.**

## Step 1 — goalc rebuild (his build-goalc.sh, local equivalent)

His script clones jak-project fresh; the LIVE toolchain's jak-project
is not a git checkout, so the clone route fails here (it did — exit
128, nothing touched). The step was executed as its exact local
equivalent, same as the B75 lane's compiler rebuild:

- The B75 patch was fetched from b401d56e and blob-verified, then
  reverse-applied to ~/jak-toolchain/jak-project — clean, zero
  rejects, proving the live tree was exactly upstream (acf0c392) +
  the B75 patch.
- The B76 patch (the verified fetched file) applied clean, zero
  rejects.
- goalc-armv6-slice rebuilt via the existing cmake/ninja tree
  (ninja exit 0) and installed to jak-project/armv6-bin/.

Environment repair along the way: the VM had again lost the Ubuntu
gcc-arm-none-eabi package; reinstalled — 13.2.1 (15:13.2.rel1-2),
the pin his hostgate.sh requires (devkitARM 16.1.0 hangs the gate,
proven in B72).

**Icon borrowing (noted per instructions):** Claude's tree lacks
jak.icn / jak-icon.png. Both copied byte-identical from OUR
spike2-b74 tree (jak.icn md5 16e1c36b34ea75f5aee79b2bff5612d7,
jak-icon.png md5 b288edecf528a607b3431be0c8bbf714) — programme
assets, not his code. Same borrowing as B75.

## Step 2 — hostgate (his scripts/hostgate.sh, TREE_NAME=spike2-b76)

Exit 0. Log: phase1/b76-ladder/hostgate-b76.out. The tail, as
produced here:

```
PLAY returned 0x0 verdict=PASS
PROPER summary fails=0 fail_lines=0 evidence_missing=0 name_mismatch=0 ring_bytes=14983 verdict=ALL-PASS
```

- GK census: syms=4789 funcs=4370 types=527 statics=668628
  fixups=20929 — **identical to Claude's own qemu census** (his
  phase1/b76/qemu-hostgate-b76.out carries the same GK init line).
- **STATE ERROR lines: 0** — in our run and in his. The 8
  inherit-state lines present in every build through B75 are gone.
- EE block 58,720,256 B (56 MiB), as designed.

## Step 3 — device build (his scripts/build.sh)

Exit 0 (log: phase1/b76-ladder/device-build-b76.log). Linear heap
patched to 48 MiB in both the .3dsx and the CIA ELF (carried B75
geometry). cia_parseback.py: title 0x0004000004A4D000 (ticket + TMD
agree), TMD version raw 64720 = **63.13.0**. Self-identification:
main.c BUILD_NUM 76; Makefile APP_DESCRIPTION "Build 76 (play runs:
method inheritance, sized object-new, static tags, 56 MiB EE)".

**Drift check vs B75** (scripts/drift.sh,
phase1/b76-ladder/drift-b75-b76.txt): 28 lines, all inside the GK
slice / bridge / manifest set — bridge_method_set grew (method
inheritance), bridge_object_new + bridge_unset_method +
new_object_sized new (his fixes), gk_fixups grew with the record,
CSWTCH renumbering. **Zero library drift.**

## Azahar gate — CIA BOOT

Harness: builds/b76-azahar-gate/run-gate.sh (adapted from B75's). It
installs JakP0-Build76.cia into the gate's emulated NAND and boots
the installed content .app (…/title/00040000/04a4d000/content/
a3a7e52b.app) — the CIA as an installed title, never the .3dsx.
Evidence: builds/b76-azahar-gate/evidence-20261209-033346/.

Gate receipts (guest log jakp0-s2-log.txt, 391 lines):

- TIT.DGO: objs=15 linked=13 fixups=7100 miss=0
- VI1.DGO: objs=55 linked=43 fixups=35929 miss=0
- INT.DGO: objs=8 linked=7 fixups=4205 miss=0
- Device GK census identical to the hostgate census (4789 / 4370 /
  527 / 668628 / 20929); EE block 58,720,256 B.
- **STATE ERROR: 0. Null-parent: 0.** No BADTYPE, no DOUBLE-FREE.
- Witness streamed the whole run: 8,050 lines over ~33.6 min of
  guest time, live=STILL at the BOOT_VERDICT waypoint, discrx=0
  (as always).
- Frames shot-02 (t=90 s) and shot-44 (t=1980 s): the clean
  bottom-screen selector with the **B76** tag — START GAME /
  SYNTHETIC (DEBUG) / PROPER PROOF (DEBUG), TITLE status, KEYS
  pill — legible and unchanged across a 33-minute dwell. No crash.

Scope note, stated plainly: in the device build the (play) call sits
behind the PROPER PROOF menu pick (main.c logs PLAY call / PLAY
returned inside the PROPER run). The gate harness sends no input —
the same scope as every prior Jak gate — so the gate's end state is
the selector, and the (play) return is proven by the hostgate above.
The hardware run (Nate picks PROPER PROOF) is the device proof, per
Claude's test card. Harness history: the first gate run stopped at
~90 s on my B75-era stop condition (DGO/BOOT markers); the condition
was corrected to the B76 marker and the gate re-ran the full window.

## Push staging

Paths staged at ~/workspace/repo-push/jak-build76.paths (58 paths:
the PR's 57 + this worklog) — NOT pushed (pushes and merges are
Nate's; PR #4 is Claude's branch).
