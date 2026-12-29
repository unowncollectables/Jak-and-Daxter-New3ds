#---------------------------------------------------------------------------------
.SUFFIXES:
#---------------------------------------------------------------------------------

ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment. export DEVKITARM=<path to>devkitARM")
endif

TOPDIR ?= $(CURDIR)
include $(DEVKITARM)/3ds_rules

#---------------------------------------------------------------------------------
# TARGET is the name of the output
# BUILD is the directory where object files & intermediate files will be placed
# SOURCES is a list of directories containing source code
# DATA is a list of directories containing data files
# INCLUDES is a list of directories containing header files
# GRAPHICS is a list of directories containing graphics files
# GFXBUILD is the directory where converted graphics files will be placed
#   If set to $(BUILD), it will statically link in the converted
#   files as if they were data files.
#
# NO_SMDH: if set to anything, no SMDH file is generated.
# ROMFS is the directory which contains the RomFS, relative to the Makefile (Optional)
# APP_TITLE is the name of the app stored in the SMDH file (Optional)
# APP_DESCRIPTION	:=	Build 68 (8-arg calls + ladder)
# APP_AUTHOR is the author of the app stored in the SMDH file (Optional)
# ICON is the filename of the icon (.png), relative to the project folder.
#   If not set, it attempts to use one of the following (in this order):
#     - <Project name>.png
#     - icon.png
#     - <libctru folder>/default_icon.png
#---------------------------------------------------------------------------------
TARGET		:=	$(notdir $(CURDIR))
BUILD		:=	build
ICON		:=	jak-icon.png
APP_TITLE	:=	Jak and Daxter 3DS
APP_DESCRIPTION	:=	Build 84 (the title screen: the game loads its title level itself)
APP_AUTHOR	:=	Ghost
SOURCES		:=	source
DATA		:=	data
INCLUDES	:=	include
GRAPHICS	:=	gfx
GFXBUILD	:=	$(BUILD)
#ROMFS		:=	romfs
#GFXBUILD	:=	$(ROMFS)/gfx

#---------------------------------------------------------------------------------
# options for code generation
#---------------------------------------------------------------------------------
ARCH	:=	-march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft

CFLAGS	:=	-g -Wall -O3 -mword-relocations \
			-ffunction-sections \
			-ffp-contract=off \
			$(ARCH)
# -ffp-contract=off: Build 84 lane 1 patch P2.1 -- pin FP contraction
# off so a future toolchain/FPU change cannot silently fuse a mul+add
# into one rounding (VFPv2 vmla is unfused today; the pin is defensive).

CFLAGS	+=	$(INCLUDE) -D__3DS__ -DJAK_PACKAGE_BUILD=64966 -DJAK_WITNESS=0 -DJAK_WITNESS_NET=0 -DJAK_ORB_VISIBILITY=1
ifeq ($(JAK_QA_SMALL_HEAP),1)
CFLAGS += -DJAK_QA_SMALL_HEAP=1
endif

