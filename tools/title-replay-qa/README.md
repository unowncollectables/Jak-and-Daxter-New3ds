# Headless title QA helper
This host-only QA helper runs a local Azahar libretro core against a
private disposable profile and a user-provided game build. It is not
part of the 3DS executable, builder, or physical performance measurement.

Build on Linux with:
```sh
cc -O2 -Wall -Wextra -Werror -Wno-unused-parameter play.c -ldl -l:libEGL.so.1 -o play
cc -std=c11 -Wall -Wextra -Werror test-stall-guard.c -o test-stall-guard
./test-stall-guard
```

The positional arguments are libretro core, build, private capture folder,
maximum host frames, button script, and capture interval. The button file
contains start frame, end frame, and hexadecimal libretro mask. Set
QA_AUTOCLOSE=1 for a bounded scripted run. Set QA_GL=1 on a compatible EGL
host. Stop early only when QA_STALL_LOG points to the normal buffered
title log inside this exact disposable profile. The optional guard
returns status 12 on 240 matching stall reports without intervening
stream or game progress, preserving the emitted log and capture. Without
that option, runs honor only the requested frame cap or ordinary error.
It does not turn any frame cap, warning or emulator timing into a pass.

Set QA_WAV to a path to keep the sound the build plays as a WAV file (game
music: it stays on the PC) and print how loud each ten seconds were.

Tested on the same failing 14,500-frame Azahar scenario: early stop at
6,101 displayed frames with the same identified original part 4 failure.
This is a test iteration improvement, not an in-game FPS increase.
