// The port's own code for the two mips2c functions that run most often
// (fast_gk.cpp). Same reads, same arithmetic in the same order, same
// writes and calls as OpenGOAL's translations of the game's functions;
// fast_test.cpp runs both on the same memory and compares it.
#pragma once
#include <cstdint>

// 1: done, *result is the function's result. 0: nothing was changed, the
// translation has to run.
typedef int (*gk_m2c_fast_fn)(const uint32_t* args, uint32_t pp, uint32_t st, uint32_t* result);
int gk_fast_sp_process_block_2d(const uint32_t* args, uint32_t pp, uint32_t st, uint32_t* result);
int gk_fast_render_ocean_quad(const uint32_t* args, uint32_t pp, uint32_t st, uint32_t* result);
void gk_fast_link(void);
