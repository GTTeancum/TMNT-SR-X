#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "marvel_original_button_display_secondary_metadata.h"
typedef struct F {char trace[64];unsigned n,fail,method,fields,visits,stores,ctors;bool null_array,second_null,dup_visit,bad_child,deny_ctor,dirty;int32_t slot,index,length;MarvelOriginalAnimatorRef list,enumerable;MarvelOriginalRepresentativeRef color;} F;
static const int nullable_none=0,nullable_some=1;
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
static bool own(A,unsigned m){F*f=v;if(m==14624){assert(a->object==20&&a->source_visit==22+f->visits-1);return hit(v,'b');}assert(m==f->method);return H('O');}
static bool array(A,MarvelOriginalButtonDisplayArrayField field,MarvelOriginalAnimatorRef*out){F*f=v;assert(field==(f->method==14628?MARVEL_BUTTON_DISPLAY_SECONDARY_LOC_IDS:(f->fields?MARVEL_BUTTON_DISPLAY_SECONDARY_COLOR:MARVEL_BUTTON_DISPLAY_SECONDARY_LOC_INDICES)));++f->fields;*out=f->null_array||(f->second_null&&f->fields==2)?0:30+f->fields;return H('a');}
static bool visit(A,MarvelOriginalAnimatedObjectCall*out){F*f=v;++f->visits;*out=(MarvelOriginalAnimatedObjectCall){20,f->dup_visit?22:21+f->visits};return H('v');}
static bool new_list(A,MarvelOriginalAnimatorRef input,MarvelOriginalAnimatedObjectCall*out){F*f=v;assert(input==f->enumerable);++f->ctors;*out=(MarvelOriginalAnimatedObjectCall){f->bad_child?input:40,41};return H('L')&&input&&!f->deny_ctor;}
static bool owns_list(A,MarvelOriginalAnimatorRef input,const MarvelOriginalAnimatedObjectCall*c){F*f=v;assert(input==f->enumerable&&c->object==40&&c->source_visit==41);return H('q');}
static bool store_list(A,MarvelOriginalAnimatorRef arr,int32_t i,MarvelOriginalAnimatorRef l){F*f=v;assert(arr==31&&l==40);f->slot=i;if(!H('S')||i<0||i>=f->length)return false;++f->stores;f->list=l;return true;}
static bool store_index(A,MarvelOriginalAnimatorRef arr,int32_t i,int32_t index){F*f=v;assert(arr==31);f->slot=i;if(!H('I')||i<0||i>=f->length)return false;f->index=index;++f->stores;return true;}
static bool store_color(A,MarvelOriginalAnimatorRef arr,int32_t i,MarvelOriginalRepresentativeRef color){F*f=v;assert(arr==32&&i==f->slot);if(!H('C')||i<0||i>=f->length)return false;f->color=color;++f->stores;return true;}
static bool dirty(A,bool d){F*f=v;assert(d);if(!H('!'))return false;f->dirty=true;return true;}
static bool run(F*f,int32_t flags,int32_t index,MarvelOriginalRepresentativeRef color){
    MarvelOriginalButtonDisplayIdMetadataOps common={.ctx=f,.owns_method=own,.array_field=array,.most_significant_bit_visit=visit,.store_layout_dirty=dirty};
    MarvelOriginalButtonDisplaySecondaryMetadataOps o={f,&common,new_list,owns_list,store_list,store_index,store_color};
    const MarvelOriginalAnimatedObjectCall a={20,21};
    return f->method==14628?marvel_original_button_display_set_secondary_loc_ids(&o,&a,flags,f->enumerable):marvel_original_button_display_set_secondary_loc_id_index(&o,&a,flags,index,color);
}
int main(void){
    unsigned n=0;const char*loc="OavbLqS!",*idx="OavbIavbC!";
    F f={.method=14628,.length=28,.enumerable=50};assert(run(&f,9,0,R(NULL))&&!strcmp(f.trace,loc)&&f.slot==3&&f.list==40&&f.dirty);++n;
    for(unsigned i=1;i<=strlen(loc);++i){f=(F){.method=14628,.length=28,.enumerable=50,.fail=i};assert(!run(&f,9,0,R(NULL))&&f.n==i&&!f.dirty);++n;}
    f=(F){.method=14628,.length=28};assert(!run(&f,9,0,R(NULL))&&!strcmp(f.trace,"OavbL")&&!f.list);++n;
    f=(F){.method=14628,.length=28,.enumerable=50,.null_array=true};assert(!run(&f,9,0,R(NULL))&&!strcmp(f.trace,"OavbLq")&&f.ctors==1&&!f.stores);++n;
    f=(F){.method=14628,.length=28,.enumerable=50};assert(!run(&f,0,0,R(NULL))&&!strcmp(f.trace,"OavbLqS")&&f.slot==-1&&f.ctors==1&&!f.stores);++n;
    f=(F){.method=14628,.length=28,.enumerable=50,.bad_child=true};assert(!run(&f,9,0,R(NULL))&&!strcmp(f.trace,"OavbL"));++n;
    f=(F){.method=14628,.length=28,.enumerable=50,.deny_ctor=true};assert(!run(&f,9,0,R(NULL))&&!strcmp(f.trace,"OavbL"));++n;
    f=(F){.method=14629,.length=28};assert(run(&f,9,INT32_MIN,R(&nullable_none))&&!strcmp(f.trace,idx)&&f.visits==2&&f.slot==3&&f.index==INT32_MIN&&same(f.color,R(&nullable_none))&&f.stores==2&&f.dirty);++n;
    f=(F){.method=14629,.length=28};assert(run(&f,1,INT32_MAX,R(&nullable_some))&&f.slot==0&&f.index==INT32_MAX&&same(f.color,R(&nullable_some)));++n;
    for(unsigned i=1;i<=strlen(idx);++i){f=(F){.method=14629,.length=28,.fail=i};assert(!run(&f,9,7,R(&nullable_some))&&f.n==i&&!f.dirty&&f.stores==(i>5?1u:0u)+(i>9?1u:0u));++n;}
    f=(F){.method=14629,.length=28,.second_null=true};assert(!run(&f,9,7,R(&nullable_some))&&!strcmp(f.trace,"OavbIavb")&&f.stores==1&&f.index==7);++n;
    f=(F){.method=14629,.length=28,.dup_visit=true};assert(!run(&f,9,7,R(&nullable_some))&&!strcmp(f.trace,"OavbIav")&&f.stores==1);++n;
    f=(F){.method=14629,.length=28};assert(!run(&f,9,7,R(NULL))&&!strcmp(f.trace,"OavbIavb")&&f.stores==1);++n;
    f=(F){.method=14629,.length=28};assert(!run(&f,INT32_MIN,7,R(&nullable_some))&&!strcmp(f.trace,"OavbI")&&!f.stores&&f.slot==31);++n;
    printf("PASS %u original ButtonDisplay logical secondary metadata cases\n",n);
}
