#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_menuhelper_default_style.h"
typedef struct F {char trace[100],font_trace[100],style_trace[100];unsigned n,fn,sn,fail,ffail,sfail,reads,visits,style_colors,outer_colors,indexes[2],writes[2];bool change_final,alias,dup_visit,deny_ctor,bad_default_visit;MarvelOriginalAnimatorRef cache,font;MarvelOriginalRepresentativeRef values[2];MarvelOriginalButtonStyleVec2 offset;int32_t text_case;} F;
static const int ids[2]={0,1},empty_tok=2,named_tok=3;
static const char empty[]="",named[]="PommeTilt",id_prop[]="ID",empty_prop[]="IsEmpty";
static MarvelOriginalRepresentativeRef R(const void*p){return (MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool ihit(F*f,char c){assert(f->fn+1<sizeof f->font_trace);f->font_trace[f->fn++]=c;return f->fn!=f->ffail;}
static bool shit(F*f,char c){assert(f->sn+1<sizeof f->style_trace);f->style_trace[f->sn++]=c;return f->sn!=f->sfail;}
#define S void*v,uint64_t q
#define H(c) (assert(q==11),hit(v,c))
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define D(c) (assert(a->object==20),shit(v,c))
static bool own_static(S,unsigned m){assert(m==13868);return H('O');}
static bool cache_read(S,MarvelOriginalAnimatorRef*out){F*f=v;++f->reads;*out=f->reads==2&&f->change_final?0:f->cache;return H('r');}
static bool reserve_style(S,MarvelOriginalAnimatedObjectCall*out){*out=(MarvelOriginalAnimatedObjectCall){20,21};return H('s');}
static bool own_style(S,const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalButtonStyleFontCompositionOps*o){F*f=v;assert(a->object==20&&a->source_visit==21&&o);return H('Q')&&!f->deny_ctor;}
static bool literal_name(S,MarvelOriginalCollectionValue*out){out->token=R(&named_tok);return H('n');}
static bool reserve_named(S,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalStyleFontChild*out){F*f=v;assert(a->object==20&&a->source_visit==21);*out=(MarvelOriginalStyleFontChild){f->alias?30:40,R(&ids[1]),41};return H('N');}
static bool own_named(S,const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalStyleFontChild*first,const MarvelOriginalStyleFontChild*child,const MarvelOriginalFontIdOps*o){assert(a->object==20&&first->ref==30&&child->ref==40&&same(first->id,R(&ids[0]))&&same(child->id,R(&ids[1]))&&o);return H('q');}
static const unsigned setters[]={14635,14637,14639,14641,14643,14645,14647};
static const MarvelOriginalButtonStyleColorLiteral colors[]={MARVEL_BUTTON_STYLE_WHITE,MARVEL_BUTTON_STYLE_BLACK,MARVEL_BUTTON_STYLE_TRANSPARENT,MARVEL_BUTTON_STYLE_BLACK};
static bool visit(S,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalAnimatedObjectCall*out){F*f=v;assert(a->object==20&&m==setters[f->visits]);unsigned i=f->visits++;*out=(MarvelOriginalAnimatedObjectCall){20,f->dup_visit&&i?50:50+i};return H('v');}
static bool literal_color(S,MarvelOriginalButtonStyleColorLiteral l,MarvelOriginalButtonStyleColor*out){F*f=v;assert(f->outer_colors<4&&l==colors[f->outer_colors]);*out=(MarvelOriginalButtonStyleColor){100+f->outer_colors++};return H('c');}
static bool vector(S,float x,float y,MarvelOriginalButtonStyleVec2*out){assert(x==0&&y==1);*out=(MarvelOriginalButtonStyleVec2){x,y};return H('V');}
static bool cache_store(S,MarvelOriginalAnimatorRef r){F*f=v;assert(r==20);if(!H('W'))return false;f->cache=r;return true;}
static bool default_reserve(A,MarvelOriginalStyleFontChild*out){F*f=v;assert(a->source_visit==21);*out=(MarvelOriginalStyleFontChild){30,R(&ids[0]),f->bad_default_visit?11:31};return D('d');}
static bool default_owns(A,const MarvelOriginalStyleFontChild*c,const MarvelOriginalFontIdOps*o,unsigned m){assert(a->source_visit==21&&c->ref==30&&same(c->id,R(&ids[0]))&&m==16192&&o);return D('Q');}
static bool style_own(A,unsigned m){F*f=v;if(a->source_visit==21)assert(m==14648);else assert(a->source_visit>=50&&a->source_visit==49+f->visits&&m==setters[f->visits-1]);return D('o');}
static bool style_store_font(A,MarvelOriginalAnimatorRef r){F*f=v;assert(r==(a->source_visit==21?30:40));if(!D('F'))return false;f->font=r;return true;}
static bool style_color(A,MarvelOriginalButtonStyleColorLiteral l,MarvelOriginalButtonStyleColor*out){F*f=v;assert(a->source_visit==21&&f->style_colors<4&&l==colors[f->style_colors]);*out=(MarvelOriginalButtonStyleColor){10+f->style_colors++};return D('c');}
static bool style_store_color(A,MarvelOriginalButtonStyleColorField field,MarvelOriginalButtonStyleColor c){assert(c.packed==(a->source_visit==21?10u:100u)+(unsigned)field);return D((char)('0'+field));}
static bool zero(A,MarvelOriginalButtonStyleVec2*out){assert(a->source_visit==21);*out=(MarvelOriginalButtonStyleVec2){0,0};return D('z');}
static bool offset(A,MarvelOriginalButtonStyleVec2 p){F*f=v;assert(p.x==0&&p.y==(a->source_visit==21?0:1));f->offset=p;return D('S');}
static bool style_base(A){assert(a->source_visit==21);return D('B');}
static bool casing(A,int32_t n){F*f=v;assert(n==2&&a->source_visit==56);f->text_case=n;return D('C');}
static int slot(MarvelOriginalRepresentativeRef id){if(same(id,R(&ids[0])))return 0;if(same(id,R(&ids[1])))return 1;return -1;}
static bool id_own(void*v,MarvelOriginalRepresentativeRef id){(void)v;return slot(id)>=0;}
static bool font_own(void*v,MarvelOriginalRepresentativeRef id,unsigned m){assert((slot(id)==0&&m==16192)||(slot(id)==1&&(m==16193||m==9169)));return id_own(v,id);}
static bool idx(void*v,MarvelOriginalRepresentativeRef id,int32_t n){F*f=v;assert(slot(id)>=0&&n==-1);++f->indexes[slot(id)];return ihit(f,'I');}
static bool object_ctor(void*v,MarvelOriginalRepresentativeRef id){assert(slot(id)>=0);return ihit(v,'O');}
static bool default_value(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){assert(slot(id)>=0);out->token=R(&empty_tok);return ihit(v,'D');}
static bool write_value(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue val){F*f=v;int i=slot(id);assert(i>=0&&(same(val.token,R(&empty_tok))||(i==1&&same(val.token,R(&named_tok)))));f->values[i]=same(val.token,R(&named_tok))?R(named):R(empty);++f->writes[i];return ihit(f,'W');}
static bool target(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionStringSetTarget*out){assert(slot(id)>=0);*out=MARVEL_ORIGINAL_COLLECTION_STRING_SET_INDEXED;return ihit(v,'T');}
static bool prop(void*v,MarvelOriginalCollectionProperty p,MarvelOriginalRepresentativeRef*out){*out=R(p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?id_prop:empty_prop);return ihit(v,p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'i':'s');}
static bool equal(void*v,MarvelOriginalRepresentativeRef x,MarvelOriginalRepresentativeRef y,bool*out){*out=x.object&&y.object&&!strcmp(x.object,y.object);return ihit(v,'e');}
static bool get_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=v;assert(slot(id)>=0);*out=f->values[slot(id)];return ihit(f,'g');}
static bool run(F*f,MarvelOriginalAnimatorRef*out){
    MarvelOriginalCollectionStringOps indexed={.setter={.collection={.ctx=f,.owns_collection_id=id_own,.write_id_value=write_value,.get_default_value=default_value}},.owns_string_raise=id_own,.get_property_literal=prop,.source_string_equal=equal,.virtual_get_id=get_id,.resolve_virtual_set_target=target,.owns_indexed_id=id_own,.write_index=idx,.base_object_ctor=object_ctor};
    MarvelOriginalFontIdOps font={&indexed,font_own};
    MarvelOriginalButtonDisplayStyleOps style={.ctx=f,.owns_method=style_own,.store_style_font=style_store_font,.color_literal=style_color,.store_style_color=style_store_color,.vector2_zero=zero,.store_style_drop_shadow_offset=offset,.store_style_text_case=casing,.object_ctor=style_base};
    MarvelOriginalButtonStyleFontCompositionOps compose={.ctx=f,.style=&style,.font=&font,.reserve_font_id=default_reserve,.owns_font_occurrence=default_owns};
    MarvelOriginalMenuHelperDefaultStyleOps o={f,&compose,own_static,cache_read,reserve_style,own_style,literal_name,reserve_named,own_named,visit,literal_color,vector,cache_store};
    return marvel_original_menu_helper_get_button_display_style(&o,11,out);
}
int main(void){
    F f={0};MarvelOriginalAnimatorRef out=0;unsigned cases=0;
    assert(run(&f,&out)&&out==20&&f.cache==20&&f.reads==2&&f.font==40&&f.offset.y==1&&f.text_case==2&&f.indexes[0]==2&&f.indexes[1]==3&&f.writes[0]==1&&f.writes[1]==2&&same(f.values[1],R(named)));
    const char*outer="OrsQnNqvcvcvcvcvVvvWr",*style="odQFc0c1c2c3zSBoFo0o1o2o3oSoC",*inner="IODTIWiiegsieiiegIODTIWiiegsieiiegTIWiiegsieiieg";
    assert(!strcmp(f.trace,outer)&&!strcmp(f.style_trace,style)&&!strcmp(f.font_trace,inner));++cases;
    for(unsigned i=1;i<=strlen(outer);++i){f=(F){.fail=i};assert(!run(&f,&out)&&f.n==i&&!strncmp(f.trace,outer,i));++cases;}
    for(unsigned i=1;i<=strlen(style);++i){f=(F){.sfail=i};assert(!run(&f,&out)&&f.sn==i&&!strncmp(f.style_trace,style,i)&&!f.cache);++cases;}
    for(unsigned i=1;i<=strlen(inner);++i){f=(F){.ffail=i};assert(!run(&f,&out)&&f.fn==i&&!strncmp(f.font_trace,inner,i)&&!f.cache);++cases;}
    f=(F){.cache=77};assert(run(&f,&out)&&out==77&&!strcmp(f.trace,"Orr")&&!f.fn&&!f.sn);++cases;
    f=(F){.cache=77,.change_final=true};assert(run(&f,&out)&&!out&&!strcmp(f.trace,"Orr"));++cases;
    f=(F){.change_final=true};assert(run(&f,&out)&&!out&&f.cache==20);++cases;
    f=(F){.alias=true};assert(!run(&f,&out)&&!strcmp(f.trace,"OrsQnN")&&!f.cache);++cases;
    f=(F){.dup_visit=true};assert(!run(&f,&out)&&!strcmp(f.trace,"OrsQnNqvcv")&&!f.cache);++cases;
    f=(F){.deny_ctor=true};assert(!run(&f,&out)&&!strcmp(f.trace,"OrsQ")&&!f.sn);++cases;
    f=(F){.bad_default_visit=true};assert(!run(&f,&out)&&!strcmp(f.trace,"OrsQ")&&!strcmp(f.style_trace,"od")&&!f.fn);++cases;
    printf("PASS %u original MenuHelper logical default style source cases\n",cases);
}
