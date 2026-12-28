#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_button_display_static_order.h"
typedef struct F {char trace[32];unsigned n,fail,init;bool bad_visit,bad_array,bad_handle;MarvelOriginalAnimatorRef retained;int32_t values[10];} F;
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define S void*v,uint64_t q
#define H(c) (assert(q==11),hit(v,c))
static bool own(S,unsigned m){assert(m==14633);return H('O');}
static bool reserve(S,int32_t n,MarvelOriginalAnimatedObjectCall*out){F*f=v;assert(n==10);*out=(MarvelOriginalAnimatedObjectCall){f->bad_array?0:20,f->bad_visit?11:21};return H('a');}
static bool handle(S,uint32_t token,MarvelOriginalAnimatorRef*out){F*f=v;assert(token==UINT32_C(0x04003147));*out=f->bad_handle?0:30;return H('h');}
static bool init(S,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef h,const int32_t*values,int32_t count){F*f=v;const int32_t expected[]={2,4,64,128,256,512,1,8,16,32};assert(a->object==20&&a->source_visit==21&&h==30&&count==10&&!memcmp(values,expected,sizeof expected));if(!H('I'))return false;++f->init;memcpy(f->values,values,sizeof f->values);return true;}
static bool store(S,MarvelOriginalAnimatorRef ref){F*f=v;assert(ref==20&&f->init==1);if(!H('S'))return false;f->retained=ref;return true;}
static bool run(F*f){MarvelOriginalButtonDisplayStaticOrderOps o={f,own,reserve,handle,init,store};return marvel_original_button_display_construct_static_order(&o,11);}
int main(void){
    unsigned n=0;F f={0};const char*all="OahIS";
    assert(run(&f)&&!strcmp(f.trace,all)&&f.init==1&&f.retained==20&&f.values[0]==2&&f.values[9]==32);++n;
    for(unsigned i=1;i<=strlen(all);++i){f=(F){.fail=i};assert(!run(&f)&&f.n==i&&!strncmp(f.trace,all,i)&&!f.retained);++n;}
    f=(F){.bad_visit=true};assert(!run(&f)&&!strcmp(f.trace,"Oa")&&!f.init);++n;
    f=(F){.bad_array=true};assert(!run(&f)&&!strcmp(f.trace,"Oa")&&!f.init);++n;
    f=(F){.bad_handle=true};assert(!run(&f)&&!strcmp(f.trace,"Oah")&&!f.init);++n;
    assert(!marvel_original_button_display_construct_static_order(NULL,0));++n;
    printf("PASS %u original ButtonDisplay logical static order cases\n",n);
}
