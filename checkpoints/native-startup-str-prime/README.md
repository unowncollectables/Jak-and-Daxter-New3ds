# New 3DS startup-stream experiment and cumulative release checks

64904 was a focused recovery build, not the union of the gameplay and art checkpoints. Its exact installer verification covered the title and a Load Game movement run. It did not require the standalone Journal integration, a visible/collectible stock Orb, or an end-to-end New Game opening. Those previous partial proofs cannot substitute for a check of the packaged build.

## Narrow startup experiment

An actual handheld 64904 run recorded an intro STR request taking over a second and an NDSP queue drain immediately after. The earlier J3DA animation read-ahead and the raw STR request are separate paths. This source-only candidate primes the exact two startup STR archives, bounded at 2 MiB each, before audio starts. A late/unavailable/invalid cache must leave the stock reader available. The host test uses synthetic archives, checks 1,200 byte-exact reads without I/O after priming and five fallback cases. ARMv6K strict-warning compilation also passes. No measured handheld improvement or runtime integration yet.

Wire the helper only after the stock file opener/reader declarations. Prime before the audible startup sequences, ideally as an independent job during existing boot work. Publish cache access only after join; do not perform a synchronous priming attempt mid-cutscene. Call the cached lookup before stock I/O in the existing chunk routine. Close paths and retries must not free data while in flight. Retain the genuine playback clock and first-picture release. Audit memory and boot-time cost on the same final installer, and ensure startup stalls were eliminated rather than merely hidden or moved into the audio window.

## Evidence required before another handoff

- One known CIA and its exact SD staging, with matching build manifest and a clean profile. Do not reuse an old screenshot, cutscene state, or inconsistent side build.
- Cold boot through the original logos, real title and New Game opening through the first controllable area. Check scene transitions, animation and audio synchronization; synthetic sound is not audio verification. No forced full Training route.
- Same build, normal Geyser Rock entry: original Orb visible before touching it, stock pickup increases its total once, and the approved Field Journal visibly renders its real totals on the bottom screen. Existing source references are in `tools/jak-integrated-gameplay-checkpoint`, `source-authored-geyser-orb`, and `verified-native-lower-orbs`.
- Existing movement requirements stay in place. Use the same handheld camera workload to compare frame pacing; the existing on-device log shows most time in frame acquire, not proof of what inside the graphics queue caused it. Do not describe emulator performance as handheld improvement.
