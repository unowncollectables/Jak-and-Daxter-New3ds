# Sage dialogue headroom with the combined renderer

The exact combined Azahar baseline played every original Scene E chunk
and returned control, but its 96-block cinema buffer logged one recovered
underrun during the scene near sound-bank reprime and art streaming.
This does not establish which job delayed audio servicing.

An exact private probe changes eight coordinated ARM words: a 192-block
allocated/pre-filled PCM buffer and a 160-block running refill target,
with 32 blocks reserved. Original decoder, voice data, 48 kHz format,
clock, and all non-cinema audio paths were left intact. For 980 PCM16
samples per block, allocation is 376,320 bytes, up 188,160 bytes.
The renderer, camera, inputs, and saves were not changed.

Tests:
- 14,000 exact ARM wrap cases and seven sample-block sizes verified
  allocation, playable length and refill agreement.
- The previous combined image reported one run-dry recovery. One matched
  exact Azahar run with the larger buffer completed 2,500 blocks with
  zero bytes remaining, no underrun or decoder restart, no fullscale
  samples, and all 13 original art chunks. Normal movement resumed,
  START hold did not quit, and the disposable save banks were unchanged.
  This is not a handheld result or an exhaustive synchronization test.

Use `test_buffer_192_arm.py` with Unicorn. The private `buffer_192.py`
only patches exact cloud stage v2 image
`6f6dab9430aa2b0ab5a6783908571d1e2ebf7ec750c22c28dc1b65320ba38491`.
The exact tested result hashes to
`7c8586c85b012f5d97a285bd51e2402ca0f537242d4200cf558828609a6ae7e1`.
This space-saving probe reuses the emulator-only cloud prototype.
Re-link properly and verify on a physical New 3DS before any release.
No retail input, compiled executable, log, or save is included here.
