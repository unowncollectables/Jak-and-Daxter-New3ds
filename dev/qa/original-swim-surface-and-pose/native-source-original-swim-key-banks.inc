/* These eight clips are rebuilt from the owner's original GAME and
 * stock hero rig. They fix the lagged joint packet for drawing only.
 * Collision, controls, authored GOAL blend state and saves are unmodified. */
static const char *const source_swim_names[]={
    "eichar-swim-stance","eichar-swim-walk","eichar-swim-walk-to-down",
    "eichar-swim-down","eichar-swim-down-to-up","eichar-swim-up",
    "eichar-swim-up-to-stance","eichar-swim-jump"
};
#define SOURCE_SWIM_BANKS (sizeof source_swim_names/sizeof *source_swim_names)
static AnimClip source_swim_banks[SOURCE_SWIM_BANKS];
static void source_load_authored_swim_banks(Char *ch)
{
    static bool tried;
    if(tried||!ch->anim_loaded)return;
    tried=true;
    const char *const path="sdmc:/jak3ds/eichar-swim-lod0.j3da";
    FILE *test=fopen(path,"rb");
    if(!test)return;
    fclose(test);
    AnimClip dry={0};
    clipSnapshot(ch,&dry);
    unsigned loaded=0;
    for(unsigned i=0;i<SOURCE_SWIM_BANKS;++i){
        if(loadAnimFor(ch,path,source_swim_names[i])){
            clipSnapshot(ch,source_swim_banks+i);
            if(strcmp(source_swim_banks[i].clip,source_swim_names[i]))clipFree(source_swim_banks+i);
            else ++loaded;
        }
    }
    clipCommit(ch,&dry);
    if(loaded!=SOURCE_SWIM_BANKS){
        for(unsigned i=0;i<SOURCE_SWIM_BANKS;++i)clipFree(&source_swim_banks[i]);
        return;
    }
    gk_logf("SOURCE original eight swim render clips loaded");
}

static bool source_apply_exact_swim_key(Char *ch,uint32_t actor,
                                        float (*native)[4][4])
{
    const uint32_t control=source_vs_word(actor+120u),water=source_vs_word(actor+152u);
    if(!(source_vs_word(water)&0x800u)||
       source_vs_word(control-4u)!=gk_type_offset("joint-control"))return false;
    const uint32_t channel=source_vs_word(control+12u),art=source_vs_word(channel+12u);
    if(source_vs_word(art-4u)!=gk_type_offset("art-joint-anim"))return false;
    const uint32_t name=source_vs_word(art+4u),n=source_vs_word(name);
    if(n<15u||n>32u||!source_vs_span(name+4u,n+1u))return false;
    unsigned i=0;
    for(;i<SOURCE_SWIM_BANKS;++i){
        if(strlen(source_swim_names[i])==n&&!memcmp(gk_ee_base+name+4u,source_swim_names[i],n+1u))break;
    }
    if(i==SOURCE_SWIM_BANKS||!source_swim_banks[i].loaded)return false;
    const uint32_t key_bits=source_vs_word(channel+16u);
    float key;
    memcpy(&key,&key_bits,sizeof key);
    const AnimClip *const active=source_swim_banks+i;
    if(!isfinite(key)||key<0.f||key>active->frames||!(active->fps>0))return false;

    float root[16];
    for(unsigned r=0;r<4u;++r)for(unsigned c=0;c<4u;++c)root[r*4u+c]=native[0][c][r];
    root[3]*=1.f/4096.f;root[7]*=1.f/4096.f;root[11]*=1.f/4096.f;
    AnimClip prior={0},borrow=*active,restored_frame={0};
    clipSnapshot(ch,&prior);
    clipCommit(ch,&borrow);
    composeBonesFor(ch,fminf(key,(float)(active->frames-1))/active->fps);
    /* The pointers in restored_frame were borrowed from active. Restore
       the previous live bank without freeing shared authored frames. */
    clipSnapshot(ch,&restored_frame);
    clipCommit(ch,&prior);
    for(int bone=0;bone<ch->bones;++bone){
        float world[16],palette[16];
        mMul(world,root,ch->world[bone]);
        mMul(palette,root,ch->pal[bone]);
        memcpy(ch->world[bone],world,sizeof world);
        memcpy(ch->pal[bone],palette,sizeof palette);
        world[3]*=4096.f;world[7]*=4096.f;world[11]*=4096.f;
        for(unsigned r=0;r<4u;++r)for(unsigned c=0;c<4u;++c)native[bone][c][r]=world[r*4u+c];
    }
    static bool logged;
    if(!logged){logged=true;gk_logf("SOURCE original swim render bank follows live authored frame key");}
    return true;
}
