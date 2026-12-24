#!/bin/sh
# Host checks for the sprite renderer (JAK_SPRITE). Compiles the port's own
# gs_ps2.c for the host and runs the VIF/VU1 capture test.
set -e
here=$(cd "$(dirname "$0")" && pwd)
src=$here/../../source-64966/source
out=$here/build
mkdir -p "$out"
# no GPU state set up again through a kept citro3d pointer
python3 "$here/citro_state_check.py" "$src"
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_SPRITE=1 -DJAK_MERC=1 -DJAK_WITNESS=0 \
  "$here/vif_capture_test.c" "$src/gs_ps2.c" -o "$out/vif_capture_test"
"$out/vif_capture_test"
cc -std=gnu2x -O1 -Wall -Wextra -I"$src" "$here/sprite_math_test.c" -lm -o "$out/sprite_math_test"
"$out/sprite_math_test"
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_TEX_UPLOAD=1 -DJAK_SPRITE=1 -DJAK_MERC=1 -DJAK_WITNESS=0 \
  "$here/tex_upload_test.c" "$src/gs_ps2.c" -o "$out/tex_upload_test"
"$out/tex_upload_test"
# the texture page block copy writes the same VRAM bytes as the texel loop
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_TEX_UPLOAD=1 -DJAK_WITNESS=0 \
  "$here/tex_copy_test.c" "$src/gs_ps2.c" -o "$out/tex_copy_block"
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_WITNESS=0 \
  "$here/tex_copy_test.c" "$src/gs_ps2.c" -o "$out/tex_copy_texel"
"$out/tex_copy_block" "$out/vram_block.bin" && "$out/tex_copy_texel" "$out/vram_texel.bin" &&
  cmp "$out/vram_block.bin" "$out/vram_texel.bin" && echo "texture page copy: block copy matches the texel loop: ALL PASS"
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_SKY=1 -DJAK_TIME_OF_DAY=1 -DJAK_WITNESS=0 \
  "$here/sky_test.c" "$src/gs_ps2.c" -lm -o "$out/sky_test"
"$out/sky_test"
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_SKY=1 -DJAK_TIME_OF_DAY=1 -DJAK_TEX_UPLOAD=1 -DJAK_SPRITE=1 -DJAK_WITNESS=0 \
  "$here/sky_test.c" "$src/gs_ps2.c" -lm -o "$out/sky_upload_test"
"$out/sky_upload_test"
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_SHADOW=1 -DJAK_SPRITE=1 -DJAK_MERC=1 -DJAK_WITNESS=0 \
  "$here/shadow_capture_test.c" "$src/gs_ps2.c" -o "$out/shadow_capture_test"
"$out/shadow_capture_test"
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_OCEAN=1 -DJAK_TIME_OF_DAY=1 -DJAK_SPRITE=1 -DJAK_WITNESS=0 \
  "$here/ocean_test.c" "$src/gs_ps2.c" -lm -o "$out/ocean_test"
"$out/ocean_test"
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_OCEAN=1 -DJAK_TIME_OF_DAY=1 -DJAK_SPRITE=1 -DJAK_TEX_UPLOAD=1 -DJAK_WITNESS=0 \
  "$here/ocean_test.c" "$src/gs_ps2.c" -lm -o "$out/ocean_upload_test"
"$out/ocean_upload_test"
cc -std=gnu2x -O1 -Wall -Wextra -I"$src" "$here/ocean_math_test.c" -lm -o "$out/ocean_math_test"
"$out/ocean_math_test"
# eye sprites between the texture uploads: alone, and with the sky blends
# and the ocean texture in the same chain-order replay
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_TEX_UPLOAD=1 -DJAK_MERC=1 -DJAK_WITNESS=0 \
  "$here/eye_upload_test.c" "$src/gs_ps2.c" -lm -o "$out/eye_upload_test"
"$out/eye_upload_test"
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_TEX_UPLOAD=1 -DJAK_MERC=1 -DJAK_SKY=1 -DJAK_OCEAN=1 -DJAK_TIME_OF_DAY=1 -DJAK_SPRITE=1 -DJAK_WITNESS=0 \
  "$here/eye_upload_test.c" "$src/gs_ps2.c" -lm -o "$out/eye_upload_raster_test"
"$out/eye_upload_raster_test"
# the generic buckets kept fragment by fragment (JAK_GENERIC)
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_GENERIC=1 -DJAK_MERC=1 -DJAK_TEX_UPLOAD=1 -DJAK_WITNESS=0 \
  "$here/generic_capture_test.c" "$src/gs_ps2.c" -lm -o "$out/generic_capture_test"
"$out/generic_capture_test"
# the distortion sprites kept from the sprite bucket (JAK_SPRITE_DISTORT)
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_SPRITE=1 -DJAK_SPRITE_DISTORT=1 -DJAK_WITNESS=0 \
  "$here/distort_capture_test.c" "$src/gs_ps2.c" -lm -o "$out/distort_capture_test"
"$out/distort_capture_test"
# the debug, debug-no-zbuf and subtitle buckets' draws kept with their bucket (JAK_DIRECT)
cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_SPRITE=1 -DJAK_DIRECT=1 -DJAK_WITNESS=0 \
  "$here/direct_capture_test.c" "$src/gs_ps2.c" -lm -o "$out/direct_capture_test"
"$out/direct_capture_test"
# the font's textures, kept from the moment the game copies them (__pc-texture-relocate)
for lazy in 0 1; do
  cc -std=gnu2x -O1 -Wall -Wextra -Wno-unused-parameter -I"$src" -DJAK_SPRITE=1 -DJAK_DIRECT=1 -DJAK_FAST_CHAIN=$lazy -DJAK_LAZY_UPLOAD=$lazy \
    -DJAK_TEX_UPLOAD=$lazy -DJAK_WITNESS=0 "$here/font_keep_test.c" "$src/gs_ps2.c" -lm -o "$out/font_keep_test"
  "$out/font_keep_test"
done
