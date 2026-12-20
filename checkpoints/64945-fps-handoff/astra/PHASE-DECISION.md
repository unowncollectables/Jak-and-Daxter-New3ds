# Geyser Rock frame 120 measurement decision

## Finding

The exact A observer is a useful interval recorder. Its JQ1 records alone cannot prove a synchronized coverage experiment. The saved 70-event A run still passes the pinned decoder and seven linked identities for ELF 1fbe3a049359fdc8dfef394973b7528f903a0e4ae859459793488a20388ec2df. It supplies wiring evidence only. No emulator timing was used, no additional launch was necessary, and no program or package was built.

## What must match

| Test | Required evidence | Failure outcome |
|---|---|---|
| Generation | Entire contiguous 119, 120, 121 sequence through acquisition 122, distinct producer threads, exact caller PCs, queue and callback, zero failed submissions, no overlap at capture boundaries | Reject |
| Batch | One D24S8 and color clear, one list, one top transfer. Same dimensions, addresses, slots, flags, pitch and guard lengths. Require P3D then PPF with nested mono publication and return. Allow the SDK's non-advancing PSC1 only in the validated clear position and match it across arms | Reject |
| Command isolation | Three separate full, masked, full logs, strict existing H gate and matching fingerprints. Compare all nine finalized lists. The only permitted middle-list differences are coordinates at zero-based words 30 and 31. Check the disabled restore and finalization, reconstitute the original H fingerprint, compare every other byte, including both guards | Reject differences. Missing bytes leave causality indeterminate |
| Same inputs | Match per-generation native pose, animation and effects, mutable GPU buffers, textures and inherited GPU state. Include cloud scroll and VBO, pond activity and phase, actors and journal. Use fixed scene and owner provenance | Reject differences. Missing input evidence leaves causality indeterminate |
| Ownership and disturbance | Independently bound instrumentation and scheduling uncertainty, no logging in the critical issue-through-acquire interval, no foreign queues or same-type events already pending. Verify producer-side evidence separately | Reject known contamination. Unknown ownership permits only interval descriptions |

The full scissor covers 240 by 400 native pixels. The diagnostic covers the central 16 by 16. Both have 630 triggers and 36,620 words before the four-word restore, then eight finalization words. The center list is 146,528 bytes. Each guard is 146,512 bytes. Each clear covers 384,000 color and 384,000 depth/stencil bytes. The full display transfer has a nominal 384,000-byte RGBA8 source and 288,000-byte BGR8 destination at 720 bytes per column. Counts are descriptor footprints. Actual payload colors intentionally differ. Equal byte counts cannot establish equal bus traffic, compression, cache behavior or service time.

JQ1 fingerprints the pre-edit list. It contains neither the finalized list nor referenced memory. A pointer can remain unchanged while the geometry changes. The earlier two unpaired stocks differed from the accepted stock by 966 and 2,142 top pixels with differing cloud offsets. The pixel harness held state by pausing simulation and reissuing the list. That harness has different fences and cannot stand in for the timing observer.

## Shortest useful sequence

1. A provenance-bound single full receipt can locate exposed wait relative to the relays. Split only the following Begin from V through A by clipping P3D, PPF, publication return and swap return to that interval. The five pieces must sum exactly in ticks. Keep Sync separate. Do not add prior queue duration or pair it with the current camera.
2. Before activation of a contrast, establish the same-build all-full null spread and independently bound the recorder and logging disturbance on target. The exact probe timestamps and uses atomics on the relay path. Its own formatted JQ1 output starts after acquisition 122, but other title telemetry remains active. The saved log shows cloud and terrain logging before the ring dump and TRAINPERF between dump records. File line order cannot bound scheduling or flush overhead. Keep the same log path and reject interruptions. Without independent bounds, do not classify timing differences.
3. For a controlled comparison, use one matched full, masked, full triplet bracketed by valid guards. The controls must represent the same inputs. A changed CPU/relay interleaving relative to the next Begin can be the effect being measured. Keep each lane's CPU order, IRQ order, queue identity and all generation boundaries strict. Never pool three moving frames or treat the unchanged post-transfer destination size as proof of pure transfer time.
4. A receiving-thread stamp has no hardware issue ticket. An identical earlier P3D or PPF delivered in the accepted slot is observationally indistinguishable. Guard frames, a full ring, stable signatures and a successful swap do not close this gap. Independent producer or enqueue provenance would be needed to exclude a stale same-type relay. No callback replacement or extra drain wait is proposed. Without that evidence the result remains observational. The current ELF does not provide those extra records. A changed binary would require its own link audit and site pin.

## Decision rule

Use integer ticks. L is a predeclared bound on pairwise differences, at least the sum of independently reviewed null spread, differential observer jitter and logging jitter. It is not estimated from the treatment triplet. Never reuse synthetic values for a device. If the two full controls differ by more than L, mark drift. A change is clear only if B clears both full endpoints by more than L plus their spread. Flat requires B within L of both. Borderline and mixed patterns remain unresolved.

* Shorter list-entry-to-P3D, list-return-to-P3D and clear-relay-to-P3D together, with stable guards, issue cost, publication, P3D handler and P3D-to-PPF gap, support a coverage-sensitive pre-relay interval, conditional on the external controls. The scissor affects depth and subsequent effects too. It does not isolate texture cost.
* Require stable Sync and submit-to-V, plus shorter clipped pre-relay wait, Begin and submit-to-acquisition before reporting exposed wait relief. Earlier work may have been hidden by the CPU. A long or changing P3D-to-PPF gap warrants transfer or relay investigation. Transfer issue already precedes P3D. The gap includes relay scheduling and cannot isolate pure DMA.
* No detectable change means within the declared envelope for this view. It does not prove transfer dominance or geometry dominance. Drift, unmatched inputs, pending ambiguity and calibration failures bar causal claims. One triplet is exploratory.

## Evidence and execution

phase_probe.py accepts a single log for a wiring check or three logs for strict pairing. Bare JQ1 cannot promote a comparison. With --observed origin.json A [B A], an independently reviewed capture can expose descriptive world-120 tick counts only. A B A followed by a review directory additionally checks the external evidence contract in PHASE-INPUTS.md. No physical evidence file is supplied.

test_phase.py exercised the archived A receipt and synthetic intervals, including hidden effects, drift, null response, threshold boundaries, changed guard workloads, overhead and ambiguous stale substitution. It rejected 895 corruptions. See phase-results.txt and phase-wiring.txt. f120_coverage.py and f120-coverage.txt support the intervention ranking in COVERAGE-PRIORITY.md. Run with Python -B from this private folder using its empty tmp for TMP, TEMP and TMPDIR.
