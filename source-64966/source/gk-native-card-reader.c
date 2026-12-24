/* Game-native dual banks: a successful write never replaces the newest valid bank. */
#include "gk-native-card-reader.h"
#include "gklite.h"
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

#ifndef JAK_CARD_READ_ROOT
#define JAK_CARD_READ_ROOT "sdmc:/jak3ds/saves3ds"
#endif

enum { BANK=0x10800, HEADER=0x400, PAYLOAD=0x10000, FOOT=0x10400,
       BLIND=64, SLOTS=4, INFO_PREFIX=28, INFO_SLOT=68, INFO_SIZE=300,
       OK=1, BAD_HANDLE=2, INTERNAL_ERROR=4, READ_ERROR=6, NO_MEMORY=8,
       NO_SAVE=13, NO_SPACE=14, BAD_VERSION=15 };
struct card_metadata {
    uint32_t generation;
    uint8_t blind[BLIND];
    unsigned char bank;
};
static struct card_metadata table[SLOTS];
static unsigned done_scan;
static unsigned last_result=OK;
static uint8_t stage[BANK];
static uint8_t compare_chunk[1024];
static uint32_t le32(const uint8_t*p) {
    return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;
}
static void put32(uint8_t*p,uint32_t x) {
    for(unsigned i=0;i<4;++i)p[i]=(uint8_t)(x>>(8u*i));
}
static uint32_t checksum(const uint8_t*p) {
    uint32_t x=0;
    for(unsigned at=0;at<PAYLOAD;at+=4) {
        const uint32_t t=0u-(x>>31);
        x=(x<<1)^t^le32(p+at)^0x12345678u;
    }
    return x^0xedd1e666u;
}
static bool bank_path(char *path,size_t capacity,unsigned which,unsigned bank) {
    if(which>=SLOTS||bank>=2)return false;
    const int n=snprintf(path,capacity,JAK_CARD_READ_ROOT "/slot%u.%c",which+1,'a'+bank);
    return n>0&&(size_t)n<capacity;
}
static bool read_bank(unsigned which,unsigned bank,struct card_metadata *out) {
    char path[128];
    if(!bank_path(path,sizeof(path),which,bank))return false;
    FILE*f=fopen(path,"rb");
    if(!f)return false;
    size_t got=fread(stage,1,sizeof(stage),f);
    bool same=got==sizeof(stage)&&fgetc(f)==EOF&&!ferror(f);
    fclose(f);
    if(!same||memcmp(stage,stage+FOOT,HEADER)||le32(stage+8)!=0x12345678u||
       !le32(stage)||le32(stage+HEADER+4)!=1u||le32(stage+4)!=checksum(stage+HEADER))
        return false;
    out->generation=le32(stage);
    out->bank=(unsigned char)bank;
    memcpy(out->blind,stage+12,BLIND);
    return true;
}
static void scan(void) {
    memset(table,0,sizeof(table));
    for(unsigned i=0;i<SLOTS;++i)for(unsigned j=0;j<2;++j){
        struct card_metadata d;
        if(read_bank(i,j,&d)&&d.generation>table[i].generation)table[i]=d;
    }
    done_scan=1;
}
static bool ee_range(uint32_t p,unsigned n) {
    return p>=0x10000u && !(p&3u) && p<=GK_EE_SIZE-n;
}
static uint8_t* info_pointer(uint32_t offset) {
    if(ee_range(offset,INFO_SIZE))return gk_ee_base+offset;
#if defined(__arm__)
    /* Original GOAL also asks for slot info into its current stack frame. */
    uintptr_t sp;
    __asm__ volatile("mov %0, sp" : "=r"(sp));
    const uintptr_t p=(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base+offset);
    if(p>=sp&&p-sp<=0x10000u-INFO_SIZE&&!(p&3u))return (uint8_t*)p;
#endif
    return NULL;
}
static uint32_t get_info(uint32_t slot,uint32_t pointer) {
    uint8_t *p=info_pointer(pointer);
    if(!p)return GK_SYMTAB_OFF;
    memset(p,0,INFO_SIZE);
    put32(p+4,1);
    if(slot!=0)return GK_SYMTAB_OFF;
    if(!done_scan)scan();
    put32(p,1);put32(p+8,1);put32(p+12,1);
    uint32_t last=0,latest=0;
    for(unsigned i=0;i<SLOTS;++i)if(table[i].generation){
        uint8_t *out=p+INFO_PREFIX+INFO_SLOT*i;
        put32(out,1);
        memcpy(out+4,table[i].blind,BLIND);
        if(table[i].generation>latest){latest=table[i].generation;last=i;}
    }
    put32(p+16,last);put32(p+20,2);put32(p+24,8000);
    return GK_SYMTAB_OFF;
}
static uint32_t card_load(uint32_t handle,uint32_t which,uint32_t dest) {
    /* The kernel takes a handle returned by get_info, not its slot index. */
    if(handle!=1){last_result=BAD_HANDLE;return OK;}
    if(!ee_range(dest,PAYLOAD)){last_result=NO_MEMORY;return OK;}
    if(which>=SLOTS){last_result=NO_SAVE;return OK;}
    if(!done_scan)scan();
    const struct card_metadata old=table[which];
    if(!old.generation){last_result=NO_SAVE;return OK;}
    struct card_metadata now;
    if(!read_bank(which,old.bank,&now)&&!read_bank(which,old.bank^1u,&now)){
        last_result=READ_ERROR;return OK;
    }
    memcpy(gk_ee_base+dest,stage+HEADER,PAYLOAD);
    table[which]=now;
    last_result=OK;
    gk_logf("SOURCE native bank copied slot=%lu generation=%lu\n",
            (unsigned long)which+1,(unsigned long)now.generation);
    return OK;
}
/* Validate bytes before moving the bank into the slot. On FAT, replacing
 * an existing inactive bank may require deleting that inactive bank first. */
