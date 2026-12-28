#include "marvel_original_menucontext_constructor_prefix.h"
#pragma GCC diagnostic push
/* Frozen fixture main is renamed and not called; the implicit main
 * return convention no longer applies to that ordinary function. */
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main original_context_fixture_main
#include "../../mission/round213-shared-original-context-network-id-composition/verify-original-context-network-id-composition.c"
#undef main
#pragma GCC diagnostic pop
typedef struct TFixture{F context;char trace[64];unsigned n,fail;bool alias,wrong_ctx,wrong_fsm,missing_sound;unsigned sound_count;MarvelOriginalAnimatorRef fsm,sound[2];char sound_trace[64];unsigned sn,sfail,sound_writes[2],sound_indexes[2];MarvelOriginalRepresentativeRef sound_name[2];}TFixture;
static bool hit(TFixture*t,char c){assert(t->n+1<sizeof t->trace);t->trace[t->n++]=c;return t->n!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define Q void*v,const MarvelOriginalFSMCall*q
#define H(c) (assert(a->object==10&&a->source_visit==11),hit(v,c))
#define X(c) (assert(q->fsm==20&&q->source_visit==21),hit(v,c))
static bool own(A,unsigned m){assert(m==13895);return H('O');}
static bool reserve(A,MarvelOriginalFSMCall*q){TFixture*t=v;*q=(MarvelOriginalFSMCall){20,t->wrong_fsm?11:21};return H('f');}
static bool storefsm(A,MarvelOriginalAnimatorRef r){TFixture*t=v;assert(r==20);t->fsm=r;return H('F');}
static bool fsmown(Q,unsigned m){assert(m==9747);return X('q');}
static bool current_state(Q,uint8_t x){assert(x==255);return X('c');}
static bool next_state(Q,uint8_t x){assert(x==255);return X('n');}
static bool prev_state(Q,uint8_t x){assert(x==255);return X('p');}
static bool newstates(Q,MarvelOriginalAnimatorRef*out){*out=22;return X('l');}
static bool storestates(Q,MarvelOriginalAnimatorRef r){assert(r==22);return X('L');}
static bool fsmobject(Q){return X('B');}
static bool newsound(A,MarvelOriginalMenuContextCtorField f,MarvelOriginalMenuSoundChild*out){TFixture*t=v;assert((unsigned)f==t->sound_count);++t->sound_count;*out=(MarvelOriginalMenuSoundChild){t->alias?30:30+f,obj(9+f),40+f};return H('s')&&!t->missing_sound;}
static bool sound_bridge(A,MarvelOriginalMenuContextCtorField f,const MarvelOriginalMenuSoundChild*c,const MarvelOriginalIndexedCtorEntryOps*o){assert(c->ref==30+f&&mscc_same(c->id,obj(9+f))&&c->source_visit==40+f&&o);return H('w');}
static bool sh(TFixture*t,char ch){assert(t->sn+1<sizeof t->sound_trace);t->sound_trace[t->sn++]=ch;return t->sn!=t->sfail;}
static int sound_slot(MarvelOriginalRepresentativeRef r){assert(mscc_same(r,obj(9))||mscc_same(r,obj(10)));return mscc_same(r,obj(10));}
static bool sound_owns(void*v,MarvelOriginalRepresentativeRef r){(void)v;return mscc_same(r,obj(9))||mscc_same(r,obj(10));}
static bool sound_entry(void*v,MarvelOriginalRepresentativeRef r,MarvelOriginalIndexedCtorClass k,bool named){return sound_owns(v,r)&&k==MARVEL_ORIGINAL_INDEXED_CTOR_SOUND&&!named;}
static bool sound_index(void*v,MarvelOriginalRepresentativeRef r,int32_t n){TFixture*t=v;assert(n==-1);++t->sound_indexes[sound_slot(r)];return sh(t,'I');}
static bool sound_object(void*v,MarvelOriginalRepresentativeRef r){assert(sound_owns(v,r));return sh(v,'O');}
static bool sound_default(void*v,MarvelOriginalRepresentativeRef r,MarvelOriginalCollectionValue*out){assert(sound_owns(v,r));out->token=obj(6);return sh(v,'D');}
static bool sound_target(void*v,MarvelOriginalRepresentativeRef r,MarvelOriginalCollectionStringSetTarget*out){assert(sound_owns(v,r));*out=MARVEL_ORIGINAL_COLLECTION_STRING_SET_INDEXED;return sh(v,'T');}
static bool sound_write(void*v,MarvelOriginalRepresentativeRef r,MarvelOriginalCollectionValue value){TFixture*t=v;int i=sound_slot(r);assert(mscc_same(value.token,obj(6)));++t->sound_writes[i];t->sound_name[i]=R(empty);return sh(t,'W');}
static bool sound_literal(void*v,MarvelOriginalCollectionProperty p,MarvelOriginalRepresentativeRef*out){*out=R(p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?prop_id:prop_empty);return sh(v,p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'i':'s');}
static bool sound_equal(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){*out=a.object&&b.object&&!strcmp(a.object,b.object);return sh(v,'e');}
static bool sound_get_id(void*v,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){TFixture*t=v;*out=t->sound_name[sound_slot(r)];return sh(t,'g');}
static bool storesound(A,MarvelOriginalMenuContextCtorField f,MarvelOriginalAnimatorRef r){TFixture*t=v;assert(r==30+f);t->sound[f]=r;return H('S');}
static bool contextvisit(A,MarvelOriginalContextConstructorRef*out){TFixture*t=v;*out=(MarvelOriginalContextConstructorRef){obj(0),obj(t->wrong_ctx?2:1)};return H('v');}
static bool same_context(A,const MarvelOriginalContextConstructorRef*r,const MarvelOriginalContextNetworkIdOps*o){assert(o&&mscc_same(r->context,obj(0)));return H('Q')&&mscc_same(r->actual_constructor_occurrence,obj(1));}
static bool run(TFixture*t)
{
    F*f=&t->context;
    MarvelOriginalCollectionIdEmptyOps getter={.ctx=f,.owns_collection_id=owns_collection,.read_id_value=current};
    MarvelOriginalCollectionStringOps collection={.setter={.collection={.ctx=f,.owns_collection_id=owns_collection,.write_id_value=write_id,.get_default_value=default_value}},.owns_string_raise=owns_collection,.get_property_literal=literal,.source_string_equal=str_equal,.virtual_get_id=get_id,.get_empty_string_literal=empty_literal,.resolve_virtual_set_target=target,.owns_indexed_id=owns_collection,.write_index=index_write,.base_object_ctor=object_ctor,.owns_network_channel_id=owns_network,.write_channel=channel,.indexed_getter=&getter,.source_string_inequality=inequality};
    MarvelOriginalContextNetworkIdOps context={f,owns_ctx,alloc,write_field,base,read_field,type,name,value,owns_value,&collection};
    MarvelOriginalFSMConstructorOps fsm={.ctx=t,.owns_body=fsmown,.store_current_state=current_state,.store_next_state=next_state,.store_previous_state=prev_state,.new_state_collection=newstates,.store_state_collection=storestates,.system_object_ctor=fsmobject};
    MarvelOriginalCollectionStringOps sounds={.setter={.collection={.ctx=t,.owns_collection_id=sound_owns,.write_id_value=sound_write,.get_default_value=sound_default}},.owns_string_raise=sound_owns,.get_property_literal=sound_literal,.source_string_equal=sound_equal,.virtual_get_id=sound_get_id,.resolve_virtual_set_target=sound_target,.owns_indexed_id=sound_owns,.write_index=sound_index,.base_object_ctor=sound_object};
    MarvelOriginalIndexedCtorEntryOps sound={&sounds,sound_entry};
    MarvelOriginalMenuContextCtorPrefixOps o={t,&fsm,&context,&sound,own,reserve,storefsm,newsound,sound_bridge,storesound,contextvisit,same_context};
    return marvel_original_menu_context_constructor_prefix(&o,&(MarvelOriginalAnimatedObjectCall){10,11});
}
static TFixture fresh(void){TFixture t={0};t.context=reset();return t;}
int main(void){
    unsigned cases=0;TFixture t=fresh();
    const char*outer="OfqcnplLBFswSswSvQ",*sounds="IODTIWiiegsieiiegIODTIWiiegsieiieg",*context="NHIODTKqHIWiiegsieiiegPBRYMSTKqHIWiiegsieiieg";
    assert(run(&t)&&!strcmp(t.trace,outer)&&!strcmp(t.context.trace,context)&&t.fsm==20&&t.sound[0]==30&&t.sound[1]==31&&!strcmp(t.sound_trace,sounds)&&t.sound_indexes[0]==2&&t.sound_indexes[1]==2&&t.sound_writes[0]==1&&t.sound_writes[1]==1);++cases;
    for(unsigned i=1;i<=strlen(outer);++i){t=fresh();t.fail=i;assert(!run(&t)&&t.n==i&&!strncmp(t.trace,outer,i)&&!t.context.n);++cases;}
    for(unsigned i=1;i<=strlen(context);++i){t=fresh();t.context.fail=i;assert(!run(&t)&&t.context.n==i&&!strncmp(t.context.trace,context,i));++cases;}
    for(unsigned i=1;i<=strlen(sounds);++i){t=fresh();t.sfail=i;assert(!run(&t)&&t.sn==i&&!strncmp(t.sound_trace,sounds,i)&&!t.context.n);++cases;}
    t=fresh();t.alias=true;assert(!run(&t)&&!strcmp(t.trace,"OfqcnplLBFswSs")&&!t.sound[1]&&!t.context.n);++cases;
    t=fresh();t.wrong_ctx=true;assert(!run(&t)&&!strcmp(t.trace,outer)&&!t.context.n);++cases;
    t=fresh();t.wrong_fsm=true;assert(!run(&t)&&!strcmp(t.trace,"Of")&&!t.context.n);++cases;
    t=fresh();t.missing_sound=true;assert(!run(&t)&&!strcmp(t.trace,"OfqcnplLBFs")&&!t.context.n);++cases;
    printf("PASS %u original MenuContext logical constructor prefix cases\n",cases);
}
