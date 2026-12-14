#!/usr/bin/env python3
"""Exercise the patch itself without an ISO, emulator, or private build."""
import argparse
import os
from pathlib import Path
import re
import subprocess
import tempfile

HARNESS = r'''
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#define GK_SYMTAB_OFF 0x1000u
enum { WAIT_PARENT=0x200u, PICK_PARENT=0x250u, WAIT_CHILD=0x300u, PICK_CHILD=0x350u,
       WAIT_NAME=0x480u, PICK_NAME=0x488u, FUEL=0x500u, ECO=0x600u, STATE=0x700u, BUZZER=0x800u };
static unsigned char image[8192];
static unsigned char *gk_ee_base=image;
static struct mock_type { uint32_t methods[27]; } fuel_t, eco_t;
static uint32_t gk_type_offset(const char *name) {
    if (!strcmp(name,"fuel-cell")) return FUEL;
    if (!strcmp(name,"buzzer")) return BUZZER;
    if (!strcmp(name,"eco-collectable")) return ECO;
    return !strcmp(name,"state") ? STATE : 0;
}
static int type_is_a(uint32_t a,uint32_t b) { return (a==FUEL||a==BUZZER)&&b==ECO; }
static struct mock_type *type_obj(uint32_t code) { return (code==FUEL||code==BUZZER)?&fuel_t:&eco_t; }
static int gk_sym_index(const char *name) {
    if (!strcmp(name,"wait")) return 0;
    return !strcmp(name,"pickup") ? 1 : -1;
}
static uint32_t sym_cell_off(int idx) { return WAIT_NAME+8u*(unsigned)idx; }
static int source_actor_span(uint32_t p,size_t n) { return p>=4u&&p<=sizeof image&&n<=sizeof image-p; }
static uint32_t source_actor_word(uint32_t p) {
    uint32_t v=0;
    if(source_actor_span(p,sizeof v))memcpy(&v,image+p,sizeof v);
    return v;
}
static void word_set(uint32_t p,uint32_t v) { memcpy(image+p,&v,sizeof v); }
static int source_linked_state_handler(uint32_t h) {
    return h==GK_SYMTAB_OFF||(h>=0x1101u&&h<=0x1120u);
}
static const uint32_t parent_wait[6]={0x1000,0x1101,0x1102,0x1000,0x1103,0x1104};
static const uint32_t parent_pick[6]={0x1000,0x1105,0x1106,0x1000,0x1107,0x1108};
static const uint32_t child_wait[6]={0xe28c2001u,0x1109,0,0,0,0x110a};
static const uint32_t child_pick[6]={0xe28c2001u,0x110b,0x110c,0x110d,0x110e,0xe28c2001u};
static const uint32_t linked_wait[6]={0x1000,0x1109,0x1102,0x1000,0x1103,0x110a};
static const uint32_t linked_pick[6]={0x1000,0x110b,0x110c,0x110d,0x110e,0x1108};
static int accepted,rejected;
static void gk_logf(const char *f,...) {
    if (strstr(f,"linked after")) ++accepted;
    if (strstr(f,"failed validation")) ++rejected;
}
static void state_new(uint32_t at,uint32_t name,const uint32_t hooks[6]) {
    word_set(at-4,STATE);
    word_set(at,name);
    word_set(at+4,GK_SYMTAB_OFF);
    memcpy(image+at+8,hooks,6*sizeof(uint32_t));
}
static void setup(void) {
    memset(image,0,sizeof image);
    eco_t.methods[22]=WAIT_PARENT;eco_t.methods[23]=PICK_PARENT;
    fuel_t.methods[22]=WAIT_CHILD;fuel_t.methods[23]=PICK_CHILD;
    state_new(WAIT_PARENT,WAIT_NAME,parent_wait);
    state_new(PICK_PARENT,PICK_NAME,parent_pick);
    state_new(WAIT_CHILD,WAIT_NAME,child_wait);
    state_new(PICK_CHILD,PICK_NAME,child_pick);
    accepted=rejected=0;
}
'''

CASES = r'''
int main(void) {
    setup();
    source_link_fuel_cell_states();
    assert(accepted==1&&rejected==0);
    assert(!memcmp(image+WAIT_CHILD+8,linked_wait,sizeof linked_wait));
    assert(!memcmp(image+PICK_CHILD+8,linked_pick,sizeof linked_pick));
    assert(!memcmp(image+PICK_PARENT+8,parent_pick,sizeof parent_pick));
    assert(source_actor_word(PICK_CHILD+4)==GK_SYMTAB_OFF);
    source_link_fuel_cell_states();
    assert(accepted==2&&rejected==0);
    assert(!memcmp(image+PICK_CHILD+8,linked_pick,sizeof linked_pick));
    /* Bad inherited pickup exit must prevent even a safe wait partial write. */
    setup();
    word_set(PICK_PARENT+8,0xe28c2001u);
    source_link_fuel_cell_states();
    assert(accepted==0&&rejected==1);
    assert(!memcmp(image+WAIT_CHILD+8,child_wait,sizeof child_wait));
    assert(!memcmp(image+PICK_CHILD+8,child_pick,sizeof child_pick));
    setup();
    word_set(PICK_PARENT,WAIT_NAME);
    source_link_fuel_cell_states();
    assert(accepted==0&&rejected==1);
    assert(!memcmp(image+WAIT_CHILD+8,child_wait,sizeof child_wait));
    setup();
    word_set(PICK_CHILD+20,0x20000u);
    source_link_fuel_cell_states();
    assert(accepted==0&&rejected==1);
    assert(!memcmp(image+WAIT_CHILD+8,child_wait,sizeof child_wait));
    assert(source_actor_word(PICK_CHILD+20)==0x20000u);
    setup();
    word_set(PICK_CHILD+28,0x1110u);
    source_link_buzzer_states();
    assert(accepted==1&&rejected==0);
    const uint32_t buzzer_wait_linked[6]={0x1000,0x1109,0x1102,0x1000,0x1103,0x1104};
    const uint32_t buzzer_pick_linked[6]={0x1000,0x110b,0x1106,0x1000,0x110e,0x1110};
    assert(!memcmp(image+WAIT_CHILD+8,buzzer_wait_linked,sizeof buzzer_wait_linked));
    assert(!memcmp(image+PICK_CHILD+8,buzzer_pick_linked,sizeof buzzer_pick_linked));
    setup(); /* unverified authored event may never enter the table */
    source_link_buzzer_states();
    assert(accepted==0&&rejected==1);
    assert(!memcmp(image+WAIT_CHILD+8,child_wait,sizeof child_wait));
}
'''

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('gklite',type=Path,help='gklite.c with the patch applied')
    args=parser.parse_args()
    source=args.gklite.read_text()
    fns=[]
    for name in ('collectable_state_pair','fuel_cell_states','buzzer_states'):
        fn=re.search(r'^static void source_link_'+name+r'\([^)]*\)\n\{.*?^\}',source,re.M|re.S)
        if fn is None:
            parser.error('missing authored state linker '+name)
        fns.append(fn[0])

    with tempfile.TemporaryDirectory() as d:
        unit=Path(d)/'states.c'
        binary=Path(d)/'states'
        unit.write_text(HARNESS+'\n'.join(fns)+'\n'+CASES)
        subprocess.run([os.getenv('CC','cc'),'-std=c11','-Wall','-Wextra','-Werror',str(unit),'-o',str(binary)],check=True)
        subprocess.run([str(binary)],check=True)
    print('PASS: exact GOAL inheritance, authored overrides, idempotence, and atomic rejection of invalid states or callbacks.')

if __name__=='__main__':
    main()
