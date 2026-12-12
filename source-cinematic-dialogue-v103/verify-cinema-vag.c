#include "gk-cinema-vag.h"
#include <assert.h>
#include <stdio.h>
int main(int argc,char **argv) {
    if(argc==1) {
        uint8_t hdr[48]={0},block[16]={0};int16_t pcm[28]={0};
        uint32_t bytes, rate;
        memcpy(hdr,"VAGp",4);hdr[15]=16;hdr[18]=0xbb;hdr[19]=0x80;
        struct cinema_vag_history hist={0};
        assert(cinema_vag_header(hdr,&bytes,&rate)&&bytes==16&&rate==48000);
        hdr[15]=1;assert(!cinema_vag_header(hdr,&bytes,&rate));
        block[0]=12;block[2]=0xf1;block[3]=0x78;
        assert(cinema_vag_decode(&hist,block,pcm));
        assert(pcm[0]==1&&pcm[1]==-1&&pcm[2]==-8&&pcm[3]==7&&pcm[4]==0);
        hist=(struct cinema_vag_history){32760,-32760};block[0]=0x40;
        assert(cinema_vag_decode(&hist,block,pcm)&&pcm[0]==32767);
        block[0]=0xf0;assert(!cinema_vag_decode(&hist,block,pcm));
        puts("VAG: header bounds, nibble order, signed data, saturated history and filter validation passed");
        return 0;
    }
    FILE *f=fopen(argv[1],"rb");
    if(!f)return 1;
    uint8_t hdr[48],block[16];int16_t pcm[28];uint32_t bytes, rate;
    if(fread(hdr,1,sizeof hdr,f)!=sizeof hdr||!cinema_vag_header(hdr,&bytes,&rate))return 1;
    struct cinema_vag_history hist={0};
    for(uint32_t i=0;i<bytes;i+=16) {
        if(fread(block,1,16,f)!=16||!cinema_vag_decode(&hist,block,pcm))return 1;
        if(fwrite(pcm,sizeof *pcm,28,stdout)!=28)return 1;
    }
    return fclose(f)!=0;
}
