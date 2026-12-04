# Build 22 tree — ready for the fix-implementation lane

Prepared Dec 4, 2026 (Lane D, mechanical prep only — no behaviour,
logging, or logic changes).

## Tree

`phase1/spike2-b22/` — copied from `phase1/spike2-b21/`
(`source/` + `Makefile` + `patch_linear_heap.py` only; no `build/`,
no old `.3dsx`/`.elf`/`.smdh` were carried over — the outputs now in
the tree are from the clean build below). `spike2-b21/` is untouched
and still reads `BUILD_NUM 21` (the flown build).

**Sole source diff vs b21** (verified with `diff -r`):

```
source/main.c:292
< #define BUILD_NUM 21
> #define BUILD_NUM 22
```

That define is the only place `BUILD_NUM` is set; all three banner
sites consume the macro, so this one line is the whole bump. The
historical `// Build 21:` comments in main.c (fail-path leak plug,
LOADFAIL lfree, split stage names, HEAP telemetry) were deliberately
left as-is — they describe when that code landed, not the current
build number.

## Build command (exact)

```sh
source /opt/devkitpro/devkitarm.sh
cd ~/workspace/jak-3ds-port/phase1/spike2-b22
make            # rebuild;  make clean && make  for a from-scratch build
```

That's it — edit source, run `make`, ship `spike2-b22.3dsx`.
Outputs land in the tree root: `spike2-b22.elf`, `spike2-b22.3dsx`,
`spike2-b22.smdh` (TARGET is the directory name, so do not rename
the directory or the outputs change name with it).

## Quirks / notes for the implementation lane

- **Env is not pre-set in a fresh shell:** `DEVKITARM`/`DEVKITPRO`
  are empty until you `source /opt/devkitpro/devkitarm.sh` (the
  Makefile hard-errors without it). That script also puts
  `arm-none-eabi-*` on PATH.
- **The heap patch is a Makefile post-step, not a source setting:**
  the `all` target runs `patch_linear_heap.py` on the built .3dsx
  after linking (32 → 48 MiB linear heap). A normal `make` therefore
  always produces the patched header; if you ever build the .3dsx
  by hand outside `make`, the patch does NOT fire and the header
  stays 32 MiB. The script refuses (non-zero exit, build fails) if
  the header words aren't the known defaults, so a silent bad patch
  can't ship.
- **Pre-existing warnings, not yours to fix:** strncpy-truncation
  notes in main.c, one `'mRotPivot' defined but not used`, and the
  linker GNU-stack note on crtn.o. Same class as Builds 19–21;
  clean build = exit 0 with only these.
- **Banner discipline still applies to your rebuilds:** after any
  rebuild, BUILD_NUM must read 22 at all three banner sites in the
  ELF — verify from disassembly, not source (see verification
  below for the exact addresses/method in this build; addresses
  will shift once you edit code, the method won't).

## Verification of THIS tree (from the built artifacts, Dec 4)

Clean `make` from the fresh copy: **exit 0**, `spike2-b22.elf` /
`spike2-b22.3dsx` / `spike2-b22.smdh` produced, and the Makefile's
patch step fired: `__linear_heap_size 33554432 -> 50331648
(32 -> 48 MiB)`.

**BUILD_NUM = 22 at all three banner sites** — `arm-none-eabi-objdump
-d spike2-b22.elf`, mov-immediate feeding each call, format string
resolved through the literal pool into .rodata:

| Site | Evidence | Format string (literal → .rodata) |
|---|---|---|
| printStats printf | `mov r1, #22` @0x102a6c → `bl printf` @0x102a74 | 0x1345a8 `"\x1b[1;0HJakP0-Build %d  spike2\n"` |
| Log-header snprintf | `mov r1, #320` (buf size) + `mov r3, #22` @0x105da8 → `bl snprintf` @0x105db4 | 0x134d14 `"JakP0-Build %d\n"` |
| LEVEL SELECT printf | `mov r1, #22` @0x105f1c (right after `bl consoleClear`) → `bl printf` @0x105f24 | 0x134d44 `"JakP0-Build %d -- LEVEL SELECT\n\n"` |

No stale banner remnants: zero `mov r1/r3, #21` in the disassembly.

**.3dsx header words, re-read from the shipped binary itself**
(offsets per patch_linear_heap.py: code segment at
header_size + 3×reloc_hdr_size = 68; words at +0x10 / +0x14):

- `__heap_size` = **25,165,824** (24 MiB) ✓
- `__linear_heap_size` = **50,331,648** (48 MiB) ✓
