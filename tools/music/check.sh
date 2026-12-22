#!/bin/sh
# Host test for the port's .MUS player (no game data: it builds its own small files).
set -e
cd "$(dirname "$0")"
cc -std=c11 -Wall -Wextra -O1 -g -DGK_MUS_HOST -fsanitize=address,undefined music_test.c \
  ../../source-64966/source/gk-native-music-core.c -lm -o /tmp/gk_music_test
/tmp/gk_music_test
