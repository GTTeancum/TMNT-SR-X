#include "marvel_original_menuhelper_default_text_selection_style.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static bool visit(const MarvelOriginalMenuHelperDefaultTextStyleOps *o,uint64_t v,const MarvelOriginalAnimatedObjectCall *s,const MarvelOriginalStyleFontChild *first,const MarvelOriginalStyleFontChild *named,unsigned method,uint64_t seen[11],unsigned n,MarvelOriginalAnimatedObjectCall *out)
{
    *out=(MarvelOriginalAnimatedObjectCall){0};
    if(!CALL(o,setter_visit,v,s,method,out)||out->object!=s->object||!out->source_visit||
       out->source_visit==v||out->source_visit==s->source_visit||out->source_visit==first->source_visit||out->source_visit==named->source_visit)return false;
    for(unsigned i=0;i<n;++i)if(seen[i]==out->source_visit)return false;
    seen[n]=out->source_visit;return true;
}
bool marvel_original_menu_helper_get_default_text_selection_style(const MarvelOriginalMenuHelperDefaultTextStyleOps *o,uint64_t v,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef retained=0;
    if(!o||!v||!out||!CALL(o,owns_static_method,v,13867)||!CALL(o,default_style_static_field,v,&retained))return false;
    if(!retained){
        MarvelOriginalAnimatedObjectCall s={0},q={0};
        MarvelOriginalStyleFontChild first={0},named={0};
        MarvelOriginalCollectionValue name={0};uint64_t seen[11]={0};
        if(!o->font||!CALL(o,new_completed_style,v,&s,&first)||!s.object||!s.source_visit||s.source_visit==v||
           !first.ref||first.ref==s.object||!first.source_visit||first.source_visit==v||first.source_visit==s.source_visit||
           !marvel_original_representative_valid(first.id)||!CALL(o,owns_completed_style,v,&s,&first)||
           !CALL(o,groundhog_literal,v,&name)||!marvel_original_representative_valid(name.token)||
           !CALL(o,reserve_named_font,v,&s,&named)||!named.ref||named.ref==s.object||named.ref==first.ref||
           !named.source_visit||named.source_visit==v||named.source_visit==s.source_visit||named.source_visit==first.source_visit||
           !marvel_original_representative_valid(named.id)||(named.id.object==first.id.object&&named.id.lifetime==first.id.lifetime)||
           !CALL(o,owns_named_font_ctor,v,&s,&named,o->font)||
           marvel_original_font_id_ctor_string(o->font,named.id,name)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !visit(o,v,&s,&first,&named,15084,seen,0,&q)||!CALL(o,set_font,&q,named.ref))return false;
        for(unsigned i=0;i<6;++i){
            MarvelOriginalButtonStyleColor c={0};const unsigned method=15086+2*i;
            /* Three independent original RGBA constructors, then
             * three separate original Color.Black getter occurrences. */
            if(i<3){
                const int32_t r=i==2?147:247,g=i==2?147:211,b=i==2?147:7;
                if(!CALL(o,color_ctor_rgba,v,r,g,b,255,&c))return false;
            }else if(!CALL(o,color_black,v,&c))return false;
            if(!visit(o,v,&s,&first,&named,method,seen,i+1,&q)||!CALL(o,set_color,&q,method,c))return false;
        }
        for(unsigned i=0;i<3;++i){
            MarvelOriginalButtonStyleVec2 vec={0};const unsigned method=15104+2*i;
            if(!CALL(o,vector2_ctor,v,0.0f,1.0f,&vec)||
               !visit(o,v,&s,&first,&named,method,seen,i+7,&q)||!CALL(o,set_offset,&q,method,vec))return false;
        }
        if(!visit(o,v,&s,&first,&named,15110,seen,10,&q)||!CALL(o,set_case,&q,2)||
           !CALL(o,store_default_style_static_field,v,s.object))return false;
    }
    return CALL(o,default_style_static_field,v,out);
}
#undef CALL