ifeq ($(JAK_TRAINING_RANGE_CULL),1)
CFLAGS += -DJAK_TRAINING_RANGE_CULL=1
endif
ifeq ($(JAK_TRAINING_RANGE_PLANES),1)
CFLAGS += -DJAK_TRAINING_RANGE_PLANES=1
endif
ifeq ($(JAK_TRAINING_RGB8),1)
CFLAGS += -DJAK_TRAINING_RGB8=1
endif
ifeq ($(JAK_TERRAIN_MIPS),1)
CFLAGS += -DJAK_TERRAIN_MIPS=1
endif
ifeq ($(JAK_TERRAIN_MIPS_RGBA8),1)
CFLAGS += -DJAK_TERRAIN_MIPS_RGBA8=1
endif
ifeq ($(JAK_VILLAGE_MIPS),1)
CFLAGS += -DJAK_VILLAGE_MIPS=1
endif
ifeq ($(JAK_TERRAIN_PACKED_VERTS),1)
CFLAGS += -DJAK_TERRAIN_PACKED_VERTS=1
endif
ifeq ($(JAK_BG3_LEVELS),1)
CFLAGS += -DJAK_BG3_LEVELS=1
endif
ifeq ($(JAK_BG3),1)
CFLAGS += -DJAK_BG3=1
endif
ifeq ($(JAK_MERC),1)
CFLAGS += -DJAK_MERC=1
endif
# test builds only: logs the way to the nearest pickups (QASEEK)
ifeq ($(JAK_QA_PICKUPS),1)
CFLAGS += -DJAK_QA_PICKUPS=1
endif
ifeq ($(JAK_LEVEL_ACTORS),1)
CFLAGS += -DJAK_LEVEL_ACTORS=1
endif
ifeq ($(JAK_SPRITE),1)
CFLAGS += -DJAK_SPRITE=1
endif
ifeq ($(JAK_TEX_UPLOAD),1)
CFLAGS += -DJAK_TEX_UPLOAD=1
endif
ifeq ($(JAK_TIME_OF_DAY),1)
CFLAGS += -DJAK_TIME_OF_DAY=1
endif
# JAK_SKY: the game's own sky (needs JAK_SPRITE, JAK_TIME_OF_DAY, JAK_MIPS2C_SKY)
ifeq ($(JAK_SKY),1)
CFLAGS += -DJAK_SKY=1
endif
# JAK_SHADOW: the game's own shadows (needs JAK_SPRITE, JAK_MERC, JAK_MIPS2C_SHADOW)
ifeq ($(JAK_SHADOW),1)
CFLAGS += -DJAK_SHADOW=1
endif
# JAK_FOG: the game's fog on ground, scenery and merc, as OpenGOAL applies it (needs JAK_BG3)
ifeq ($(JAK_FOG),1)
CFLAGS += -DJAK_FOG=1
endif
# JAK_BG3_LOWRES: draw the lowres tfrag trees with the normal and trans trees (needs JAK_BG3)
ifeq ($(JAK_BG3_LOWRES),1)
CFLAGS += -DJAK_BG3_LOWRES=1
endif
# JAK_BG3_ENVMAP: the shine on envmapped tie scenery, as Tie3's second draw (needs JAK_BG3)
ifeq ($(JAK_BG3_ENVMAP),1)
CFLAGS += -DJAK_BG3_ENVMAP=1
endif
# JAK_SPRITE_MIPS: sprite textures with mipmaps, made and sampled as
# OpenGOAL's texture pool does (needs JAK_SPRITE)
ifeq ($(JAK_SPRITE_MIPS),1)
ifneq ($(JAK_SPRITE),1)
$(error JAK_SPRITE_MIPS=1 needs JAK_SPRITE=1)
endif
CFLAGS += -DJAK_SPRITE_MIPS=1
endif
# JAK_SPRITE_DISTORT: the distortion (heat haze) sprites, sampling a copy of
# the picture drawn so far (needs JAK_SPRITE)
ifeq ($(JAK_SPRITE_DISTORT),1)
ifneq ($(JAK_SPRITE),1)
$(error JAK_SPRITE_DISTORT=1 needs JAK_SPRITE=1)
endif
CFLAGS += -DJAK_SPRITE_DISTORT=1
endif
# JAK_NO_LOADING_BAR: the port's own LOADING bar and bottom-screen load
# panel are never drawn (the PS2 game has no such screen); loads still log
ifeq ($(JAK_NO_LOADING_BAR),1)
CFLAGS += -DJAK_NO_LOADING_BAR=1
endif
# JAK_LINEAR_EXTRA_MB=N: N MiB moved from the app heap to the linear heap at
# boot (the heap keeps the 64 MiB EE block plus 16 MiB)
ifeq ($(JAK_DIRECT),1)
CFLAGS += -DJAK_DIRECT=1
endif
ifeq ($(JAK_BG3_HUB),1)
CFLAGS += -DJAK_BG3_HUB=1
endif
# JAK_BG3_TRAINING: Geyser Rock drawn the general way, as every other level
# (needs JAK_BG3_HUB). Until Dec 29 this line was missing and the switch was
# ignored: run 17 drew Geyser Rock the old, hand-built way.
ifeq ($(JAK_BG3_TRAINING),1)
CFLAGS += -DJAK_BG3_TRAINING=1
endif
# JAK_FRAME_PACE: a gameplay frame waits for the screen only when it is shorter
# than one refresh
ifeq ($(JAK_FRAME_PACE),1)
CFLAGS += -DJAK_FRAME_PACE=1
endif
# JAK_GPU_EARLY: the GPU can start on the ground while the CPU builds the rest
# of the frame; off in play until turned on (see source/gpu-early.c)
ifeq ($(JAK_GPU_EARLY),1)
CFLAGS += -DJAK_GPU_EARLY=1
endif
ifeq ($(JAK_GAME_CAMERA),1)
CFLAGS += -DJAK_GAME_CAMERA=1
endif
ifeq ($(JAK_OPENING_GAME),1)
CFLAGS += -DJAK_OPENING_GAME=1
endif
ifeq ($(JAK_OCEAN_TEX_GPU),1)
CFLAGS += -DJAK_OCEAN_TEX_GPU=1
endif
# JAK_FAST_CHAIN: the draw chain walk, the ocean programs' packets, sky blends
# and texture decodes a run at a time; the same output (tools/speed/check.sh)
ifeq ($(JAK_FAST_CHAIN),1)
CFLAGS += -DJAK_FAST_CHAIN=1
endif
# JAK_LAZY_UPLOAD: the frame's texture page uploads copied only where
# something reads or draws; the same texels (needs JAK_TEX_UPLOAD)
ifeq ($(JAK_LAZY_UPLOAD),1)
ifneq ($(JAK_TEX_UPLOAD),1)
$(error JAK_LAZY_UPLOAD=1 needs JAK_TEX_UPLOAD=1)
endif
CFLAGS += -DJAK_LAZY_UPLOAD=1
endif
# JAK_REAL_CLOCK: the game's timer runs, so a frame that took five refreshes
# of the screen moves the game on by as much as the game's own rule has it
# (four at most for what moves), not by one (source/game_clock.h)
ifeq ($(JAK_REAL_CLOCK),1)
CFLAGS += -DJAK_REAL_CLOCK=1
endif
# JAK_VRAM_KEEP: the sky's textures, the eyes and the sea's source texture,
# which the processor draws into the GS memory, are kept while nothing they
# are made from changed; the same texels (tools/speed/check.sh)
ifeq ($(JAK_VRAM_KEEP),1)
ifneq ($(JAK_LAZY_UPLOAD),1)
$(error JAK_VRAM_KEEP=1 needs JAK_LAZY_UPLOAD=1)
endif
CFLAGS += -DJAK_VRAM_KEEP=1
endif
ifeq ($(JAK_ONE_SYMBOL),1)
CFLAGS += -DJAK_ONE_SYMBOL=1
endif
# JAK_JOINT_MATH: the game's do-joint-math! (every animated actor's bones),
# which the compiled game code lacks
ifeq ($(JAK_JOINT_MATH),1)
CFLAGS += -DJAK_JOINT_MATH=1
endif
# JAK_LEVEL_CODE: every level's own villagers, enemies, moving scenery and
# water, from the game's level source compiled into sdmc:/jak3ds/LEVELS.GKM
# (tools/level-code). Needs JAK_ONE_SYMBOL and JAK_LEVEL_ACTORS.
ifeq ($(JAK_LEVEL_CODE),1)
CFLAGS += -DJAK_LEVEL_CODE=1
endif
# JAK_SHARED_STACKS: the game's processes take turns on a few stacks, as the
# PS2 kernel's do, in place of 64 KiB of the app heap for each. Off until run.
ifeq ($(JAK_SHARED_STACKS),1)
CFLAGS += -DJAK_SHARED_STACKS=1
endif
# JAK_TITLE_GAME: the title from the game's own levels, camera and actors
ifeq ($(JAK_TITLE_GAME),1)
CFLAGS += -DJAK_TITLE_GAME=1
endif
# JAK_BG3_BOTH: both levels the game holds are loaded and drawn
ifeq ($(JAK_BG3_BOTH),1)
CFLAGS += -DJAK_BG3_BOTH=1
endif
ifeq ($(JAK_BG3_VIS),1)
CFLAGS += -DJAK_BG3_VIS=1
endif
# JAK_BG3_FAST: ground, scenery and grass wholly outside the view are not sent
# to the GPU, and shared nodes are tested once; the same picture
# (tools/speed/ground_check.sh)
ifeq ($(JAK_BG3_FAST),1)
CFLAGS += -DJAK_BG3_FAST=1
endif
# JAK_C3D_AGAIN: the ground's draws that follow one another with only other
# indices copy the last one's GPU commands (needs JAK_FAST_C3D)
ifeq ($(JAK_C3D_AGAIN),1)
ifneq ($(JAK_FAST_C3D),1)
$(error JAK_C3D_AGAIN=1 needs JAK_FAST_C3D=1)
endif
CFLAGS += -DJAK_C3D_AGAIN=1
endif
# JAK_BONES_KEEP: a character's next draw sends the GPU only the bones that the
# last one did not (needs JAK_MERC)
ifeq ($(JAK_BONES_KEEP),1)
ifneq ($(JAK_MERC),1)
$(error JAK_BONES_KEEP=1 needs JAK_MERC=1)
endif
CFLAGS += -DJAK_BONES_KEEP=1
endif
# JAK_BG3_LAMPS: when only a lamp's flicker changed the light, only the colours
# with something in that lamp's palette are made again; the same colours
# (tools/speed/ground_check.sh; needs JAK_BG3_FAST and JAK_FAST_CHAIN)
ifeq ($(JAK_BG3_LAMPS),1)
ifneq ($(JAK_BG3_FAST)$(JAK_FAST_CHAIN),11)
$(error JAK_BG3_LAMPS=1 needs JAK_BG3_FAST=1 and JAK_FAST_CHAIN=1)
endif
CFLAGS += -DJAK_BG3_LAMPS=1
endif
# JAK_FAST_C3D: the same GPU commands from fewer instructions for every draw
# (source/fast_c3d.c)
ifeq ($(JAK_FAST_C3D),1)
CFLAGS += -DJAK_FAST_C3D=1
endif
ifneq ($(JAK_LINEAR_EXTRA_MB),)
CFLAGS += -DJAK_LINEAR_EXTRA_MB=$(JAK_LINEAR_EXTRA_MB)
endif
# JAK_ARENA_HEAP: boot leaves out the port's own three link tests (TITLE.DGO,
# VI1.DGO, INT.DGO, 14.2 MB nothing reads afterwards), malloc uses the memory
# they filled, and the app heap gives 14,024,704 bytes more to the linear heap
# (source/gk-heap-spans.h, tools/heap-spans/check.sh)
ifeq ($(JAK_ARENA_HEAP),1)
CFLAGS += -DJAK_ARENA_HEAP=1
endif
# JAK_BG3_PREFETCH: the next level's BG3 file is read on the second core
# while the game loads that level, so entering it does not freeze
ifeq ($(JAK_BG3_PREFETCH),1)
CFLAGS += -DJAK_BG3_PREFETCH=1
endif
# JAK_MUSIC: the game's music (.MUS files from sdmc:/jak3ds/ or its MUS/
# folder) played by the port's own player, as the overlord drives it
ifeq ($(JAK_MUSIC),1)
CFLAGS += -DJAK_MUSIC=1
endif
# JAK_SFX: the game's sound effects and spoken hints by the port's own
# player, as the overlord and the PS2 sound library play them (needs
# JAK_MUSIC: they share its mixer)
ifeq ($(JAK_SFX),1)
ifneq ($(JAK_MUSIC),1)
$(error JAK_SFX=1 needs JAK_MUSIC=1)
endif
CFLAGS += -DJAK_SFX=1
endif
# JAK_PS2_MENU: the menu drawn by the PS2 game's own handlers, with working
# "Aspect ratio" and "Center screen" (gk-native-options.c). Off until tested.
ifeq ($(JAK_PS2_MENU),1)
CFLAGS += -DJAK_PS2_MENU=1
endif
# JAK_WIDE_ARGS: the game code from gkslice-wide.s instead of gkslice.s: the
# functions that lost half of a 64-bit argument get it back (tools/wide-args
# makes the file on the owner's machine from his gkslice.s)
ifeq ($(JAK_WIDE_ARGS),1)
ifeq ($(wildcard $(CURDIR)/source/gkslice-wide.s $(CURDIR)/../source/gkslice-wide.s),)
$(error JAK_WIDE_ARGS=1 needs source/gkslice-wide.s: run tools/wide-args/make-slice.sh)
endif
# (made before repair_lanes.py kept rounded numbers: every animation wrong)
ifeq ($(shell grep -ls -m1 '^@ rounded numbers kept' $(CURDIR)/source/gkslice-wide.s $(CURDIR)/../source/gkslice-wide.s),)
$(error source/gkslice-wide.s is an old one: run tools/level-code/make-level-code.sh and tools/wide-args/make-slice.sh again)
endif
# (made before game_math.py had quaternion*!: Jak stays on his side once he leans)
ifeq ($(shell grep -ls -m1 '^@ turns put together as the game does' $(CURDIR)/source/gkslice-wide.s $(CURDIR)/../source/gkslice-wide.s),)
$(error source/gkslice-wide.s is from before run 18: run tools/wide-args/make-slice.sh again)
endif
CFLAGS += -DJAK_WIDE_ARGS=1
endif
# JAK_LANES: the game code from gkslice-lanes.s: 22 functions that compare four
# numbers at once (in view, boxes touching, same place) look at all of them and
# leave the stack as it was, and every number that is rounded down and used
# again keeps its value (animations, face shapes). The owner makes it from his own gkslice.s:
#   python3 tools/opengoal/repair_lanes.py source/gkslice.s source/gkslice-lanes.s
# gkslice-wide.s has the same repair, so JAK_WIDE_ARGS needs no JAK_LANES.
ifeq ($(JAK_LANES)-$(filter 1,$(JAK_WIDE_ARGS)),1-)
ifeq ($(wildcard $(CURDIR)/source/gkslice-lanes.s $(CURDIR)/../source/gkslice-lanes.s),)
$(error JAK_LANES=1 needs source/gkslice-lanes.s: run tools/opengoal/repair_lanes.py on gkslice.s)
endif
ifeq ($(shell grep -ls -m1 '^@ rounded numbers kept' $(CURDIR)/source/gkslice-lanes.s $(CURDIR)/../source/gkslice-lanes.s),)
$(error source/gkslice-lanes.s is an old one: run tools/opengoal/repair_lanes.py on gkslice.s again)
endif
JAK_SLICE := gkslice-lanes.s
endif
# JAK_SHORT_CODE: the game code from gkslice-short.s: gkslice-wide.s with the
# steps that do nothing taken out (a quarter of the instructions), the same
# results (tools/opengoal/shorten_slice.py; shorten_test.py runs both). Nothing
# to make by hand: this Makefile makes it from the gkslice-wide.s it finds, and
# again whenever that file or the tool changes (python3, under a minute).
ifeq ($(JAK_SHORT_CODE),1)
ifneq ($(JAK_WIDE_ARGS),1)
$(error JAK_SHORT_CODE=1 needs JAK_WIDE_ARGS=1)
endif
JAK_SLICE := gkslice-short.s
ifneq ($(wildcard $(CURDIR)/source/gkslice-wide.s),)
ifneq ($(lastword $(shell python3 $(CURDIR)/../tools/opengoal/shorten_slice.py --keep $(CURDIR)/source/gkslice-wide.s $(CURDIR)/source/gkslice-short.s 1>&2 && echo made)),made)
$(error source/gkslice-short.s could not be made: see above, or leave JAK_SHORT_CODE out)
endif
endif
CFLAGS += -DJAK_SHORT_CODE=1
endif
# JAK_OCEAN_MIPS: the ocean texture's mipmaps, made as OpenGOAL's
# make_texture_with_mipmaps makes them (needs JAK_OCEAN)
ifeq ($(JAK_OCEAN_MIPS),1)
ifneq ($(JAK_OCEAN),1)
$(error JAK_OCEAN_MIPS=1 needs JAK_OCEAN=1)
endif
CFLAGS += -DJAK_OCEAN_MIPS=1
endif
# JAK_OCEAN: the game's own ocean (needs JAK_SPRITE, JAK_TIME_OF_DAY, JAK_MIPS2C_OCEAN)
ifeq ($(JAK_OCEAN),1)
CFLAGS += -DJAK_OCEAN=1
endif
# JAK_MIPS2C: OpenGOAL's own mips2c helpers, prebuilt by
# ../tools/mips2c-gk/check.sh (ARM_CXX=devkitARM g++) into libmips2c_gk.a
ifeq ($(JAK_MIPS2C),1)
CFLAGS += -DJAK_MIPS2C=1
# TOPDIR, not CURDIR: the second pass of make runs in build/
MIPS2C_LIB ?= $(TOPDIR)/../tools/mips2c-gk/build/libmips2c_gk.a
ifeq ($(wildcard $(MIPS2C_LIB)),)
$(error JAK_MIPS2C=1 needs $(MIPS2C_LIB): run tools/mips2c-gk/check.sh)
endif
MIPS2C_LIBS := $(MIPS2C_LIB) -lstdc++
endif
# JAK_MIPS2C_FAST: the port's own code for sp-process-block-2d and
# render-ocean-quad, bit for bit what the translations give (needs
# JAK_MIPS2C and a libmips2c_gk.a made since tools/mips2c-gk/fast_gk.cpp)
ifeq ($(JAK_MIPS2C_FAST),1)
ifneq ($(JAK_MIPS2C),1)
$(error JAK_MIPS2C_FAST=1 needs JAK_MIPS2C=1)
endif
CFLAGS += -DJAK_MIPS2C_FAST=1
endif
# JAK_MIPS2C_JOINT: also bind the game's joint animation functions (needs JAK_MIPS2C)
ifeq ($(JAK_MIPS2C_JOINT),1)
ifneq ($(JAK_MIPS2C),1)
$(error JAK_MIPS2C_JOINT=1 needs JAK_MIPS2C=1)
endif
CFLAGS += -DJAK_MIPS2C_JOINT=1
endif
# JAK_MIPS2C_TEXTURE: also bind adgif-shader<-texture-with-update! (needs JAK_MIPS2C)
ifeq ($(JAK_MIPS2C_TEXTURE),1)
ifneq ($(JAK_MIPS2C),1)
$(error JAK_MIPS2C_TEXTURE=1 needs JAK_MIPS2C=1)
endif
CFLAGS += -DJAK_MIPS2C_TEXTURE=1
endif
# JAK_MIPS2C_SKY: also bind the sky renderer's helpers (needs JAK_MIPS2C)
ifeq ($(JAK_MIPS2C_SKY),1)
ifneq ($(JAK_MIPS2C),1)
$(error JAK_MIPS2C_SKY=1 needs JAK_MIPS2C=1)
endif
CFLAGS += -DJAK_MIPS2C_SKY=1
endif
# JAK_MIPS2C_SHADOW: also bind shadow-execute and shadow-xform-verts (needs JAK_MIPS2C)
ifeq ($(JAK_MIPS2C_SHADOW),1)
ifneq ($(JAK_MIPS2C),1)
$(error JAK_MIPS2C_SHADOW=1 needs JAK_MIPS2C=1)
endif
CFLAGS += -DJAK_MIPS2C_SHADOW=1
endif
# JAK_MIPS2C_RIPPLE: also bind the ripple helpers (needs JAK_MIPS2C)
ifeq ($(JAK_MIPS2C_RIPPLE),1)
ifneq ($(JAK_MIPS2C),1)
$(error JAK_MIPS2C_RIPPLE=1 needs JAK_MIPS2C=1)
endif
# without it gkslice.s loses half of each pointer of a see-through model and
# the first moving water stops the game (tools/wide-args/README.md)
ifneq ($(JAK_WIDE_ARGS),1)
$(error JAK_MIPS2C_RIPPLE=1 needs JAK_WIDE_ARGS=1)
endif
CFLAGS += -DJAK_MIPS2C_RIPPLE=1
endif
# JAK_MIPS2C_GENERIC: also bind mercneric and the generic renderer's EE helpers (needs JAK_MIPS2C)
ifeq ($(JAK_MIPS2C_GENERIC),1)
ifneq ($(JAK_MIPS2C),1)
$(error JAK_MIPS2C_GENERIC=1 needs JAK_MIPS2C=1)
endif
CFLAGS += -DJAK_MIPS2C_GENERIC=1
endif
# JAK_GENERIC: the game's generic renderer for mercneric's output (needs JAK_MERC,
# JAK_TEX_UPLOAD, JAK_MIPS2C and JAK_MIPS2C_GENERIC)
ifeq ($(JAK_GENERIC),1)
ifneq ($(JAK_MERC)$(JAK_TEX_UPLOAD)$(JAK_MIPS2C)$(JAK_MIPS2C_GENERIC),1111)
$(error JAK_GENERIC=1 needs JAK_MERC=1 JAK_TEX_UPLOAD=1 JAK_MIPS2C=1 JAK_MIPS2C_GENERIC=1)
endif
CFLAGS += -DJAK_GENERIC=1
endif
# JAK_MIPS2C_OCEAN: also bind the ocean's helpers (needs JAK_MIPS2C)
ifeq ($(JAK_MIPS2C_OCEAN),1)
ifneq ($(JAK_MIPS2C),1)
$(error JAK_MIPS2C_OCEAN=1 needs JAK_MIPS2C=1)
endif
CFLAGS += -DJAK_MIPS2C_OCEAN=1
endif
ifeq ($(JAK_NATIVE_D24),1)
CFLAGS += -DJAK_NATIVE_D24=1
endif
ifeq ($(JAK_FRAME_TRACE),1)
CFLAGS += -DJAK_FRAME_TRACE=1
endif
ifeq ($(JAK_TERRAIN_SPARSE),1)
CFLAGS += -DJAK_TERRAIN_SPARSE=1
endif
ifeq ($(JAK_GPU_HEROES),1)
CFLAGS += -DJAK_GPU_HEROES=1
endif

