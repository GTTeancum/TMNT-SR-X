#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "marvel_original_button_display_retained_metadata.h"
typedef struct F {char trace[32];unsigned n,fail,method;MarvelOriginalAnimatorRef refs[3];MarvelOriginalButtonStyleVec2 vecs[4];MarvelOriginalButtonDisplayPoint points[2];bool bs[3],dirty;MarvelOriginalButtonStyleColor colors[3];float priority;} F;
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
static bool own(A,unsigned m){F*f=v;assert(m==f->method);return H('O');}
static bool read_ref(A,MarvelOriginalButtonDisplayRefField f,MarvelOriginalAnimatorRef*out){F*t=v;*out=t->refs[f];return H('r');}
static bool store_ref(A,MarvelOriginalButtonDisplayRefField f,MarvelOriginalAnimatorRef x){F*t=v;if(!H('R'))return false;t->refs[f]=x;return true;}
static bool read_vec(A,MarvelOriginalButtonDisplayVecField f,MarvelOriginalButtonStyleVec2*out){F*t=v;*out=t->vecs[f];return H('v');}
static bool shadow(A,MarvelOriginalButtonStyleVec2 x){F*f=v;if(!H('V'))return false;f->vecs[3]=x;return true;}
static bool read_point(A,MarvelOriginalButtonDisplayPointField f,MarvelOriginalButtonDisplayPoint*out){F*t=v;*out=t->points[f];return H('p');}
static bool store_point(A,MarvelOriginalButtonDisplayPointField f,MarvelOriginalButtonDisplayPoint x){F*t=v;if(!H('P'))return false;t->points[f]=x;return true;}
static bool read_bool(A,MarvelOriginalButtonDisplayBoolField f,bool*out){F*t=v;*out=t->bs[f];return H('b');}
static bool store_bool(A,MarvelOriginalButtonDisplayBoolField f,bool x){F*t=v;if(!H('B'))return false;t->bs[f]=x;return true;}
static bool read_color(A,MarvelOriginalButtonDisplayDirectColorField f,MarvelOriginalButtonStyleColor*out){F*t=v;*out=t->colors[f];return H('c');}
static bool store_color(A,MarvelOriginalButtonDisplayDirectColorField f,MarvelOriginalButtonStyleColor x){F*t=v;if(!H('C'))return false;t->colors[f]=x;return true;}
static bool read_priority(A,float*out){F*f=v;*out=f->priority;return H('q');}
static bool store_priority(A,float x){F*f=v;if(!H('Q'))return false;f->priority=x;return true;}
static bool dirty(A,bool b){F*f=v;assert(b);if(!H('!'))return false;f->dirty=b;return true;}
static MarvelOriginalButtonDisplayRetainedOps ops(F*f){return(MarvelOriginalButtonDisplayRetainedOps){f,own,read_ref,store_ref,read_vec,shadow,read_point,store_point,read_bool,store_bool,read_color,store_color,read_priority,store_priority,dirty};}
int main(void){
    const MarvelOriginalAnimatedObjectCall a={20,21};unsigned n=0;
    const unsigned refs[]={14600,14608,14614},vecs[]={14569,14570,14573,14590},points[]={14602,14604},bs[]={14575,14577,14579},colors[]={14582,14592,14594};
    for(unsigned i=0;i<3;++i){F f={.method=refs[i]};MarvelOriginalButtonDisplayRetainedOps o=ops(&f);MarvelOriginalAnimatorRef out=99;
        assert(marvel_original_button_display_get_retained_ref(&o,&a,(MarvelOriginalButtonDisplayRefField)i,&out)&&!out&&!strcmp(f.trace,"Or"));++n;
        f=(F){.method=refs[i]+1};o=ops(&f);assert(marvel_original_button_display_set_retained_ref(&o,&a,(MarvelOriginalButtonDisplayRefField)i,40+i)&&f.refs[i]==40+i&&f.dirty==(i==2)&&!strcmp(f.trace,i==2?"OR!":"OR"));++n;
        f.method=refs[i];assert(marvel_original_button_display_get_retained_ref(&o,&a,(MarvelOriginalButtonDisplayRefField)i,&out)&&out==40+i);++n;
        f.method=refs[i]+1;assert(marvel_original_button_display_set_retained_ref(&o,&a,(MarvelOriginalButtonDisplayRefField)i,0)&&!f.refs[i]);++n;
    }
    for(unsigned i=1;i<=3;++i){F f={.method=14615,.fail=i};MarvelOriginalButtonDisplayRetainedOps o=ops(&f);assert(!marvel_original_button_display_set_retained_ref(&o,&a,MARVEL_BUTTON_DISPLAY_FONT_ID,55)&&f.n==i&&!f.dirty&&f.refs[2]==(i==3?55u:0u));++n;}
    for(unsigned i=0;i<4;++i){F f={.method=vecs[i]};f.vecs[i]=(MarvelOriginalButtonStyleVec2){-3.25f,5.5f};MarvelOriginalButtonDisplayRetainedOps o=ops(&f);MarvelOriginalButtonStyleVec2 out={0};assert(marvel_original_button_display_get_retained_vec(&o,&a,(MarvelOriginalButtonDisplayVecField)i,&out)&&out.x==-3.25f&&out.y==5.5f&&!strcmp(f.trace,"Ov"));++n;}
    F f={.method=14591};MarvelOriginalButtonDisplayRetainedOps o=ops(&f);assert(marvel_original_button_display_set_shadow_offset(&o,&a,(MarvelOriginalButtonStyleVec2){-3,4})&&f.vecs[3].x==-3&&!f.dirty);++n;
    for(unsigned i=0;i<2;++i){f=(F){.method=points[i]+1};o=ops(&f);MarvelOriginalButtonDisplayPoint out={0};assert(marvel_original_button_display_set_retained_point(&o,&a,(MarvelOriginalButtonDisplayPointField)i,(MarvelOriginalButtonDisplayPoint){INT32_MIN,INT32_MAX})&&!f.dirty);++n;
        f.method=points[i];assert(marvel_original_button_display_get_retained_point(&o,&a,(MarvelOriginalButtonDisplayPointField)i,&out)&&out.x==INT32_MIN&&out.y==INT32_MAX&&!strcmp(f.trace,"OPOp"));++n;}
    for(unsigned i=0;i<3;++i){f=(F){.method=bs[i]+1};o=ops(&f);bool out=false;assert(marvel_original_button_display_set_retained_bool(&o,&a,(MarvelOriginalButtonDisplayBoolField)i,true)&&!f.dirty);++n;
        f.method=bs[i];assert(marvel_original_button_display_get_retained_bool(&o,&a,(MarvelOriginalButtonDisplayBoolField)i,&out)&&out&&!strcmp(f.trace,"OBOb"));++n;}
    for(unsigned i=0;i<3;++i){f=(F){.method=colors[i]+1};o=ops(&f);MarvelOriginalButtonStyleColor out={0};assert(marvel_original_button_display_set_direct_color(&o,&a,(MarvelOriginalButtonDisplayDirectColorField)i,(MarvelOriginalButtonStyleColor){UINT32_MAX})&&!f.dirty);++n;
        f.method=colors[i];assert(marvel_original_button_display_get_direct_color(&o,&a,(MarvelOriginalButtonDisplayDirectColorField)i,&out)&&out.packed==UINT32_MAX&&!strcmp(f.trace,"OCOc"));++n;}
    f=(F){.method=14607};o=ops(&f);assert(marvel_original_button_display_set_render_priority(&o,&a,-1.25f)&&!f.dirty);++n;
    f.method=14606;float out=0;assert(marvel_original_button_display_get_render_priority(&o,&a,&out)&&out==-1.25f&&!strcmp(f.trace,"OQOq"));++n;
    f=(F){0};o=ops(&f);MarvelOriginalAnimatorRef bad=0;assert(!marvel_original_button_display_get_retained_ref(&o,&a,(MarvelOriginalButtonDisplayRefField)99,&bad)&&!f.n);++n;
    printf("PASS %u original ButtonDisplay retained logical metadata cases\n",n);
}
