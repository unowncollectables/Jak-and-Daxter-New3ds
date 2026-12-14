# Restore the Geyser Rock pond's original ripple data

An unchanged Azahar replay of normal water entry corrupted the original
catch-frame allocator, then crashed when the water splash needed it.
Watching the first write identified the original ripple waveform loop, not
the later allocation, as the source of the corruption.

A partial integration kept the Training water method and manifest
relocations but lost its 132-byte authored static object. The symbol
therefore pointed into the continue-point pair pool, and the ripple code
treated a pair value as its wave count. The exact live failure starts at
the ripple store, then hits a splash allocation; no need to disable either
feature.

The reproduction repair script copies only the missing authored static
tail from the already-generated matching Training water source. It checks
the entire existing image prefix, exact word count, original three-wave
header and both already-present relocations. It adds 8 bytes of alignment
and the 132-byte object, preserving all pre-existing static and code
content. This restores the stage-defined wave settings and moves the
calculated start of the continue-point pair pool past the actual static
image. The script refuses a different prefix, missing fixups or an
existing output file.

The source checkpoint contains no game data. Both input assemblies are
local build inputs. This is not an installer or a console result.

## Prevent the same integration mistake

Run `python audit-linked-jak-static-image.py candidate.elf gkmanifest.h`
on each compiled candidate. It reads the linked ARM static extent, checks
every generated relocation against it, and validates the original Training
wave object and nonoverlapping pair-pool start. The test rejected the
earlier broken linked image at the two out-of-bounds pond fixups and passed
all 28,551 relocations on the repaired candidate. This is a build-time
check, not a firmware or gameplay result.
