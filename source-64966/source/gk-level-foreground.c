/* The foreground's draw lists (gk-level-foreground.h).
 *
 * An actor puts itself on a draw list when it gets its skeleton
 * (make-nodes-from-jg, process-drawable.gc): the list of its entity's level,
 * or level-default's when it has no entity. Jak, Daxter and what they spawn
 * are on level-default's; every villager, enemy, platform, crate, Orb and
 * the title's logo are on their level's.
 *
 * The game runs level-default's lists from the draw hook itself, but a
 * level's from inside the drawing of its ground: the hook runs
 * *background-draw-engine*, which calls the bsp-header's draw method for
 * each active level, and that method runs the level's three lists after it
 * has queued the ground's trees. The port draws the ground itself, never ran
 * that engine, and so (up to run 7) nothing on a level's list was ever asked
 * to draw. It is run here as the hook does, init-background first. Only
 * finish-background, which would turn the queued trees into ground DMA, is
 * still left out: BG3 draws them. */
#include "gk-level-foreground.h"
#include "gklite.h"
#include "gkmanifest.h"
#include <string.h>

#if (defined(JAK_MERC) && JAK_MERC) || defined(GK_LEVEL_FOREGROUND_TEST)
#define LEVELS_AT 0x60u   /* level-group: its three inline levels, basic-relative */
#define LEVEL_SIZE 0xa30u

static uint32_t word(uint32_t a)
{
	uint32_t v;
	memcpy(&v, gk_ee_base + a, 4);
	return v;
}
static int is(uint32_t obj, uint32_t type, uint32_t bytes)
{
	return type && obj > 4u && obj != GK_SYMTAB_OFF && obj < GK_EE_SIZE - bytes && !(obj & 3u) && word(obj - 4u) == type;
}
static uint32_t call(uint32_t fn, uint32_t pp, uint32_t symtab, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	return gk_call4((const void*)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base + fn), gk_ee_base, pp, symtab, a, b, c, d);
}
/* connections in use: engine's length, int16 at 8 */
static unsigned count(uint32_t engine)
{
	return word(engine + 4u) & 0xffffu;
}

int gk_level_foreground(uint32_t pp, uint32_t symtab, uint32_t frame)
{
	static uint32_t init, exec, one, engine_t, group_t;
	static uint8_t told;
	if (!one)
	{
		init = gk_func_value("init-background");
		exec = gk_func_value("(method execute-connections engine)");
		one = gk_func_value("foreground-engine-execute");
		engine_t = gk_type_offset("engine");
		group_t = gk_type_offset("level-group");
	}
	const uint32_t back = gk_sym_value("*background-draw-engine*"), group = gk_sym_value("*level*");
	if (!init || !exec || !one || !is(back, engine_t, 64u) || !is(group, group_t, LEVELS_AT + 3u * LEVEL_SIZE))
	{
		if (!told)
			gk_logf("FOREGROUND cannot run: init=%lx execute=%lx foreground=%lx background-engine=%lx level=%lx",
			        (unsigned long)init, (unsigned long)exec, (unsigned long)one, (unsigned long)back, (unsigned long)group);
		told = 1;
		return -1;
	}
	(void)call(init, pp, symtab, 0u, 0u, 0u, 0u);
	const unsigned levels = count(back);
	(void)call(exec, pp, symtab, back, frame, 0u, 0u);

	/* level-default is the third level; foreground-draw-engine is its engine
	 * array (layout offset 272, basic-relative 268) */
	const uint32_t def = group + LEVELS_AT + 2u * LEVEL_SIZE + 268u;
	for (uint32_t i = 0; i < 2u; i++)
	{
		const uint32_t engine = word(def + 4u * i);
		if (is(engine, engine_t, 64u)) (void)call(one, pp, symtab, engine, frame, 2u, i);
	}

	/* every 300 passes: how many actors stand on each list */
	static uint32_t passes;
	if (passes++ % 300u == 0u)
	{
		unsigned n[3][3];
		for (uint32_t l = 0; l < 3u; l++)
			for (uint32_t i = 0; i < 3u; i++)
			{
				const uint32_t engine = word(group + LEVELS_AT + l * LEVEL_SIZE + 268u + 4u * i);
				n[l][i] = is(engine, engine_t, 64u) ? count(engine) : 0u;
			}
		gk_logf("FOREGROUND pass=%lu levels=%u lists level0=%u+%u+%u level1=%u+%u+%u default=%u+%u", (unsigned long)passes,
		        levels, n[0][0], n[0][1], n[0][2], n[1][0], n[1][1], n[1][2], n[2][0], n[2][1]);
	}
	return (int)levels;
}
#endif
