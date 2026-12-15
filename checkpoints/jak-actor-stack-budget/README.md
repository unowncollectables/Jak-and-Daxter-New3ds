# Reconstructed Geyser Rock actor-stack budget candidate

This is a replacement for the older bounded-stack checkpoint, not a patch
to layer on top of it. Apply to the same native gameplay source before the
older bounded-stack patch; copy the header into source/ and apply the
runtime patch with -p1. It is not a patch for the untouched Build 84 tree.

The first spike traversal was verified using ordinary controls in Azahar.
The clearing beyond it exhausted the normal C heap's 64 KiB actor-stack
allocations. An earlier replay recorded 7,851,136 bytes of free linear
memory; its 8 MiB protection rejected every fallback. This reconstructed
candidate leaves the original stack size and alignment unchanged, reuses
retired stacks ahead of allocating, and permits at most 24 linear stacks
(1.5 MiB total), leaving at least 5.5 MiB for graphics. It keeps the
normal allocator first and throttles exhaustion logs.

The host fixture passed with AddressSanitizer and UndefinedBehaviorSanitizer,
and compiled to an ARM object. It exercises the observed free-space value,
all 24 leases, the exact graphics floor, and simulated fragmentation.
Neither the candidate integration nor the post-clearing route is verified
by that fixture. An earlier cold emulator replay of a different scratch
build armed with the same caps reached the spike section but its exact
test state and subsequent result could not be recovered after a workspace
reset. Use a new exact same-build playthrough and check lease logs plus
responsive movement beyond the clearing before calling the fix verified.
No hardware, package, or frame-rate claim.
