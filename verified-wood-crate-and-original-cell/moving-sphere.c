#include <stdbool.h>
#include <math.h>
#include <string.h>
typedef struct {float x,y,z;} V;
static V sub(V a,V b){return (V){a.x-b.x,a.y-b.y,a.z-b.z};}
static V add(V a,V b){return (V){a.x+b.x,a.y+b.y,a.z+b.z};}
static V scale(V a,float s){return (V){a.x*s,a.y*s,a.z*s};}
static float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static V cross(V a,V b){return (V){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static V readv(const float p[4]){return (V){p[0],p[1],p[2]};}
static void writev(float p[4],V a){p[0]=a.x;p[1]=a.y;p[2]=a.z;p[3]=1;}
static float entering_root(V p,V v,float rr) {
    float a=dot(v,v), b=dot(p,v), c=dot(p,p)-rr;
    if(!(b<0)||!(a>0))return 2;
    if(c<=0)return 0;
    float d=b*b-a*c;
    if(!(d>=0))return 2;
    /* Equivalent root without cancellation for near-contact sweeps. */
    return c/(-b+sqrtf(d));
}
static bool in_triangle(V q,const V p[3],V n) {
    for(unsigned i=0;i<3;++i)if(dot(cross(sub(p[(i+1)%3],p[i]),sub(q,p[i])),n)<0)return false;
    return true;
}
/* The native caller distinguishes touch and solid policy. Return the
 * authored face normal, never a side-adjusted or radial normal. A center
 * already in the face slab can report u=0; only the caller decides which
 * side and motion are allowed for a solid collision. */
float jak_sweep_sphere_triangle(const float start[4],const float dir[4],float radius,
                                const float vertices[3][4],float hit[4],float normal[4]) {
    if(!isfinite(radius)||radius<0)return -1;
    V p[3]={readv(vertices[0]),readv(vertices[1]),readv(vertices[2])};
    V o=readv(start), v=readv(dir);
    float u=2; V at={0};
    V n=cross(sub(p[1],p[0]),sub(p[2],p[0]));
    float lensq=dot(n,n), rr=radius*radius;
    if(!(lensq>0)||!isfinite(lensq))return -1;
    n=scale(n,1/sqrtf(lensq));
    const float height=dot(sub(o,p[0]),n), slope=dot(v,n);
    float t_face=2.f;
    if(fabsf(height)<=radius)t_face=0.f;
    else if(height>radius&&slope<0.f)t_face=(radius-height)/slope;
    else if(height< -radius&&slope>0.f)t_face=(-radius-height)/slope;
    if(t_face>=0.f&&t_face<=1.f){
        const V center=add(o,scale(v,t_face));
        const V q=sub(center,scale(n,dot(sub(center,p[0]),n)));
        if(in_triangle(q,p,n)){u=t_face;at=q;}
    }
    for(unsigned i=0;i<3;++i) {
        const V a=p[i], edge=sub(p[(i+1)%3],a), rel=sub(o,a);
        const float e2=dot(edge,edge);
        if(e2>0) {
            float q0=dot(rel,edge)/e2,qv=dot(v,edge)/e2;
            float t=entering_root(sub(rel,scale(edge,q0)),sub(v,scale(edge,qv)),rr);
            float q=q0+qv*t;
            if(t>=0&&t<=1&&t<u&&q>0&&q<1) {
                V surface=add(a,scale(edge,q)), radial=sub(add(o,scale(v,t)),surface);
                float d=dot(radial,radial);
                if(d>0){u=t;at=surface;}
            }
        }
        float t=entering_root(rel,v,rr);
        if(t>=0&&t<=1&&t<u) {
            V radial=sub(add(o,scale(v,t)),a);float d=dot(radial,radial);
            if(d>0){u=t;at=a;}
        }
    }
    if(u>1)return -1;
    writev(hit,at);writev(normal,n);return u;
}
