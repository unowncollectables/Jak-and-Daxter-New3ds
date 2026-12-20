#!/bin/sh
# compile one C file for the 3DS ARM11 the way the 64945 Makefile does (compile only)
exec arm-none-eabi-gcc -c -std=gnu2x -g -Wall -O3 -mword-relocations -ffunction-sections -ffp-contract=off \
 -march=armv6k+fp -mtune=mpcore -mfloat-abi=hard -mtp=soft \
 -I/home/user/ext/libctru/libctru/include -I/home/user/ext/citro3d/include -I/home/user/work64945/gen -I. \
 -D__3DS__ -DJAK_PACKAGE_BUILD=64945 -DJAK_WITNESS=0 -DJAK_WITNESS_NET=0 -DJAK_ORB_VISIBILITY=1 \
 -DJAK_FRAME_TRACE=1 -DJAK_GPU_HEROES=1 -DJAK_TRAINING_RANGE_CULL=1 -DJAK_TRAINING_RANGE_PLANES=1 \
 -DJAK_TRAINING_RGB8=1 -DJAK_TERRAIN_SPARSE=1 "$@"
