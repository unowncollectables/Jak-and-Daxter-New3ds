#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "gk-training-stock-lift-spline.h"

/* Uniform cubic validation on a clamped three-span spline, with
 * independent Cox-de Boor basis recursion rather than point interpolation. */
static double basis(const float *u,unsigned i,unsigned degree,double t)
{
    if(!degree)return t>=u[i]&&t<u[i+1u];
    const double n=u[i+degree]-u[i],d=u[i+degree+1u]-u[i+1u];
    double sum=0.;
    if(n>0.)sum+=(t-u[i])/n*basis(u,i,degree-1u,t);
    if(d>0.)sum+=(u[i+degree+1u]-t)/d*basis(u,i+1u,degree-1u,t);
    return sum;
}
int main(void)
{
    /* Synthesized test geometry only: native units and high translations. */
    const float k[10]={0.,0.,0.,0.,.28f,.71f,1.,1.,1.,1.};
    float p[6][4]={{-5340000.f,240000.f,4000000.f,1.f},
        {-5340800.f,200000.f,4003000.f,1.f},{-5345000.f,151000.f,4044000.f,1.f},
        {-5343000.f,110000.f,4065000.f,1.f},{-5356000.f,75000.f,4089000.f,1.f},
        {-5350000.f,45000.f,4125000.f,1.f}};
    float out[4];
    for(int step=0;step<=10000;++step){
        const float phase=step/10000.f;
        assert(gk_training_eval_authored_spline(p,k,phase,out));
        assert(out[3]==1.f);
        for(unsigned j=0;j<3u;++j){
            double reference=0.;
            if(step==10000)reference=p[5][j];
            else for(unsigned n=0;n<6u;++n)reference+=p[n][j]*basis(k,n,3u,phase);
            assert(fabs(reference-out[j])<=2.);
        }
    }
    assert(gk_training_eval_authored_spline(p,k,-.25f,out)&&!memcmp(out,p[0],16u));
    assert(gk_training_eval_authored_spline(p,k,1.25f,out)&&!memcmp(out,p[5],16u));
    assert(!gk_training_eval_authored_spline(p,k,NAN,out));
    p[4][2]=NAN;assert(!gk_training_eval_authored_spline(p,k,0.9f,out));p[4][2]=4089000.f;
    const float invalid[10]={0.,0.,0.,0.,.6f,.3f,1.,1.,1.,1.};
    assert(!gk_training_eval_authored_spline(p,invalid,.5f,out));
    puts("PASS: 10,001 phases matched independent cubic basis (within 2 native units), including both exact endpoints.");
}
