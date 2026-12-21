#include "background-collision.h"
#include <math.h>
#include <string.h>

static uint16_t le16(const uint8_t *p) {
    return (uint16_t)(p[0] | ((uint16_t)p[1]<<8));
}
static uint32_t le32(const uint8_t *p) {
    return p[0] | ((uint32_t)p[1]<<8) | ((uint32_t)p[2]<<16) | ((uint32_t)p[3]<<24);
}
typedef struct { uint8_t i[3], pat; } FaceCode;

static bool parse(const JakBackgroundFragment *f, FaceCode *codes) {
    const uint8_t *cur=f->bytes+f->vertex_bytes;
    const uint8_t *const end=cur+f->strip_bytes, *const pat=end;
    unsigned count=0;
    while(cur<end) {
        unsigned a=*cur++;
        if(a>=128) return count==f->face_count;
        if(end-cur<2) return false;
        unsigned b=*cur++, c=*cur++;
        if(a>=f->vertex_count||b>=128||b>=f->vertex_count||c>=128||c>=f->vertex_count||
           count>=f->face_count||pat[count]>=f->surface_count) return false;
        codes[count]=(FaceCode){{a,b,c},pat[count]};
        ++count;
        bool flipped=false;
        for(;;) {
            if(cur==end)return false;
            unsigned token=*cur++;
            if(token==0)break;
            /* The sign chooses whether to advance the leading vertex.
               Magnitude encodes the next vertex plus one. */
            if(token<128) { a=b; flipped=!flipped; }
            unsigned d=(token<128?token:256-token)-1;
            b=c;c=d;
            if(c>=f->vertex_count||count>=f->face_count||pat[count]>=f->surface_count)return false;
            codes[count]=(FaceCode){{flipped?c:a,b,flipped?a:c},pat[count]};
            ++count;
        }
    }
    return false;
}

typedef struct {
    FaceCode codes[512];
    float points[255][3];
    int32_t icoord[255][3];
} PreparedBackground;

static bool valid_background(const JakBackgroundFragment *f,const JakBackgroundQuery *q,
                             JakBackgroundSink sink)
{
    if(!f||!q||!sink||!f->bytes||!f->surface_lut||!f->surface_count||
       !f->vertex_count||f->vertex_count>255||!f->face_count||f->face_count>512||
       6u*f->vertex_count>f->vertex_bytes||
       (size_t)f->vertex_bytes+f->strip_bytes+f->face_count>f->size)return false;
    return true;
}

static bool prepare_background(const JakBackgroundFragment *f,PreparedBackground *p)
{
    FaceCode *codes=p->codes;
    float (*points)[3]=p->points;
    int32_t (*icoord)[3]=p->icoord;
    if(!parse(f,codes))return false;
    for(unsigned i=0;i<f->vertex_count;++i) {
        float world[3];
        for(unsigned j=0;j<3;++j) {
            /* ULP at the PS2 float bias 0x4d000000 is 16. Keep float
               subtract order to match the original packed vertex path. */
            const float bias=134217728.0f;
            world[j]=(bias+16.0f*le16(f->bytes+6*i+2*j))-(bias-(float)f->base[j]);
        }
        for(unsigned j=0;j<3;++j) {
            float v=world[j];
            if(f->instance_matrix) {
                const int16_t *m=f->instance_matrix;
                v=(64.0f*m[12+j]+f->instance_center[j])+
                  world[0]*(m[j]/4096.0f)+world[1]*(m[4+j]/4096.0f)+world[2]*(m[8+j]/4096.0f);
            }
            if(!isfinite(v)||v<-2147483648.0f||v>=2147483648.0f)return false;
            points[i][j]=v;
            icoord[i][j]=(int32_t)v;
        }
    }
    return true;
}

