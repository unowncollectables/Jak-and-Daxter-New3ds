# Restore original swim-state callback ordering

An actual Azahar playthrough reached the coastal path beyond both Geyser Rock
spike stretches. When Jak slipped into the water and the controller pressed
jump, the GOAL state transition tried to execute a zero-offset entry callback
at the base of the guest data arena. The ARM abort was in the indirect
`enter-state` call, not the earlier GOAL thread allocation failure.

The ahead-of-time bootstrap assigned several original state aliases before
their parent state callbacks were initialized. Repair only the source-authored
aliases: swim rise and swim jump reuse swim stance's enter callback, and the
second swim jump state reuses the original normal jump event, enter and code.
Resolve these during the bootstrap after their parents exist. Do not skip the
entry callback or weaken indirect call safety globally.

Run `restore-stock-swim-state-parents.py <known-slice.s> <new-slice.s>` to apply
the narrowly anchored source patch. This directory is source only and includes
no retail game data, executable, disc image, emulator state or save.
