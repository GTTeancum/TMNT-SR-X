#include "marvel_original_paris_lerp.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
typedef struct F{unsigned calls,arity;float x,y,z;bool fail;}F;
static bool v2(void *p,float x,float y,MarvelOriginalVector2 *out){F*f=p;++f->calls;assert(f->arity==2&&x==f->x&&y==f->y);if(f->fail)return false;*out=(MarvelOriginalVector2){x,y};return true;}
static bool v3(void *p,float x,float y,float z,MarvelOriginalVector3 *out){F*f=p;++f->calls;assert(f->arity==3&&x==f->x&&y==f->y&&z==f->z);if(f->fail)return false;*out=(MarvelOriginalVector3){x,y,z};return true;}
int main(void){unsigned n=0;
#define C(x) do{assert(x);++n;}while(0)
 C(marvel_original_paris_lerp(2.,10.,0.)==2.f);C(marvel_original_paris_lerp(2.,10.,1.)==10.f);C(marvel_original_paris_lerp(2.,10.,.25)==4.f);C(marvel_original_paris_lerp(2.,10.,-1.)==-6.f);C(marvel_original_paris_lerp(2.,10.,2.)==18.f);C(marvel_original_paris_lerp(10.,2.,.25)==8.f);C(marvel_original_paris_lerp(100000000.,100000001.,16.)==100000016.f);C(isnan(marvel_original_paris_lerp(NAN,1.,.5)));C(isnan(marvel_original_paris_lerp(1.,INFINITY,0.)));C(isinf(marvel_original_paris_lerp(1.,INFINITY,.5)));C(marvel_original_range_lerp(3.f,7.f,.5f)==5.f);C(marvel_original_range_lerp(7.f,3.f,2.f)==-1.f);
 MOOriginalParisLerpOps ops={v2,v3},missing={0}; F f={.arity=2,.x=3.f,.y=5.f};MarvelOriginalVector2 a={1.f,9.f},b={5.f,1.f},out={-99.f,-99.f};
 C(marvel_original_paris_lerp_v2(&ops,&f,a,b,.5,&out)&&out.x==3.f&&out.y==5.f&&f.calls==1);f.fail=true;out.x=-99.f;C(!marvel_original_paris_lerp_v2(&ops,&f,a,b,.5,&out)&&out.x==-99.f&&f.calls==2);C(!marvel_original_paris_lerp_v2(&missing,&f,a,b,.5,&out)&&f.calls==2);C(!marvel_original_paris_lerp_v2(&ops,&f,a,b,.5,NULL)&&f.calls==2);
 MarvelOriginalVector3 x={1.f,3.f,7.f},y={5.f,9.f,-1.f},z={-99.f,-99.f,-99.f};f=(F){.arity=3,.x=9.f,.y=15.f,.z=-9.f};C(marvel_original_paris_lerp_v3(&ops,&f,x,y,2.,&z)&&z.x==9.f&&z.y==15.f&&z.z==-9.f&&f.calls==1);f.fail=true;z.z=-99.f;C(!marvel_original_paris_lerp_v3(&ops,&f,x,y,2.,&z)&&z.z==-99.f&&f.calls==2);C(!marvel_original_paris_lerp_v3(&missing,&f,x,y,2.,&z)&&f.calls==2);C(!marvel_original_paris_lerp_v3(&ops,&f,x,y,2.,NULL)&&f.calls==2);
 printf("original Paris Lerp %u checks PASS\n",n);return 0;
}