static bool emit_background(const JakBackgroundFragment *f,const JakBackgroundQuery *q,
                            JakBackgroundSink sink,void *context,const PreparedBackground *p)
{
    const FaceCode *codes=p->codes;
    const float (*points)[3]=p->points;
    const int32_t (*icoord)[3]=p->icoord;
    for(unsigned i=0;i<f->face_count;++i) {
        const FaceCode *c=codes+i;
        const uint32_t surface=le32(f->surface_lut+4u*c->pat);
        if(surface&q->ignore)continue;
        bool outside=false;
        for(unsigned j=0;j<3;++j) {
            int32_t a=icoord[c->i[0]][j],b=icoord[c->i[1]][j],d=icoord[c->i[2]][j];
            if((a>q->hi[j]&&b>q->hi[j]&&d>q->hi[j])||(a<q->lo[j]&&b<q->lo[j]&&d<q->lo[j])){
                outside=true;break;
            }
        }
        if(outside)continue;
        JakBackgroundFace face={.surface=surface};
        for(unsigned j=0;j<3;++j) {
            memcpy(face.v[j],points[c->i[j]],3*sizeof(float));
            face.v[j][3]=1.0f;
        }
        sink(&face,context);
    }
    return true;
}

bool jak_background_query(const JakBackgroundFragment *f,const JakBackgroundQuery *q,
                          JakBackgroundSink sink,void *context)
{
    if(!valid_background(f,q,sink))return false;
    PreparedBackground p;
    return prepare_background(f,&p)&&emit_background(f,q,sink,context,&p);
}

/* Fixed fragments only. Store the input bytes rather than assuming a guest
 * address cannot be overwritten by a level reload. Query, surface LUT and
 * collision consumer remain live; the packed tie transform is never cached. */
enum { BG_PREP_SLOTS=8, BG_PACKED_LIMIT=4080 };
typedef struct {
    const uint8_t *address;
    size_t size;
    unsigned vertex_count, vertex_bytes, strip_bytes, face_count; size_t surface_count;
    int32_t base[3];
    uint8_t packed[BG_PACKED_LIMIT];
    PreparedBackground prepared;
} CachedBackground;
static CachedBackground bg_prepared[BG_PREP_SLOTS];
static unsigned bg_prepared_next;
static bool bg_prepared_active;

bool jak_background_query_fixed(const JakBackgroundFragment *f,const JakBackgroundQuery *q,
                                JakBackgroundSink sink,void *context)
{
    if(!valid_background(f,q,sink))return false;
    if(f->instance_matrix||f->size>BG_PACKED_LIMIT||bg_prepared_active)
        return jak_background_query(f,q,sink,context);
    CachedBackground *p=NULL;
    for(unsigned i=0;i<BG_PREP_SLOTS;++i){
        CachedBackground *c=&bg_prepared[i];
        if(c->address==f->bytes&&c->size==f->size&&c->vertex_count==f->vertex_count&&
           c->vertex_bytes==f->vertex_bytes&&c->strip_bytes==f->strip_bytes&&
           c->face_count==f->face_count&&c->surface_count==f->surface_count&&
           !memcmp(c->base,f->base,sizeof(c->base))&&!memcmp(c->packed,f->bytes,f->size)){
            p=c;break;
        }
    }
    if(!p){
        p=&bg_prepared[bg_prepared_next];
        bg_prepared_next=(bg_prepared_next+1u)%BG_PREP_SLOTS;
        p->address=NULL; /* Invalid data must not leave a partially replaced entry. */
        if(!prepare_background(f,&p->prepared))return false;
        p->size=f->size;p->vertex_count=f->vertex_count;p->vertex_bytes=f->vertex_bytes;
        p->strip_bytes=f->strip_bytes;p->face_count=f->face_count;p->surface_count=f->surface_count;
        memcpy(p->base,f->base,sizeof(p->base));memcpy(p->packed,f->bytes,f->size);
        p->address=f->bytes;
    }
    bg_prepared_active=true;
    const bool ok=emit_background(f,q,sink,context,&p->prepared);
    bg_prepared_active=false;
    return ok;
}
