/* Owner-local startup archive cache. Build into the existing STR reader
 * after str_open_file/read_to_host exist. Prime before audible playback.
 * If primed by a worker, join it before first use or cleanup; no live
 * guest pointer is passed to the worker. Missing/invalid input preserves
 * the stock file-backed reader. */
#include <stdlib.h>

#define STARTUP_STR_FILE_LIMIT (2u * 1024u * 1024u)
static struct {
    const char *name;
    uint8_t *bytes;
    size_t length;
    uint32_t table[128];
} startup_str_cache[] = {{.name="NDINTRO.STR"}, {.name="LOINTRO.STR"}};

static void gk_startup_str_clear(void)
{
    for (size_t i=0; i<sizeof startup_str_cache/sizeof startup_str_cache[0]; ++i) {
        free(startup_str_cache[i].bytes);
        startup_str_cache[i].bytes=NULL;
        startup_str_cache[i].length=0;
    }
}

static unsigned gk_startup_str_prime(void)
{
    unsigned cached=0;
    for (size_t i=0; i<sizeof startup_str_cache/sizeof startup_str_cache[0]; ++i) {
        if (startup_str_cache[i].bytes) {
            ++cached;
            continue;
        }
        FILE *f=str_open_file(startup_str_cache[i].name);
        if (!f) continue;
        uint8_t *p=NULL;
        const long end=fseek(f,0,SEEK_END)==0 ? ftell(f) : -1;
        const size_t index_size=sizeof startup_str_cache[i].table;
        if (end>=(long)index_size && end<=(long)STARTUP_STR_FILE_LIMIT &&
            fseek(f,0,SEEK_SET)==0 && (p=malloc((size_t)end)) &&
            read_to_host(f,p,(size_t)end)==0) {
            uint32_t table[128];
            /* The stock reader interprets the on-disk index as LE u32s. */
            for (size_t j=0;j<128;++j) {
                const uint8_t *q=p+j*4;
                table[j]=(uint32_t)q[0]|((uint32_t)q[1]<<8)|
                         ((uint32_t)q[2]<<16)|((uint32_t)q[3]<<24);
            }
            unsigned nonempty=0;
            bool valid=true;
            for (size_t j=0;j<64;++j) {
                const uint32_t n=table[64+j];
                if (!n) continue;
                const uint64_t off=(uint64_t)table[j]*2048u;
                if (off<index_size || off>(uint64_t)end || n>(uint64_t)end-off) {
                    valid=false;
                    break;
                }
                ++nonempty;
            }
            if (valid && nonempty) {
                memcpy(startup_str_cache[i].table,table,sizeof table);
                startup_str_cache[i].length=(size_t)end;
                startup_str_cache[i].bytes=p;
                p=NULL;
                ++cached;
            }
        }
        free(p);
        fclose(f);
    }
    return cached;
}

/* False means stock reader owns this request; true means this exact file
 * is cached, including normal rejection of invalid chunk/guest ranges. */
static bool gk_startup_str_read(const char *name,int32_t chunk,
                                uint32_t addr,uint32_t maxlen,uint32_t *out)
{
    for (size_t i=0; i<sizeof startup_str_cache/sizeof startup_str_cache[0]; ++i) {
        const uint8_t *p=startup_str_cache[i].bytes;
        if (!p || strcmp(name,startup_str_cache[i].name)) continue;
        *out=0;
        if (chunk<0||chunk>=64||!addr||addr>=GK_EE_SIZE||!maxlen) return true;
        const uint32_t n=startup_str_cache[i].table[64+chunk];
        if (!n||n>maxlen||n>GK_EE_SIZE-addr) return true;
        const size_t off=(size_t)startup_str_cache[i].table[chunk]*2048u;
        if (off>startup_str_cache[i].length || n>startup_str_cache[i].length-off) return true;
        memcpy(gk_ee_base+addr,p+off,n);
        *out=n;
        return true;
    }
    return false;
}
