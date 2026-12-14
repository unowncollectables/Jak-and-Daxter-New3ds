#include "gklite.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
bool gk_install_standard_ground_material(void);
static unsigned char mem[GK_EE_SIZE];
unsigned char *gk_ee_base=mem;
enum { ROCK=0x208004, SURFACE=0x103204 };
static uint32_t rock=ROCK,alias;
static bool exists=true;
int gk_sym_index(const char* s){return exists&&!strcmp(s,"*standard-ground-surface*")?3:-1;}
uint32_t gk_sym_value(const char *s){return !strcmp(s,"*standard-ground-surface*")?alias:rock;}
uint32_t gk_type_offset(const char *s){return !strcmp(s,"surface")?SURFACE:0;}
void gk_set_sym_value(const char *s,uint32_t v){assert(!strcmp(s,"*standard-ground-surface*"));alias=v;}
void gk_logf(const char *s,...){(void)s;}
static void wr(uint32_t p,uint32_t x){memcpy(mem+p,&x,4);}
int main(void)
{
    assert(!gk_install_standard_ground_material()&&alias==0);
    wr(ROCK-4,SURFACE);wr(ROCK+24,0x40000000u);
    assert(!gk_install_standard_ground_material()&&alias==0);
    wr(ROCK+24,0x3f800000u);
    exists=false;assert(!gk_install_standard_ground_material()&&alias==0);
    exists=true;alias=0x1170;assert(!gk_install_standard_ground_material()&&alias==0x1170);
    alias=0;rock=0;assert(!gk_install_standard_ground_material()&&alias==0);
    rock=ROCK;assert(gk_install_standard_ground_material()&&alias==ROCK);
    assert(!gk_install_standard_ground_material()&&alias==ROCK);
    puts("Original ground alias: rejected unavailable, incorrect-type and nonunit candidates; kept existing bindings");
}
