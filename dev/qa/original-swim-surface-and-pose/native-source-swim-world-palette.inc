/* Build the swimming mesh palette from the original native animation.
 * Unused slots remain identities; missing specialty matrices are
 * completed in a render-only copy, never in the game's collision rig. */
extern unsigned gk_original_swim_render_pose(uint32_t, unsigned,
                                              float (*)[4][4], uint8_t *);
static bool source_swim_animation(Char *ch, uint32_t actor)
{
    if(ch->bones<4||ch->bones>MERC_MAX_BONES||ch->bones>ch->joints+1)return false;
    static float native[MERC_MAX_BONES][4][4];
    static uint8_t ready[MERC_MAX_BONES];
    if(!gk_original_swim_render_pose(actor,(unsigned)ch->bones,native,ready))return false;
    for(int bone=0;bone<ch->bones;++bone)
        if((bone==0||bone==chars[1].attach_bone||ch->pal_referenced[bone])&&!ready[bone])return false;
    for(int bone=0;bone<ch->bones;++bone){
        float *dst=ch->world[bone];
        if(ready[bone]){
            for(unsigned r=0;r<4;++r)for(unsigned c=0;c<4;++c)dst[r*4+c]=native[bone][c][r];
            dst[3]*=1.f/4096.f;dst[7]*=1.f/4096.f;dst[11]*=1.f/4096.f;
        }
        else mIdent(dst);
        if(bone==0)memcpy(ch->pal[0],dst,sizeof ch->pal[0]);
        else if(ch->pal_referenced[bone])mMul(ch->pal[bone],dst,ch->invbind[bone-1]);
        else mIdent(ch->pal[bone]);
    }
    static bool reported;
    if(!reported){reported=true;gk_logf("SOURCE live original swim pose rendered from %u native bones",(unsigned)ch->bones);}
    return true;
}
