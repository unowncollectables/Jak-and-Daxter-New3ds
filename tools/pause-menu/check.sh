#!/bin/sh
# The option menu's test: the game's own menu code runs under qemu-arm and the
# port's side of it (bottom-screen panel, clock, language, aspect ratio, screen
# position) has to agree. Same variables as tools/wide-args/test/check.sh.
# DUMP=<folder> also writes the bottom screens as .ppm pictures.
here=$(cd "$(dirname "$0")" && pwd)
TEST="$here/menu_test.c" DEFS=-DJAK_PS2_MENU=1 SKIP=native-source-journal \
  WORK=${WORK:-/tmp/pause-menu-test} exec sh "$here/../wide-args/test/check.sh"
