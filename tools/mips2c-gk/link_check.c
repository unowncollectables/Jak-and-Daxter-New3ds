/* Link check for libmips2c_gk.a (check.sh): stands in for the port's own
 * symbols so the linker reports anything else the library needs. */
#include <stdint.h>
#include <stddef.h>
uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }
uint32_t gk_kmalloc_common(uint32_t bytes) { (void)bytes; return 0; }
uint32_t gk_m2c_symbol_cell(const char* name) { (void)name; return 0; }
int gk_m2c_init(void);
void gk_shadow_vu1_mscal(void* vu_mem, uint32_t imm);
static uint32_t vu[1024][4] __attribute__((aligned(16)));
int main(void) { gk_shadow_vu1_mscal(vu, 10); return gk_m2c_init(); }
