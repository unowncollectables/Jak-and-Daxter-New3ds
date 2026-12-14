/* Native gameplay has already evaluated the genuine swimming clip. For
 * swim visualization only, read these live bone worlds, instead of
 * rotating the fallback stance. Retain original scene lighting/skinning. */
static bool source_swim_animation(Char *ch, uint32_t actor)
{
    const uint32_t water=source_vs_word(actor+152u),skel=source_vs_word(actor+120u);
    const uint32_t arr=source_vs_word(actor+112u), channel=source_vs_word(skel+12u);
    const uint32_t art=source_vs_word(channel+12u), name=source_vs_word(art+4u);
    const uint32_t n=source_vs_word(name), arr_kind=gk_type_offset("cspace-array");
    const uint32_t anim_kind=gk_type_offset("art-joint-anim");
    if(!source_vs_span(water,0x20u)||!source_vs_span(art,24u)||
       !anim_kind||source_vs_word(art-4u)!=anim_kind||
       n<15u||n>64u||!source_vs_span(name+4u,n)||
       memcmp(gk_ee_base+name+4u,"eichar-swim-",12)!=0||
       ch->bones<4||ch->bones>MERC_MAX_BONES||
       !arr_kind||!source_vs_span(arr,12u+(unsigned)ch->bones*32u)||
       source_vs_word(arr-4u)!=arr_kind||
       source_vs_word(arr)!=(uint32_t)(ch->joints+1)||
       ch->bones>ch->joints+1)return false;
    static float w[MERC_MAX_BONES][16];
    for(int bone=0;bone<ch->bones;++bone){
        const uint32_t ptr=source_vs_word(arr+28u+32u*(unsigned)bone);
        if(!source_vs_span(ptr,64u))return false;
        float raw[16];
        memcpy(raw,gk_ee_base+ptr,sizeof raw);
        if(!isfinite(raw[15])||raw[15]<0.99f||raw[15]>1.01f)return false;
        for(int a=0;a<16;++a)if(!isfinite(raw[a]))return false;
        for(int r=0;r<4;++r)for(int c=0;c<4;++c)
            w[bone][r*4+c]=raw[r+4*c];
        w[bone][3]*=1.f/4096.f;w[bone][7]*=1.f/4096.f;w[bone][11]*=1.f/4096.f;
    }
    memcpy(ch->world,w,sizeof(float)*16u*(unsigned)ch->bones);
    memcpy(ch->pal[0],ch->world[0],sizeof ch->world[0]);
    for(int bone=1;bone<ch->bones;++bone){
        if(ch->pal_referenced[bone])
            mMul(ch->pal[bone],ch->world[bone],ch->invbind[bone-1]);
        else mIdent(ch->pal[bone]);
    }
    static bool reported;
    if(!reported){reported=true;gk_logf("SOURCE live original swim pose rendered from %u native bones",(unsigned)ch->bones);}
    return true;
}
