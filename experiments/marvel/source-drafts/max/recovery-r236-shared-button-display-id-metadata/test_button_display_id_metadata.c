#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "marvel_original_button_display_id_metadata.h"
typedef struct F {char trace[48];unsigned n,fail,method;bool null_array,null_icon,bad_bit_visit,bad_id_visit,dirty;int32_t index,length;MarvelOriginalAnimatorRef value;MarvelOriginalButtonDisplayArrayField field;} F;
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
#define I void*v,const MarvelOriginalAnimationIDCall*q
#define Q(c) (assert(q->id==40&&q->source_visit==31),hit(v,c))
static bool own(A,unsigned m){F*f=v;assert(a->object==20);if(m==14624){assert(a->source_visit==22);return hit(f,'b');}assert(m==f->method&&a->source_visit==21);return H('O');}
static bool array(A,MarvelOriginalButtonDisplayArrayField f,MarvelOriginalAnimatorRef*out){F*t=v;t->field=f;*out=t->null_array?0:30;return H('a');}
static bool bitvisit(A,MarvelOriginalAnimatedObjectCall*out){F*f=v;*out=(MarvelOriginalAnimatedObjectCall){20,f->bad_bit_visit?21:22};return H('v');}
static bool store(A,MarvelOriginalButtonDisplayArrayField f,MarvelOriginalAnimatorRef arr,int32_t i,MarvelOriginalAnimatorRef val){F*t=v;assert(f==t->field&&arr==30);t->index=i;if(!H('S')||i<0||i>=t->length)return false;t->value=val;return true;}
static bool read_icon(A,MarvelOriginalAnimatorRef arr,int32_t i,MarvelOriginalAnimationIDRef*out){F*f=v;assert(arr==30&&f->field==MARVEL_BUTTON_DISPLAY_ICON_ID);f->index=i;*out=f->null_icon?0:40;return H('r')&&i>=0&&i<f->length;}
static bool visit(A,MarvelOriginalAnimationIDRef id,MarvelOriginalAnimationIDCall*out){F*f=v;assert(id==40);*out=(MarvelOriginalAnimationIDCall){id,f->bad_id_visit?22:31};return H('q');}
static bool dirty(A,bool val){F*f=v;assert(val);if(!H('!'))return false;f->dirty=true;return true;}
static bool idown(I,unsigned m){assert(m==16785||m==17052||m==16786);return Q('o');}
static bool resolve(I,unsigned*out){*out=17052;return Q('x');}
static bool event(I){return Q('e');}
static bool index(I,int32_t n){assert(n==-1);return Q('i');}
static bool set_id(I,MarvelOriginalAnimationIDRef name){F*f=v;if(!Q('N'))return false;f->value=name;return true;}
static bool raise(I,MarvelOriginalAnimationIDProperty p){assert(p==MARVEL_ANIMATION_ID_ID);return Q('P');}
static MarvelOriginalButtonDisplayIdMetadataOps ops(F*f,const MarvelOriginalAnimationIDOps*id){return(MarvelOriginalButtonDisplayIdMetadataOps){f,id,own,array,bitvisit,store,read_icon,visit,dirty};}
static bool run(F*f,int32_t flags,MarvelOriginalAnimatorRef value){
    MarvelOriginalAnimationIDOps id={.ctx=f,.owns_body=idown,.resolve_invalidate_cache=resolve,.trigger_update_list_event=event,.store_anim_index=index,.base_set_id=set_id,.raise_property_changed=raise};
    MarvelOriginalButtonDisplayIdMetadataOps o=ops(f,&id);const MarvelOriginalAnimatedObjectCall a={20,21};
    switch(f->method){case 14625:return marvel_original_button_display_set_loc_id(&o,&a,flags,value);case 14626:return marvel_original_button_display_set_override_text(&o,&a,flags,value);case 14627:return marvel_original_button_display_set_icon(&o,&a,flags,value);}
    return false;
}
int main(void){
    unsigned n=0;const char*reftrace="OavbS!",*icontrace="OavbrqoxooeiNP!";
    const struct {int32_t flags,index;} cases[]={{0,-1},{1,0},{2,1},{3,1},{9,3},{INT32_MIN,31},{-1,31},{INT32_MAX,30},{1<<27,27}};
    for(unsigned i=0;i<sizeof cases/sizeof *cases;++i){F f={0};MarvelOriginalButtonDisplayIdMetadataOps o=ops(&f,NULL);int32_t out=99;assert(marvel_original_button_display_find_most_significant_bit(&o,&(MarvelOriginalAnimatedObjectCall){20,22},cases[i].flags,&out)&&out==cases[i].index&&!strcmp(f.trace,"b"));++n;}
    for(unsigned m=14625;m<=14626;++m){
        F f={.method=m,.length=28};assert(run(&f,9,55)&&f.index==3&&f.dirty&&f.value==55&&f.field==(m==14625?MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID:MARVEL_BUTTON_DISPLAY_OVERRIDE_TEXT)&&!strcmp(f.trace,reftrace));++n;
        f=(F){.method=m,.length=28};assert(run(&f,1,0)&&f.index==0&&f.dirty&&!f.value);++n;
        for(unsigned i=1;i<=strlen(reftrace);++i){f=(F){.method=m,.length=28,.fail=i};assert(!run(&f,9,55)&&f.n==i&&!f.dirty);++n;}
        f=(F){.method=m,.length=28};assert(!run(&f,0,55)&&f.index==-1&&!f.dirty&&!strcmp(f.trace,"OavbS"));++n;
        f=(F){.method=m,.length=28};assert(!run(&f,INT32_MIN,55)&&f.index==31&&!f.dirty);++n;
        f=(F){.method=m,.length=28,.null_array=true};assert(!run(&f,9,55)&&!strcmp(f.trace,"Oavb"));++n;
        f=(F){.method=m,.length=28,.bad_bit_visit=true};assert(!run(&f,9,55)&&!strcmp(f.trace,"Oav"));++n;
    }
    F f={.method=14627,.length=28};assert(run(&f,9,55)&&f.index==3&&f.dirty&&f.value==55);
    assert(!strcmp(f.trace,icontrace));unsigned len=f.n;++n;
    for(unsigned i=1;i<=len;++i){f=(F){.method=14627,.length=28,.fail=i};assert(!run(&f,9,55)&&f.n==i&&!f.dirty);++n;}
    f=(F){.method=14627,.length=28,.null_icon=true};assert(!run(&f,9,55)&&!strcmp(f.trace,"Oavbr")&&!f.dirty);++n;
    f=(F){.method=14627,.length=28,.bad_id_visit=true};assert(!run(&f,9,55)&&!strcmp(f.trace,"Oavbrq")&&!f.dirty);++n;
    f=(F){.method=14627,.length=28};assert(run(&f,9,0)&&!f.value&&f.dirty);++n;
    printf("PASS %u original ButtonDisplay logical ID metadata cases\n",n);
}
