#!/bin/sh
# Host tests for the port's music (no game data: they build their own small
# files): the .MUS player, then the glue the game's commands go through.
set -e
cd "$(dirname "$0")"
b=$(pwd)/build; mkdir -p "$b/sd/jak3ds"
src=../../source-64966/source
cc -std=c11 -Wall -Wextra -O1 -g -DGK_MUS_HOST -fsanitize=address,undefined music_test.c \
  $src/gk-native-music-core.c -lm -o "$b/music_test" & a=$!
cc -std=gnu11 -Wall -Wextra -O2 -g -DJAK_MUSIC=1 -Ihost3ds -fsanitize=address,undefined glue_test.c \
  $src/gk-native-music.c $src/gk-native-music-core.c -lm -lpthread -o "$b/glue_test"
wait $a
"$b/music_test"
"$b/music_test" "$b/sd/jak3ds"
# two music volumes, the names as the game spells them
python3 -I -c "import struct,sys; open(sys.argv[1],'wb').write(struct.pack('<I12si12si', 2, b'midi0', 0x60, b'ame0', 0x40))" \
  "$b/sd/jak3ds/TWEAKVAL.MUS"
"$b/glue_test" "$b/sd"
