#ifndef GK_AUTHORED_TRAINING_RIPPLE_H
#define GK_AUTHORED_TRAINING_RIPPLE_H
#include <math.h>
#include <stdint.h>

enum { GKT_WAVE_COUNT=3 };
typedef struct { float scale,xdiv,zdiv,speed; } GktWave;
static const GktWave gkt_training_pond[GKT_WAVE_COUNT]={
    {40.f,1.f,0.f,1.5f},{40.f,-1.f,1.f,1.5f},{20.f,5.f,3.f,.75f}
};
typedef struct {
    float xbase,zbase,step,angle; /* original merc effect metadata, in GOAL units */
} GktRippleGrid;
typedef struct { float sine[GKT_WAVE_COUNT],cosine[GKT_WAVE_COUNT]; } GktRippleBasis;
static inline float gkt_lerp(float a,float b,float t){return a+t*(b-a);}
static inline float gkt_turn(float angle){return angle*(6.2831853071795864769f/65536.f);}
static inline void gkt_grid_angles(const GktWave *wave,float x,float z,float *out_s,float *out_c)
{
    float ix=truncf(x),iz=truncf(z);
    float s[4],c[4];
    for(unsigned i=0;i<4;++i)
    {
        float ds=ix+(float)(i&1u),dt=iz+(float)(i>>1);
        float a=gkt_turn(4096.f*(wave->xdiv*ds+wave->zdiv*dt));
        s[i]=sinf(a);c[i]=cosf(a);
    }
    *out_s=gkt_lerp(gkt_lerp(s[0],s[1],x-ix),gkt_lerp(s[2],s[3],x-ix),z-iz);
    *out_c=gkt_lerp(gkt_lerp(c[0],c[1],x-ix),gkt_lerp(c[2],c[3],x-ix),z-iz);
}
static inline GktRippleBasis gkt_make_basis(GktRippleGrid g,float localx,float localz)
{
    float c=cosf(gkt_turn(g.angle)),s=sinf(gkt_turn(g.angle));
    const float x=(localx*c-localz*s-g.xbase)/g.step;
    const float z=(localz*c+localx*s-g.zbase)/g.step;
    GktRippleBasis out;
    for(unsigned i=0;i<GKT_WAVE_COUNT;++i)
        gkt_grid_angles(&gkt_training_pond[i],x,z,out.sine+i,out.cosine+i);
    return out;
}
static inline uint16_t gkt_advance_phase(uint16_t p,const GktWave *w,float frames)
{
    float length=sqrtf(w->xdiv*w->xdiv+w->zdiv*w->zdiv);
    float delta=-4096.f*w->speed*length/60.f;
    return (uint16_t)(int32_t)((float)p+frames*delta);
}
static inline float gkt_pond_height(const GktRippleBasis *b,const float s[GKT_WAVE_COUNT],
                                    const float c[GKT_WAVE_COUNT],float faded_world_m)
{
    float h=0.f;
    /* Linear interpolation is distributed across the three original
       cosines; their total possible magnitude is <127 even before clipping. */
    for(unsigned i=0;i<GKT_WAVE_COUNT;++i)
        h+=gkt_training_pond[i].scale*(c[i]*b->cosine[i]-s[i]*b->sine[i]);
    return h*faded_world_m/128.f;
}
#endif
