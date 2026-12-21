/* Composite only sprite layers addressed to the original Jak1 eye framebuffer.
 * One in-flight guest chain writes this CPU buffer. Native rendering consumes it
 * after the frame begins and never aliases GS VRAM or shader draw records. */
static uint32_t eye_scratch[2][2][1024], eye_ready[2][2][1024];
static unsigned eye_pending, eye_active, eye_done, eye_layers[2], eye_invalid;
static uint32_t eye_page, eye_seq, eye_tile_seq[2][2];
void gs_hero_eye_request(unsigned mask,uint32_t page)
{
    if(mask==0){eye_pending=0;eye_done=0;return;}
    eye_pending=mask&3u;eye_page=page;
}
const uint32_t *gs_hero_eye_pixels(unsigned actor,unsigned side,uint32_t *seq)
{
    if(actor>=2||side>=2||!(eye_done&(1u<<actor)))return NULL;
    *seq=eye_tile_seq[actor][side];return eye_ready[actor][side];
}
static void eye_chain_begin(void)
{
    eye_active=eye_pending;eye_pending=0;
    if(!eye_active)return;
    memset(eye_scratch,0,sizeof eye_scratch);
    eye_layers[0]=eye_layers[1]=eye_invalid=0;
}
static void eye_chain_end(void)
{
    if(!eye_active)return;
    unsigned ready=0;
    for(unsigned i=0;i<2;++i){
        if(!(eye_active&(1u<<i))||(eye_invalid&(1u<<i))||eye_layers[i]!=7)continue;
        for(unsigned j=0;j<2;++j)if(!eye_tile_seq[i][j]||
           memcmp(eye_ready[i][j],eye_scratch[i][j],sizeof eye_ready[i][j])){
            memcpy(eye_ready[i][j],eye_scratch[i][j],sizeof eye_ready[i][j]);
            eye_tile_seq[i][j]=++eye_seq;
        }
        ready|=1u<<i;
    }
    eye_done=ready;eye_active=0;
}
static int eye_clamp(int v,unsigned n,unsigned mode,unsigned lo,unsigned hi)
{
    if(mode==0)return v&(n-1u);
    if(mode==1)return v<0?0:v>=(int)n?(int)n-1:v;
    if(mode==2)return v<(int)lo?(int)lo:v>(int)hi?(int)hi:v;
    return (v&lo)|hi;
}
static int eye_byte(int v){return v<0?0:v>255?255:v;}
static bool eye_alpha_test(unsigned a,unsigned mode,unsigned ref)
{
    switch(mode){
    case 0:return false;case 1:return true;case 2:return a<ref;case 3:return a<=ref;
    case 4:return a==ref;case 5:return a>=ref;case 6:return a>ref;default:return a!=ref;
    }
}
static void eye_sprite(const gs_rawv* a,const gs_rawv* b)
{
    if(!eye_active||(gs.frame&511u)!=eye_page||((gs.frame>>24)&63u))return;
    const int sx=gs.scissor&2047, ex=(gs.scissor>>16)&2047;
    const int sy=(gs.scissor>>32)&2047,ey=(gs.scissor>>48)&2047;
    const unsigned row=sy/32;
    if(row>=2||!(eye_active&(1u<<row)))return;
    const uint64_t p=prim_bits(), t=gs.tex0, al=gs.alpha, test=gs.test,c=gs.clamp;
    if((sy&31)||ey!=sy+31||(sx!=0&&sx!=32)||(ex!=31&&ex!=63)||sx>ex||
       (p&0x110u)!=0x110u||((t>>20)&63u)!=0x13u||
       ((t>>26)&255u)!=0x44u||!((t>>34)&1u)||((t>>35)&3u)||
       ((test>>16)&1u&&((test>>17)&3u)!=1u)){
        eye_invalid|=1u<<row;return;
    }
    const int offx=gs.xyoffset&65535u,offy=(gs.xyoffset>>32)&65535u;
    const int x0=(int)a->x-offx,y0=(int)a->y-offy,x1=(int)b->x-offx,y1=(int)b->y-offy;
    const int minx=x0<x1?x0:x1,maxx=x0>x1?x0:x1;
    const int miny=y0<y1?y0:y1,maxy=y0>y1?y0:y1;
    if(++eye_layers[row]>7||minx< -8192||maxx>8192||miny< -8192||maxy>8192||
       a->u>256||a->v>256||b->u>256||b->v>256){eye_invalid|=1u<<row;return;}
    if(minx==maxx||miny==maxy)return;
    /* Eyes use four immutable 16x16 indexed layers. VRAM generation changes
     * on upload/relocate, so out-of-level copies cannot linger in the cache. */
    static struct {uint64_t key;uint32_t generation,px[256];} cache[4];
    static unsigned ring;
    unsigned slot=0;
    for(;slot<4;++slot)
        if(cache[slot].key==t&&cache[slot].generation==gs_vram_gen)break;
    if(slot==4){
        slot=ring++&3u;uint32_t w=0,h=0;
        if(!gs_tex0_available(t)||!eye_decode(t,cache[slot].px,&w,&h,1)||w!=16||h!=16){
            eye_invalid|=1u<<row;return;
        }
        cache[slot].key=t;cache[slot].generation=gs_vram_gen;
    }
    const uint32_t *image=cache[slot].px;
    /* A sprite's sampling axes are separable. Keep the original signed
     * fixed-point truncation, but divide only once per clipped row/column. */
    uint8_t us[64],vs[32];
    for(int x=sx;x<=ex;++x){
        us[x]=255;
        if(16*x<minx||16*x>=maxx)continue;
        const int fu=((int)a->u*(x1-x0)+(16*x-x0)*((int)b->u-(int)a->u))/(x1-x0);
        const unsigned u=eye_clamp(fu>>4,16,c&3u,(c>>4)&1023u,(c>>14)&1023u);
        if(u>=16){eye_invalid|=1u<<row;return;}
        us[x]=(uint8_t)u;
    }
    for(int y=sy;y<=ey;++y){
        vs[y-sy]=255;
        if(16*y<miny||16*y>=maxy)continue;
        const int fv=((int)a->v*(y1-y0)+(16*y-y0)*((int)b->v-(int)a->v))/(y1-y0);
        const unsigned v=eye_clamp(fv>>4,16,(c>>2)&3u,(c>>24)&1023u,(c>>34)&1023u);
        if(v>=16){eye_invalid|=1u<<row;return;}
        vs[y-sy]=(uint8_t)v;
    }
    /* In the PS2 0x80 color scale, 128 is exactly identity. Wider
     * sprites reuse a 16x16 texel several times, so do its byte-saturating
     * color modulation once. Smaller, nonidentity sprites retain the
     * original direct loop. The destination test, blend and mask still
     * run for every pixel in the original order. */
    const bool identity=b->r==128u&&b->g==128u&&b->b==128u&&b->a==128u;
    if(!identity&&(maxx-minx)*(maxy-miny)<512*256){
        for(int y=sy;y<=ey;++y){
            const unsigned v=vs[y-sy];
            if(v==255u)continue;
            for(int x=sx;x<=ex;++x){
                const unsigned u=us[x];
                if(u==255u)continue;
                uint32_t *dest=&eye_scratch[row][x>>5][32*(y-sy)+(x&31)], old=*dest, src=image[v*16+u];
                unsigned sa=eye_byte((src>>24)*b->a>>7);
                bool preserve_alpha=false;
                if((test&1u)&&!eye_alpha_test(sa,(test>>1)&7u,(test>>4)&255u)){
                    unsigned fail=(test>>12)&3u;
                    if(fail==0||fail==2)continue;
                    preserve_alpha=fail==3;
                }
                if((test&(1u<<14))&&(old>>31)!=((test>>15)&1u))continue;
                uint32_t val=(preserve_alpha?old>>24:sa)<<24;
                const unsigned mod[3]={b->r,b->g,b->b};
                for(unsigned k=0;k<3;++k){
                    const int rgb=eye_byte(((src>>(8*k))&255u)*mod[k]>>7);
                    const int prev=(old>>(8*k))&255u;
                    int result=rgb;
                    if(p&64u){
                        int xrgb[4]={rgb,prev,0,0};
                        unsigned fa=(al>>4)&3u;
                        int factor=fa==0?(int)sa:fa==1?(int)(old>>24):(int)((al>>32)&255u);
                        result=eye_byte(((xrgb[al&3u]-xrgb[(al>>2)&3u])*factor>>7)+xrgb[(al>>6)&3u]);
                    }
                    val|=(uint32_t)result<<(8*k);
                }
                const uint32_t mask=gs.frame>>32;
                *dest=(val&~mask)|(old&mask);
            }
        }
        return;
    }
    const uint32_t *modulated_image=image;
    uint32_t prepared[256];
    if(!identity){
        for(unsigned i=0;i<256;++i){
            const uint32_t src=image[i];
            const unsigned a=eye_byte((src>>24)*b->a>>7),
                r=eye_byte((src&255u)*b->r>>7),
                g=eye_byte(((src>>8)&255u)*b->g>>7),
                d=eye_byte(((src>>16)&255u)*b->b>>7);
            prepared[i]=(a<<24)|(d<<16)|(g<<8)|r;
        }
        modulated_image=prepared;
    }
    for(int y=sy;y<=ey;++y){
        const unsigned v=vs[y-sy];
        if(v==255u)continue;
        for(int x=sx;x<=ex;++x){
            const unsigned u=us[x];
            if(u==255u)continue;
            uint32_t *dest=&eye_scratch[row][x>>5][32*(y-sy)+(x&31)], old=*dest, src=modulated_image[v*16+u];
            unsigned sa=src>>24;
            bool preserve_alpha=false;
            if((test&1u)&&!eye_alpha_test(sa,(test>>1)&7u,(test>>4)&255u)){
                unsigned fail=(test>>12)&3u;
                if(fail==0||fail==2)continue;
                preserve_alpha=fail==3;
            }
            if((test&(1u<<14))&&(old>>31)!=((test>>15)&1u))continue;
            uint32_t val=(preserve_alpha?old>>24:sa)<<24;
            for(unsigned k=0;k<3;++k){
                const int rgb=(src>>(8*k))&255u;
                const int prev=(old>>(8*k))&255u;
                int result=rgb;
                if(p&64u){
                    int xrgb[4]={rgb,prev,0,0};
                    unsigned fa=(al>>4)&3u;
                    int factor=fa==0?(int)sa:fa==1?(int)(old>>24):(int)((al>>32)&255u);
                    result=eye_byte(((xrgb[al&3u]-xrgb[(al>>2)&3u])*factor>>7)+xrgb[(al>>6)&3u]);
                }
                val|=(uint32_t)result<<(8*k);
            }
            const uint32_t mask=gs.frame>>32;
            *dest=(val&~mask)|(old&mask);
        }
    }
}