CXXFLAGS	:= $(CFLAGS) -fno-rtti -fno-exceptions -std=gnu++11

ASFLAGS	:=	-g $(ARCH)
LDFLAGS	=	-specs=3dsx.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map) -Wl,--wrap=__system_allocateHeaps
ifeq ($(JAK_ARENA_HEAP),1)
LDFLAGS	+=	-Wl,--wrap=_sbrk_r
endif
ifeq ($(JAK_FAST_C3D),1)
LDFLAGS	+=	-Wl,--wrap=GPUCMD_Add -Wl,--wrap=C3D_UpdateUniforms
endif
ifeq ($(JAK_GPU_EARLY),1)
LDFLAGS	+=	-Wl,--wrap=GX_BindQueue -Wl,--wrap=GX_ProcessCommandList -Wl,--wrap=GX_TextureCopy -Wl,--wrap=GX_DisplayTransfer
endif
# A JAK_ switch given on the command line that no line of this Makefile reads
# would be ignored without a word (JAK_BG3_TRAINING in run 17): stop instead.
JAK_CMDLINE := $(foreach v,$(filter JAK_%,$(.VARIABLES)),$(if $(filter command line,$(origin $(v))),$(v)))
JAK_UNREAD := $(foreach v,$(JAK_CMDLINE),$(if $(shell grep -F -q '$$($(v))' $(firstword $(MAKEFILE_LIST)) && echo y),,$(v)))
ifneq ($(strip $(JAK_UNREAD)),)
$(error switches this Makefile does not read, so they would do nothing: $(JAK_UNREAD))
endif

