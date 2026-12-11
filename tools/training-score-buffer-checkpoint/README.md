# Training score buffer experiment

Matched continuous Azahar runs from the same zero-task Training checkpoint
both stalled after the 12-block prefill and one real underrun, with and
without the extra refill call. A separate original-bank retry played briefly
and stalled again, so this checkpoint tests the buffer boundary directly.

The original music engine and output rate are unchanged. This doubles
the mono PCM ring from 12 to 24 slots, updating allocation, prefill,
device loop length, writer wrap, and late-write limit together. The
ROM-free ARM fixture covers 10,812 positions with wrap and bounds checks.
Native playback and hardware are unverified; the experiment is not a
console release and contains no game data.

Assemble the shim with GNU ARM tools and extract its `.text`, then run
`python3 test_ring24.py /path/to/ring24.bin` with Unicorn installed.
The local image maker requires the exact earlier score witness build.