static bool staged_file_matches(const char *path) {
    FILE *f=fopen(path,"rb");
    if(!f)return false;
    bool equal=true;
    for(size_t i=0;i<BANK&&equal;i+=sizeof(compare_chunk)) {
        const size_t remaining=BANK-i;
        const size_t n=remaining<sizeof(compare_chunk)?remaining:sizeof(compare_chunk);
        equal=fread(compare_chunk,1,n,f)==n&&!memcmp(compare_chunk,stage+i,n);
    }
    equal=equal&&fgetc(f)==EOF&&!ferror(f);
    if(fclose(f))return false;
    return equal;
}
static unsigned store_inactive_bank(const char *path,bool spare_replaceable) {
    char temporary[148];
    int fd=-1;
    for(unsigned i=0;i<16&&fd<0;++i) {
        const int n=snprintf(temporary,sizeof(temporary),"%s.pending%u",path,i);
        if(n<=0||(size_t)n>=sizeof(temporary))return INTERNAL_ERROR;
        fd=open(temporary,O_WRONLY|O_CREAT|O_EXCL,0600);
        if(fd<0&&errno!=EEXIST)return errno==ENOSPC?NO_SPACE:INTERNAL_ERROR;
    }
    if(fd<0)return INTERNAL_ERROR;
    FILE *f=fdopen(fd,"wb");
    if(!f) {close(fd);unlink(temporary);return INTERNAL_ERROR;}
    bool ready=fwrite(stage,1,BANK,f)==BANK&&fflush(f)==0;
    int failure=ready?0:errno;
    if(fclose(f)!=0){ready=false;if(!failure)failure=errno;}
    if(ready&&!staged_file_matches(temporary))ready=false;
    if(ready&&rename(temporary,path)==0)return OK;
    if(ready) {
        failure=errno;
        if(failure==EEXIST&&spare_replaceable) {
            struct stat info;
            if(!stat(path,&info)&&S_ISREG(info.st_mode)&&!unlink(path)) {
                if(!rename(temporary,path))return OK;
                failure=errno;
            }
        }
    }
    unlink(temporary);
    return failure==ENOSPC?NO_SPACE:INTERNAL_ERROR;
}
static uint32_t card_save(uint32_t handle,uint32_t which,uint32_t payload,uint32_t preview) {
    if(handle!=1){last_result=BAD_HANDLE;return OK;}
    if(which>=SLOTS){last_result=NO_SAVE;return OK;}
    if(!ee_range(payload,PAYLOAD)||!ee_range(preview,BLIND)||preview!=payload+16u){
        last_result=NO_MEMORY;return OK;
    }
    const uint8_t *src=gk_ee_base+payload;
    const uint32_t save_type=gk_type_offset("game-save");
    if(le32(src+4)!=1u||!save_type||le32(src)!=save_type){
        last_result=BAD_VERSION;return OK;
    }
    /* Re-read both banks before choosing a target. Never overwrite an
     * unrecognized existing file when no valid copy has been identified. */
    struct card_metadata current={0}, other={0};
    for(unsigned bank=0;bank<2;++bank)
        if(read_bank(which,bank,&other)&&other.generation>current.generation)current=other;
    if(current.generation==UINT32_MAX){last_result=INTERNAL_ERROR;return OK;}
    const uint32_t generation=current.generation+1;
    unsigned dest=current.generation?(current.bank^1u):0u;
    char path[128];
    if(!bank_path(path,sizeof(path),which,dest)){
        last_result=INTERNAL_ERROR;return OK;
    }
    if(!current.generation) {
        struct stat info;
        if(!stat(path,&info)) {
            dest=1;
            if(!bank_path(path,sizeof(path),which,dest)||!stat(path,&info)){
                last_result=INTERNAL_ERROR;return OK;
            }
        }
        if(errno!=ENOENT){last_result=INTERNAL_ERROR;return OK;}
    }
    if(mkdir(JAK_CARD_READ_ROOT,0755)!=0&&errno!=EEXIST){
        last_result=errno==ENOSPC?NO_SPACE:INTERNAL_ERROR;return OK;
    }
    memset(stage,0,HEADER);
    memcpy(stage+HEADER,src,PAYLOAD);
    put32(stage,generation);
    put32(stage+4,checksum(stage+HEADER));
    put32(stage+8,0x12345678u);
    memcpy(stage+12,gk_ee_base+preview,BLIND);
    put32(stage+HEADER-4,generation);
    memcpy(stage+FOOT,stage,HEADER);
    last_result=store_inactive_bank(path,current.generation!=0);
    if(last_result==OK){
        table[which].generation=generation;
        table[which].bank=(unsigned char)dest;
        memcpy(table[which].blind,stage+12,BLIND);
        gk_logf("SOURCE native bank saved slot=%lu bank=%c generation=%lu\n",
                (unsigned long)which+1,'a'+dest,(unsigned long)generation);
    } else {
        gk_logf("SOURCE native bank save failed slot=%lu code=%u\n",
                (unsigned long)which+1,last_result);
    }
    return OK;
}
static uint32_t check(void){return last_result;}
static uint32_t run(void){return GK_SYMTAB_OFF;}
bool gk_install_native_card_reader(void) {
    static const char *names[]={"mc-get-slot-info","mc-load","mc-check-result","mc-run","mc-save"};
    const void *f[]={(const void*)get_info,(const void*)card_load,(const void*)check,(const void*)run,(const void*)card_save};
    if(!gk_ee_base)return false;
    uint32_t h=gk_sym_value("*progress-process*");
    if(!ee_range(h,4))return false;
    uint32_t p=le32(gk_ee_base+h);
    uint32_t progress=gk_type_offset("progress");
    if(!ee_range(p,128)||!progress||le32(gk_ee_base+p-4)!=progress)return false;
    /* The Load Game, Save Game or New Game file screen, not the boot UI. */
    const uint32_t screen=le32(gk_ee_base+p+124);
    if(screen!=0x10&&screen!=0x11&&screen!=0x12&&screen!=0x0d)return false;
    for(unsigned i=0;i<sizeof(names)/sizeof(names[0]);++i)if(gk_sym_index(names[i])<0||gk_func_value(names[i]))return false;
    done_scan=0;
    last_result=OK;
    for(unsigned i=0;i<sizeof(names)/sizeof(names[0]);++i)
        gk_set_sym_value(names[i],(uint32_t)((uintptr_t)f[i]-(uintptr_t)gk_ee_base));
    return true;
}
