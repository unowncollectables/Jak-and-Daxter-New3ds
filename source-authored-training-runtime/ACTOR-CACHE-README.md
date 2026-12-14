# Native process metadata and draw-hook context

The corrected original visibility exposed a native allocation fault rather
than an Orb collision bug. A bounded emulator witness showed the first
authored Orb and other ordinary entities entering their stock initializer
with a nonsensical 3,850,576,192-byte heap length. A live Power Cell
HUD object subsequently lost its correct type in memory.

Original `entity-info-lookup` uses slot 13 of a process type as a data cache.
The port filled that slot with a generic unset-method ARM address. The
original lookup accepted the nonzero address as a record, and its heap-size
read returned ARM instruction bytes. Keep the slot zero initially only in
the real `process-tree` hierarchy, allowing the original metadata lookup
or original default allocation to run. The exact unit fixture verifies
that unrelated virtual slots are unchanged.

The native Training draw tail in this revision runs from the actual draw-hook
callback, preserving the original display process and symbol registers.
The original optional moving-heap compaction is deferred for this ARM path
only and the global flag is restored after the original method. There is no
forced actor, pickup, mask write, or cutscene bypass.

Layer these source changes on the existing runtime checkpoint: use the
new include in place of the earlier post-dispatch include, add its ARM
thunk and apply the native-hook and process-cache patches. This is a
candidate checkpoint; first-area completion and hardware are not implied.
