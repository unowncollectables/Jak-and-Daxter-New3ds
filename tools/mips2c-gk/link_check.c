/* Link check for libmips2c_gk.a (check.sh): stands in for the port's own
 * symbols so the linker reports anything else the library needs. */
#include <stdint.h>
#include <stddef.h>
uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }
uint32_t gk_kmalloc_common(uint32_t bytes) { (void)bytes; return 0; }
uint32_t gk_m2c_symbol_cell(const char* name) { (void)name; return 0; }
int gk_m2c_init(void);
int main(void) { return gk_m2c_init(); }
