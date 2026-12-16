# Private Windows replay tooling, not a game package

The Windows replay frontend accepts the official Azahar 2127.1 libretro
DLL. Build the source as a 64-bit Windows program. It refuses to start
without a local, non-reparse-point `user` directory next to the frontend
and bounded replay enabled. The upstream core uses that portable profile
instead of the owner's installed Azahar settings. The Windows renderer in
this helper is software only. Never use emulator frame pacing as New 3DS
performance evidence.

`Stage-OwnedAzaharInput.ps1` checks the relevant owner-local ZIP inputs
and writes a private staging tree only to a new `jak-*` directory under
TEMP. Verify all approved Orb and Journal bytes by SHA-256 before any
copy. It combines the old inputs solely to test source recovery. Do not
use its output as proof of the final Builder ZIP; the final replay must
instead stage only the exact contents of that ZIP. No ROM, SD card,
existing replay profile, or installed title is modified.

Inputs to the frontend are the absolute DLL path, absolute program path,
capture directory, host frame bound, keys script, and capture interval.
Set `QA_AUTOCLOSE=1`. Capture output stays in the disposable profile.
The host saves only the first 128 repeated unmapped guest errors and
fails the bounded replay instead of continuing to write large logs.
