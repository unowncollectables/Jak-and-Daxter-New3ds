/* The part of OpenGOAL's game/runtime.h that the mips2c functions and
 * Ptr<T> use, for the 3DS port: where game memory starts. The port sets
 * both to its own game memory (gk_ee_base) before any function runs.
 * Keeps the PC runtime (threads, background worker, boot) out. */
#pragma once
#include "common/common_types.h"
#include "common/versions/versions.h"
extern u8* g_ee_main_mem;
extern u8* g_ee_main_mem_exec;
