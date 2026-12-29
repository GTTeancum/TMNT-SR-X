#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_menuhelper_default_text_selection_style.h"
#define main canonical_indexed_fixture_main
#include "verify-original-collection-string-raise.c"
#undef main
typedef struct T {F font;char trace[80];unsigned n,fail,reads,visits,colors,black,vecs;bool deny_style,alias,dup_visit,final_null;MarvelOriginalAnimatorRef cache,stylefont;int32_t casing;} T;
static const int default_id=10;
static bool hit(T*t,char c){assert(t->n+1<sizeof t->trace);t->trace[t->n++]=c;return t->n!=t->fail;}
#define S void*v,uint64_t q
#define H(c) (assert(q==11),hit(v,c))
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define X(c) (assert(a->object==20&&a->source_visit>=50&&a->source_visit<=60),hit(v,c))
static bool static_own(S,unsigned m){assert(m==13867);return H('O');}
static bool cache_read(S,MarvelOriginalAnimatorRef*out){T*t=v;++t->reads;*out=t->final_null&&t->reads==2?0:t->cache;return H('r');}
static bool new_style(S,MarvelOriginalAnimatedObjectCall*out,MarvelOriginalStyleFontChild*first){*out=(MarvelOriginalAnimatedObjectCall){20,21};*first=(MarvelOriginalStyleFontChild){30,R(&default_id),31};return H('s');}
static bool completed(S,const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalStyleFontChild*f){T*t=v;assert(a->object==20&&a->source_visit==21&&f->ref==30&&same(f->id,R(&default_id)));return H('Q')&&!t->deny_style;}
static bool name_literal(S,MarvelOriginalCollectionValue*out){out->token=R(&typed_nonempty);return H('n');}
static bool reserve(S,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalStyleFontChild*out){T*t=v;assert(a->object==20);*out=(MarvelOriginalStyleFontChild){t->alias?30:40,R(&id_obj),41};return H('N');}
static bool own_font(S,const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalStyleFontChild*c,const MarvelOriginalFontIdOps*o){assert(a->object==20&&c->ref==40&&same(c->id,R(&id_obj))&&o);return H('q');}
static bool font_method(void*v,MarvelOriginalRepresentativeRef id,unsigned m){assert(m==16193||m==9169);return owns_collection(v,id);}
static const unsigned setters[]={15084,15086,15088,15090,15092,15094,15096,15104,15106,15108,15110};
static bool setter(S,const MarvelOriginalAnimatedObjectCall*a,unsigned method,MarvelOriginalAnimatedObjectCall*out){T*t=v;assert(a->object==20&&t->visits<11&&method==setters[t->visits]);unsigned i=t->visits++;*out=(MarvelOriginalAnimatedObjectCall){20,t->dup_visit?50:50+i};return H('v');}
static bool setfont(A,MarvelOriginalAnimatorRef r){T*t=v;assert(r==40&&a->source_visit==50);if(!X('F'))return false;t->stylefont=r;return true;}
static bool rgba(S,int32_t r,int32_t g,int32_t b,int32_t alpha,MarvelOriginalButtonStyleColor*out){T*t=v;assert(t->colors<3&&alpha==255&&r==(t->colors==2?147:247)&&g==(t->colors==2?147:211)&&b==(t->colors==2?147:7));*out=(MarvelOriginalButtonStyleColor){100+t->colors++};return H('c');}
static bool black(S,MarvelOriginalButtonStyleColor*out){T*t=v;assert(t->black<3);*out=(MarvelOriginalButtonStyleColor){103+t->black++};return H('b');}
static bool setcolor(A,unsigned m,MarvelOriginalButtonStyleColor c){T*t=v;assert(m==setters[t->visits-1]&&c.packed==99+t->visits-1);return X('C');}
static bool vec(S,float x,float y,MarvelOriginalButtonStyleVec2*out){T*t=v;assert(x==0&&y==1&&t->vecs<3);++t->vecs;*out=(MarvelOriginalButtonStyleVec2){x,y};return H('z');}
static bool setoffset(A,unsigned m,MarvelOriginalButtonStyleVec2 p){T*t=v;assert(m==setters[t->visits-1]&&p.x==0&&p.y==1);return X('Z');}
static bool setcase(A,int32_t n){T*t=v;assert(n==2&&a->source_visit==60);if(!X('K'))return false;t->casing=n;return true;}
static bool store(S,MarvelOriginalAnimatorRef r){T*t=v;assert(r==20);if(!H('W'))return false;t->cache=r;return true;}
static T fresh(void){T t={0};t.font.indexed=true;return t;}
static bool run(T*t,MarvelOriginalAnimatorRef*out){
    F*f=&t->font;MarvelOriginalCollectionIdEmptyOps getter={.ctx=f,.owns_collection_id=owns_collection,.read_id_value=typed_get};
    MarvelOriginalCollectionStringOps indexed=ops;indexed.setter.collection.ctx=f;indexed.setter.collection.get_default_value=default_value;indexed.owns_indexed_id=owns_indexed;indexed.write_index=index_write;indexed.base_object_ctor=object_ctor;indexed.indexed_getter=&getter;indexed.source_string_inequality=inequality;
    MarvelOriginalFontIdOps font={&indexed,font_method};
    MarvelOriginalMenuHelperDefaultTextStyleOps o={t,&font,static_own,cache_read,new_style,completed,name_literal,reserve,own_font,setter,setfont,rgba,black,setcolor,vec,setoffset,setcase,store};
    return marvel_original_menu_helper_get_default_text_selection_style(&o,11,out);
}
int main(void){
    unsigned n=0;T t=fresh();MarvelOriginalAnimatorRef out=0;
    const char*outer="OrsQnNqvFcvCcvCcvCbvCbvCbvCzvZzvZzvZvKWr",*font="IODTIWiiegsieiiegTIWiiegsieiieg";
    /* Original exact outer callback order. */
    assert(run(&t,&out)&&out==20&&t.cache==20&&t.stylefont==40&&t.casing==2&&t.visits==11&&t.colors==3&&t.black==3&&t.vecs==3&&!strcmp(t.font.trace,font));
    assert(!strcmp(t.trace,outer));unsigned len=t.n;++n;
    for(unsigned i=1;i<=len;++i){t=fresh();t.fail=i;assert(!run(&t,&out)&&t.n==i&&!strncmp(t.trace,outer,i));++n;}
    for(unsigned i=1;i<=strlen(font);++i){t=fresh();t.font.fail=i;assert(!run(&t,&out)&&t.font.n==i&&!t.cache);++n;}
    t=fresh();t.cache=90;assert(run(&t,&out)&&out==90&&!strcmp(t.trace,"Orr")&&!t.font.n);++n;
    t=fresh();t.cache=90;t.final_null=true;assert(run(&t,&out)&&!out&&!strcmp(t.trace,"Orr"));++n;
    t=fresh();t.deny_style=true;assert(!run(&t,&out)&&!strcmp(t.trace,"OrsQ"));++n;
    t=fresh();t.alias=true;assert(!run(&t,&out)&&!strcmp(t.trace,"OrsQnN"));++n;
    t=fresh();t.dup_visit=true;assert(!run(&t,&out)&&!t.cache);++n;
    printf("PASS %u original MenuHelper text selection style logical source cases\n",n);
}
