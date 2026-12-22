/* ARM-side leaves for the original Jak 1 ledge search. The PS2 VU methods
 * use guest-layout collision buffers. Keep that layout, the original
 * filter/order/limits, and the existing GOAL collision checks and events.
 * No stage-specific geometry or movement adjustment belongs here.
 *
 * Reference: pinned OpenGOAL game/mips2c/jak1_functions/collide_edge_grab.cpp,
 * methods 16, 15 and 18 on collide-edge-work and method 10 on the hold list.
 */
#include "gk-native-edge-work.h"
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum {
    WORK_VERTS=640, WORK_EDGES=1664, WORK_TRIS=6272, WORK_LIST=7808,
    MAX_VERTS=64, MAX_EDGES=96, MAX_TRIS=48, VERT_SIZE=16,
    EDGE_SIZE=48, ET_SIZE=32, CACHE_TRIS=4908, CT_SIZE=64,
    MAX_CACHE_TRIS=461, HOLD_SIZE=48, HOLD_MAX=32,
    LIST_ITEMS=16, LIST_ATTEMPTS=1552
};
typedef struct { float x,y,z,w; } vec4;
typedef struct { uint8_t *ee; size_t bytes; } mem;
static bool span(mem m,uint32_t p,size_t n) {
    return m.ee && p>=0x10000 && !(p&3) && (size_t)p<=m.bytes && n<=m.bytes-p;
}
static uint32_t rd(mem m,uint32_t p) {
    uint32_t v=0; if(span(m,p,4)) memcpy(&v,m.ee+p,4); return v;
}
static void wr(mem m,uint32_t p,uint32_t v) {
    if(span(m,p,4)) memcpy(m.ee+p,&v,4);
}
static float rf(mem m,uint32_t p) {
    float v=0; if(span(m,p,4)) memcpy(&v,m.ee+p,4); return v;
}
static vec4 rv(mem m,uint32_t p) {
    vec4 v={0}; if(span(m,p,16)) memcpy(&v,m.ee+p,16); return v;
}
static void wv(mem m,uint32_t p,vec4 v) {
    if(span(m,p,16)) memcpy(m.ee+p,&v,16);
}
static bool finite3(vec4 v) { return isfinite(v.x) && isfinite(v.y) && isfinite(v.z); }
static vec4 add(vec4 a,vec4 b) { return (vec4){a.x+b.x,a.y+b.y,a.z+b.z,1.f}; }
static vec4 sub(vec4 a,vec4 b) { return (vec4){a.x-b.x,a.y-b.y,a.z-b.z,0.f}; }
static vec4 mul(vec4 a,float f) { return (vec4){a.x*f,a.y*f,a.z*f,0.f}; }
static float dot(vec4 a,vec4 b) { return (a.x*b.x+a.y*b.y)+a.z*b.z; }
static vec4 cross(vec4 a,vec4 b) { return (vec4){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x,1.f}; }
static bool unit(vec4 *v) {
    float q=dot(*v,*v);
    if(!(q>0.f)||!isfinite(q)) return false;
    float w=v->w; *v=mul(*v,1.f/sqrtf(q)); v->w=w;
    return finite3(*v);
}

/* The original vector truncation and integer-box comparison admit faces
 * that touch a boundary; do not replace it with a floating AABB test. */
static bool intersects(vec4 a,vec4 b,vec4 c,mem m,uint32_t w) {
    float low[3]={fminf(a.x,fminf(b.x,c.x)),fminf(a.y,fminf(b.y,c.y)),fminf(a.z,fminf(b.z,c.z))};
    float high[3]={fmaxf(a.x,fmaxf(b.x,c.x)),fmaxf(a.y,fmaxf(b.y,c.y)),fmaxf(a.z,fmaxf(b.z,c.z))};
    for(unsigned k=0;k<3;k++) {
        if(low[k]<-1073741824.f||high[k]>1073741824.f) return false;
        if((int32_t)low[k]>(int32_t)rd(m,w+112+4*k) ||
           (int32_t)high[k]<(int32_t)rd(m,w+96+4*k)) return false;
    }
    return true;
}

