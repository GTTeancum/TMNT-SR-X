#ifndef MARVEL_ORIGINAL_PLAYFIELD_CONSTRUCTION_H
#define MARVEL_ORIGINAL_PLAYFIELD_CONSTRUCTION_H
#include "marvel_original_scene_get_player.h"
#include "marvel_original_collection_id.h"
typedef struct MarvelOriginalPlayfieldCtorRef {
    MarvelOriginalRepresentativeRef playfield,occurrence;
} MarvelOriginalPlayfieldCtorRef;
typedef struct MarvelOriginalRenderListCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,MarvelOriginalRepresentativeRef);
    bool (*new_render_item_list)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_items_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*object_ctor)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalRenderListCtorOps;
static inline bool morl_owned(MarvelOriginalRepresentativeRef r,const MarvelOriginalRenderListCtorOps*o)
{return o&&o->owns_constructor&&marvel_original_representative_valid(r)&&o->owns_constructor(o->ctx,r);}
/* #16377 RenderList logical ctor only, no renderer or draw. */
static inline MarvelOriginalRepresentativeResult marvel_original_render_list_construct(MarvelOriginalRepresentativeRef r,const MarvelOriginalRenderListCtorOps*o)
{
    if(!morl_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef items={0};
    return o->new_render_item_list&&o->new_render_item_list(o->ctx,&items)&&morl_owned(r,o)&&marvel_original_representative_valid(items)&&
       o->write_items_field&&o->write_items_field(o->ctx,r,items)&&morl_owned(r,o)&&
       o->object_ctor&&o->object_ctor(o->ctx,r)&&morl_owned(r,o)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
typedef struct MarvelOriginalColorOverlayCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_overlay_padding)(void *,MarvelOriginalRepresentativeRef,int32_t);
    /* Actual #9330 GameObject2d base ctor, including genuine identity
     * and all original dependencies, not actor activation or fallback. */
    bool (*actual_base_game_object_ctor)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalColorOverlayCtorOps;
static inline bool moco_owned(MarvelOriginalRepresentativeRef r,const MarvelOriginalColorOverlayCtorOps*o)
{return o&&o->owns_constructor&&marvel_original_representative_valid(r)&&o->owns_constructor(o->ctx,r);}
static inline MarvelOriginalRepresentativeResult marvel_original_color_overlay_construct(MarvelOriginalRepresentativeRef r,const MarvelOriginalColorOverlayCtorOps*o)
{
    if(!moco_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return o->write_overlay_padding&&o->write_overlay_padding(o->ctx,r,32)&&moco_owned(r,o)&&
       o->actual_base_game_object_ctor&&o->actual_base_game_object_ctor(o->ctx,r)&&moco_owned(r,o)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
typedef struct MarvelOriginalPlayfieldCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalPlayfieldCtorRef*);
    bool (*new_layer_list)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_layer_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_tilesets_list)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_tilesets_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_render_list_receiver)(void *,MarvelOriginalRepresentativeRef*,const MarvelOriginalRenderListCtorOps**);
    bool (*write_render_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_overlay_receiver)(void *,MarvelOriginalRepresentativeRef*,const MarvelOriginalColorOverlayCtorOps**);
    bool (*source_string_literal)(void *,const MarvelOriginalPlayfieldCtorRef*,const char*,MarvelOriginalRepresentativeRef*,MarvelOriginalCollectionValue*);
    bool (*owns_literal)(void *,const MarvelOriginalPlayfieldCtorRef*,const char*,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue);
    bool (*actual_overlay_set_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_priority_receiver)(void *,const MarvelOriginalPlayfieldCtorRef*,MarvelOriginalRepresentativeRef*);
    bool (*owns_priority_receiver)(void *,const MarvelOriginalPlayfieldCtorRef*,MarvelOriginalRepresentativeRef);
    const MarvelOriginalCollectionStringOps *collection;
    bool (*actual_overlay_set_priority)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_background_overlay)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_foreground_overlay)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*object_ctor)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalPlayfieldCtorOps;
