# Build 81 worklog — symbol->string

## B80 hardware result
- Boot reached `play`; the game's own `load-package` opened ART.CGO (21 objs)
  through the dgo-load bridge. Object 0 `dir-tpages` linked. Crash on object 1
  `tpage-463`, data abort.
- Crash dump (Luma, 23 regs): pc=0x11b600 lr=0x11b8f8 far=0x8645b482 =
  r10 (EE base 0x8167000) + r2 0x7e2f4482. The cloud-built b80 ELF matches the
  device code dump byte for byte; pc = `gkfn_string_eq`, lr = `gkfn_name_eq`.
  Stack: `file_info_correct_version_q` <- `(method relocate texture-page)` <-
  `gk_call3` (the B79 relocate call in gklite_dgo.c) <- load-package <- play.

## Cause
`file-info-correct-version?` does `(name= (-> info file-type value) "texture-page")`.
On disc, file-type is a TYPE link (klink, relocation & 0x80), so `value` is the
type object's first word: its name symbol. name= then calls
`(symbol->string sym)` = the word at `sym + SYM_TO_STRING_OFFSET` (0x20000).
gk-lite never had a name table there, and sym+0x20000 lands inside the
statics image (0xC000..0xBCC1C), so a statics word was used as a string.

## Fix
- `scripts/hostgate.sh` (trees with `gensrc/.b81-symstr`) rewrites
  `SYM_TO_STRING_OFFSET` to `#x1ef000` in the gate corpus before goalc.
- gk-lite: `GK_SYMSTR_DELTA 0x1EF000` (table 0x1F0000..0x1FB000), name strings
  at 0x170000..0x1F0000 (common heap shrunk 0xB0000 -> 0x20000; census peak
  1,136 B). `gk_symstr_set` writes a GOAL string per cell for #f, #t, every
  manifest symbol (4,866 names, 163,899 B) and every symbol a DGO interns.
- gk_init stamps the symbol type word for the whole symtab tail, so
  interned symbols also pass `(= (-> x type) symbol)`.

## Gate
- `tools/rung3/b81-symstr-tests.gc` + `b81_symstr_checks` (after play):
  table entry, symbol->string length (texture-page 12, #f 2), name= both
  ways and #f, file-info-correct-version? (v7 pass, v6 reject), and the game's
  full texture-page relocate on an empty built-here page (allocate-func,
  upload-now! -> __pc-texture-upload-now, directory registration).
- Full gate ALL-PASS (`qemu-hostgate-b81.out`); boot-order gate fails=0
  (`qemu-hostgate-b81-bootpath.out`, evidence-missing only for skipped checks,
  same as B80).
- devkitARM device build compiles (`make NO_SMDH=1`).
