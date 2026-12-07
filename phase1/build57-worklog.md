# Build 57 worklog — ARM KERNEL objects (NEED-ARM-OBJECTS → NEED-PLAY)

Dec 6, 2026. Tree `phase1/spike2-b57` (copy of shipped b56). AI-assisted.

## What shipped

Retail `KERNEL.CGO` is PS2 MIPS. Build 57 compiles the matching
OpenGOAL `goal_src/jak1/kernel/*.gc` sources through
`goalc-armv6-slice` and links them into the EE slice alongside the
PROPER math corpus.

- Host gate: `verdict=ALL-PASS`
- Slice: 432 functions, 501 symbols (includes `identity`,
  `kernel-dispatcher`, `execute-process-tree`, `string=`, …)
- CIA: `JakP0-Build57.cia`, tmd 57.0.0, TID `0004000004A4D000`,
  SHA1 `39ab84511169ac6088f8569c7437a0246ce7f443`, size 349632
- Boot path: CGO walk → gk_init → ARM symbol census →
  `identity(42)` → `NEED-PLAY` (GAME/`play` still missing)

## Tools

- `tools/rung3/boot_inventory.py` / `work-b41/boot-compile-files.sh`:
  form-by-form KERNEL inventory (415 OK / 13 gaps — mostly x86 asm
  thread/catch and 64-bit IntegerMath).
- `tools/rung3/mkcorpus_boot.py`: layers KERNEL onto corpus-b40.
  Skips: boot gaps, host-owned `format` bridge, load-time exec,
  top-level `(new …)` pool construction, reader-cond blocks that
  allocate. Injects PC_PORT scratchpad stubs.
- `scripts/hostgate.sh`: regenerates corpus-b57 → gkslice.

## Runtime / layout

- `GK_STATIC_REGION` 0x1000 → 0x4000 (statics image ~7 KiB).
- `statics_build` refuses truncate instead of silently clipping.

## Not in this build

- Top-level KERNEL pool/`process-tree` construction (needs asm gaps
  closed: `reset-and-call`, thread-suspend/resume, …).
- `play` / title-start (lives in GAME `level.gc` + title objects).
- B45 menus untouched.

## Next

Compile the GAME/title slice toward `play`, then call it from
`gameBoot` after the ARM KERNEL census.
