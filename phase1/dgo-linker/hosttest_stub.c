#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "gklite.h"
#include "stub_names.h"
unsigned char* gk_ee_base;
void gk_logf(const char* fmt, ...) { char b[512]; va_list ap; va_start(ap, fmt); vsnprintf(b, sizeof b, fmt, ap); va_end(ap); fputs(b, stdout); if (b[strlen(b)-1] != '\n') putchar('\n'); }
int gk_sym_index(const char* n) { for (unsigned i = 0; i < sizeof(stub_syms)/sizeof(*stub_syms); i++) if (!strcmp(stub_syms[i], n)) return (int)i; return -1; }
uint32_t gk_type_offset(const char* n) { for (unsigned i = 0; i < sizeof(stub_types)/sizeof(*stub_types); i++) if (!strcmp(stub_types[i], n)) return GK_TYPE_OFF + i * GK_TYPE_OBJSZ; return 0; }
void gk_set_sym_value(const char* n, uint32_t v) { int i = gk_sym_index(n); if (i >= 0) *(uint32_t*)(gk_ee_base + GK_SYMTAB_OFF + (GK_SYM_RESERVED + i) * GK_SYM_SLOT) = v; }
#include "gklite_dgo.h"
int main(int argc, char** argv) {
    gk_ee_base = calloc(1, GK_EE_SIZE);
    /* mirror gk_init's fixed cells */
    *(uint32_t*)(gk_ee_base + GK_SYMTAB_OFF) = GK_SYMTAB_OFF;
    *(uint32_t*)(gk_ee_base + GK_SYMTAB_OFF + GK_SYM_SLOT) = GK_SYMTAB_OFF + GK_SYM_SLOT;
    gk_dgo_heap heap = { GK_DGO_LEVEL_OFF, GK_DGO_LEVEL_OFF, GK_DGO_LEVEL_OFF + GK_DGO_LEVEL_SIZE, GK_DGO_LEVEL_OFF + GK_DGO_LEVEL_SIZE };
    gk_dgo_result res;
    int rc = gk_dgo_load_file(argv[1], &heap, 0, &res);
    printf("HOSTTEST rc=%d objs=%u linked=%u partial=%u code=%u bytes=%u fixups=%u sym=%u typ=%u miss=%u intern_sym=%u intern_typ=%u heap_cur=0x%x\n",
           rc, res.objs, res.linked, res.partial, res.code_objs, res.bytes, res.ptr_fixups, res.sym_links, res.type_links, res.sym_miss, res.interned_syms, res.interned_types, heap.current);
    return 0;
}
