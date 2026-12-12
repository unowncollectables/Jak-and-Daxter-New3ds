#include "gk-geyser-effect-defs.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint32_t get32(const unsigned char *b)
{
    return (uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;
}
int main(int n,char **argv)
{
    assert(n==2);
    FILE *f=fopen(argv[1],"rb");
    assert(f);
    unsigned char buffer[22810];
    assert(fread(buffer,1,sizeof buffer,f)==sizeof buffer);
    assert(fgetc(f)==EOF && fclose(f)==0);
    GkGeyserFxDefs defs;
    assert(gk_geyser_fx_decode(buffer,sizeof buffer,&defs));
    assert(defs.group[0].id==146 && defs.group[4].count==172);
    assert(defs.launcher[0].id==752 && defs.launcher[44].id==797);
    assert(defs.sound && !memcmp(defs.sound+12,"geyser",6));
    assert(!gk_geyser_fx_decode(buffer,sizeof(buffer)-1,&defs));
    for(size_t i=0;i<sizeof buffer;i+=257)
    {
        buffer[i]^=32;
        assert(!gk_geyser_fx_decode(buffer,sizeof buffer,&defs));
        buffer[i]^=32;
    }
    const uint32_t ee=0x500000;
    static unsigned char arena[GK_GEYSER_EE_ARENA_BYTES];
    GkGeyserFxBindings types={0x120000,0x122000,0x124000,0x126000,
                                  {0x2000,0x2008,0x2010,0x2018,0x2020,0x2028,0x2030,0x2038}};
    GkGeyserFxAddresses ptr;
    assert(gk_geyser_fx_materialize(&defs,&types,arena,sizeof arena,ee,&ptr));
    for(unsigned i=0;i<GK_GEYSER_GROUPS;++i)
    {
        const unsigned char *g=arena+ptr.group[i]-ee;
        const unsigned char *name=arena+get32(g+8)-ee;
        assert(get32(g-4)==types.group_type&&get32(name-4)==types.string_type);
        assert(get32(name)==defs.group[i].name_len&&!memcmp(name+4,defs.group[i].name,get32(name)));
        assert(!memcmp(g+28,defs.group[i].config+8,16));
        assert(!memcmp(arena+get32(g+12)-ee,defs.group[i].items,defs.group[i].count*32u));
    }
    for(unsigned i=0;i<GK_GEYSER_FIELD_LINKS;++i)
    {
        const GkGeyserFxLink *fix=defs.link+i;
        unsigned j=0;
        while(defs.launcher[j].id!=fix->launcher)++j;
        const uint32_t list=get32(arena+ptr.launcher[j]-ee+8);
        const uint32_t target=get32(arena+list-ee+fix->field*16+4);
        if(fix->kind==1)assert(target==types.callback_cells[fix->index]);
        else
        {
            assert(get32(arena+target-ee-4)==types.sound_type);
            assert(!memcmp(arena+target-ee,defs.sound,GK_GEYSER_SOUND_BODY));
        }
    }
    memset(arena,0xff,sizeof arena);
    types.callback_cells[5]=0;
    assert(!gk_geyser_fx_materialize(&defs,&types,arena,sizeof arena,ee,&ptr));
    for(size_t i=0;i<sizeof arena;++i)assert(arena[i]==0xff);
    puts("PASS: original data decoded, native layout and all 12 bindings verified; missing callbacks cause no writes");
    return 0;
}
