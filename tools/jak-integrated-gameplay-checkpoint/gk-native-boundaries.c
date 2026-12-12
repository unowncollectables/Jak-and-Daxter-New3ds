#include "gklite.h"
#include "gk-native-boundaries.h"
#include <math.h>
#include <string.h>
enum { LB_FLAGS=2, LB_TOP=4, LB_BOTTOM=8, LB_NEXT=16, LB_CMD=20, LB_POINT=60 };
static bool bounded(uint32_t o,size_t n) {
    return gk_ee_base&&(o&3u)==0&&o>=0x10000u&&n<=GK_EE_SIZE&&o<=GK_EE_SIZE-n;
}
static uint32_t cell(const char *name) {
    int i=gk_sym_index(name);
    if(i<0)return 0;
    uint32_t c=GK_SYMTAB_OFF+((uint32_t)i+GK_SYM_RESERVED)*GK_SYM_SLOT;
    return c<GK_SYMTAB_END?c:0;
}
static uint32_t get(uint32_t o) {
    uint32_t n;
    memcpy(&n,gk_ee_base+o,4);
    return n;
}
static void put(uint32_t o,uint32_t n) {memcpy(gk_ee_base+o,&n,4);}
static void number(uint32_t o,float n) {memcpy(gk_ee_base+o,&n,4);}
static const void *native(uint32_t o) {
    return (const void *)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base+o);
}
static bool symbol(uint32_t c) {
    return c>=GK_SYMTAB_OFF&&c<GK_SYMTAB_END&&!(c%GK_SYM_SLOT);
}
static bool argstring(uint32_t p,uint32_t strtype) {
    if(!bounded(p,4)||!strtype||get(p-4)!=strtype)return false;
    uint32_t n=get(p);
    return n&&n<=127&&bounded(p,5+n)&&gk_ee_base[p+4+n]==0;
}
static bool command(JAKBoundaryCommand c,uint32_t strtype) {
    if (c.opcode==0) return c.argument[0]==GK_SYMTAB_OFF&&c.argument[1]==GK_SYMTAB_OFF;
    if (c.opcode==2||c.opcode>6||!symbol(c.argument[1]))return false;
    return c.opcode==6?argstring(c.argument[0],strtype):symbol(c.argument[0]);
}
static bool row(const JAKBoundaryRecord *r,uint32_t strtype) {
    if(r->flags>3||r->point_count<((r->flags&1u)?3:2)||r->point_count>255||
       !isfinite(r->top)||!isfinite(r->bottom)||!r->points||
       !command(r->forward,strtype)||!command(r->backward,strtype)||
       (!r->forward.opcode&&!r->backward.opcode))return false;
    for(unsigned j=0;j<r->point_count;++j)
        if(!isfinite(r->points[j].x)||!isfinite(r->points[j].z))return false;
    return true;
}
static void set_command(uint32_t addr,JAKBoundaryCommand cmd) {
    put(addr,cmd.opcode); /* reserved high bytes are zero */
    put(addr+4,cmd.argument[0]);
    put(addr+8,cmd.argument[1]);
}
bool gk_install_native_boundaries(const JAKBoundaryRecord *rows,size_t n) {
    if(!gk_ee_base||!rows||!n||n>256)return false;
    uint32_t t=gk_type_offset("load-boundary"), sq=gk_type_offset("string"),
             tt=gk_type_offset("type"), list=cell("*load-boundary-list*"),
             global=cell("global"), ctor=gk_func_value("(method new load-boundary)");
    if(!bounded(t,sizeof(gk_type_obj))||!tt||get(t-4)!=tt||!symbol(list)||
       !symbol(global)||!ctor||get(t+16)!=ctor)return false;
    const uint32_t false_cell=GK_SYMTAB_OFF;
    uint32_t head=get(list);
    if(head!=false_cell)return false;
    for(size_t i=0;i<n;++i)if(!row(rows+i,sq))return false;

    /* Authoritative source order with a head-prepending native list. Fail
       closed rather than replacing the runtime list with an incomplete chain. */
    for(size_t i=n;i>0;--i) {
        const JAKBoundaryRecord *w=rows+i-1;
        uint32_t o=gk_call5(native(ctor),gk_ee_base,0,GK_SYMTAB_OFF,
                           global,t,w->point_count,false_cell,false_cell);
        if(!bounded(o,LB_POINT+16u*w->point_count)||get(o-4)!=t||
           (get(o)&0xffffu)!=w->point_count||get(o+LB_NEXT)!=false_cell)return false;
        gk_ee_base[o+LB_FLAGS]=w->flags;
        number(o+LB_TOP,w->top);
        number(o+LB_BOTTOM,w->bottom);
        set_command(o+LB_CMD,w->forward);
        set_command(o+LB_CMD+12,w->backward);
        for(unsigned j=0;j<w->point_count;++j) {
            number(o+LB_POINT+16u*j,w->points[j].x);
            number(o+LB_POINT+16u*j+8u,w->points[j].z);
        }
        put(o+LB_NEXT,head);
        head=o;
    }
    if(get(list)!=false_cell)return false;
    put(list,head);
    return true;
}
bool gk_native_boundaries_tick(uint32_t target_pp) {
    if(!bounded(target_pp,4))return false;
    uint32_t original=gk_func_value("render-boundaries"),
             list=cell("*load-boundary-list*"), target=cell("*target*");
    if(!original||!symbol(list)||!symbol(target)||get(target)!=target_pp||
       !bounded(get(list),LB_POINT+32u))return false;
    (void)gk_call1(native(original),gk_ee_base,target_pp,GK_SYMTAB_OFF,GK_SYMTAB_OFF);
    return true;
}
