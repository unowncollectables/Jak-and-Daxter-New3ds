# Pending hot transitions | private ARM prototype

**Outcome.** In the offline schedules, pending and canceled hot requests never entered the software presenter. On an admitted failed transition, all 288,000 expected BGR bytes reached only the alternate buffer. No byte of the outstanding destination changed. This tests a caller boundary under controlled conditions. The installed game is unchanged. No physical race or performance result is inferred.

## Prototype and caller contract

hot_pending.c is a freestanding C controller for a single hot gameplay transition, tested with Training as the old world and Village as the requested one. Only the controller was compiled. No game link or package. The default observation provider denies admission. The controller has no production hook or event loop. The test adapter exists only with HOT_OFFLINE.

The intended seam is the outer display decision before any renderer can clear state. For a hot request the controller owns both the world call at main.c 11860 and any subsequent software branch at 11900. Open once with a sealed request. A retry for that same request must precede startup/opening selection at 11855 or any other writer. Retain the same GS frame, actor/level, simulation time, old CPU and GPU leases, and target ownership. No ordinary gameplay step uses the gate. Do not advance the frame count, dispatch the same logical step twice, run Journal, send the presentation heartbeat or call any other presenter on a hold. A real scheduler must still support APT and cancellation. The tests step explicitly on simulated progress. They never spin or add a service wait.

| Decision | Meaning for the owner |
| --- | --- |
| PENDING | Keep the transaction. Busy, incomplete publication, one-screen progress, pending display work and in-progress reentry grant no second presenter. |
| CANCELLED | Precommit cancellation latched through drain. Old scene intact. Re-evaluate the next request under a new ticket. |
| NATIVE or SOFTWARE | Exactly one presentation path was selected. No generic false-return fallback. Native success owns the next generation. |
| LATE_CANCEL | Already entered the renderer. Drop this software presentation, preserve actual resulting world ID and re-evaluate. Never resurrect a released scene. |
| PINNED | Unsupported, lost or contaminated authority. Keep remaining leases and stop automatic reuse. No timeout converts this to a successful release. |
| CLOSED | Terminal duplicate. No side effects. |

DisplayDecision is a structure. An attempted !hot_step(h) was rejected by the ARM compiler. hot_open checks disjoint BGR8 spans, overflow, identities and ticket. hot_step waits for a nonblocking gxCmdQueueWait(q,0) success, then later progress of both C3D_FrameCounter values, a generation-specific finish return witness, both display pending bits clear, and the verified alternate address and dimensions. It resamples authority before the world call and after a false result. The old scene stays intact up to admission. The first destructive clears are still native-source-world.inc 609-611. No early Begin, dummy End or dual-scene allocation. Following a failed load, RETRY_SW can defer only the presentation. It never replays the load.

## Exact offline tests

hot-120.txt and hot-121.txt contain the source, installed ELF, trace and ARM hashes. The two stored sets of clear/list/transfer descriptors in armed-A.jq1 target 0x30000000 and 0x3008ca00 respectively. Each test ran at -O2 and -Os. Each combination had 258 step checks including terminal duplicates, with 119 pending and 10 successful software outcomes. These are assertions in scripted schedules, not independent timing samples.

* Negative control at 2/3 completions entered the installed false branch at 0x4c1ed8. The software blit wrote 288,000 bytes over the outstanding destination, changing 286,881 sentinel bytes. This is a constructed schedule. It does not establish its frequency on hardware.
* Paused the final callback at onQueueFinish, before gspPresentBuffer and at the post-swap return at 0x4d5a68. Intermediate queue idle, pointer flip and cleared pending flags never sufficed. The accepted path required the actual virtual relay call to return, the expected mono publication arguments, later dual-counter progress and simulated display acknowledgement.
* Eight one-shot cancellation points before admission retained all old labeled allocations, skipped load and prevented software writes. Cancellation during each of the three load/camera failure paths and during deferred presentation suppressed fallback after the irreversible boundary. Six pending top/bottom interruptions retried presentation once without loading twice.
* The installed source_render_world at 0x4b7478 executed the original clears, hot sync path, unloadLevel and failure branches. Atlas open failure (622) left ID 0. Injected partial geometry failure (626) exercised the second unload and left ID 0. Injected bad camera (679) retained installed ID 2. Existing rejected stage (608) kept ID 1 without teardown. Exact labeled frees were checked. Every admitted failed case reached the original software tail once, with zero mismatched alternate bytes and the prior destination intact.
* Invalid or overlapping requests, foreign DMA, reordered IRQs, missing authority, changed generations, lost right, suspend/restore, extra work, changed buffer/format, absent finish receipt, stale counters and revoked ownership all held or pinned. No producer tag exists for an otherwise identical stale PPF. Both unverified PPF cases pinned. The default C configuration pinned even after the complete sequence.

## Limits and next seam

hot_arm.py binds the new ARM routine to the installed symbols in virtual memory using retire_sdk.py. Both code and read-only data are checked against the load segments. Two stripped read-only SDK helpers use the pinned local archive instructions as in RETIREMENT.md. hot_fixture.py supplies synthetic EE symbols, tagged allocations, simulated services, lock and timing responses. The test injects the relay at the linked SDK dispatcher. A service wait inside the pre-existing hot FrameSync is substituted with two virtual VBlank callbacks. The original blit, cache-flush dispatch and swap at 0x4c1ef4-0x4c1f8c execute against virtual buffers with a deterministic synthetic RGB raster. Execution stops before the software wait at 0x4c1f94. No live event or game data was written. The successful native branch is a return-value control only. No route replay, real asset loads, physical display, timing or full game scheduler was tested.

The test authority supplies exclusive completion provenance and ordered ownership through the final use. An SDK queue flag, a matching IRQ sequence and later VBlanks cannot prove those properties. An actual adapter needs a serialized outer display owner covering fallback, Journal, authored routes, APT, CPU readers and every GX producer. It must freeze the requested route and frame, verify distinct physical buffers and collect a generation-scoped publication return. Cancellation after renderer entry cannot roll back the old scene. No real adapter is enabled. This is independent of remap, JQ2 and exit-order.patch.

Reproduce privately from E:\DotWork\jak-f120-offline with TEMP, TMP and TMPDIR pointing to its empty tmp directory. Use the pinned Unicorn wheel command from RETIREMENT.md. Run python -B hot_test.py 120 and python -B hot_test.py 121 in separate processes, serially. Scratch includes hot.elf, hot.bin, the wheel and extracted DLL. See hot-cleanup.txt for hashes.

