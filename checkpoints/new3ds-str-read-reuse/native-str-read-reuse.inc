/* Chunked STR animation requests arrive serially on the native RPC path.
 * Keep one read-only archive and its 512-byte index live. Do not cache
 * guest addresses, link state, payload contents or failed opens. */
#include <limits.h>

static struct {
    FILE *file;
    char name[64];
    uint32_t index[128];
} gk_str_reader;

static void gk_str_reader_close(void)
{
    if(gk_str_reader.file)fclose(gk_str_reader.file);
    gk_str_reader.file=NULL;
    gk_str_reader.name[0]=0;
}

static uint32_t gk_str_read_chunk(const char *file_name,int32_t chunk,
                                  uint32_t addr,uint32_t maxlen)
{
    if(chunk<0||chunk>=64||!addr||addr>=GK_EE_SIZE||!maxlen||
       !file_name[0]||strlen(file_name)>=sizeof gk_str_reader.name)return 0;
    if(!gk_str_reader.file||strcmp(gk_str_reader.name,file_name)){
        gk_str_reader_close();
        FILE *f=str_open_file(file_name);
        if(!f)return 0;
        if(read_to_host(f,(uint8_t*)gk_str_reader.index,sizeof gk_str_reader.index)){
            fclose(f);
            return 0;
        }
        strcpy(gk_str_reader.name,file_name);
        gk_str_reader.file=f;
    }
    const uint32_t size=gk_str_reader.index[64+chunk];
    const uint64_t offset=(uint64_t)gk_str_reader.index[chunk]*2048u;
    if(!size||size>maxlen||size>GK_EE_SIZE-addr||offset>(uint64_t)LONG_MAX)return 0;
    if(fseek(gk_str_reader.file,(long)offset,SEEK_SET)||
       read_to_ee(gk_str_reader.file,addr,size)){
        gk_str_reader_close();
        return 0;
    }
    return size;
}
