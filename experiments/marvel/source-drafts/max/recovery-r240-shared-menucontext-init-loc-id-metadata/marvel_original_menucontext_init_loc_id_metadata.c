#include "marvel_original_menucontext_init_loc_id_metadata.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static bool same_ref(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object && a.lifetime==b.lifetime;}
MarvelOriginalMenuInitLocBranch marvel_original_menu_context_init_loc_id_metadata(const MarvelOriginalMenuInitLocMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    const int32_t flags[]={1,32,8};
    MarvelOriginalAnimatorRef display=0;
    MarvelOriginalButtonDisplayLocChild children[3]={{0}};
    uint64_t setters[3]={0};
    if (!o || !a || !a->object || !a->source_visit ||
        !CALL(o,owns_method,a,13924) || !CALL(o,completed_earlier_init_source,a) ||
        !CALL(o,button_display_field,a,&display))return MARVEL_MENU_INIT_LOC_UNAVAILABLE;
    if (!display)return MARVEL_MENU_INIT_LOC_NO_DISPLAY_AT_0090;
    for(unsigned i=0;i<3;++i){
        MarvelOriginalMenuInitLocLiteral literal=(MarvelOriginalMenuInitLocLiteral)i;
        MarvelOriginalCollectionValue name={0};
        MarvelOriginalButtonDisplayLocChild *c=&children[i];
        MarvelOriginalAnimatedObjectCall setter={0};
        /* Each original expression rereads actual field, then evaluates
         * a distinct named LocID newobj even when receiver is null. */
        if (!CALL(o,button_display_field,a,&display) ||
            !CALL(o,source_literal,a,literal,&name) || !marvel_original_representative_valid(name.token) ||
            !CALL(o,reserve_named_loc_id,a,literal,c) || !c->ref || c->ref==a->object || c->ref==display ||
            !c->source_visit || c->source_visit==a->source_visit ||
            !marvel_original_representative_valid(c->id))return MARVEL_MENU_INIT_LOC_UNAVAILABLE;
        for(unsigned j=0;j<i;++j)if(c->ref==children[j].ref || same_ref(c->id,children[j].id) ||
            c->source_visit==children[j].source_visit || c->source_visit==setters[j])return MARVEL_MENU_INIT_LOC_UNAVAILABLE;
        if (!CALL(o,owns_named_loc_ctor,a,literal,c,o->loc) ||
            marvel_original_indexed_ctor_entry(c->id,o->loc,MARVEL_ORIGINAL_INDEXED_CTOR_LOC,true,name)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED ||
            !display || display==a->object || !CALL(o,set_loc_visit,a,display,c,&setter) ||
            setter.object!=display || !setter.source_visit || setter.source_visit==a->source_visit)return MARVEL_MENU_INIT_LOC_UNAVAILABLE;
        for(unsigned j=0;j<=i;++j)if(setter.source_visit==children[j].source_visit ||
            (j<i && setter.source_visit==setters[j]))return MARVEL_MENU_INIT_LOC_UNAVAILABLE;
        setters[i]=setter.source_visit;
        if(!marvel_original_button_display_set_loc_id(o->display,&setter,flags[i],c->ref))return MARVEL_MENU_INIT_LOC_UNAVAILABLE;
    }
    return MARVEL_MENU_INIT_LOC_NEEDS_REFRESH_AT_0085;
}
#undef CALL
