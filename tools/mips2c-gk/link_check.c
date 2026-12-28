/* Link check for libmips2c_gk.a (check.sh): stands in for the port's own
 * symbols so the linker reports anything else the library needs. */
#include <stdint.h>
#include <stddef.h>
uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }
uint32_t gk_kmalloc_common(uint32_t bytes) { (void)bytes; return 0; }
uint32_t gk_m2c_symbol_cell(const char* name) { (void)name; return 0; }
uint32_t gk_m2c_stack_room(void) { return 0xFFFFFFFFu; }
int gk_m2c_init(void);
void gk_shadow_vu1_mscal(void* vu_mem, uint32_t imm);
int gk_ocean_tex_mscal(void* vu_mem, uint32_t prog, uint32_t top);
uint32_t gk_ocean_tex_strip_gif(uint32_t strip, uint32_t (*out)[4]);
int gk_ocean_mid_mscal(void* vu_mem, uint32_t prog, uint32_t top);
int gk_ocean_near_mscal(void* vu_mem, uint32_t prog, uint32_t top);
void gs_gif_kick(const uint32_t (*qw)[4], uint32_t n) { (void)qw; (void)n; }
static uint32_t vu[1024][4] __attribute__((aligned(16)));
static uint32_t pkt[199][4];
int main(void) {
  gk_shadow_vu1_mscal(vu, 10);
  (void)gk_ocean_tex_mscal(vu, 0, 0);
  (void)gk_ocean_tex_strip_gif(0, pkt);
  (void)gk_ocean_mid_mscal(vu, 0, 0);
  (void)gk_ocean_near_mscal(vu, 0, 0);
  return gk_m2c_init();
}
