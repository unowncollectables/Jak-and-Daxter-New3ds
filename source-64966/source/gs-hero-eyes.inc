/* Composite only sprite layers addressed to the original Jak1 eye framebuffer.
 * One in-flight guest chain writes this CPU buffer. Native rendering consumes it
 * after the frame begins and never aliases GS VRAM or shader draw records. */
/* With JAK_MERC and JAK_TEX_UPLOAD the game's own update-eyes draws every
 * eye slot (the 11 of *eye-control-array*, one 64x32 row each in the eye
 * page), so every row is kept; otherwise the two hero rows. */
#if defined(JAK_MERC) && JAK_MERC && defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
#define EYE_ALL_SLOTS 1
#define EYE_ROWS 11u
#else
#define EYE_ALL_SLOTS 0
#define EYE_ROWS 2u
#endif
static uint32_t eye_scratch[EYE_ROWS][2][1024], eye_ready[EYE_ROWS][2][1024];
static unsigned eye_pending, eye_active, eye_done, eye_layers[EYE_ROWS], eye_invalid;
static uint32_t eye_page, eye_seq, eye_tile_seq[EYE_ROWS][2];
void gs_hero_eye_request(unsigned mask,uint32_t page)
{
    if(mask==0){eye_pending=0;eye_done=0;return;}
    eye_pending=mask&((1u<<EYE_ROWS)-1u);eye_page=page;
}
const uint32_t *gs_hero_eye_pixels(unsigned actor,unsigned side,uint32_t *seq)
{
    if(actor>=EYE_ROWS||side>=2||!(eye_done&(1u<<actor)))return NULL;
    *seq=eye_tile_seq[actor][side];return eye_ready[actor][side];
}
#if GS_VRAM_KEEP
/* A row whose seven sprites are last time's, from textures that hold the
 * same, is last time's row: most of the eyes in sight keep still. */
typedef struct {
    uint64_t gs[8];
    uint32_t xy[8],rgba,stamp;
} eye_key;
static struct { eye_key key[7]; unsigned ok; } eye_kept[EYE_ROWS];
static unsigned eye_keep;
#endif
static void eye_chain_begin(void)
{
#if GS_EYE_OPS
    eye_op_n=eye_op_done=0;
#endif
    eye_active=eye_pending;eye_pending=0;
#if EYE_ALL_SLOTS
    if(!eye_active){eye_done=0;return;} /* no eye pass in this chain: no rows */
#else
    if(!eye_active)return;
#endif
#if GS_VRAM_KEEP
    eye_keep=0; /* each row is cleared by its first sprite (eye_op_run_next) */
#else
    memset(eye_scratch,0,sizeof eye_scratch);
#endif
#if EYE_ALL_SLOTS
    memset(eye_layers,0,sizeof eye_layers);eye_invalid=0;
#else
    eye_layers[0]=eye_layers[1]=eye_invalid=0;
#endif
}
static void eye_chain_end(void)
{
    if(!eye_active)return;
#if GS_EYE_OPS
    eye_op_run_upto(0xFFFFFFFFu); /* tex_uploads_apply ran them all; none left */
#endif
    unsigned ready=0;
    for(unsigned i=0;i<EYE_ROWS;++i){
#if GS_VRAM_KEEP
        if(eye_keep&(1u<<i)){ready|=1u<<i;continue;}
#endif
        if(!(eye_active&(1u<<i))||(eye_invalid&(1u<<i))||eye_layers[i]!=7)continue;
        for(unsigned j=0;j<2;++j)if(!eye_tile_seq[i][j]||
           memcmp(eye_ready[i][j],eye_scratch[i][j],sizeof eye_ready[i][j])){
            memcpy(eye_ready[i][j],eye_scratch[i][j],sizeof eye_ready[i][j]);
            eye_tile_seq[i][j]=++eye_seq;
        }
        ready|=1u<<i;
#if GS_VRAM_KEEP
        if(eye_kept[i].ok==1)eye_kept[i].ok=2;
#endif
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
#if GS_EYE_OPS
/* With the draw hook's own texture uploads (JAK_TEX_UPLOAD), gs_ps2.c
 * applies the uploads after the chain, but the game draws the eyes in the
 * middle of it: a level's eyes in its pris-tex bucket, right after that
 * bucket's upload, which later uploads into the shared common segment
 * overwrite. So each eye sprite is kept with the GS state it was drawn with
 * and run in chain order between the uploads (eye_op_run_upto), when the
 * VRAM model holds what the PS2's VRAM held at that point. */
typedef struct { uint64_t frame, scissor, xyoffset, prim, tex0, alpha, test, clamp; } eye_gs;
#define ES_FRAME s->frame
#define ES_SCISSOR s->scissor
#define ES_XYOFFSET s->xyoffset
#define ES_PRIM s->prim
#define ES_TEX0 s->tex0
#define ES_ALPHA s->alpha
#define ES_TEST s->test
#define ES_CLAMP s->clamp
#else
#define ES_FRAME gs.frame
#define ES_SCISSOR gs.scissor
#define ES_XYOFFSET gs.xyoffset
#define ES_PRIM prim_bits()
#define ES_TEX0 gs.tex0
#define ES_ALPHA gs.alpha
#define ES_TEST gs.test
#define ES_CLAMP gs.clamp
#endif
#if GS_EYE_OPS
static void eye_sprite_run(const eye_gs* s,const gs_rawv* a,const gs_rawv* b)
#else
static void eye_sprite(const gs_rawv* a,const gs_rawv* b)
#endif
{
    if(!eye_active||(ES_FRAME&511u)!=eye_page||((ES_FRAME>>24)&63u))return;
    const int sx=ES_SCISSOR&2047, ex=(ES_SCISSOR>>16)&2047;
    const int sy=(ES_SCISSOR>>32)&2047,ey=(ES_SCISSOR>>48)&2047;
    const unsigned row=sy/32;
    if(row>=EYE_ROWS||!(eye_active&(1u<<row)))return;
    const uint64_t p=ES_PRIM, t=ES_TEX0, al=ES_ALPHA, test=ES_TEST,c=ES_CLAMP;
    if((sy&31)||ey!=sy+31||(sx!=0&&sx!=32)||(ex!=31&&ex!=63)||sx>ex||
       (p&0x110u)!=0x110u||((t>>20)&63u)!=0x13u||
       ((t>>26)&255u)!=0x44u||!((t>>34)&1u)||((t>>35)&3u)||
       ((test>>16)&1u&&((test>>17)&3u)!=1u)){
        eye_invalid|=1u<<row;return;
    }
    const int offx=ES_XYOFFSET&65535u,offy=(ES_XYOFFSET>>32)&65535u;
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
                const uint32_t mask=ES_FRAME>>32;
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
            const uint32_t mask=ES_FRAME>>32;
            *dest=(val&~mask)|(old&mask);
        }
    }
}
#undef ES_FRAME
#undef ES_SCISSOR
#undef ES_XYOFFSET
#undef ES_PRIM
#undef ES_TEX0
#undef ES_ALPHA
#undef ES_TEST
#undef ES_CLAMP
#if GS_EYE_OPS
/* Seven layers a row (iris, pupil and lid of each eye, and the clear);
 * a row with more than that is refused by eye_sprite_run anyway. */
