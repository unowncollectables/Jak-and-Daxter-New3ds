/* Source-only camera depth audit: compare native and authored triangle coverage. */
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stddef.h>

typedef struct {float x,y,z;} Vec;
static Vec sub(Vec a, Vec b) { return (Vec){a.x-b.x,a.y-b.y,a.z-b.z}; }
static float dot(Vec a, Vec b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
static Vec cross(Vec a, Vec b) {
    return (Vec){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};
}
static int lower(float x,int w) {
    if (x<0.f) return 0;
    if (x>=(float)w) return w;
    return (int)ceilf(x);
}
static int upper(float x,int w) {
    if (x<0.f) return -1;
    if (x>=(float)w) return w-1;
    return (int)floorf(x);
}
void coast_trace(const Vec *tri, size_t count, const Vec *cam, int nx, int ny,
                 float fov, float *depth, int32_t *index) {
    const Vec eye=cam[0],forward=cam[1],up=cam[2],right=cam[3];
    const float hf=fov*(5.f/3.f), near=.35f,far=450.f;
    for (int q=0;q<nx*ny;++q) { depth[q]=FLT_MAX; index[q]=-1; }
    for (size_t i=0;i<count;++i) {
        Vec g[3]; float x0=FLT_MAX,y0=FLT_MAX,x1=-FLT_MAX,y1=-FLT_MAX;
        int in=0,too_far=0;
        for (int j=0;j<3;++j) {
            Vec v=g[j]=sub(tri[i*3+j],eye);
            float z=dot(v,forward);
            if (z>far) ++too_far;
            if (z<near) continue;
            ++in;
            float x=(dot(v,right)/(z*hf)*.5f+.5f)*(float)nx-.5f;
            float y=(.5f-dot(v,up)/(z*fov)*.5f)*(float)ny-.5f;
            x0=fminf(x,x0); y0=fminf(y,y0); x1=fmaxf(x,x1); y1=fmaxf(y,y1);
        }
        if (!in || too_far==3) continue;
        const int l=in==3?lower(x0,nx):0, r=in==3?upper(x1,nx):nx-1;
        const int t=in==3?lower(y0,ny):0, b=in==3?upper(y1,ny):ny-1;
        if (l>r || t>b) continue;
        Vec e1=sub(g[1],g[0]),e2=sub(g[2],g[0]),q=cross(g[0],e1);
        for (int y=t;y<=b;++y) for (int x=l;x<=r;++x) {
            float h=((x+.5f)*2.f/nx-1.f)*hf,w=(1.f-(y+.5f)*2.f/ny)*fov;
            Vec v={forward.x+right.x*h+up.x*w,forward.y+right.y*h+up.y*w,
                   forward.z+right.z*h+up.z*w};
            Vec p=cross(v,e2);
            float det=dot(e1,p);
            if (fabsf(det)<1e-8f) continue;
            float a=-dot(g[0],p)/det, c=-dot(v,q)/det;
            if (a<0 || c<0 || a+c>1.f) continue;
            float d=-dot(e2,q)/det;
            int j=x+y*nx;
            if (d>=near && d<=far && d<depth[j]) { depth[j]=d; index[j]=(int32_t)i; }
        }
    }
}
