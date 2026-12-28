#!/bin/sh
# When does the game ask for music and sound banks? Its own compiled code
# (update-sound-banks and the settings' update) runs under qemu-arm in the
# situations a player meets. Same variables as tools/wide-args/test/check.sh.
here=$(cd "$(dirname "$0")" && pwd)
TEST="$here/request_test.c" DEFS=-DJAK_MUSIC=1 \
  WORK=${WORK:-/tmp/music-request-test} exec sh "$here/../wide-args/test/check.sh"
