"""Add an exact-build, read-only attack trace at ordinary input edges."""
from pathlib import Path
import re
import sys

src,symbols,out=(Path(x) for x in sys.argv[1:])
syms=symbols.read_text()
ee_symbol,=re.findall(r"^([0-9a-fA-F]+) [bBdD] gk_ee_base$",syms,re.M)
data=src.read_text()
marker="static int16_t input("
assert data.count(marker)==1
observer=r'''
static void qa_attack_witness(void *lib,unsigned frame,unsigned held_ticks) {
   void *sys=dlsym(lib,"_ZN4Core6System10s_instanceE");
   void *(*memory)(void*)=dlsym(lib,"_ZN4Core6System6MemoryEv");
   uint32_t (*rd)(void*,uint32_t)=dlsym(lib,"_ZN6Memory12MemorySystem6Read32Ej");
   if(!sys||!memory||!rd)return;
   void *m=memory(sys);
   const uint32_t ee=rd(m,0x@EE@u),padlist=rd(m,ee+0x1870u),p=rd(m,ee+0x2110u);
   if(padlist<0x10000u||padlist+8u>=0x04000000u||p<0x10000u||p+480u>=0x04000000u)return;
   const uint32_t pad=rd(m,ee+padlist+4u),root=rd(m,ee+p+108u);
   if(pad<0x10000u||pad+72u>=0x04000000u||root<0x10000u||root+876u>=0x04000000u)return;
   const uint32_t lv=rd(m,ee+p+472u);
   if(lv<0x10000u||lv+4u>=0x04000000u||rd(m,ee+lv)!=0x2af8u)return;
   const uint32_t status=rd(m,ee+p+32u),state=rd(m,ee+p+52u),next=rd(m,ee+p+72u);
   fprintf(stderr,"QA PUNCH EDGE frame=%u held-frame=%u mask=%x abs=%x previous=%x edge=%x previous-edge=%x state=%x next=%x status=%x motion=%x\n",
           frame,held_ticks,mask,rd(m,ee+pad+40u),rd(m,ee+pad+44u),rd(m,ee+pad+56u),
           rd(m,ee+pad+60u),state,next,status,rd(m,ee+root+268u));
}

'''.replace("@EE@", ee_symbol)
data=data.replace(marker,observer+marker)
run="for(unsigned i=0;i<ticks;i++,step++)((void(*)(void))retro_run)();"
assert data.count(run)==1
data=data.replace(run,"""for(unsigned i=0;i<ticks;i++,step++){
    ((void(*)(void))retro_run)();
    if((mask&2u)&&i<48u)qa_attack_witness(lib,step,i+1);
  }""")
out.write_text(data)
