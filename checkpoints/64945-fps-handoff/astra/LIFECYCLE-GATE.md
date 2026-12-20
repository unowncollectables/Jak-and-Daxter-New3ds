# Private lifecycle gate for the transition display owner

**Disposition.** Keep it off in the game. Before admission, either a planned stop or an APT notification excludes the renderer. After admission, a planned stop can settle the current work under continuing independent authority. An actual lifecycle notification permanently pins the transaction. No test grants permission to free a scene or to reuse the display after authority is lost.

## Admission and retention

lifecycle_owner.c is a separate version of display_owner.c. lifecycle-owner.patch records just that private delta. The owner remains single-use and single-dispatcher. All participants must share its lifetime. Only the lifecycle word is shared with the notification path. Allocate and initialize the ticket once before exposing it. Never reset, unhook or free it while readers, callbacks or submissions can exist.

1. The dispatcher claims DRIVE with an atomic compare/exchange. Before each route it reserves CALL and checks again. Startup, A, B/C, world, prompt, Journal and software blit all cross the same renderer_entry. An atomic transition from DRIVE|CALL to DRIVE|CALL|EXEC is the exact admission point. Signals before this point prevent entry. Concurrent or recursive dispatch cannot acquire a second lease.
2. owner_stop announces a planned stop while the context is still valid. It blocks new producers. Keep calling the owner at existing outer boundaries to check the current generation, matching target, queue, independent ordered/exclusive authority, closed frame, finish return, subsequent VBlanks, both display acknowledgements, route counts and alternation. A validated stop returns QUIET once, then CLOSED. It does not start a following Journal or fallback. Pending publications keep their leases. A pending or quiet result is never a software rendering decision.
3. owner_apt and owner_invalidate announce a hard loss. No wait, submission, free, SDK manipulation or attempt to drain in a callback. If EXEC is clear, DEAD is immediate. Otherwise REVOKE bars new entry at once and leave converts it to DEAD when the admitted body returns. An interruption during the release CAS cannot erase it. The owner returns PINNED even if a callback later reports the expected event types. Restoration cannot reopen this ticket.
4. Hold both possible generations, command buffer, target, both screen pairs, frame, scene allocations, effects, textures, readers and related callback storage on hard loss. The held field labels the current action for diagnosis only. The call can have submitted before the owner updates the recorded generation. The whole ticket stays pinned even if held is zero. A separate outer scheduler must continue servicing required APT duties independently of this terminal ticket. These routines never authorize teardown or cancel the SDK's own publication.

## Evidence and limits

The original load/check then branch admitted a race. In an intermediate private version, invalidating at the stock world branch still entered world. The final version adds an atomic commit **inside the shared renderer entry**. The -O2 ARM controller in the receipts is pinned by hash. Test addresses below apply to that link only.

| Interrupted instruction | Observed behavior |
| --- | --- |
| Claim STREX 0xd00018, branch to private entry 0xd0095c, entry STREX 0xd00140 | Stop and hard loss both excluded world. The entry STREX cut also excluded each of the seven individual routes. |
| Just after entry commit 0xd00144 or at the stock world BL 0xd00234 | The call already owns EXEC. The stock body can still start after the signal and issue all three commands. Hard loss changed 19 to 51 (REVOKE), then pinned. Cooperative stop changed 19 to 23 (STOP), then awaited proof. |
| Source clear, open frame, End, three service returns, body return | Interleaving nested steps never started a second presenter. Already admitted work continued. Late injected SDK notifications could post top while the hard ticket remained pinned. |
| Leave STREX 0xd009c4 and following instruction 0xd009c8 | Hard signal before release produced 51 then pinned. After release it produced 9 (DRIVE and DEAD) directly. Both planned stops settled only after acknowledgement. |

The guarantee is at atomic admission. An asynchronous signal cannot recall the next stock instruction or guarantee the system preserves GPU rights during an admitted call. A real integration would have to serialize voluntary context destruction with this lease and provide independent producer and completion authority. This prototype keeps every unproven case closed. It supplies no hardware fence or intrinsic same-type IRQ identity.

The fixture executes the installed 64945 ARM functions in memory using NATIVE-SUBMISSIONS.md inputs and limits. It registers the test hook with the real aptHook at 0x4dc5e0 after C3D_Init, checks preservation of the original cookie and runs aptMainLoop and aptHandleSleep. With sleep pending, the owner hook preceded C3Di_AptEventHook on both sleep and wake. aptSendCommand and LightEvent_Wait were simulated at their two verified callsites. Idle suspend/restore callbacks were exercised directly, including the SDK queue reset. No actual OS suspension, live service events, hardware concurrency, memory ordering, pixels or timing were measured.

lifecycle-120.txt and lifecycle-121.txt cover opposite top buffer orientations. Each includes 11 planned and 11 hard world interruptions after admission, authored interruptions, combined stop and loss, failed loads, Journal and top acknowledgements, disabled adapter, missing authority, failed cache and service calls, changed command bytes, extra work, lost rights, changed epoch, withheld same-type provenance, missing finish and revocation during paused finish. Normal world, startup, A, B, C and D2 command digests match the prior stock comparisons. The observer's positive authority and service delivery are explicit test inputs. No new game build or shared edits.

## Reproduce privately

Use the directory and wheel pin in RETIREMENT.md, with TEMP, TMP and TMPDIR set to this directory's empty tmp. Run Python 3.13 with -B lifecycle_verify.py and assertions enabled. It links only the temporary controller, tests the default-deny and offline variants and checks that both orientation receipts agree apart from the header. lifecycle-cleanup.txt records the retained hashes and verified scratch cleanup.
