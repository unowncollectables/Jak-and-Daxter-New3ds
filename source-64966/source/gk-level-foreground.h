/* The foreground's draw lists, as real-main-draw-hook (drawable.gc) runs
 * them (JAK_MERC). */
#ifndef GK_LEVEL_FOREGROUND_H
#define GK_LEVEL_FOREGROUND_H
#include <stdint.h>

/* One pass for `frame` (a display-frame): every active level's list, then the
 * list of what belongs to no level. Each visible process-drawable's draw-bones
 * puts its pc-merc-draw-request into the frame's DMA. Returns how many lists
 * of levels were run, or -1 when the game's code or data for it is missing
 * (logged once); nothing is run then. */
int gk_level_foreground(uint32_t process, uint32_t symtab, uint32_t frame);
#endif