LIBS	:= -lcitro3d -lctru -lm
LIBS	+= $(MIPS2C_LIBS)

#---------------------------------------------------------------------------------
# list of directories containing libraries, this must be the top level containing
# include and lib
#---------------------------------------------------------------------------------
LIBDIRS	:= $(CTRULIB)


#---------------------------------------------------------------------------------
# no real need to edit anything past this point unless you need to add additional
# rules for different file extensions
#---------------------------------------------------------------------------------
ifneq ($(BUILD),$(notdir $(CURDIR)))
#---------------------------------------------------------------------------------

export OUTPUT	:=	$(CURDIR)/$(TARGET)
export TOPDIR	:=	$(CURDIR)

export VPATH	:=	$(foreach dir,$(SOURCES),$(CURDIR)/$(dir)) \
			$(foreach dir,$(GRAPHICS),$(CURDIR)/$(dir)) \
			$(foreach dir,$(DATA),$(CURDIR)/$(dir))

export DEPSDIR	:=	$(CURDIR)/$(BUILD)

CFILES		:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES	:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
SFILES		:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.s)))
JAK_SLICE	?=	$(if $(filter 1,$(JAK_WIDE_ARGS)),gkslice-wide.s,gkslice.s)
SFILES		:=	$(filter-out $(filter-out $(JAK_SLICE),gkslice.s gkslice-wide.s gkslice-lanes.s gkslice-short.s),$(SFILES))
PICAFILES	:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.v.pica)))
SHLISTFILES	:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.shlist)))
GFXFILES	:=	$(foreach dir,$(GRAPHICS),$(notdir $(wildcard $(dir)/*.t3s)))
BINFILES	:=	$(foreach dir,$(DATA),$(notdir $(wildcard $(dir)/*.*)))

#---------------------------------------------------------------------------------
# use CXX for linking C++ projects, CC for standard C
#---------------------------------------------------------------------------------
ifeq ($(strip $(CPPFILES)),)
#---------------------------------------------------------------------------------
	export LD	:=	$(CC)
#---------------------------------------------------------------------------------
else
#---------------------------------------------------------------------------------
	export LD	:=	$(CXX)
#---------------------------------------------------------------------------------
endif
#---------------------------------------------------------------------------------

#---------------------------------------------------------------------------------
ifeq ($(GFXBUILD),$(BUILD))
#---------------------------------------------------------------------------------
export T3XFILES :=  $(GFXFILES:.t3s=.t3x)
#---------------------------------------------------------------------------------
else
#---------------------------------------------------------------------------------
export ROMFS_T3XFILES	:=	$(patsubst %.t3s, $(GFXBUILD)/%.t3x, $(GFXFILES))
export T3XHFILES		:=	$(patsubst %.t3s, $(BUILD)/%.h, $(GFXFILES))
#---------------------------------------------------------------------------------
endif
#---------------------------------------------------------------------------------

export OFILES_SOURCES 	:=	$(CPPFILES:.cpp=.o) $(CFILES:.c=.o) $(SFILES:.s=.o)

export OFILES_BIN	:=	$(addsuffix .o,$(BINFILES)) \
			$(PICAFILES:.v.pica=.shbin.o) $(SHLISTFILES:.shlist=.shbin.o) \
			$(addsuffix .o,$(T3XFILES))

export OFILES := $(OFILES_BIN) $(OFILES_SOURCES)

export HFILES	:=	$(PICAFILES:.v.pica=_shbin.h) $(SHLISTFILES:.shlist=_shbin.h) \
			$(addsuffix .h,$(subst .,_,$(BINFILES))) \
			$(GFXFILES:.t3s=.h)

export INCLUDE	:=	$(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) \
			$(foreach dir,$(LIBDIRS),-I$(dir)/include) \
			-I$(CURDIR)/$(BUILD)

export LIBPATHS	:=	$(foreach dir,$(LIBDIRS),-L$(dir)/lib)

export _3DSXDEPS	:=	$(if $(NO_SMDH),,$(OUTPUT).smdh)

ifeq ($(strip $(ICON)),)
	icons := $(wildcard *.png)
	ifneq (,$(findstring $(TARGET).png,$(icons)))
		export APP_ICON := $(TOPDIR)/$(TARGET).png
	else
		ifneq (,$(findstring icon.png,$(icons)))
			export APP_ICON := $(TOPDIR)/icon.png
		endif
	endif
else
	export APP_ICON := $(TOPDIR)/$(ICON)
endif

ifeq ($(strip $(NO_SMDH)),)
	export _3DSXFLAGS += --smdh=$(CURDIR)/$(TARGET).smdh
endif

ifneq ($(ROMFS),)
	export _3DSXFLAGS += --romfs=$(CURDIR)/$(ROMFS)
endif

.PHONY: all clean

#---------------------------------------------------------------------------------
all: $(BUILD) $(GFXBUILD) $(DEPSDIR) $(ROMFS_T3XFILES) $(T3XHFILES)
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile $(OUTPUT).elf
	@echo ELF-only

$(BUILD):
	@mkdir -p $@

ifneq ($(GFXBUILD),$(BUILD))
$(GFXBUILD):
	@mkdir -p $@
endif

ifneq ($(DEPSDIR),$(BUILD))
$(DEPSDIR):
	@mkdir -p $@
endif

#---------------------------------------------------------------------------------
clean:
	@echo clean ...
	@rm -fr $(BUILD) $(TARGET).3dsx $(OUTPUT).smdh $(TARGET).elf $(GFXBUILD)

#---------------------------------------------------------------------------------
$(GFXBUILD)/%.t3x	$(BUILD)/%.h	:	%.t3s
#---------------------------------------------------------------------------------
	@echo $(notdir $<)
	@tex3ds -i $< -H $(BUILD)/$*.h -d $(DEPSDIR)/$*.d -o $(GFXBUILD)/$*.t3x

#---------------------------------------------------------------------------------
else

#---------------------------------------------------------------------------------
# main targets
#---------------------------------------------------------------------------------
$(OUTPUT).3dsx	:	$(OUTPUT).elf $(_3DSXDEPS)

$(OFILES_SOURCES) : $(HFILES)

$(OUTPUT).elf	:	$(OFILES)

#---------------------------------------------------------------------------------
# you need a rule like this for each extension you use as binary data
#---------------------------------------------------------------------------------
%.bin.o	%_bin.h :	%.bin
#---------------------------------------------------------------------------------
	@echo $(notdir $<)
	@$(bin2o)

#---------------------------------------------------------------------------------
.PRECIOUS	:	%.t3x %.shbin
#---------------------------------------------------------------------------------
%.t3x.o	%_t3x.h :	%.t3x
#---------------------------------------------------------------------------------
	$(SILENTMSG) $(notdir $<)
	$(bin2o)

#---------------------------------------------------------------------------------
%.shbin.o %_shbin.h : %.shbin
#---------------------------------------------------------------------------------
	$(SILENTMSG) $(notdir $<)
	$(bin2o)

-include $(DEPSDIR)/*.d

#---------------------------------------------------------------------------------------
endif
#---------------------------------------------------------------------------------------
