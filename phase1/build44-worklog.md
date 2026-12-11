# Build 44 worklog — colour side-by-side discriminator

Dec 6, 2026. Tree `phase1/spike2-b44` (copy of spike2-b43). AI-assisted.

## Why

Build 43c's layout-fixed run showed the earlier "ETC1 clear / RGBA8
draws" split was confounded with **row position**: top rows were clear
for both formats; bottom rows drew. Class 42 needs a discriminator
where format is not aliased to screen Y.

## Changes

1. **Grid A/B/C side-by-side pairs.** For content `k=0..15`, ETC1 at
   the left of the pair and its RGBA8 twin at the right. Same row,
   same scale — only the GPU format differs.
2. **Draw loop** draws all 32 panels on every grid (dropped the B42
   `i >= 16` skip that left twin quads undrawn on B/C).
3. **TEXPROBE-CANARY** samples: `outside` (expect clear `203040`) and
   `backdrop-gap` between the first pair (expect magenta `FF00FF`).
   Gap=clear convicts FB sample / overlay draw before texture.
4. **vstream TEXUP** regained `param=%08x maxlvl=%d` (the path that
   actually runs on village1; the earlier restore only hit the
   preload/texcache lines).

## Ship

Version 44.0.0, TID `0004000004A4D000`. SD unchanged
(`probe.j3dt` + `probe-rgba8.j3dt` already on card). Card:
`builds/TEST-CARD-BUILD44.md`.