typedef enum MarvelOriginalPlayfieldCtorResult {
    MARVEL_ORIGINAL_PLAYFIELD_CTOR_UNAVAILABLE,
    MARVEL_ORIGINAL_PLAYFIELD_CTOR_INCOMPLETE,
    MARVEL_ORIGINAL_PLAYFIELD_CTOR_LOGICAL_FALSE_PATH_COMPLETE,
    MARVEL_ORIGINAL_PLAYFIELD_CTOR_AWAIT_SPECIAL_LAYER
} MarvelOriginalPlayfieldCtorResult;
typedef struct MarvelOriginalPlayfieldSpecialLayerBoundary {
    MarvelOriginalPlayfieldCtorRef actual;
    MarvelOriginalRepresentativeRef description,filename;
    uint32_t method,call_il,callee;
    int32_t index;
} MarvelOriginalPlayfieldSpecialLayerBoundary;
static inline bool mopfc_owned(const MarvelOriginalPlayfieldCtorRef*r,const MarvelOriginalPlayfieldCtorOps*o)
{
    return r&&o&&o->owns_constructor&&marvel_original_representative_valid(r->playfield)&&marvel_original_representative_valid(r->occurrence)&&
       o->owns_constructor(o->ctx,r);
}
#define MOPFC(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mopfc_owned(r,o))
static inline bool mopfc_literal(const MarvelOriginalPlayfieldCtorRef*r,const MarvelOriginalPlayfieldCtorOps*o,const char*literal,MarvelOriginalRepresentativeRef*raw,MarvelOriginalCollectionValue*value)
{
    return MOPFC(source_string_literal,r,literal,raw,value)&&marvel_original_representative_valid(*raw)&&marvel_original_representative_valid(value->token)&&
       MOPFC(owns_literal,r,literal,*raw,*value);
}
/* Original pair of source overlay constructor call sequences, reused
 * for both actual authored-in-code default overlays. Same captured object
 * throughout each Name/priority publication; no scene insertion. */
static inline bool mopfc_overlay(const MarvelOriginalPlayfieldCtorRef*r,const MarvelOriginalPlayfieldCtorOps*o,const char*name,const char*priority,MarvelOriginalRepresentativeRef*out)
{
    const MarvelOriginalColorOverlayCtorOps*a=NULL;MarvelOriginalRepresentativeRef actor={0},raw={0},id={0};MarvelOriginalCollectionValue value={0};
    if(!MOPFC(new_overlay_receiver,&actor,&a)||!a||a->ctx!=o->ctx||
       marvel_original_color_overlay_construct(actor,a)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mopfc_owned(r,o)||
       !mopfc_literal(r,o,name,&raw,&value)||!MOPFC(actual_overlay_set_name,actor,raw)||
       !mopfc_literal(r,o,priority,&raw,&value)||!o->collection||o->collection->setter.collection.ctx!=o->ctx||
       !MOPFC(new_priority_receiver,r,&id)||!marvel_original_representative_valid(id)||
       !MOPFC(owns_priority_receiver,r,id)||
       marvel_original_render_priority_id_ctor(id,o->collection,true,value)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !mopfc_owned(r,o)||!MOPFC(owns_priority_receiver,r,id)||!MOPFC(actual_overlay_set_priority,actor,id))
        return false;
    *out=actor;return true;
}
/* #16502 logical ctor. False has no later layer call; true stops before
 * actual InsertSpecialTileLayer at IL0082 (resource setter dependency).
 * Boundary is only next invocation arguments, never a source return. */
static inline MarvelOriginalPlayfieldCtorResult marvel_original_playfield_construct(const MarvelOriginalPlayfieldCtorRef*r,const MarvelOriginalPlayfieldCtorOps*o,bool special,MarvelOriginalPlayfieldSpecialLayerBoundary*out)
{
    if(!mopfc_owned(r,o)||(special&&!out))return MARVEL_ORIGINAL_PLAYFIELD_CTOR_UNAVAILABLE;
    MarvelOriginalRepresentativeRef v={0},description={0},filename={0};MarvelOriginalCollectionValue ignored={0};
    const MarvelOriginalRenderListCtorOps *render=NULL;
    if(!MOPFC(new_layer_list,&v)||!marvel_original_representative_valid(v)||!MOPFC(write_layer_list,r->playfield,v)||
       !MOPFC(new_tilesets_list,&v)||!marvel_original_representative_valid(v)||!MOPFC(write_tilesets_list,r->playfield,v)||
       !MOPFC(new_render_list_receiver,&v,&render)||!render||render->ctx!=o->ctx||
       marvel_original_render_list_construct(v,render)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mopfc_owned(r,o)||!MOPFC(write_render_list,r->playfield,v)||
       !mopfc_overlay(r,o,"OVERLAY_BackgroundColorOverlay","BackgroundFlash",&v)||!MOPFC(write_background_overlay,r->playfield,v)||
       !mopfc_overlay(r,o,"OVERLAY_ForegroundColorOverlay","AboveForegroundVFX",&v)||!MOPFC(write_foreground_overlay,r->playfield,v)||
       !MOPFC(object_ctor,r->playfield))return MARVEL_ORIGINAL_PLAYFIELD_CTOR_INCOMPLETE;
    if(!special)return MARVEL_ORIGINAL_PLAYFIELD_CTOR_LOGICAL_FALSE_PATH_COMPLETE;
    if(!mopfc_literal(r,o,"Collision",&description,&ignored)||!mopfc_literal(r,o,"Editor\\collisionkit",&filename,&ignored))
        return MARVEL_ORIGINAL_PLAYFIELD_CTOR_INCOMPLETE;
    *out=(MarvelOriginalPlayfieldSpecialLayerBoundary){*r,description,filename,16502u,0x82u,16527u,0};
    return MARVEL_ORIGINAL_PLAYFIELD_CTOR_AWAIT_SPECIAL_LAYER;
}
#undef MOPFC
#endif
