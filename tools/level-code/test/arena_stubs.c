/* For check.sh with ARENA=1: what main.c gives the game with JAK_ARENA_HEAP. */
#include <malloc.h>
#include <stddef.h>
unsigned char* gk_ee_reserved;
void* gk_host_stack_alloc(size_t n) { return memalign(16, n); }
__attribute__((constructor)) static void reserve(void) { gk_ee_reserved = memalign(4096, 64u << 20); }
