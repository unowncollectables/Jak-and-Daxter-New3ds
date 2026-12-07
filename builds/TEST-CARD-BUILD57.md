# JAK AND DAXTER — Build 57 test

**ARM KERNEL objects are in the CIA. Boot proves they link.**

Install `JakP0-Build57.cia` with FBI (version 57.0.0). SD already has
GAME.CGO / KERNEL.CGO / TITLE.DGO — leave them.

Build 56 walked the retail CGOs and stopped at NEED-ARM-OBJECTS.
This build compiles KERNEL.CGO's GOAL sources through goalc-armv6-slice
into the EE slice (identity, kernel-dispatcher, strings, …), walks the
CGOs, then checks those ARM symbols and calls `identity(42)`.

## Run
1. Install 57. Launch (auto-boots).
2. Line 1 must say `JakP0-Build 57 (ARM KERNEL objects…`.
3. Log should show `BOOTWALK` / `BOOTARM have kernel-dispatcher` /
   `BOOTARM call identity(42)=42 … OK`, then `NEED-PLAY`.
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
