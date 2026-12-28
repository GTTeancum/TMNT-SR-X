#include "marvel_original_button_display_constructor_prefix.h"
#define main canonical_indexed_fixture_main
#include "verify-original-collection-string-raise.c"
#undef main
typedef struct TNew {F font;char trace[64];unsigned n,fail;bool badfont,badbuilder,badlist,badvisit,deny_font;MarvelOriginalAnimatorRef font_ref,builder,list;int32_t indices[2];unsigned vectors;} TNew;
static bool hit_new(TNew*t,char c){assert(t->n+1<sizeof t->trace);t->trace[t->n++]=c;return t->n!=t->fail;}
#define AA void*v,const MarvelOriginalAnimatedObjectCall*a
#define HH(c) (assert(a->object==20&&a->source_visit==21),hit_new(v,c))
static bool own_new(AA,unsigned m){assert(m==14581);return HH('O');}
static bool zero_new(AA,MarvelOriginalButtonStyleVec2*out){*out=(MarvelOriginalButtonStyleVec2){0,0};return HH('z');}
static bool vec_new(AA,MarvelOriginalButtonDisplayCtorVectorField f,MarvelOriginalButtonStyleVec2 p){TNew*t=v;assert((unsigned)f==t->vectors++&&p.x==0&&p.y==0);return HH(f==MARVEL_BUTTON_DISPLAY_START_POS?'P':'S');}
static bool font_new(AA,MarvelOriginalStyleFontChild*out){TNew*t=v;*out=(MarvelOriginalStyleFontChild){t->badfont?20:30,R(&id_obj),31};return HH('f');}
static bool bridge_new(AA,const MarvelOriginalStyleFontChild*c,const MarvelOriginalFontIdOps*o,unsigned m){assert(o&&c->ref==30&&same(c->id,R(&id_obj))&&c->source_visit==31&&m==16192);return HH('Q')&&!((TNew*)v)->deny_font;}
static bool store_font_new(AA,MarvelOriginalAnimatorRef r){TNew*t=v;assert(r==30);if(!HH('F'))return false;t->font_ref=r;return true;}
static bool index_new(AA,MarvelOriginalButtonDisplayCtorIndexField f,int32_t x){TNew*t=v;assert(x==-1&&f<=MARVEL_BUTTON_DISPLAY_FLASH_INDEX);if(!HH(f==MARVEL_BUTTON_DISPLAY_HOVER_INDEX?'h':'i'))return false;t->indices[f]=x;return true;}
static bool builder_new(AA,MarvelOriginalAnimatedObjectCall*out){TNew*t=v;*out=(MarvelOriginalAnimatedObjectCall){t->badbuilder?30:40,41};return HH('b');}
static bool store_builder_new(AA,MarvelOriginalAnimatorRef r){TNew*t=v;assert(r==40);if(!HH('B'))return false;t->builder=r;return true;}
static bool list_new(AA,MarvelOriginalAnimatedObjectCall*out){TNew*t=v;*out=(MarvelOriginalAnimatedObjectCall){t->badlist?40:50,t->badvisit?41:51};return HH('l');}
static bool store_list_new(AA,MarvelOriginalAnimatorRef r){TNew*t=v;assert(r==50);if(!HH('L'))return false;t->list=r;return true;}
static TNew fresh_new(void){TNew t={0};t.font.indexed=true;return t;}
static bool owns_font_new(void*v,MarvelOriginalRepresentativeRef id,unsigned m){assert(m==16192);return owns_collection(v,id);}
static bool run_new(TNew*t)
{
    F*f=&t->font;
    MarvelOriginalCollectionIdEmptyOps getter={.ctx=f,.owns_collection_id=owns_collection,.read_id_value=typed_get};
    MarvelOriginalCollectionStringOps indexed=ops;
    indexed.setter.collection.ctx=f;indexed.setter.collection.get_default_value=default_value;
    indexed.owns_indexed_id=owns_indexed;indexed.write_index=index_write;indexed.base_object_ctor=object_ctor;indexed.indexed_getter=&getter;indexed.source_string_inequality=inequality;
    MarvelOriginalFontIdOps font={&indexed,owns_font_new};
    MarvelOriginalButtonDisplayCtorPrefixOps o={t,&font,own_new,zero_new,vec_new,font_new,bridge_new,store_font_new,index_new,builder_new,store_builder_new,list_new,store_list_new};
    return marvel_original_button_display_constructor_prefix(&o,&(MarvelOriginalAnimatedObjectCall){20,21});
}
int main(void){
    unsigned n=0;TNew t=fresh_new();const char*outer="OzPzSfQFhibBlL",*inner="IODTIWiiegsieiieg";
    assert(run_new(&t)&&!strcmp(t.trace,outer)&&!strcmp(t.font.trace,inner)&&t.font_ref==30&&t.builder==40&&t.list==50&&t.vectors==2&&t.indices[0]==-1&&t.indices[1]==-1&&t.font.indexes==2&&t.font.writes==1);++n;
    for(unsigned i=1;i<=strlen(outer);++i){t=fresh_new();t.fail=i;assert(!run_new(&t)&&t.n==i&&!strncmp(t.trace,outer,i));++n;}
    for(unsigned i=1;i<=strlen(inner);++i){t=fresh_new();t.font.fail=i;assert(!run_new(&t)&&!strcmp(t.trace,"OzPzSfQ")&&t.font.n==i&&!strncmp(t.font.trace,inner,i)&&!t.font_ref);++n;}
    t=fresh_new();t.badfont=true;assert(!run_new(&t)&&!strcmp(t.trace,"OzPzSf"));++n;
    t=fresh_new();t.badbuilder=true;assert(!run_new(&t)&&!strcmp(t.trace,"OzPzSfQFhib"));++n;
    t=fresh_new();t.badlist=true;assert(!run_new(&t)&&!strcmp(t.trace,"OzPzSfQFhibBl"));++n;
    t=fresh_new();t.badvisit=true;assert(!run_new(&t)&&!strcmp(t.trace,"OzPzSfQFhibBl"));++n;
    t=fresh_new();t.deny_font=true;assert(!run_new(&t)&&!strcmp(t.trace,"OzPzSfQ")&&!t.font.n);++n;
    printf("PASS %u original ButtonDisplay logical constructor prefix cases\n",n);
}