#define EYE_MAX_OPS (EYE_ROWS*8u)
typedef struct { eye_gs s; gs_rawv a, b; uint32_t after, seq; } eye_op;
static eye_op eye_ops[EYE_MAX_OPS];
static void eye_sprite(const gs_rawv* a,const gs_rawv* b)
{
    if(!eye_active||(gs.frame&511u)!=eye_page||((gs.frame>>24)&63u))return;
    const unsigned row=((gs.scissor>>32)&2047)/32;
    if(row>=EYE_ROWS||!(eye_active&(1u<<row)))return;
    if(eye_op_n>=EYE_MAX_OPS){eye_invalid|=1u<<row;return;}
    eye_op *o=&eye_ops[eye_op_n++];
    o->s.frame=gs.frame;o->s.scissor=gs.scissor;o->s.xyoffset=gs.xyoffset;o->s.prim=prim_bits();
    o->s.tex0=gs.tex0;o->s.alpha=gs.alpha;o->s.test=gs.test;o->s.clamp=gs.clamp;
    o->a=*a;o->b=*b;o->after=gs_tex_up_n;
#if GS_RASTER
    o->seq=gs_vop_seq++;
#else
    o->seq=0;
#endif
}
static int eye_op_ready(uint32_t upto,uint32_t *seq)
{
    if(eye_op_done>=eye_op_n||eye_ops[eye_op_done].after>upto)return 0;
    *seq=eye_ops[eye_op_done].seq;return 1;
}
#if GS_VRAM_KEEP
/* The first sprite of a row: whether its seven, one after another in the
 * chain with nothing between, give what the row holds. */
static int eye_row_kept(const eye_op *o,unsigned row)
{
    eye_key key[7];
    eye_kept[row].ok=eye_kept[row].ok==2?2:0;
    if((uint32_t)(o-eye_ops)+7u>eye_op_n){eye_kept[row].ok=0;return 0;}
    memset(key,0,sizeof key);
    for(unsigned i=0;i<7;++i){
        const eye_gs *s=&o[i].s;
        if(((s->scissor>>32)&2047)/32!=row||o[i].seq!=o->seq+i||o[i].after!=o->after){eye_kept[row].ok=0;return 0;}
        const uint64_t g[8]={s->frame,s->scissor,s->xyoffset,s->prim,s->tex0,s->alpha,s->test,s->clamp};
        const gs_rawv *a=&o[i].a,*b=&o[i].b;
        const uint32_t xy[8]={a->x,a->y,a->u,a->v,b->x,b->y,b->u,b->v};
        memcpy(key[i].gs,g,sizeof g);memcpy(key[i].xy,xy,sizeof xy);
        key[i].rgba=b->r|(uint32_t)b->g<<8|(uint32_t)b->b<<16|(uint32_t)b->a<<24;
        key[i].stamp=gs_tex0_stamp(s->tex0);
    }
    if(eye_kept[row].ok==2&&!memcmp(key,eye_kept[row].key,sizeof key))return 1;
    memcpy(eye_kept[row].key,key,sizeof key);
    eye_kept[row].ok=1; /* 2 once the row is made */
    return 0;
}
#endif
static void eye_op_run_next(void)
{
    const eye_op *o=&eye_ops[eye_op_done++];
#if GS_VRAM_KEEP
    const unsigned row=((o->s.scissor>>32)&2047)/32; /* (below EYE_ROWS: eye_sprite) */
    if(eye_keep&(1u<<row)){
        /* an eighth sprite: the row is refused, as without this */
        if(++eye_layers[row]>7){eye_keep&=~(1u<<row);eye_kept[row].ok=0;eye_invalid|=1u<<row;}
        return;
    }
    if(!eye_layers[row]&&!(eye_invalid&(1u<<row))){
        memset(eye_scratch[row],0,sizeof eye_scratch[row]);
        if(eye_row_kept(o,row)){eye_keep|=1u<<row;eye_layers[row]=1;gs_kept_eyes++;return;}
        gs_made_eyes++;
    }
#endif
    eye_sprite_run(&o->s,&o->a,&o->b);
}
static void eye_op_run_upto(uint32_t upto)
{
    uint32_t seq;
    while(eye_op_ready(upto,&seq))eye_op_run_next();
}
#endif