void gk_edge_collect_tris(uint8_t *ee,size_t size,uint32_t w) {
    mem m={ee,size};
    if(!span(m,w,WORK_LIST)) return;
    wr(m,w+16,0);
    uint32_t cache=rd(m,w), count=rd(m,cache), found=0;
    if(count>MAX_CACHE_TRIS) count=MAX_CACHE_TRIS;
    if(!span(m,cache,CACHE_TRIS+(size_t)count*CT_SIZE)) return;
    for(uint32_t i=0;i<count && found<MAX_TRIS;i++) {
        uint32_t ct=cache+CACHE_TRIS+i*CT_SIZE, pat=rd(m,ct+48);
        uint32_t mode=pat&56;
        if((mode!=0 && mode!=16)||(pat&5)||((pat>>14)&63)==2) continue;
        vec4 a=rv(m,ct),b=rv(m,ct+16),c=rv(m,ct+32);
        if(!finite3(a)||!finite3(b)||!finite3(c)||!intersects(a,b,c,m,w)) continue;
        vec4 normal=cross(sub(b,a),sub(c,a));
        if(!unit(&normal)||normal.y<0.707f) continue;
        uint32_t et=w+WORK_TRIS+found++*ET_SIZE;
        wr(m,et,ct); wv(m,et+16,normal);
    }
    wr(m,w+16,found);
}

static uint32_t find_vert(mem m,uint32_t w,vec4 p) {
    uint32_t n=rd(m,w+8), start=w+WORK_VERTS;
    if(n>MAX_VERTS||!finite3(p)) return 0;
    for(uint32_t i=0;i<n;i++) {
        vec4 d=sub(rv(m,start+i*VERT_SIZE),p);
        if(dot(d,d)<=1677.7216f) return start+i*VERT_SIZE;
    }
    if(n==MAX_VERTS) return 0;
    wv(m,start+n*VERT_SIZE,p); wr(m,w+8,n+1);
    return start+n*VERT_SIZE;
}

static bool push_edge(mem m,uint32_t w,vec4 origin,uint32_t t,
                      uint32_t a,uint32_t b,uint32_t nil) {
    uint32_t n=rd(m,w+12),start=w+WORK_EDGES;
    if(n>MAX_EDGES) return false;
    for(uint32_t i=0;i<n;i++) {
        uint32_t q=start+i*EDGE_SIZE;
        if(rd(m,q+8)==b && rd(m,q+12)==a) {
            /* Shared opposite-facing sides are interior, not a handhold. */
            wr(m,q,0); return true;
        }
    }
    if(n==MAX_EDGES) return false;
    uint32_t q=start+n*EDGE_SIZE;
    wr(m,w+12,n+1); wr(m,q,nil); wr(m,q+4,t); wr(m,q+8,a); wr(m,q+12,b);
    vec4 p=rv(m,a),dir=sub(rv(m,b),p);
    vec4 out={-dir.z,0.f,dir.x,1.f};
    vec4 away=sub(origin,p);
    if(dot(out,away)<0.f||!unit(&out)||!unit(&dir)) {
        wr(m,q,0);
        return true;
    }
    dir.w=1.f; wv(m,q+16,out); wv(m,q+32,dir);
    return true;
}

void gk_edge_collect_edges(uint8_t *ee,size_t size,uint32_t w,uint32_t nil) {
    mem m={ee,size};
    if(!span(m,w,WORK_LIST)) return;
    wr(m,w+8,0); wr(m,w+12,0);
    uint32_t shape=rd(m,w+4),n=rd(m,w+16);
    if(!span(m,shape,28)||n>MAX_TRIS) return;
    vec4 origin=rv(m,shape+12);
    if(!finite3(origin)) return;
    for(uint32_t i=0;i<n;i++) {
        uint32_t t=w+WORK_TRIS+i*ET_SIZE,ct=rd(m,t);
        if(!span(m,ct,CT_SIZE)) continue;
        uint32_t a=find_vert(m,w,rv(m,ct)), b=find_vert(m,w,rv(m,ct+16)),
                 c=find_vert(m,w,rv(m,ct+32));
        if(!a||!b||!c) return;
        if(!push_edge(m,w,origin,t,a,b,nil)||!push_edge(m,w,origin,t,b,c,nil)||
           !push_edge(m,w,origin,t,c,a,nil)) return;
    }
}

