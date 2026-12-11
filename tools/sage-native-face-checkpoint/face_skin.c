/* Scene E only. The build step authenticates and validates the private
   immutable geometry tables before mapping them into the app. */
#include <stdint.h>
typedef struct { uint32_t target; float v[3]; } Delta;
typedef struct { uint16_t index,n; float base[3]; Delta d[]; } Vertex;
typedef struct { uint32_t magic,version,nv,frames,nt,n; uint8_t w[]; } Face;
extern void skin_model(void *,const float *);
#define TABLE ((const Face * const *)0x992000u)
#define CACHE ((uint16_t *)0x991f90u)
__attribute__((section(".face"),noinline))
void face_skin(uint8_t *mesh,const float *placement,uint32_t actor,uint32_t frame) {
    const Face *a=TABLE[actor];
    if (a && CACHE[actor] != frame+1) {
        CACHE[actor]=frame+1;
        const uint8_t *w=a->w+frame*a->nt;
        const Vertex *v=(const Vertex *)(a->w+((a->frames*a->nt+3)&~3u));
        float *out=*(float **)(mesh+20);
        for (uint32_t n=a->n;n;--n) {
            float x=v->base[0], y=v->base[1], z=v->base[2];
            const Delta *d=v->d,*end=d+v->n;
            for (;d!=end;++d) {
                const float f=((int32_t)w[d->target]-64)*(1.0f/128.0f);
                if (f) {
                    x+=d->v[0]*f;
                    y+=d->v[1]*f;
                    z+=d->v[2]*f;
                }
            }
            float *o=out+v->index*3;
            o[0]=x; o[1]=y; o[2]=z;
            v=(const Vertex *)end;
        }
    }
    skin_model(mesh,placement);
}
