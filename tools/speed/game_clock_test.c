/* The game's timer (game_clock.h): frames of any length, one after another,
 * add up to the real time, and frames of whole refreshes give the numbers
 * the PS2 gives. */
#include <stdio.h>
#include <stdlib.h>
#include "../../source-64966/source/game_clock.h"
/* display-frame-start's sum */
static uint32_t ratio(uint32_t count) { const float f = (float)count / 9765.f; return f < 1.3f ? 1u : count / 9765u + 1u; }
int main(void)
{
	int bad = 0;
	srand(3);
	static const double fps[] = {59.94, 60, 45, 30, 24, 20, 17.3, 15, 12.5, 11.51, 9.1};
	for (unsigned k = 0; k < sizeof fps / sizeof *fps; k++)
	{
		GameClock c;
		double t = 123456789.0;
		const double start = t;
		uint64_t sum = 0;
		game_clock_reset(&c, (uint64_t)t);
		for (int i = 0; i < 20000; i++)
		{
			t += (double)GAME_CLOCK_HZ / fps[k] * (fps[k] < 50 ? 0.9 + 0.2 * rand() / RAND_MAX : 1);
			const uint32_t n = ratio(game_clock_count(&c, (uint64_t)t));
			game_clock_reset(&c, (uint64_t)t);
			sum += n;
		}
		const double real = (t - start) / (double)GAME_CLOCK_HZ, game = (double)sum / 59.94;
		printf("%5.2f fps: %.1f s real, %.1f s to the game\n", fps[k], real, game);
		if (game / real > 1.002 || game / real < (fps[k] > 10 ? 0.998 : 0.98)) bad++;
	}
	for (uint32_t n = 1; n <= 40; n++)
	{
		GameClock c;
		const uint64_t at = 5000000000ull, end = at + (uint64_t)((double)n * GAME_CLOCK_HZ / 59.94) + 1000;
		game_clock_reset(&c, at);
		const uint32_t r = ratio(game_clock_count(&c, end)), want = n > 7 ? 7 : n;
		if (r != want && r + 1 != want) { printf("%u refreshes give %u\n", n, r); bad++; }
	}
	{ /* after many days the sums still hold */
		GameClock c;
		const uint64_t at = 40ull * 86400ull * GAME_CLOCK_HZ;
		game_clock_reset(&c, at);
		if (ratio(game_clock_count(&c, at + 3 * GAME_CLOCK_HZ / 59)) != 3) bad++;
	}
	printf(bad ? "game clock: %d FAIL\n" : "game clock: ALL PASS\n", bad);
	return bad != 0;
}