void gk_edge_add_hold(uint8_t *ee,size_t size,uint32_t l,uint32_t item,uint32_t nil) {
    mem m={ee,size};
    if(!span(m,l,LIST_ATTEMPTS+HOLD_MAX*16)||!span(m,item,HOLD_SIZE)) return;
    uint32_t tried=rd(m,l+4);
    if(tried<HOLD_MAX) { wv(m,l+LIST_ATTEMPTS+tried*16,rv(m,item+16)); wr(m,l+4,tried+1); }
    float rating=rf(m,item+4);
    if(!isfinite(rating)) return;
    uint32_t link=l+8;
    for(unsigned k=0;k<=HOLD_MAX;k++) {
        uint32_t old=rd(m,link);
        if((old==nil)||(!old)||!span(m,old,HOLD_SIZE)) {
            wr(m,link,item); wr(m,item,nil); return;
        }
        if(old==item) return;
        if(rating<rf(m,old+4)) { wr(m,link,item); wr(m,item,old); return; }
        link=old;
    }
}

static bool split_candidate(mem m,uint32_t w,uint32_t l,uint32_t item,
                            uint32_t edge,vec4 p,vec4 delta,int sign,
                            int stage,uint32_t nil,gk_edge_invoke call,void *ctx) {
    uint32_t end=rd(m,edge+(sign>0?12:8));
    if(!span(m,end,16)||!span(m,item,HOLD_SIZE)) return false;
    /* Compare along the existing unit edge, not globally along X. */
    if(dot(sub(rv(m,end),p),delta)*(float)sign<0.f) return false;
    wv(m,item+16,p);
    if(call(ctx,17,w,item,edge)==nil) return false;
    gk_edge_add_hold(m.ee,m.bytes,l,item,nil);
    m.ee[item+8]=(uint8_t)(int8_t)(sign*(stage+1));
    return true;
}

uint32_t gk_edge_find_hold(uint8_t *ee,size_t size,uint32_t w,uint32_t l,
                          uint32_t info,uint32_t nil,gk_edge_invoke call,void *ctx) {
    mem m={ee,size};
    if(!call||!span(m,w,WORK_LIST)||!span(m,l,LIST_ATTEMPTS+HOLD_MAX*16)||!span(m,info,320)) return nil;
    for(unsigned i=0;i<16;i++) {
        uint32_t curr=rd(m,l+8);
        if(curr==nil||!span(m,curr,HOLD_SIZE)) return nil;
        if(call(ctx,19,w,curr,info)!=nil) return nil+8u;
        uint32_t edge=rd(m,curr+12);
        int split=(int)(int8_t)m.ee[curr+8];
        wr(m,l+8,rd(m,curr));
        if(split<-1||split>1||!span(m,edge,EDGE_SIZE)) continue;
        unsigned stage=(unsigned)(split<0?-split:split);
        float step=rf(m,w+168+4*stage);
        vec4 center=rv(m,curr+16),delta=mul(rv(m,edge+32),step);
        if(!isfinite(step)||!finite3(center)||!finite3(delta)) continue;
        if(split>0) {
            split_candidate(m,w,l,curr,edge,add(center,delta),delta,1,split,nil,call,ctx);
        } else if(split<0) {
            split_candidate(m,w,l,curr,edge,sub(center,delta),delta,-1,-split,nil,call,ctx);
        } else {
            bool plus=split_candidate(m,w,l,curr,edge,add(center,delta),delta,1,0,nil,call,ctx);
            if(plus) {
                uint32_t n=rd(m,l);
                if(n>=HOLD_MAX) continue;
                curr=l+LIST_ITEMS+n*HOLD_SIZE;
            }
            if(split_candidate(m,w,l,curr,edge,sub(center,delta),delta,-1,0,nil,call,ctx) && plus)
                wr(m,l,rd(m,l)+1);
        }
    }
    return nil;
}
