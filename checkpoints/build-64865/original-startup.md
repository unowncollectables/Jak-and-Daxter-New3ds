# Original Jak 1 startup inputs

Build 64865's readable fallback is a test aid, not the original startup.
Normal 3DS input reaches the story cutscenes, but the pre-menu logos and
title still need a native picture. Keep the original game in control of
timing, audio, transitions, and START. Do not treat an active stream, a
visible fallback, or a loading percentage as proof of the original picture.

The existing runtime loads `TIT.DGO` and plays the four original animation
streams; it does not currently draw the whole title. The pinned Jak 1
`title-obs.gc` uses the original Naughty Dog and logo models with separate
animated cameras, then streams the Sandover backdrop behind the title.
The real title also needs the translated blinking prompt, not a screenshot
or a replacement menu.

`prepare-original-startup.py` verifies the owner's already extracted
Build 64864 inputs and can stage just the needed archives into a new
private working directory for the pinned OpenGOAL extractor. The two input
configs separate title geometry from the original 39 stream parts:

| Original file | Stock animation | Parts |
|---|---|---:|
| NDINTRO.STR | ndi-intro | 4 |
| LOINTRO.STR | logo-intro | 3 |
| LOI2.STR | logo-intro-2 | 15 |
| LOLOOP.STR | logo-loop | 17 |

Point the established local extractor at `title-geometry-inputs.json` with
level extraction enabled, and at `startup-animations-inputs.json` with the
same private annotation settings as the story opening extraction. Use the
actual `logo-english-lod0`, `ndi-lod0`, and authored animation tracks, not
the English subtitle or cover art. Keep extracted textures, converted
geometry, animation, and original disc data off GitHub.

The synthetic tests verify exact chunk preservation, wrong and overlapping
inputs, original title object order, and refusal to write into the source
folder. This is input preparation; it does not yet fix the native title
or qualify a new install.
