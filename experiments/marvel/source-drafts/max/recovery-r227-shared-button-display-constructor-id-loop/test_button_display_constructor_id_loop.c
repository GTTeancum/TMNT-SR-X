#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_button_display_constructor_id_loop.h"
static bool same_ref(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F {
    unsigned n,fail,inner,inner_fail,locs,animations,clears,sets,stores,reads,fields,idx_writes,loc_writes,cache_resets;
    char trace[500],innertrace[4000];
    bool wrong_field,wrong_cell,dup_loc,dup_anim,wrong_setter,wrong_clear,null_icons;
    int tokens[28];MarvelOriginalRepresentativeRef loc_values[28];
    MarvelOriginalAnimatorRef loccells[28],animcells[28],sources[28];
} F;
static const int empty_token=0;
static const char id_prop[]="ID",empty_prop[]="IsEmpty",empty_string[]="";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool ihit(F*f,char c){assert(f->inner+1<sizeof f->innertrace);f->innertrace[f->inner++]=c;return f->inner!=f->inner_fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
static bool own(A,unsigned m){assert(m==14581);return H('O');}
static bool prior(A){return H('P');}
static bool field(A,MarvelOriginalButtonDisplayArrayField t,MarvelOriginalAnimatorRef*out){F*f=v;assert(t==MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID||t==MARVEL_BUTTON_DISPLAY_ICON_ID);++f->fields;*out=t==MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID?30:40;if(f->wrong_field&&f->fields==2)*out=31;return H(t==MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID?'l':'a');}
static bool reserve_loc(A,int32_t i,MarvelOriginalButtonDisplayLocChild*out){F*f=v;assert((unsigned)i==f->locs);++f->locs;*out=(MarvelOriginalButtonDisplayLocChild){f->dup_loc&&i>0?100:100+i,R(&f->tokens[i]),200+i};return H('L');}
static bool owns_loc_ctor(A,int32_t i,const MarvelOriginalButtonDisplayLocChild*c,const MarvelOriginalIndexedCtorEntryOps*o){F*f=v;assert(c->ref==100u+i&&same_ref(c->id,R(&f->tokens[i]))&&c->source_visit==200u+i&&o);return H('q');}
static bool loc_owned(void*v,MarvelOriginalRepresentativeRef id){F*f=v;return f->locs&&same_ref(id,R(&f->tokens[f->locs-1]));}
static bool loc_ctor_owned(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalIndexedCtorClass k,bool named){return loc_owned(v,id)&&k==MARVEL_ORIGINAL_INDEXED_CTOR_LOC&&!named;}
static bool loc_idx(void*v,MarvelOriginalRepresentativeRef id,int32_t x){F*f=v;assert(loc_owned(v,id)&&x==-1);++f->idx_writes;return ihit(f,'I');}
static bool loc_base(void*v,MarvelOriginalRepresentativeRef id){assert(loc_owned(v,id));return ihit(v,'O');}
static bool loc_default(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){assert(loc_owned(v,id));out->token=R(&empty_token);return ihit(v,'D');}
static bool loc_write(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue val){F*f=v;assert(loc_owned(v,id)&&same_ref(val.token,R(&empty_token)));f->loc_values[f->locs-1]=R(empty_string);++f->loc_writes;return ihit(f,'W');}
static bool loc_literal(void*v,MarvelOriginalCollectionProperty p,MarvelOriginalRepresentativeRef*out){*out=R(p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?id_prop:empty_prop);return ihit(v,p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'i':'s');}
static bool loc_equal(void*v,MarvelOriginalRepresentativeRef p,MarvelOriginalRepresentativeRef q,bool*out){*out=p.object&&q.object&&!strcmp(p.object,q.object);return ihit(v,'e');}
static bool loc_get(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=v;assert(loc_owned(v,id));*out=f->loc_values[f->locs-1];return ihit(f,'g');}
static bool loc_target(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionStringSetTarget*out){assert(loc_owned(v,id));*out=MARVEL_ORIGINAL_COLLECTION_STRING_SET_INDEXED;return ihit(v,'T');}
static bool store(A,MarvelOriginalButtonDisplayArrayField t,MarvelOriginalAnimatorRef array,int32_t i,MarvelOriginalAnimatorRef value){F*f=v;const bool loc=t==MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID;assert(array==(loc?30:40)&&value==(loc?100u+i:300u+i));if(!H(loc?'s':'S'))return false;(loc?f->loccells:f->animcells)[i]=value;++f->stores;return true;}
static bool read(A,MarvelOriginalButtonDisplayArrayField t,MarvelOriginalAnimatorRef array,int32_t i,MarvelOriginalAnimatorRef*out){F*f=v;const bool loc=t==MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID;assert(array==(loc?30:40));*out=f->wrong_cell?999:(loc?f->loccells:f->animcells)[i];++f->reads;return H(loc?'r':'R');}
static bool owns_clear(A,int32_t i,const MarvelOriginalButtonDisplayLocChild*c,MarvelOriginalAnimatorRef cell,const MarvelOriginalIndexedCtorEntryOps*o,uint64_t*visit){F*f=v;assert(cell==c->ref&&cell==100u+i&&o);++f->clears;*visit=f->wrong_clear?c->source_visit:600u+i;return H('C');}
static bool reserve_anim(A,int32_t i,MarvelOriginalAnimationIDCall*out){F*f=v;assert((unsigned)i==f->animations);++f->animations;*out=(MarvelOriginalAnimationIDCall){f->dup_anim&&i>0?300:300+i,400+i};return H('N');}
static bool owns_anim_ctor(A,int32_t i,const MarvelOriginalAnimationIDCall*c,const MarvelOriginalAnimationIDConstructorOps*o){assert(c->id==300u+i&&c->source_visit==400u+i&&o);return H('Q');}
#define I void*v,const MarvelOriginalAnimationIDCall*c
static unsigned slot(F*f,const MarvelOriginalAnimationIDCall*c){assert(f->animations&&c->id==299+f->animations);return f->animations-1;}
static bool anim_ctor_own(I,unsigned m){F*f=v;assert(c->source_visit==400+slot(f,c));assert(m==17049||m==16777||m==9156);return ihit(f,'k');}
static bool anim_own(I,unsigned m){F*f=v;assert(c->source_visit==500+slot(f,c));assert(m==16780||m==17052||m==16786);return ihit(f,'K');}
static bool anim_index(I,int32_t x){F*f=v;assert(x==-1);unsigned s=slot(f,c);if(c->source_visit==500+s)++f->cache_resets;else assert(c->source_visit==400+s);return ihit(f,'j');}
static bool anim_base(I,bool named,MarvelOriginalAnimationIDRef value){F*f=v;assert(c->source_visit==400+slot(f,c)&&!named&&!value);return ihit(f,'b');}
static bool icons(A,MarvelOriginalAnimatorRef*out){F*f=v;*out=f->null_icons?0:45;return H('i');}
static bool source_visit(A,int32_t i,const MarvelOriginalAnimationIDCall*c,MarvelOriginalAnimatorRef cell,MarvelOriginalAnimationIDCall*out){F*f=v;assert(cell==c->id&&cell==300u+i);*out=(MarvelOriginalAnimationIDCall){cell,f->wrong_setter?c->source_visit:500u+i};return H('V');}
static bool source(I,MarvelOriginalAnimationIDRef*out){F*f=v;*out=f->sources[slot(f,c)];return ihit(f,'u');}
static bool source_store(I,MarvelOriginalAnimationIDRef x){F*f=v;assert(x==(f->null_icons?0:45));f->sources[slot(f,c)]=x;++f->sets;return ihit(f,'U');}
static bool prop(I,MarvelOriginalAnimationIDProperty p){F*f=v;(void)slot(f,c);assert(p==MARVEL_ANIMATION_ID_SOURCE);return ihit(f,'p');}
static bool add_event(I,MarvelOriginalAnimationIDRef r){F*f=v;(void)slot(f,c);assert(r==45&&!f->null_icons);return ihit(f,'+');}
static bool data(I,MarvelOriginalAnimationIDRef r,MarvelOriginalAnimationIDRef*out){F*f=v;(void)slot(f,c);assert(r==45);*out=0;return ihit(f,'d');}
static bool data_store(I,MarvelOriginalAnimationIDRef r){F*f=v;(void)slot(f,c);assert(!r);return ihit(f,'D');}
static bool resolve(I,unsigned*out){F*f=v;(void)slot(f,c);*out=17052;return ihit(f,'x');}
static bool event(I){F*f=v;(void)slot(f,c);return ihit(f,'e');}
static bool run(F*f){
    MarvelOriginalCollectionStringOps shared={.setter={.collection={.ctx=f,.owns_collection_id=loc_owned,.write_id_value=loc_write,.get_default_value=loc_default}},
      .owns_string_raise=loc_owned,.get_property_literal=loc_literal,.source_string_equal=loc_equal,.virtual_get_id=loc_get,.resolve_virtual_set_target=loc_target,.owns_indexed_id=loc_owned,.write_index=loc_idx,.base_object_ctor=loc_base};
    MarvelOriginalIndexedCtorEntryOps loc={&shared,loc_ctor_owned};
    MarvelOriginalAnimationIDOps fields={.ctx=f,.owns_body=anim_own,.source=source,.store_source=source_store,.store_source_data=data_store,.add_data_changed=add_event,.raise_property_changed=prop,.animation_data=data,.resolve_invalidate_cache=resolve,.trigger_update_list_event=event,.store_anim_index=anim_index};
    MarvelOriginalAnimationIDConstructorOps ctor={.ctx=f,.fields=&fields,.owns_body=anim_ctor_own,.generic_collection_string_ctor=anim_base};
    MarvelOriginalButtonDisplayCtorIdLoopOps o={f,&loc,&ctor,own,prior,field,reserve_loc,owns_loc_ctor,store,read,owns_clear,reserve_anim,owns_anim_ctor,icons,source_visit};
    return marvel_original_button_display_constructor_id_loop(&o,&(MarvelOriginalAnimatedObjectCall){20,21});
}
int main(void){
    F f={0};unsigned cases=0;
    assert(run(&f)&&f.locs==28&&f.animations==28&&f.clears==28&&f.sets==28&&f.stores==56&&f.reads==56&&f.fields==112&&f.idx_writes==84&&f.loc_writes==56&&f.cache_resets==28);
    const char*outer="lLqslrCaNQSaRiV",*inner="IODTIWiiegsieiiegDTIWiiegsieiiegkjkkbKuUpuu+dDxKKej";
    /* Exact per-iteration order for callbacks across all 28. */
    assert(!strncmp(f.trace,"OP",2)&&f.n==2+28*strlen(outer));
    for(unsigned i=0;i<28;++i){assert(!strncmp(f.trace+2+i*strlen(outer),outer,strlen(outer))&&f.loccells[i]==100+i&&f.animcells[i]==300+i&&f.sources[i]==45);}
    assert(f.inner==28*strlen(inner));for(unsigned i=0;i<28;++i)assert(!strncmp(f.innertrace+i*strlen(inner),inner,strlen(inner)));
    const unsigned outer_n=f.n,inner_n=f.inner;++cases;
    for(unsigned i=1;i<=outer_n;++i){f=(F){.fail=i};assert(!run(&f)&&f.n==i);++cases;}
    for(unsigned i=1;i<=inner_n;++i){f=(F){.inner_fail=i};assert(!run(&f)&&f.inner==i);++cases;}
    f=(F){.wrong_field=true};assert(!run(&f)&&f.fields==2&&f.stores==1);++cases;
    f=(F){.wrong_cell=true};assert(!run(&f)&&f.stores==1&&!f.clears);++cases;
    f=(F){.dup_loc=true};assert(!run(&f)&&f.locs==2&&f.stores==2);++cases;
    f=(F){.dup_anim=true};assert(!run(&f)&&f.animations==2&&f.stores==3);++cases;
    f=(F){.wrong_clear=true};assert(!run(&f)&&f.stores==1&&f.clears==1&&f.loc_writes==1);++cases;
    f=(F){.wrong_setter=true};assert(!run(&f)&&f.stores==2&&!f.sets);++cases;
    f=(F){.null_icons=true};assert(run(&f)&&f.sets==28&&!f.sources[27]);++cases;
    printf("PASS %u original ButtonDisplay logical ID loop cases (%u/%u callback stops)\n",cases,outer_n,inner_n);
}
