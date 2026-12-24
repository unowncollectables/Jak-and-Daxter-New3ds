/* Load the local, original game-text object through the same GOAL V2
 * relinker used by streamed art. The stock text table, string objects,
 * lookup method, localized glyphs, and UI own what appears in game. */
enum {STOCK_TEXT_BANK=65536u,STOCK_TEXT_LANGUAGES=7u,STOCK_TEXT_PRESS_START=0x16eu};
static uint32_t stock_text_banks[2];
static unsigned stock_text_live;
static unsigned stock_text_language=STOCK_TEXT_LANGUAGES;
static unsigned stock_text_missing;
static uint32_t stock_text_live_object;
static bool stock_text_span(uint32_t a,uint32_t n,uint32_t lo,uint32_t hi)
{
    return !(a&3u)&&a>=lo&&hi>=lo&&n<=hi-lo&&a<=hi-n;
}
static bool stock_text_string(uint32_t obj,uint32_t lo,uint32_t hi,uint32_t nmax)
{
    if(!stock_text_span(obj,8u,lo+4u,hi)||ee_rd32(obj-4u)!=gk_type_offset("string"))
        return false;
    const uint32_t n=ee_rd32(obj);
    return n<=nmax&&n<hi-obj-4u&&gk_ee_base[obj+4u+n]==0;
}
static uint32_t stock_text_read_bank(unsigned lang,unsigned bank)
{
    char name[16];
    snprintf(name,sizeof name,"%uCOMMON.TXT",lang);
    FILE *f=str_open_file(name);
    if(!f)return 0;
    uint32_t hdr[3];
    bool sized=fseek(f,0,SEEK_END)==0;
    const long len=sized?ftell(f):-1;
    if(len<=64||len>STOCK_TEXT_BANK||fseek(f,0,SEEK_SET)!=0||
       fread(hdr,sizeof hdr,1,f)!=1||hdr[0]!=0xffffffffu||hdr[2]!=2u||
       hdr[1]<sizeof hdr||hdr[1]>=(uint32_t)len-16u||hdr[1]%16u||
       fseek(f,0,SEEK_SET)!=0){fclose(f);return 0;}
    uint32_t base=stock_text_banks[bank];
    if(!base){
        const uint32_t kmalloc=gk_sym_value("kmalloc");
        if(kmalloc)
            base=gk_call4(gk_ee_base+kmalloc,gk_ee_base,0,GK_SYMTAB_OFF,0,STOCK_TEXT_BANK,0x40,0);
        if(!stock_text_span(base,STOCK_TEXT_BANK,GK_GLOBAL_OFF,GK_GLOBAL_OFF+GK_GLOBAL_SIZE)){
            fclose(f);return 0;
        }
        stock_text_banks[bank]=base;
    }
    const bool read_ok=read_to_ee(f,base,(uint32_t)len)==0;
    fclose(f);
    if(!read_ok)return 0;
    gk_dgo_heap heap={.base=base,.current=base,.top_base=base+STOCK_TEXT_BANK,.top=base+STOCK_TEXT_BANK};
    gk_dgo_result res={0};
    uint32_t top=0;
    if(load_object_mem(base,(uint32_t)len,name,"COMMON-TEXT",&heap,0,0,&res,&top)!=0||
       res.partial||res.linked!=1||res.typed_tops!=1||top!=base+4||
       ee_rd32(base)!=gk_type_offset("game-text-info")||ee_rd32(top+4u)!=lang)return 0;
    const uint32_t count=ee_rd32(top),group=ee_rd32(top+8u),end=heap.current;
    if(!count||count>4096u||!stock_text_span(top+12u,count*8u,base+4u,end)||
       !stock_text_string(group,base,end,32u)||ee_rd32(group)!=6u||
       memcmp(gk_ee_base+group+4u,"common",6))return 0;
    bool title_found=false;
    uint32_t prior_id=0;
    for(uint32_t i=0;i<count;++i){
        const uint32_t a=top+12u+i*8u;
        const uint32_t id=ee_rd32(a),value=ee_rd32(a+4u);
        if((i&&id<=prior_id)||!stock_text_string(value,base,end,4096u))return 0;
        if(id==STOCK_TEXT_PRESS_START)title_found=ee_rd32(value)>0u;
        prior_id=id;
    }
    if(!title_found)return 0;
    gk_logf("SOURCE original common text bank, language=%u records=%lu",lang,(unsigned long)count);
    return top;
}

static uint32_t bridge_load_level_disc_text(uint32_t level)
{
    const uint32_t enabled=gk_sym_value("*level-text-file-load-flag*");
    if((int32_t)level<0&&(!enabled||enabled==GK_SYMTAB_OFF))return 0;
    /* The language the player picked on the menu, as the PS2 game reads it
       (*setting-control* current, or default until the first update). The
       PC game keeps a text language of its own that no menu here changes. */
    const uint32_t set=gk_sym_value("*setting-control*");
    unsigned lang=0;
    if(stock_text_span(set,632u,GK_STATIC_OFF,GK_EE_SIZE)&&
       ee_rd32(set-4u)==gk_type_offset("setting-control")){
        lang=ee_rd32(set+36u);
        if(lang>=STOCK_TEXT_LANGUAGES)lang=ee_rd32(set+452u);
    }
    if(lang>=STOCK_TEXT_LANGUAGES)return 0;
    if(stock_text_live_object&&stock_text_language==lang){
        gk_set_sym_value("*common-text*",stock_text_live_object);
        return 0;
    }
    if(stock_text_missing&(1u<<lang))return 0;
    const unsigned bank=stock_text_live^1u;
    const uint32_t top=stock_text_read_bank(lang,bank);
    if(!top){
        stock_text_missing|=1u<<lang;
        gk_logf("SOURCE omitted absent or invalid original common text language=%u",lang);
        return 0;
    }
    stock_text_language=lang;
    stock_text_live=bank;
    stock_text_live_object=top;
    gk_set_sym_value("*common-text*",top);
    if(!lang)gk_set_sym_value("*fallback-text*",top);
    return 0;
}
