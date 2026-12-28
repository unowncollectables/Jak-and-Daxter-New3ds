/* The port's gk_install_standard_ground_material: both of the game's names for
 * the Stone surface are restored, only from 0 and only to a real surface. */
#include "gklite.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
bool gk_install_standard_ground_material(void);
static unsigned char mem[GK_EE_SIZE];
unsigned char *gk_ee_base = mem;
enum { STONE = 0x208004, SURFACE = 0x103204, OTHER = 0x1170 };
static uint32_t stone, alias[2];
static bool known = true;
static int which(const char *s) { return !strcmp(s, "*standard-ground-surface*") ? 0 : !strcmp(s, "*swim-surface*") ? 1 : -1; }
int gk_sym_index(const char *s) { return known ? which(s) : -1; }
uint32_t gk_sym_value(const char *s) { return which(s) >= 0 ? alias[which(s)] : !strcmp(s, "*stone-surface*") ? stone : 0u; }
uint32_t gk_type_offset(const char *s) { return !strcmp(s, "surface") ? SURFACE : 0; }
void gk_set_sym_value(const char *s, uint32_t v) { assert(which(s) >= 0); alias[which(s)] = v; }
void gk_logf(const char *s, ...) { (void)s; }
static void wr(uint32_t p, uint32_t x) { memcpy(mem + p, &x, 4); }
int main(void)
{
    assert(!gk_install_standard_ground_material() && !alias[0] && !alias[1]); /* no Stone yet */
    stone = STONE;
    assert(!gk_install_standard_ground_material() && !alias[0] && !alias[1]); /* not a surface */
    wr(STONE - 4, SURFACE); wr(STONE + 24, 0x40000000u);
    assert(!gk_install_standard_ground_material() && !alias[0] && !alias[1]); /* not the Stone one */
    wr(STONE + 24, 0x3f800000u);
    known = false; assert(!gk_install_standard_ground_material() && !alias[0] && !alias[1]);
    known = true; alias[0] = OTHER;
    assert(gk_install_standard_ground_material() && alias[0] == OTHER && alias[1] == STONE); /* a set name is kept */
    alias[0] = alias[1] = 0;
    assert(gk_install_standard_ground_material() && alias[0] == STONE && alias[1] == STONE);
    assert(!gk_install_standard_ground_material());
    puts("ground and swim surface: both names get the Stone surface: ALL PASS");
}
