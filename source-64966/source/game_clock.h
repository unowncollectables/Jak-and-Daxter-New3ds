/* The game's own clock (JAK_REAL_CLOCK).
 *
 * At each frame's start the game reads the PS2's timer 1 (timer-count) and
 * starts it again (timer-reset): the time since the last frame, in 1/256 bus
 * clocks, tells how many screen refreshes the frame took, and everything
 * that moves goes that much further, up to four refreshes' worth
 * (display-frame-start, set-time-ratios in OpenGOAL's drawable.gc and
 * display.gc). So a slow frame does not make a slow game. The port gave the
 * timer as standing still, so each frame, however long, was 1/60 second to
 * the game: at 12 frames a second everything ran at a fifth of its speed.
 *
 * On the PS2 the game waits for the screen before each frame, so a frame's
 * time is whole refreshes, 9609.6 counts each, and the game divides by 9765
 * and adds one: 1 for one refresh, 2 for two. The port does not wait, so
 * the refreshes that went by are counted here on the clock's own grid and
 * given as the PS2's timer has them. The timer has 16 bits: the most it
 * gives is 65535, seven refreshes. Longer frames (a level being read) stay
 * at that; the PS2's would start again from 0. */
#ifndef GAME_CLOCK_H
#define GAME_CLOCK_H
#include <stdint.h>
#define GAME_CLOCK_HZ 268123480ull
typedef struct { uint64_t from; } GameClock;
/* refreshes (59.94 a second) since the console started */
static inline uint64_t game_clock_refreshes(uint64_t ticks)
{
	const uint64_t s = ticks / GAME_CLOCK_HZ, rest = ticks % GAME_CLOCK_HZ;
	return (s * 5994u + rest * 5994u / GAME_CLOCK_HZ) / 100u;
}
static inline void game_clock_reset(GameClock *c, uint64_t ticks) { c->from = game_clock_refreshes(ticks); }
static inline uint32_t game_clock_count(const GameClock *c, uint64_t ticks)
{
	const uint64_t n = game_clock_refreshes(ticks) - c->from;
	return n > 6u ? 65535u : (uint32_t)n * 96096u / 10u;
}
#endif
