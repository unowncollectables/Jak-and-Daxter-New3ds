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

In the first matched quiet original-bank test, Azahar rendered 845
original score blocks before one later underrun, versus 12 initial
blocks for both prior variants. The score still stopped after that
underrun, so the fix is incomplete. The new read-only diagnostic
reports the latest native block indices before the original handler.

A measured startup jump was 130 expected blocks with none written.
The optional re-prime candidate stops the native PCM channel, reuses the
same live decoder and the native prefill, and records the real underrun.
It permits at most two recoveries for the same Training context and
does not retry missing music. Eight ARM fixture cases pass. This is
still a local test against the exact wider ring build, not a release.

The native bounded re-prime kept the score running through two genuine
dropouts, producing 2,196 original blocks, before the third dropout.
The follow-up keeps a two-consecutive-failure limit and resets the
allowance only after at least 64 ordinary rendered blocks beyond
prefill. That threshold is not satisfied by re-prime alone. Ten ARM
fixture cases pass; a sustained native result remains pending.
