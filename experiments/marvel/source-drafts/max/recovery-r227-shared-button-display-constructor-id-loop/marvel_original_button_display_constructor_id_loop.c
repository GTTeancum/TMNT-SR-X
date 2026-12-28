#include "marvel_original_button_display_constructor_id_loop.h"
static bool same_ref(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
/* Existing canonical generic #9679 Clear, direct typed indexed virtual
 * setter composition, no second Clear or ID setter implementation. */
static bool clear_loc(const MarvelOriginalIndexedCtorEntryOps *o,MarvelOriginalRepresentativeRef id)
{
    if (!o || !marvel_original_collection_string_indexed_owned(id,o->shared)) return false;
    MarvelOriginalCollectionStringDispatch d={o->shared,id};
    const MarvelOriginalCollectionIdSetOps c={.ctx=&d,.owns_collection_id=marvel_original_collection_string_dispatch_owns,
        .get_default_value=marvel_original_collection_string_ctor_default,.virtual_set_id=marvel_original_collection_string_ctor_virtual_set};
    return marvel_original_collection_id_clear(id,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static bool array(const MarvelOriginalButtonDisplayCtorIdLoopOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonDisplayArrayField f,MarvelOriginalAnimatorRef *retained)
{
    MarvelOriginalAnimatorRef r=0;
    if (!CALL(o,array_field,a,f,&r) || !r || r==a->object || (*retained && *retained!=r)) return false;
    *retained=r;return true;
}
bool marvel_original_button_display_constructor_id_loop(const MarvelOriginalButtonDisplayCtorIdLoopOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef loc_array=0,anim_array=0,cell=0,icons=0;
    MarvelOriginalButtonDisplayLocChild locs[28]={{0}};
    MarvelOriginalAnimationIDCall anims[28]={{0}};
    uint64_t setters[28]={0},clears[28]={0};
    if (!o || !a || !a->object || !a->source_visit || !o->loc || !o->animation_ctor ||
        !o->animation_ctor->fields || !CALL(o,owns_method,a,14581) || !CALL(o,completed_constructor_arrays,a)) return false;
    for (int32_t i=0;i<28;++i) {
        MarvelOriginalButtonDisplayLocChild *l=&locs[i];MarvelOriginalAnimationIDCall *n=&anims[i],q={0};
        if (!array(o,a,MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID,&loc_array) ||
            !CALL(o,reserve_loc_id,a,i,l) || !l->ref || l->ref==a->object || l->ref==loc_array || l->ref==anim_array ||
            !l->source_visit || l->source_visit==a->source_visit || !marvel_original_representative_valid(l->id)) return false;
        for (int32_t j=0;j<i;++j) if (l->ref==locs[j].ref || l->ref==anims[j].id || same_ref(l->id,locs[j].id) ||
            l->source_visit==locs[j].source_visit || l->source_visit==anims[j].source_visit || l->source_visit==setters[j] || l->source_visit==clears[j]) return false;
        if (!CALL(o,owns_loc_ctor,a,i,l,o->loc) ||
            marvel_original_indexed_ctor_entry(l->id,o->loc,MARVEL_ORIGINAL_INDEXED_CTOR_LOC,false,(MarvelOriginalCollectionValue){0})!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED ||
            !CALL(o,store_cell,a,MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID,loc_array,i,l->ref) ||
            !array(o,a,MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID,&loc_array) ||
            !CALL(o,read_cell,a,MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID,loc_array,i,&cell) || cell!=l->ref ||
            !CALL(o,owns_loc_clear,a,i,l,cell,o->loc,&clears[i]) || !clears[i] || clears[i]==a->source_visit || clears[i]==l->source_visit) return false;
        for (int32_t j=0;j<i;++j) if (clears[i]==locs[j].source_visit || clears[i]==anims[j].source_visit || clears[i]==clears[j] || clears[i]==setters[j]) return false;
        if (!clear_loc(o->loc,l->id) ||
            !array(o,a,MARVEL_BUTTON_DISPLAY_ICON_ID,&anim_array) || anim_array==loc_array || anim_array==l->ref ||
            !CALL(o,reserve_animation_id,a,i,n) || !n->id || n->id==a->object || n->id==loc_array || n->id==anim_array ||
            !n->source_visit || n->source_visit==a->source_visit) return false;
        for (int32_t j=0;j<=i;++j) if (n->id==locs[j].ref || n->source_visit==locs[j].source_visit || n->source_visit==clears[j] ||
            (j<i && (n->id==anims[j].id || n->source_visit==anims[j].source_visit || n->source_visit==setters[j]))) return false;
        if (!CALL(o,owns_animation_ctor,a,i,n,o->animation_ctor) ||
            !marvel_original_animation_id_ctor(o->animation_ctor,n,false,0) ||
            !CALL(o,store_cell,a,MARVEL_BUTTON_DISPLAY_ICON_ID,anim_array,i,n->id) ||
            !array(o,a,MARVEL_BUTTON_DISPLAY_ICON_ID,&anim_array) ||
            !CALL(o,read_cell,a,MARVEL_BUTTON_DISPLAY_ICON_ID,anim_array,i,&cell) || cell!=n->id ||
            !CALL(o,icons_get,a,&icons) ||
            !CALL(o,source_setter_visit,a,i,n,cell,&q) || q.id!=n->id || !q.source_visit || q.source_visit==a->source_visit) return false;
        for (int32_t j=0;j<=i;++j) if (q.source_visit==locs[j].source_visit || q.source_visit==anims[j].source_visit || q.source_visit==clears[j] ||
            (j<i && q.source_visit==setters[j])) return false;
        setters[i]=q.source_visit;
        if (!marvel_original_animation_id_set_source(o->animation_ctor->fields,&q,icons)) return false;
    }
    return true;
}
#undef CALL
