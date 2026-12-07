# Build 60 worklog — stale gklite.o relink fix

Dec 6, 2026. Tree `phase1/spike2-b60`. Follow-up from B59 hardware.

## B59 verdict

Banner 59, but device logged `funcs=510 fixups=216` (B58 tables)
with `statics=12448` (B59 image). dma BOOTARM all miss. Cause:
`gklite.c` includes `gkmanifest.h`; make does not rebuild `gklite.o`
when hostgate rewrites that header, so the EE registered the old
symbol/func counts against a newer statics blob.

## Fix

- `scripts/hostgate.sh`: `rm -f build/gklite.o gkslice.o gmath.o`
  after copying the regenerated slice/manifest.
- `scripts/build.sh`: same rm before `make`, plus mtime guard.
- Hostgate under qemu now prints `funcs=632` matching the slice.
- Packaging confirms `dma-sync-fast` in elf and cia-elf.

## Deliverable

- CIA `builds/JakP0-Build60.cia`
- SHA1 `156613514c99ce462baa52a1c108703b0f301a36`
- tmd 60.0.0, size 387008
- Card `builds/TEST-CARD-BUILD60.md`

Expect on device: `GK init … funcs=632`, `BOOTARM have dma-sync-fast`.
Still NEED-PLAY until level.gc / play lands.
