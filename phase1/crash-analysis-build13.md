# Crash analysis — Jak Build 13 (crash_dump_00000025.dmp)

Nate's Build 13 run crashed before the first frame. Evidence: Luma
crash dump `crash_dump_00000025.dmp` (2,220 B, Dec 4, 2026). No
`jakp0-s2-log.txt` arrived — consistent with the diagnosis below:
the crash happens during startup character loading, long before the
log's FINAL lines exist. Symbolicated against the preserved Build 13
ELF (`phase1/spike2-b13/spike2-b13.elf`).

## The fault

- Exception type 3 = **data abort**. DFSR = 0x00000001 → fault
  status 0001 = **alignment fault**, WnR = 0 (a read).
- **PC = 0x00102178** → `vldr s15, [r4, #4]` inside `loadAnimFor`
  (spike2-b13/source/main.c:1115 — the invbind transpose copy,
  `inv[r * 4 + c] = raw[r + 4 * c]`). The code dump in the .dmp
  matches the ELF bytes at this address instruction for instruction.
- **FAR = 0x08322369** — the exact address the vldr tried to read.
- The saved return address in loadAnimFor's frame (SP+516, verified
  against the prologue layout) is **0x00102f94** → the return into
  `setupChars` after its **first** `loadAnimFor` call:
  `loadAnimFor(sage, "sdmc:/jakp0/sage-lod0.j3da",
  "sage-idle-ecorocks-breathe")` (r1 at the call site = the
  "sage-idle-ecorocks-breathe" rodata string, confirmed in the ELF).

Register cross-checks, all consistent:

- r9 = 0x08322240 = `buf`, the malloc'd file buffer (loadAnimFor
  moves it to r9 at function head). **FAR − buf = 297.**
- A host parse of the shipped `sage-lod0.j3da` with the parser's own
  walk puts **joint 3's invbind matrix at file offset 297** — joint
  3 is `chest`. Its parent word sits at 293 (= the crash-time lr,
  which this loop uses as a scratch pointer), and joint 4's record
  starts at 361 (= crash-time r6, the already-advanced `p`).
- sl = 74 = sage's joint count (jc). The parent-array pointer (ip)
  shows four parents already stored: joints 0–2 completed, the walk
  died on **joint 3 — the first misaligned matrix in the file**
  (joints 0, 1, 2 sit at offsets 64, 144, 220 — all ≡ 0 mod 4;
  joint 3 sits at 297 ≡ 1 mod 4).

## The mechanism

J3DA joint records are **packed with no alignment padding**: a
length-prefixed name string of arbitrary length, a 4-byte parent,
then the 64-byte invbind matrix. Where a matrix lands mod 4 is
entirely determined by the cumulative name lengths, so misaligned
matrices are the norm, not the exception. Host census of every file
in the Build 13 package (parser-exact walk):

| file | joints | misaligned matrices | first bad joint |
|---|---|---|---|
| sage-lod0.j3da | 74 | 56 | 3 ('chest') |
| eichar-lod0.j3da | 83 | 66 | 0 |
| sidekick-lod0.j3da | 49 | 41 | 0 |
| assistant-lod0.j3da | 96 | 74 | 0 |
| explorer-lod0.j3da | 58 | 45 | 3 |
| farmer-lod0.j3da | 63 | 49 | 3 |
| yakow-lod0.j3da | 33 | 27 | 0 |
| sharkey-lod0.j3da | 13 | 13 | 0 |
| evilplant-lod0.j3da | 15 | 13 | 0 |

The parser did `const float* raw = (const float*)p;` and copied
through it. In **Build 13's compile**, GCC fused that copy into the
transpose loop and emitted `vldr` directly on the file pointer.
**VFP loads take an alignment fault on unaligned addresses** on the
ARM11 — so the first misaligned matrix killed the process.

## Why Builds 11/12 lived (and why this is not a Build 13 content bug)

The file is byte-identical to Build 12's (md5
`bf3662a870a075bee8dffec04dbe3eba` both packages) and the parser
source is identical too (diffed: the only loadAnimFor change in
Build 13 is the `fold_invmain` gate, after the joint walk). What
changed is the **instruction selection**: in Build 12's ELF the same
loop reads the file pointer with scalar `ldr ip, [r1, #4]`
(0x102558), which does not alignment-fault on this core and returns
the correct bytes — proven by Samos's correct on-hardware animation
in Builds 11/12 (Jak and Daxter's files have misaligned matrices
from joint 0 and also animated correctly). The bug was latent in
every build since the J3DA loader first ran; Build 13's recompile
(setupChars grew around the same function) flipped the lowering to
vldr and armed it.

Ruled out by the evidence: MAX_CHARS 3→13, Keira's 96-joint limit
(assistant jc = 96 = ANIM_MAX_JOINTS, passes the `>` check, and her
load was never reached), the camera tour, sharkey's placement, the
fold flags — the crash is in the **first** character's anim load,
before any Build 13 novelty executed.

## The fix (Build 14, spike2-b14)

1. **loadAnimFor joint walk:** the 64-byte matrix is staged with
   `memcpy` into an aligned stack `float rawbuf[16]`; the transpose
   reads only the stack copy. Verified in the Build 14 ELF: the
   file→stack move compiles to a scalar ldr/stmia copy loop (the
   mechanism Build 12 proved on hardware), and the transpose's
   vldrs read the stack buffer.
2. **Same class, closed in `mtxFromStorage`** (frame matrices
   M0/M1): it took a `const float*` into the packed buffer at
   stream-head offsets that take every mod-4 value across sage's
   own clips (fixed64 heads at offsets ≡ 0, 2, 3, 1, 0 mod 4).
   Build 13's compile happened to read it with scalar ldr — safe
   by core behaviour, not by contract. It now takes `const u8*`
   and stages through an aligned local via memcpy, like (1).
3. **Audit of the rest of the loader:** `animRecord`'s tq pointer
   is used only as a `memcpy` source ✓; `rd32` / `jpStr` /
   `jpSkipStream` are already memcpy-based ✓; the skinning and
   playback paths read only malloc'd copies and struct arrays
   (aligned) ✓. No other float dereference of packed file bytes
   exists in the harness.

Nothing else changes in Build 14: same cast, placements, clips,
flags and 5-shot tour as Build 13. BUILD_NUM=14 verified in the
compiled ELF at both banner sites (`mov r3, #14` for the log
header snprintf, `mov r1, #14` for the console printf).

## What the missing log would have confirmed

Nothing about the fault — the dump convicts on its own, and a crash
during setupChars precedes any log finalisation. Build 14's log is
the fix's verdict: it should show the `JakP0-Build 14` banner, all
thirteen `merc model=` lines with their clips, per-character
skin/anim FINALs, and a frame total comparable to Build 12's
39.63 ms baseline plus the cast's cost curve.
