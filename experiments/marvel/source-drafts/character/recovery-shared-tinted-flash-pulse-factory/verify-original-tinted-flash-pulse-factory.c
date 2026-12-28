#include "marvel_original_tinted_flash_pulse_factory.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalAnimatorRef R;typedef MarvelTintedPulseFactoryCall FCall;typedef MarvelTintedFlashAnimationCall A;typedef MarvelStatusVisualColor Color;
#define DONE MARVEL_COMPONENT_COMPLETE
#define INC MARVEL_COMPONENT_INCOMPLETE
#define NS MARVEL_COMPONENT_NOT_STARTED
typedef struct F{char trace[64],fail;unsigned n,max_calls,fill_calls,new_arrays,allocations;bool own,bad_conv,bad_ctor_visit,force_negative;int32_t count,mode;float delay;R colors;}F;
static bool st(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->fail!=c;}
static bool own(void*c,const FCall*a){F*f=c;return f->own&&a->source_visit==10&&st(f,'Q');}
static bool max_single(void*c,float x,float y,float*r){F*f=c;assert(y==0);++f->max_calls;*r=x>y?x:y;return st(f,'M');}
static bool rounding(void*c,double x,double*r){F*f=c;*r=ceil(x);return st(f,'C');}
static bool conv(void*c,double x,int32_t*r){F*f=c;if(!st(f,'i')||f->bad_conv||!isfinite(x)||x<(double)INT32_MIN||x>(double)INT32_MAX)return false;*r=f->force_negative?-1:(int32_t)x;return true;}
static bool array(void*c,const FCall*a,int32_t n,R*r){F*f=c;(void)a;f->count=n;++f->new_arrays;*r=70;return st(f,'A')&&n>=0;}
static bool fill(void*c,const FCall*a,R r,const MarvelTintedPulsePlan*p,Color x,int32_t steps){F*f=c;(void)a;assert(r==70&&p->count==f->count&&p->count==2&&p->sample_delay==0.01f&&p->fade_in==0.01f&&p->fade_out==0.01f&&!p->wait&&!p->hold&&x.r==1&&x.g==2&&x.b==3&&x.a==4&&steps==5);++f->fill_calls;return st(f,'F');}
static bool alloc(void*c,const FCall*a,A*v){F*f=c;++f->allocations;*v=(A){80,f->bad_ctor_visit?a->source_visit:20};return st(f,'N');}
static bool ctor_own(void*c,const A*a,unsigned m){F*f=c;return a->animation==80&&a->source_visit==(m==17968?20u:21u)&&(m==17968||m==17972)&&st(f,m==17968?'O':'S');}
static bool object(void*c,const A*a){F*f=c;(void)a;return st(f,'B');}
static bool delay(void*c,const A*a,float x){F*f=c;(void)a;f->delay=x;return st(f,'d');}
static bool mode(void*c,const A*a,int32_t n){F*f=c;(void)a;f->mode=n;return st(f,'m');}
static bool colors_visit(void*c,const A*a,A*v){F*f=c;*v=(A){a->animation,21};return st(f,'v');}
static bool store_colors(void*c,const A*a,R r){F*f=c;(void)a;if(!st(f,'s'))return false;f->colors=r;return true;}
static const MarvelTintedFlashAnimationCtorOps ctor={ctor_own,object,delay,mode,colors_visit,store_colors};
static const MarvelTintedPulseFactoryOps ops={&ctor,own,max_single,rounding,conv,array,fill,alloc};
static const FCall call={10};static const Color color={1,2,3,4};
static F fresh(void){F f={0};f.own=true;return f;}
#define PFX "QMMMMCi"
#define CTOR "NOBdmvSs"
#define CK(p) do{assert(p);++count;}while(0)
static MarvelComponentStatus create(F*f,float a,float b,float c,float d,R*out){return marvel_original_tinted_flash_create_pulse(&ops,f,&call,0,color,a,b,c,d,5,out);}
int main(void){unsigned count=0;F f=fresh();MarvelTintedPulsePlan p={0};R out=99;
 CK(marvel_original_tinted_pulse_plan(&ops,&f,&call,0.01f,0,0.01f,0,&p)==DONE&&p.count==2&&p.sample_delay==0.01f&&f.max_calls==4&&!f.new_arrays&&!strcmp(f.trace,PFX));
 f=fresh();CK(marvel_original_tinted_pulse_plan(&ops,&f,&call,-1,-2,-3,-4,&p)==DONE&&p.count==0&&!p.fade_in&&!p.wait&&!p.fade_out&&!p.hold&&!strcmp(f.trace,PFX));
 f=fresh();f.bad_conv=true;p.count=99;CK(marvel_original_tinted_pulse_plan(&ops,&f,&call,0.01f,0,0,0,&p)==INC&&p.count==99&&!strcmp(f.trace,PFX));
 f=fresh();out=99;CK(create(&f,0.01f,0,0.01f,0,&out)==DONE&&out==80&&f.count==2&&f.fill_calls==1&&f.colors==70&&f.delay==0.01f&&!strcmp(f.trace,PFX "AF" CTOR));
 f=fresh();out=99;CK(create(&f,-1,0,0,0,&out)==DONE&&out==80&&f.count==0&&!f.fill_calls&&f.colors==70&&!strcmp(f.trace,PFX "A" CTOR));
 f=fresh();out=99;f.force_negative=true;CK(create(&f,0.01f,0,0,0,&out)==INC&&out==99&&f.count==-1&&f.new_arrays==1&&!f.allocations&&!strcmp(f.trace,PFX "A"));
 f=fresh();out=99;f.fail='F';CK(create(&f,0.01f,0,0.01f,0,&out)==INC&&out==99&&f.fill_calls==1&&!f.allocations&&!strcmp(f.trace,PFX "AF"));
 f=fresh();out=99;f.bad_ctor_visit=true;CK(create(&f,0.01f,0,0.01f,0,&out)==INC&&out==99&&f.allocations==1&&!strcmp(f.trace,PFX "AFN"));
 f=fresh();out=99;f.fail='s';CK(create(&f,0.01f,0,0.01f,0,&out)==INC&&out==99&&f.allocations==1&&!f.colors&&!strcmp(f.trace,PFX "AF" CTOR));
 f=fresh();out=99;f.own=false;CK(create(&f,0.01f,0,0,0,&out)==NS&&out==99&&!f.n);
 {f=fresh();A a={80,20};CK(marvel_original_tinted_flash_animation_ctor(&ctor,&f,&a,2,0.125f,0)==DONE&&f.mode==2&&f.delay==0.125f&&!f.colors&&!strcmp(f.trace,"OBdmvSs"));}
 {f=fresh();A a={80,21};CK(marvel_original_tinted_flash_animation_set_colors(&ctor,&f,&a,0)==DONE&&!f.colors&&!strcmp(f.trace,"Ss"));}
 printf("PASS %u original TintedFlashAnimation scalar/constructor source cases (no frame generation)\n",count);return 0;}
