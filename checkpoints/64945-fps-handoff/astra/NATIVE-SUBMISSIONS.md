# Native submissions through the private display owner

The six stock/owner pairs passed in both buffer orientations. All 22 interruptions inside successful native routes left the owner pinned. An admitted renderer can still issue work after invalidation and the SDK can still post the top buffer. Keep the prototype off and retain the affected resources whenever completion or ownership is uncertain.

## Execution boundary

* native_submit.py replaces the successful route substitutions in the earlier DISPLAY-OWNER.md fixture. The earlier files remain unchanged. A call into the old descriptor injector raises. Only the predecessor uses captured descriptors from armed-A.jq1, either 120 or 121. These numbers select opposite top buffers. There is no claim of a recorded frame 122.
* retire_sdk.py checks the installed 64945 ELF (b9a028ca958189a439bf28719d96c9795ff203746edbccbd2b096ce6f0bdaca3), log and SDK archive hashes. The guest uses the two stripped read-only getters from those archives. owner_arm.py links only the private freestanding controller at -O2 to installed addresses. The game loop on disk is unchanged.
* In fresh ARM memory the fixture executes C3D_Init, the normal linked shader and D24S8 target setup, then either the original gameLiveLoop decision starting at 0x4c1430 or owner_step. The startup adapter runs the installed inline branch through its actual success or fallthrough site. Opening A, opening B/C and world are direct ARM calls. The stock comparison stops at native success before any following Journal work.
* Each successor loads archived data through the game loaders and draws through Begin, clear, DrawOn, sceneRender, End, command finalization, list and transfer construction, queue Add/Run and gspSubmitGxCommand. The linked ring stores execute in virtual shared memory. The test reads the three service results at 0x4d9214. It compares the command list to the in-memory final list and decodes draw triggers and vertex counts against the linked draw calls.
* This is a bounded offline test. Selected EE symbols, pose, sequence selection and time, memory allocation and free tracking, archive reads, formatting, bulk copies, logging, audio and picture callbacks, locks, clocks, VBlank and service responses are controlled. Asset inputs come only from the archived 64945 replay copy. The cloud lookup was absent, with the sky asset available. Live Misty mood, time and sky inputs are absent. These are reproducible route tests, outside the captured Geyser view. No GPU rasterization, physical transfer, scanout, true parallelism or device performance is measured.

## Paired evidence

Per orientation, native-120.txt and native-121.txt each cover the following totals. Linear bytes sum the new linear allocation spans after the separate 4 MiB command allocation. They are comparison sizes, not peak RAM or bus traffic.

| Route | Draw calls | Command bytes | Linear bytes compared | FrameEnd call |
| --- | ---: | ---: | ---: | --- |
| Startup | 279 | 48,640 | 8,935,680 | 0x4c3210 |
| Opening A | 299 | 51,344 | 8,728,850 | 0x4be664 |
| Opening B | 462 | 82,080 | 15,305,615 | 0x4bf974 |
| Opening C | 399 | 72,528 | 11,577,548 | 0x4bf974 |
| D2 beach | 97 | 18,304 | 2,872,496 | 0x4bf974 |
| Village world | 299 | 51,504 | 8,816,754 | 0x4b7d0c |
| Total | 1,835 | 324,400 | 56,236,943 | |

There were zero byte differences within each pair across the finalized command list, compared allocations, descriptors, ring and target header. The tests also match draw calls, phase order and callers, cache requests, sync sites, asset lookup sequence, frees, service returns and callback arguments. The CPU framebuffer sentinels were untouched through submission. Each owner stayed pending across partial notifications, paused queue finish, top pointer change, post-swap return and unacknowledged presentation. With independent test authority, finish return, both VBlanks and a consumed top request, world posted Journal once and awaited bottom consumption. Authored successes bypassed Journal. Each returned NATIVE once, then CLOSED.

The first interruption run exposed an overlap in the legacy descriptor-only fixture. Its second bottom surface ended at 0x30198400, overlapping 59,392 bytes of the list starting at 0x30189c00. Only this new fixture packs its virtual bottoms at 0x30119400 and 0x30151800 and separates prior scene sentinel pointers from the list. The legacy layout is a negative control. The comparisons above were rerun with disjoint ranges. This finding concerns the test layout only.

## Interruptions and failed service calls

native-interrupt-120.txt and native-interrupt-121.txt record both orientations. At each cut the test saves the guest CPU context, reenters the actual owner on a separate stack, checks PENDING without a second dispatch, invalidates, then resumes the original instruction. This tests serialized interleaving.

* Eight world cuts cover before the first destructive clear, before unload, after Begin, before drawing, before End and after each of the three service returns. Three more cover startup, A and D2 before End. The in-flight producer continued in all eleven cases per orientation. Even at the first clear it was too late to revoke the call. After the first service return it issued two more requests. After the second it issued one. Late type-correct notifications still triggered SDK publication. No following renderer, Journal, software overwrite or additional free was admitted by the pinned owner.
* A real atlas open failure reached the linked failure branch at 0x4b77ac. The uninterrupted owner ran Journal and the rotated software blit once each under separate acknowledgements. Invalidating there prevented both. Cancellation before admission retained the old scene. Cancellation after request two drained the authorized successor before LATE_CANCEL. Invalidation and cancellation have distinct outcomes.
* The installed gxCmdQueueDoCommands stores the next index at 0x4d9208, calls gspSubmitGxCommand at 0x4d9210 and reloads the queue without testing r0. All three fault cases showed queue fields (32,3,3,0). Forced kick failure returned (ffffffff,0,0). Forced ring saturation returned (0,fffffffe,fffffffe). A failed cache request left all submit results zero. The offline observer denies exact issue evidence in all three cases, even if a late matching notification sequence is supplied.
* Missing predecessor authority blocked all frees and renderers. Withheld successor authority pinned startup, A, B and world despite otherwise valid submissions. Other controls covered close, loss of GPU rights, suspend/restore, epoch change, extra work, missing finish, same-type ambiguity, foreign DMA, changed command data and an outstanding bottom request followed by invalidation.

The positive tests explicitly model exclusive ownership and ordered delivery through the fixture. A same-type stale IRQ has no unique identifier here. That control withholds authority even with the expected event sequence. It does not detect an impostor from its type. The ring snapshot is taken before simulated consumption and cannot serve as a live hardware fence. The production adapter is still absent. A future adapter must serialize lifecycle changes against entry into a renderer, preserve cache and submit failures independently of queue counters and retain the successor through independently proven finish and publication. Never allow a timeout, queue index or matching IRQ alone to release it. No waits or service-event handling were added to the game.

## Reproduction

Use this directory on E: with TEMP, TMP and TMPDIR set to its empty tmp directory. Follow RETIREMENT.md for the pinned Unicorn 2.1.4 wheel. Run Python 3.13 with assertions and -B native_verify.py. The success and interrupt arguments also run the two suites separately. The runner serializes the temporary controller link and only replaces a receipt after the suite passes. See native-cleanup.txt for hashes and removal of temporary files. No package or gameplay changes.
