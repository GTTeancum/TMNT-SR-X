#ifndef MARVEL_ORIGINAL_GAME_OBJECT_LAYER_RESET_PREFIX_H
#define MARVEL_ORIGINAL_GAME_OBJECT_LAYER_RESET_PREFIX_H
#include "marvel_original_scene_playfield_metadata.h"
typedef struct MarvelOriginalGameObjectLayerResetRef {
    MarvelOriginalRepresentativeRef layer,occurrence;
} MarvelOriginalGameObjectLayerResetRef;
typedef struct MarvelOriginalGameObjectLayerResetOps {
    void *ctx;
    bool (*owns_reset)(void *,const MarvelOriginalGameObjectLayerResetRef*);
    bool (*write_force_hidden)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*object_names_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*names_clear)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef*);
    bool (*get_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*bind_playfield_metadata)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalPlayfieldMetadataOps**);
    bool (*bind_tile_layer_rect)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalTileLayerMetadataOps**);
    bool (*write_collision_layer_bounds)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenRect);
    bool (*read_collision_layer_bounds)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenRect*);
    bool (*get_scene_offset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2*);
    /* Actual pure Rectangle.Offset(Point) on the captured local struct,
     * not backing field and not physics/scene mutation. */
    bool (*offset_local_rect)(void *,MarvelOriginalScreenRect*,int32_t,int32_t);
    bool (*bind_override_metadata)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalLayerBoundsMetadataOps**);
    bool (*write_collision_bounds_dirty)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalGameObjectLayerResetOps;
typedef enum MarvelOriginalGameObjectLayerResetPrefixResult {
    MARVEL_ORIGINAL_LAYER_RESET_PREFIX_UNAVAILABLE,
    MARVEL_ORIGINAL_LAYER_RESET_PREFIX_INCOMPLETE,
    MARVEL_ORIGINAL_LAYER_RESET_PREFIX_AWAIT_ACTOR_LOOP
} MarvelOriginalGameObjectLayerResetPrefixResult;
typedef struct MarvelOriginalGameObjectLayerResetBoundary {
    MarvelOriginalGameObjectLayerResetRef actual;
    MarvelOriginalRepresentativeRef retained_active_scene;
    uint32_t method,next_il;
} MarvelOriginalGameObjectLayerResetBoundary;
static inline bool moglr_owned(const MarvelOriginalGameObjectLayerResetRef*r,const MarvelOriginalGameObjectLayerResetOps*o)
{return r&&o&&o->owns_reset&&marvel_original_representative_valid(r->layer)&&marvel_original_representative_valid(r->occurrence)&&o->owns_reset(o->ctx,r);}
#define MOGLR(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&moglr_owned(r,o))
/* Original #16486 base Layer.Reset: direct ForceHidden=false. */
static inline MarvelOriginalRepresentativeResult marvel_original_layer_reset_base(const MarvelOriginalGameObjectLayerResetRef*r,const MarvelOriginalGameObjectLayerResetOps*o)
{
    if(!moglr_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return MOGLR(write_force_hidden,r->layer,false)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #16435 only IL0000–005e, before actor enumeration/removal/reset.
 * No actual collision generation, actors, layer or root activation.
 * Retained actual Active scene captured once for its Playfield and Offset. */
static inline MarvelOriginalGameObjectLayerResetPrefixResult marvel_original_game_object_layer_reset_prefix(
    const MarvelOriginalGameObjectLayerResetRef*r,const MarvelOriginalGameObjectLayerResetOps*o,MarvelOriginalGameObjectLayerResetBoundary*out)
{
    if(!out||!moglr_owned(r,o))return MARVEL_ORIGINAL_LAYER_RESET_PREFIX_UNAVAILABLE;
    MarvelOriginalRepresentativeRef names={0},scene={0},pf={0},tile={0};
    MarvelOriginalScreenRect rect;MarvelOriginalScreenVec2 offset;int32_t x,y;
    const MarvelOriginalPlayfieldMetadataOps*p=NULL;const MarvelOriginalTileLayerMetadataOps*t=NULL;
    const MarvelOriginalLayerBoundsMetadataOps*b=NULL;
    if(marvel_original_layer_reset_base(r,o)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !MOGLR(object_names_field,r->layer,&names)||!marvel_original_representative_valid(names)||!MOGLR(names_clear,names)||
       !MOGLR(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
       !MOGLR(get_playfield,scene,&pf)||!marvel_original_representative_valid(pf)||
       !MOGLR(bind_playfield_metadata,pf,&p)||!p||p->ctx!=o->ctx||
       marvel_original_playfield_get_collision_layer(pf,p,&tile)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!moglr_owned(r,o)||!marvel_original_representative_valid(tile)||
       !MOGLR(bind_tile_layer_rect,tile,&t)||!t||t->ctx!=o->ctx||
       marvel_original_tile_layer_rect(tile,t,&rect)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!moglr_owned(r,o)||
       !MOGLR(write_collision_layer_bounds,r->layer,rect)||
       !MOGLR(read_collision_layer_bounds,r->layer,&rect)||
       !MOGLR(get_scene_offset,scene,&offset)||
       !marvel_original_screen_conv_i4(offset.x,&x)||!marvel_original_screen_conv_i4(offset.y,&y)||
       !MOGLR(offset_local_rect,&rect,x,y)||
       !MOGLR(bind_override_metadata,r->layer,&b)||!b||b->ctx!=o->ctx||
       marvel_original_layer_set_override_bounds(r->layer,b,(MarvelOriginalNullableLayerRect){0})!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!moglr_owned(r,o)||
       !MOGLR(write_collision_bounds_dirty,r->layer,false))
        return MARVEL_ORIGINAL_LAYER_RESET_PREFIX_INCOMPLETE;
    /* Original Offset modifies only local V2; no stfld follows. */
    *out=(MarvelOriginalGameObjectLayerResetBoundary){*r,scene,16435u,0x5eu};
    return MARVEL_ORIGINAL_LAYER_RESET_PREFIX_AWAIT_ACTOR_LOOP;
}
#undef MOGLR
#endif
