/* Asset-free mocked GOAL runtime with private synthetic, CRC-checked banks. */
#include "gklite.h"
#include "gk-native-card-reader.h"
#include <assert.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#ifndef JAK_CARD_READ_ROOT
#error JAK_CARD_READ_ROOT required for a disposable synthetic fixture
#endif
static uint8_t mem[GK_EE_SIZE], bank[0x10800];
unsigned char *gk_ee_base=mem;
enum {PROGRESS=0x104000, HANDLE=0x205004, PROC=0x206004, INFO=0x207004, OUT=0x210004,SAVE_TYPE=0x124000};
static uint32_t mapper[5];
static void wr(uint8_t*p,uint32_t x){for(unsigned j=0;j<4;++j)p[j]=x>>(8*j);}
static uint32_t rd(const uint8_t*p){return p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static int fn(const char*s) {
    static const char* names[]={"mc-get-slot-info","mc-load","mc-check-result","mc-run","mc-save"};
    for(int i=0;i<5;++i)if(!strcmp(names[i],s))return i;
    return -1;
}
uint32_t gk_type_offset(const char*s){return !strcmp(s,"progress")?PROGRESS:(!strcmp(s,"game-save")?SAVE_TYPE:0);}
int gk_sym_index(const char*s){return fn(s);}
uint32_t gk_func_value(const char*s){(void)s;return 0;}
uint32_t gk_sym_value(const char*s){return !strcmp(s,"*progress-process*")?HANDLE:GK_SYMTAB_OFF;}
void gk_set_sym_value(const char*s,uint32_t n){int i=fn(s);assert(i>=0);mapper[i]=n;}
void gk_logf(const char* format,...){(void)format;}
static void mkdir_fixture(void) {
    // Caller provisions JAK_CARD_READ_ROOT in a temporary workspace.
    memset(bank,0,sizeof(bank));
    wr(bank+8,0x12345678u);
    wr(bank+12,2);
    wr(bank+0x404,1); /* stock payload version */
    for(unsigned b=0;b<2;++b) {
        wr(bank,b?19:7);
        bank[0x420]=(uint8_t)(b?0x52:0x21);
        uint32_t ch=0;
        for(unsigned at=0x400;at<0x10400;at+=4)
            ch=(ch<<1)^((ch>>31)?UINT32_MAX:0u)^rd(bank+at)^0x12345678u;
        wr(bank+4,ch^0xedd1e666u);
        memcpy(bank+0x10400,bank,0x400);
        if(b)bank[0x424]^=0x20; /* newer bank must not beat valid older one */
        char path[192];
        int n=snprintf(path,sizeof(path),JAK_CARD_READ_ROOT "/slot1.%c",'a'+b);
        assert(n>0&&(size_t)n<sizeof(path));
        FILE*f=fopen(path,"wb");assert(f);
        assert(fwrite(bank,1,sizeof(bank),f)==sizeof(bank)&&fclose(f)==0);
    }
}
static void check_file(const char *name, unsigned generation, unsigned flag) {
    char path[192];
    const int n=snprintf(path,sizeof(path),JAK_CARD_READ_ROOT "/%s",name);
    assert(n>0&&(size_t)n<sizeof(path));
    FILE *f=fopen(path,"rb");
    assert(f);
    assert(fread(bank,1,sizeof(bank),f)==sizeof(bank)&&fgetc(f)==EOF&&fclose(f)==0);
    assert(rd(bank)==generation&&bank[0x420]==flag&&!memcmp(bank,bank+0x10400,0x400));
}
int main(void) {
    assert((uintptr_t)mem<=UINT32_MAX);
    mkdir_fixture();
    wr(mem+HANDLE,PROC);wr(mem+PROC-4,PROGRESS);
    wr(mem+PROC+124,27);
    assert(!gk_install_native_card_reader()&&!mapper[1]);
    wr(mem+PROC+124,16);
    assert(gk_install_native_card_reader()&&mapper[1]);
    uint32_t (*info)(uint32_t,uint32_t)=(void *)(uintptr_t)((uint32_t)(uintptr_t)mem+mapper[0]);
    uint32_t (*load)(uint32_t,uint32_t,uint32_t)=(void *)(uintptr_t)((uint32_t)(uintptr_t)mem+mapper[1]);
    uint32_t (*check)(void)=(void *)(uintptr_t)((uint32_t)(uintptr_t)mem+mapper[2]);
    (void)info(0,INFO);
    assert(rd(mem+INFO)==1&&rd(mem+INFO+8)==1&&rd(mem+INFO+28)==1&&rd(mem+INFO+32)==2);
    assert(rd(mem+INFO+28+68)==0);
    assert(load(1,0,OUT)==1&&check()==1&&rd(mem+OUT+4)==1&&mem[OUT+32]==0x21);
    assert(load(1,1,OUT)==1&&check()==13&&mem[OUT+32]==0x21);
    assert(load(2,0,OUT)==1&&check()==2&&mem[OUT+32]==0x21);
    assert(load(1,0,0xfffffff0)==1&&check()==8&&mem[OUT+32]==0x21);
    uint32_t (*save)(uint32_t,uint32_t,uint32_t,uint32_t)=(void *)(uintptr_t)((uint32_t)(uintptr_t)mem+mapper[4]);
    wr(mem+OUT,SAVE_TYPE);wr(mem+OUT+4,1);wr(mem+OUT+16,6);mem[OUT+32]=0x73;
    assert(save(2,0,OUT,OUT+16)==1&&check()==2);
    assert(save(1,0,OUT,OUT+20)==1&&check()==8);
    wr(mem+OUT+4,0);
    assert(save(1,0,OUT,OUT+16)==1&&check()==15);
    wr(mem+OUT+4,1);
    assert(save(1,0,OUT,OUT+16)==1&&check()==1);
    check_file("slot1.a",7,0x21);
    check_file("slot1.b",8,0x73);
    assert(rd(bank+0x3fc)==8&&rd(bank+12)==6);
    mem[OUT+32]=0x81;
    assert(save(1,0,OUT,OUT+16)==1&&check()==1);
    check_file("slot1.a",9,0x81);
    check_file("slot1.b",8,0x73);
    assert(save(1,3,OUT,OUT+16)==1&&check()==1);
    check_file("slot4.a",1,0x81);
    char path[192];
    int n=snprintf(path,sizeof(path),JAK_CARD_READ_ROOT "/slot4.b");
    assert(n>0&&(size_t)n<sizeof(path)&&mkdir(path,0777)==0);
    assert(save(1,3,OUT,OUT+16)==1&&check()==4);
    check_file("slot4.a",1,0x81);
    assert(rmdir(path)==0);
    n=snprintf(path,sizeof(path),JAK_CARD_READ_ROOT "/slot4.b.pending0");
    assert(n>0&&(size_t)n<sizeof(path));
    assert(access(path,F_OK)!=0);
    wr(mem+PROC+124,0x12);
    assert(gk_install_native_card_reader());
    (void)info(0,INFO);
    memset(mem+OUT,0,0x10000);
    assert(load(1,0,OUT)==1&&check()==1&&mem[OUT+32]==0x81);
    assert(load(1,3,OUT)==1&&check()==1&&mem[OUT+32]==0x81);
    puts("native card: alternating banks, old-bank survival, corruption fallback, verified preview, cold reload and failure cleanup passed");
}
