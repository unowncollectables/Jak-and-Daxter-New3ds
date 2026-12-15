#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define GK_EE_SIZE (1u<<20)
static uint8_t ee[GK_EE_SIZE], expected[GK_EE_SIZE];
static unsigned opens,index_reads;
static FILE *str_open_file(const char *name)
{
    ++opens;
    if(!strcmp(name,":short-index"))return tmpfile();
    return fopen(name,"rb");
}
static int read_to_host(FILE *f,uint8_t *p,size_t n)
{
    ++index_reads;
    return fread(p,1,n,f)==n?0:-1;
}
static int read_to_ee(FILE *f,uint32_t a,uint32_t n)
{
    return fread(ee+a,1,n,f)==n?0:-1;
}
#include "native-str-read-reuse.inc"

int main(int argc,char **argv)
{
    assert(argc>=2);
    unsigned parts=0;
    for(int i=1;i<argc;++i){
        assert(strlen(argv[i])<64);
        FILE *reference=fopen(argv[i],"rb");
        assert(reference);
        uint32_t table[128];
        assert(fread(table,sizeof table,1,reference)==1);
        for(int32_t chunk=0;chunk<64;++chunk){
            const uint32_t size=table[64+chunk];
            if(!size)continue;
            assert(size<sizeof expected-16);
            assert(fseek(reference,(long)table[chunk]*2048L,SEEK_SET)==0);
            assert(fread(expected,1,size,reference)==size);
            assert(gk_str_read_chunk(argv[i],chunk,16,size)==size);
            assert(memcmp(expected,ee+16,size)==0);
            assert(gk_str_read_chunk(argv[i],chunk,16,size-1u)==0);
            assert(gk_str_read_chunk(argv[i],chunk,GK_EE_SIZE-size+1,size)==0);
            ++parts;
        }
        fclose(reference);
    }
    assert(opens==(unsigned)argc-1u&&index_reads==opens);
    printf("%u original parts byte-identical; %u opens/header reads vs %u before\n",
           parts,opens,parts);
    assert(gk_str_read_chunk(argv[1],64,16,100)==0);
    assert(gk_str_read_chunk(":short-index",0,16,100)==0);
    assert(!gk_str_reader.file);
    assert(gk_str_read_chunk(argv[1],0,16,sizeof ee-16)>0);
    gk_str_reader_close();
    assert(!gk_str_reader.file);
}
