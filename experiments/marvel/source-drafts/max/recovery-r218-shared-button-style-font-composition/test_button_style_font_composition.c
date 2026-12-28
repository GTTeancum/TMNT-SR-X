#include "marvel_original_button_style_font_composition.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
/* Frozen R216 fixture's renamed main is not called; preserve its exact
 * original opaque callback helpers without duplicate source. */
#define main original_r216_fixture_main
#include "../recovery-r216-shared-button-display-style/test_button_display_style.c"
#undef main
#pragma GCC diagnostic pop
typedef struct Fixture {
    T style;
    char trace[128];unsigned n,fail;
    bool wrong_map,wrong_alias,wrong_occurrence,bridge_denied,null_source;
    unsigned index_writes[2],name_writes[2];int32_t index[2];
    MarvelOriginalRepresentativeRef values[2],strings[2];
} Fixture;
static const int ida=1,idb=2,typed_empty=3,typed_nonempty=4,typed_null=5;
static const char name_empty[]="",name_nonempty[]="style-font",prop_id[]="ID",prop_empty[]="IsEmpty";
static MarvelOriginalRepresentativeRef ref(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same_ref(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
static int slot(MarvelOriginalRepresentativeRef r){if(same_ref(r,ref(&ida)))return 0;if(same_ref(r,ref(&idb)))return 1;return -1;}
static bool st(Fixture*t,char c){assert(t->n<sizeof t->trace-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define R(voidid) void*v,MarvelOriginalRepresentativeRef voidid
#define RF(ch) (assert(slot(id)>=0),st(v,ch))
static bool owns_collection(R(id)){(void)v;return slot(id)>=0;}
static bool owns_raise(R(id)){return owns_collection(v,id);}
static bool owns_indexed(R(id)){return owns_collection(v,id);}
static bool owns_font(R(id),unsigned m){Fixture*t=v;assert(m==16192||m==16193||m==9168||m==9169);return !t->bridge_denied&&slot(id)>=0;}
static bool default_value(R(id),MarvelOriginalCollectionValue*out){out->token=ref(&typed_empty);return RF('D');}
static bool empty_literal(void*v,MarvelOriginalCollectionValue*out){out->token=ref(&typed_empty);return st(v,'z');}
static bool write_index(R(id),int32_t x){Fixture*t=v;int i=slot(id);assert(i>=0&&x==-1);++t->index_writes[i];t->index[i]=x;return RF('I');}
static bool object_ctor(R(id)){return RF('O');}
static bool value_write(R(id),MarvelOriginalCollectionValue value){
    Fixture*t=v;int i=slot(id);assert(i>=0);++t->name_writes[i];t->values[i]=value.token;
    if(value.token.object==&typed_empty)t->strings[i]=ref(name_empty);
    else if(value.token.object==&typed_nonempty)t->strings[i]=ref(name_nonempty);
    else {assert(value.token.object==&typed_null);t->strings[i]=ref(0);}
    return RF('W');
}
static bool value_read(R(id),MarvelOriginalCollectionValue*out){Fixture*t=v;int i=slot(id);assert(i>=0);out->token=t->values[i];return RF('K');}
static bool get_string(R(id),MarvelOriginalRepresentativeRef*out){Fixture*t=v;int i=slot(id);assert(i>=0);*out=t->strings[i];return RF('g');}
static bool property(void*v,MarvelOriginalCollectionProperty p,MarvelOriginalRepresentativeRef*out){assert(p<=MARVEL_ORIGINAL_COLLECTION_PROPERTY_IS_EMPTY);*out=ref(p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?prop_id:prop_empty);return st(v,p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'i':'s');}
static bool equal(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){assert(same_ref(b,ref(prop_id)));*out=a.object&&!strcmp(a.object,b.object);return st(v,'e');}
static bool target(R(id),MarvelOriginalCollectionStringSetTarget*out){*out=MARVEL_ORIGINAL_COLLECTION_STRING_SET_INDEXED;return RF('T');}
static bool reserve(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalStyleFontChild*c){assert(a->object==20&&a->source_visit==21);*c=(MarvelOriginalStyleFontChild){30,ref(&ida),31};return st(v,'n');}
static bool map(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalStyleFontChild*c){
    Fixture*t=v;assert((a->object==20&&m==9168&&r==30)||(a->object==10&&m==9169&&r==t->style.display_font));
    *c=(MarvelOriginalStyleFontChild){t->wrong_map?99:r,(m==9168||r==30||t->wrong_alias)?ref(&ida):ref(&idb),m==9168||t->wrong_occurrence?32:42};return st(v,m==9168?'M':'m');}
static bool bridge(void*v,const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalStyleFontChild*c,const MarvelOriginalFontIdOps*o,unsigned m){Fixture*t=v;assert(a&&c&&o&&(m==16192||m==9168||m==9169));return st(v,'Q')&&!t->bridge_denied;}
static bool string_ref(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalCollectionValue value,MarvelOriginalAnimatorRef*out){
    Fixture*t=v;assert(a->object==20&&same_ref(value.token,t->values[0]));*out=value.token.object==&typed_null?0:50;return st(v,'S');}
static Fixture fixture(void){
    Fixture t={0};t.style=base();t.values[0]=ref(&typed_nonempty);t.strings[0]=ref(name_nonempty);t.values[1]=ref(&typed_empty);t.strings[1]=ref(name_empty);return t;
}
static bool compose(Fixture*t,bool ctor){
    T*x=&t->style;
    MarvelOriginalButtonDisplayStyleOps s={x,style_own,newfont,stylefont,storefont,literal,stylecolor,storecolor,zero,offset,storeoffset,textcase,storetextcase,obj};
    MarvelOriginalButtonDisplaySetupStyleOps d={x,&s,down,arg,displayfont,fontget,fontset,displaycolor,displayoffset,displaytext};
    MarvelOriginalCollectionIdEmptyOps getter={.ctx=t,.owns_collection_id=owns_collection,.read_id_value=value_read};
    MarvelOriginalCollectionStringOps o={.setter={.collection={.ctx=t,.owns_collection_id=owns_collection,.write_id_value=value_write,.get_default_value=default_value}},.owns_string_raise=owns_raise,.get_property_literal=property,.source_string_equal=equal,.virtual_get_id=get_string,.get_empty_string_literal=empty_literal,.resolve_virtual_set_target=target,.owns_indexed_id=owns_indexed,.write_index=write_index,.base_object_ctor=object_ctor,.indexed_getter=&getter};
    MarvelOriginalFontIdOps f={&o,owns_font};
    MarvelOriginalButtonStyleFontCompositionOps op={t,&s,&d,&f,reserve,map,bridge,string_ref};
    MarvelOriginalAnimatedObjectCall a={10,11},style={20,21};
    return ctor?marvel_original_button_display_style_ctor_with_font(&op,&style):marvel_original_button_display_setup_style_with_font(&op,&a,&style);
}
int main(void){
    unsigned cases=0;Fixture t=fixture();assert(compose(&t,true)&&t.style.style_font==30&&t.index_writes[0]==2&&t.name_writes[0]==1&&same_ref(t.values[0],ref(&typed_empty)));
    const char *ctrace="nQIODTIWiiegsieiieg";assert(!strcmp(t.trace,ctrace)&&!strcmp(t.style.trace,"ofW4X5Y6X7ZsB"));++cases;
    for(unsigned n=1;n<=strlen(ctrace);++n){t=fixture();t.fail=n;assert(!compose(&t,true)&&t.n==n&&!strncmp(t.trace,ctrace,n));++cases;}
    t=fixture();assert(compose(&t,false)&&t.index_writes[0]==0&&t.index_writes[1]==1&&t.name_writes[1]==1&&same_ref(t.values[1],ref(&typed_nonempty))&&t.style.display_colors[0].packed==1&&t.style.display_case==-9&&t.style.stored_id==0);
    const char *trace="MQKSmQTIWiiegsieiieg";assert(!strcmp(t.trace,trace)&&!strcmp(t.style.trace,"RqGdaFc0T0e1O1g2E2i3H3koLlmtCc"));++cases;
    for(unsigned n=1;n<=strlen(trace);++n){t=fixture();t.fail=n;assert(!compose(&t,false)&&t.n==n&&!strncmp(t.trace,trace,n));++cases;}
    t=fixture();t.values[0]=ref(&typed_null);t.strings[0]=ref(0);assert(compose(&t,false)&&t.name_writes[1]==2&&same_ref(t.values[1],ref(&typed_empty)));++cases;
    t=fixture();t.wrong_map=true;assert(!compose(&t,false)&&!t.name_writes[1]&&!strcmp(t.trace,"M"));++cases;
    t=fixture();t.wrong_alias=true;assert(!compose(&t,false)&&!t.name_writes[1]);++cases;
    t=fixture();t.wrong_occurrence=true;assert(!compose(&t,false)&&!t.name_writes[1]);++cases;
    t=fixture();t.bridge_denied=true;assert(!compose(&t,true)&&!t.name_writes[0]);++cases;
    t=fixture();t.style.display_font=30;assert(compose(&t,false)&&t.name_writes[0]==1&&t.name_writes[1]==0&&same_ref(t.values[0],ref(&typed_nonempty)));++cases;
    printf("PASS %u original ButtonDisplayStyle/FontID direct composition cases\n",cases);
}
