/* The level files' own code (JAK_LEVEL_CODE).
 *
 * The PS2 game's DGO files hold one code object per source file: villagers,
 * enemies, platforms, water volumes. The loader places it on the level heap,
 * links it by name and runs its top level, which defines its types, methods,
 * states and particles. The port could only use what its slice was built
 * with, so those objects were skipped.
 *
 * sdmc:/jak3ds/LEVELS.GKM (tools/level-code/make-level-code.sh) holds the
 * same source files compiled for the 3DS. gk_level_code_link does for one of
 * them what the PS2 linker does: a place on the level heap, words filled in
 * by symbol and type name, its types made, its top level run. */
#ifndef GK_LEVEL_CODE_H
#define GK_LEVEL_CODE_H
/* The watches of runs 11 to 13 (engine symbols, placed code, reads landing on
 * it): off unless asked for, as they cost time every frame. */
#ifndef JAK_LEVEL_CODE_WATCH
#define JAK_LEVEL_CODE_WATCH 0
#endif
#include <stdint.h>

/* Links object `name` at *current (moved past it), below `ceiling`.
 * 1: linked and run. 0: the slice holds it, or LEVELS.GKM has no such
 * object. -1: it could not be linked (logged); nothing of it was run. */
int gk_level_code_link(const char* name, uint32_t* current, uint32_t ceiling);

/* gklite_dgo.c: the loader's own interning, so data and code name one
 * symbol and one type. 0 when there is no room left. */
uint32_t gk_dgo_symbol(const char* name);
uint32_t gk_dgo_type(const char* name);
/* gklite.c: gives a type object its parent, sizes and the parent's methods,
 * as the PS2 kernel's new_type does. */
void gk_type_define(uint32_t type_off, uint32_t parent_off, uint32_t size, uint32_t heap_base);
int gk_type_is_defined(uint32_t type_off);
/* gklite.c: logs an engine function symbol that something changed, and
 * between which two calls (run 10's New Game). Changes nothing. */
void gk_engine_symbols_watch(const char* when);
/* The placed files' code, kept as linked: the first word that changes is
 * logged (gk_engine_symbols_watch calls it), and so is a file read that lands
 * on it. Both only look. */
void gk_level_code_watch(const char* last, const char* when);
void gk_level_code_landing(uint32_t at, uint32_t bytes, const char* what);
/* gklite_dgo.c: the DGO whose objects are being linked, so that a level heap
 * that starts a new level gives its code room back. */
void gk_level_code_dgo(const char* dgo);
/* 1 if the engine's vector functions give the game's results; logs which. */
int gk_game_math(void);
#endif
