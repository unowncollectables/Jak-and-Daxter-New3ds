#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define GK_EE_SIZE 0x20000u
extern uint8_t *gk_ee_base;
uint32_t gk_sym_value(const char *);
uint32_t gk_type_offset(const char *);

void gk_logf(const char *,...);
