#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_menucontext_init_loc_id_metadata.h"
typedef struct F {char trace[128],ids_trace[128];unsigned n,fail,in,ifail,reads,ctors,visits,dirty,stores;bool deny_prior,initial_null,later_null,alias,bad_visit;int tokens[3];MarvelOriginalRepresentativeRef name[3];MarvelOriginalAnimatorRef cells[3];} F;
static const int literals[3]={0,1,2};static const char names[3][16]={"mnuConfirm","mnuBack","mnuHelp"};
static const char prop_id[]="ID",prop_empty[]="IsEmpty";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool ihit(F*f,char c){assert(f->in+1<sizeof f->ids_trace);f->ids_trace[f->in++]=c;return f->in!=f->ifail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==10&&a->source_visit==11),hit(v,c))
#define D(c) (assert(a->object==20&&a->source_visit>=70),hit(v,c))
static bool own(A,unsigned m){assert(m==13924);return H('O');}
static bool prior(A){F*f=v;return H('P')&&!f->deny_prior;}
static bool field(A,MarvelOriginalAnimatorRef*out){F*f=v;++f->reads;*out=(f->initial_null&&f->reads==1)||(f->later_null&&f->reads==2)?0:20;return H('d');}
static bool literal(A,MarvelOriginalMenuInitLocLiteral l,MarvelOriginalCollectionValue*out){F*f=v;assert((unsigned)l==f->ctors);out->token=R(&literals[l]);return H('l');}
static bool reserve(A,MarvelOriginalMenuInitLocLiteral l,MarvelOriginalButtonDisplayLocChild*out){F*f=v;assert((unsigned)l==f->ctors);++f->ctors;*out=(MarvelOriginalButtonDisplayLocChild){f->alias&&l?30:30+l,R(&f->tokens[l]),40+l};return H('n');}
static bool qualify(A,MarvelOriginalMenuInitLocLiteral l,const MarvelOriginalButtonDisplayLocChild*c,const MarvelOriginalIndexedCtorEntryOps*o){F*f=v;assert(c->ref==30u+l&&c->source_visit==40u+l&&same(c->id,R(&f->tokens[l]))&&o);return H('Q');}
static int slot(F*f,MarvelOriginalRepresentativeRef r){return f->ctors&&same(r,R(&f->tokens[f->ctors-1]))?(int)f->ctors-1:-1;}
static bool id_owned(void*v,MarvelOriginalRepresentativeRef id){return slot(v,id)>=0;}
static bool ctor_owned(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalIndexedCtorClass k,bool named){return id_owned(v,id)&&k==MARVEL_ORIGINAL_INDEXED_CTOR_LOC&&named;}
static bool index(void*v,MarvelOriginalRepresentativeRef id,int32_t n){assert(id_owned(v,id)&&n==-1);return ihit(v,'I');}
static bool object_ctor(void*v,MarvelOriginalRepresentativeRef id){assert(id_owned(v,id));return ihit(v,'O');}
static bool target(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionStringSetTarget*out){assert(id_owned(v,id));*out=MARVEL_ORIGINAL_COLLECTION_STRING_SET_INDEXED;return ihit(v,'T');}
static bool write_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue value){F*f=v;int i=slot(f,id);assert(i>=0&&same(value.token,R(&literals[i])));f->name[i]=R(names[i]);return ihit(v,'W');}
static bool prop(void*v,MarvelOriginalCollectionProperty p,MarvelOriginalRepresentativeRef*out){*out=R(p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?prop_id:prop_empty);return ihit(v,p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'i':'s');}
static bool equal(void*v,MarvelOriginalRepresentativeRef x,MarvelOriginalRepresentativeRef y,bool*out){*out=x.object&&y.object&&!strcmp(x.object,y.object);return ihit(v,'e');}
static bool get_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=v;int i=slot(f,id);assert(i>=0);*out=f->name[i];return ihit(v,'g');}
static bool setter_visit(A,MarvelOriginalAnimatorRef display,const MarvelOriginalButtonDisplayLocChild*c,MarvelOriginalAnimatedObjectCall*out){F*f=v;assert(display==20&&c->ref==30+f->visits);unsigned i=f->visits++;*out=(MarvelOriginalAnimatedObjectCall){display,f->bad_visit?c->source_visit:70+i};return H('v');}
static bool display_own(A,unsigned m){F*f=v;assert(a->object==20&&a->source_visit==(m==14624?80:70)+f->visits-1&&(m==14625||m==14624));return D(m==14624?'b':'S');}
static bool array(A,MarvelOriginalButtonDisplayArrayField f,MarvelOriginalAnimatorRef*out){assert(f==MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID);*out=60;return D('a');}
static bool bitvisit(A,MarvelOriginalAnimatedObjectCall*out){F*f=v;*out=(MarvelOriginalAnimatedObjectCall){20,79+f->visits};return D('i');}
static bool store(A,MarvelOriginalButtonDisplayArrayField f,MarvelOriginalAnimatorRef arr,int32_t index,MarvelOriginalAnimatorRef val){F*t=v;const int32_t slots[]={0,5,3};assert(f==MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID&&arr==60&&t->stores<3&&index==slots[t->stores]&&val==30+t->stores);if(!D('W'))return false;t->cells[t->stores++]=val;return true;}
static bool dirty(A,bool b){F*f=v;assert(b);if(!D('!'))return false;++f->dirty;return true;}
static MarvelOriginalMenuInitLocBranch run(F*f){
    MarvelOriginalCollectionStringOps shared={.setter={.collection={.ctx=f,.owns_collection_id=id_owned,.write_id_value=write_id}},.owns_string_raise=id_owned,.get_property_literal=prop,.source_string_equal=equal,.virtual_get_id=get_id,.resolve_virtual_set_target=target,.owns_indexed_id=id_owned,.write_index=index,.base_object_ctor=object_ctor};
    MarvelOriginalIndexedCtorEntryOps loc={&shared,ctor_owned};
    MarvelOriginalButtonDisplayIdMetadataOps d={.ctx=f,.owns_method=display_own,.array_field=array,.most_significant_bit_visit=bitvisit,.store_ref_cell=store,.store_layout_dirty=dirty};
    MarvelOriginalMenuInitLocMetadataOps o={f,&loc,&d,own,prior,field,literal,reserve,qualify,setter_visit};
    return marvel_original_menu_context_init_loc_id_metadata(&o,&(MarvelOriginalAnimatedObjectCall){10,11});
}
int main(void){
    unsigned n=0;F f={0};const char*outer="OPddlnQvSaibW!dlnQvSaibW!dlnQvSaibW!",*inner="IOTIWiiegsieiiegIOTIWiiegsieiiegIOTIWiiegsieiieg";
    /* Isolated bounded-source abstract provider fixture only. Prior
     * callback is a test gate, not a simulated ResetController/FSM/menu. */
    assert(run(&f)==MARVEL_MENU_INIT_LOC_NEEDS_REFRESH_AT_0085&&!strcmp(f.trace,outer)&&!strcmp(f.ids_trace,inner)&&f.reads==4&&f.ctors==3&&f.stores==3&&f.dirty==3);++n;
    for(unsigned i=1;i<=strlen(outer);++i){f=(F){.fail=i};assert(run(&f)==MARVEL_MENU_INIT_LOC_UNAVAILABLE&&f.n==i&&!strncmp(f.trace,outer,i));++n;}
    for(unsigned i=1;i<=strlen(inner);++i){f=(F){.ifail=i};assert(run(&f)==MARVEL_MENU_INIT_LOC_UNAVAILABLE&&f.in==i&&!strncmp(f.ids_trace,inner,i));++n;}
    f=(F){.deny_prior=true};assert(run(&f)==MARVEL_MENU_INIT_LOC_UNAVAILABLE&&!strcmp(f.trace,"OP")&&!f.reads);++n;
    f=(F){.initial_null=true};assert(run(&f)==MARVEL_MENU_INIT_LOC_NO_DISPLAY_AT_0090&&!strcmp(f.trace,"OPd")&&!f.ctors);++n;
    f=(F){.later_null=true};assert(run(&f)==MARVEL_MENU_INIT_LOC_UNAVAILABLE&&!strcmp(f.trace,"OPddlnQ")&&f.ctors==1&&!f.stores);++n;
    f=(F){.alias=true};assert(run(&f)==MARVEL_MENU_INIT_LOC_UNAVAILABLE&&f.ctors==2&&f.stores==1);++n;
    f=(F){.bad_visit=true};assert(run(&f)==MARVEL_MENU_INIT_LOC_UNAVAILABLE&&!strcmp(f.trace,"OPddlnQv")&&!f.stores);++n;
    printf("PASS %u original MenuContext.Init logical named LocID cases\n",n);
}
