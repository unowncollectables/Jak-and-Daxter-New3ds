/* Private f120 diagnostic. Nothing is written before the whole recorded list passes. */
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
typedef struct { uint32_t a,b; } ScStamp;
/* Fast fixture and command fingerprints only. SHA-256 pins the reference inputs offline. */
static inline ScStamp sc_stamp(const unsigned char *p,unsigned n){
    uint32_t a=2166136261u,b=0x6a09e667u;
    for(unsigned i=0;i<n;i++){
        a=(a^p[i])*16777619u;
        b=(b<<5)|(b>>27); b=(b+p[i])*0x9e3779b1u;
    }
    return (ScStamp){a,b};
}
static inline unsigned sc_select(bool l,bool r){return l==r?0:l?1:2;}
enum { SC_WORDS=0x100000, SC_LIMIT=0xc0000, SC_HEADER=0x802f0065u };
/* These arrays exist only in the temporary private build. */
#include "sc_reference.h"
static bool sc_identity(unsigned file,const void *view,const void *proj,const void *mask,
                        const void *all,const void *ranges,unsigned n){
    return file==1 && n==512 && !memcmp(proj,sc_camera,64) &&
        !memcmp(view,sc_camera+16,64) && !memcmp(mask,sc_mask,456) &&
        !memcmp(all,sc_all,456) && !memcmp(ranges,sc_stock,sizeof sc_stock);
}
static bool sc_bank(unsigned slot,const unsigned char *data,unsigned bytes){
    if(slot||bytes!=0x10800u)return false;
    ScStamp h=sc_stamp(data,bytes);
    return h.a==SC_BANK_A && h.b==SC_BANK_B;
}
/* Hardware packets start with parameter 0, header, extra parameters and even
   word alignment. Track each observed DrawElements interval, not just totals. */
static unsigned sc_commit(uint32_t *buf,unsigned *used,unsigned capacity,unsigned splits,
                          unsigned mode,const uint32_t *at,uint32_t out[8]){
    const unsigned n=*used;
    if(!buf||capacity!=SC_WORDS||splits||n>=SC_LIMIT||n<4||(n&1u)||mode<1||mode>2)return 1;
    unsigned pos=n,draws=0,index=0,vertices=0;
    bool tracking=false;
    for(unsigned i=0;i<n;){
        uint32_t h=buf[i+1];
        unsigned reg=h&1023u,extra=(h>>20)&2047u,len=2u+extra+(extra&1u);
        if((h&0xfc00u)||extra>255u||len>n-i)return 2;
        unsigned end=reg+((h>>31)?extra:0);
        if(end>1023|| (reg<=0x10&&end>=0x10))return 3;
        if(reg<=0x67&&end>=0x65){
            if(h!=SC_HEADER||pos!=n||draws||buf[i])return 4;
            pos=i;
        }
        if(draws && ((reg<=0x68&&end>=0x68)||(reg<=0x11e&&end>=0x11c)))return 5;
        if(!tracking && index<512 && at[index]<i)return 6;
        if(index<512 && at[index]==i){
            if((index&&at[index]<=at[index-1]) || (index<511 && at[index+1]<=i))return 6;
            vertices=0;
            tracking=true;
        }
        if(reg<=0x228&&end>=0x228){
            if(h!=0xf0228u)return 7;
            vertices=buf[i];
        }
        if(reg<=0x22f&&end>=0x22e){
            if(pos==n||buf[i]!=1u||(h!=0xf022fu&&h!=0xf022eu))return 8;
            if(tracking){
                if(h!=0xf022fu||vertices!=sc_stock[index][3]||
                   (index<511 && at[index+1]<=i))return 9;
                index++;tracking=false;
            }
            draws++;
        }
        i+=len;
    }
    if(index!=512 || pos==n)return 10;
    ScStamp h=sc_stamp((const unsigned char*)buf,n*4u);
    const uint32_t lo=mode==1?0u:((192u<<16)|112u);
    const uint32_t hi=mode==1?((399u<<16)|239u):((207u<<16)|127u);
    /* Restore original disabled packet, including its two ignored operands.
       Citro3D context stays disabled. Four words preserve split alignment. */
    memcpy(buf+n,buf+pos,16);
    buf[pos]=3;buf[pos+2]=lo;buf[pos+3]=hi;
    *used=n+4;
    const uint32_t record[8]={mode,pos,n,draws,h.a,h.b,lo,hi};
    memcpy(out,record,sizeof record);
    return 0;
}

