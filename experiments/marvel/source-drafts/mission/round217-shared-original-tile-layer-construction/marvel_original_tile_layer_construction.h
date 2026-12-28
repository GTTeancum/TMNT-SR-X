#ifndef MARVEL_ORIGINAL_TILE_LAYER_CONSTRUCTION_H
#define MARVEL_ORIGINAL_TILE_LAYER_CONSTRUCTION_H
#include "marvel_original_layer_init.h"
#include "marvel_original_camera_reset_lifecycle.h"
typedef struct MarvelOriginalTileCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,MarvelOriginalRepresentativeRef);
    bool (*object_ctor)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_tile_id)(void *,MarvelOriginalRepresentativeRef,int32_t);
} MarvelOriginalTileCtorOps;
static inline bool motc_owned(MarvelOriginalRepresentativeRef r,const MarvelOriginalTileCtorOps*o)
{return o&&o->owns_constructor&&marvel_original_representative_valid(r)&&o->owns_constructor(o->ctx,r);}
/* #16564 constructor(Int32): direct Object base then #16566 raw TileID. */
static inline MarvelOriginalRepresentativeResult marvel_original_tile_construct(MarvelOriginalRepresentativeRef tile,const MarvelOriginalTileCtorOps*o,int32_t id)
{
    if(!motc_owned(tile,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return o->object_ctor&&o->object_ctor(o->ctx,tile)&&motc_owned(tile,o)&&o->write_tile_id&&o->write_tile_id(o->ctx,tile,id)&&motc_owned(tile,o)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
typedef struct MarvelOriginalTileLayerCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalLayerCtorRef*);
    bool (*write_tile_size)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*write_empty_tileset_filename)(void *,MarvelOriginalRepresentativeRef);
    bool (*new_texture_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*write_texture_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_tile_scale)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*new_index_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*write_index_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*vector2_zero)(void *,MarvelOriginalScreenVec2 *);
    bool (*write_super_parallax_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*write_empty_tileset_info_path)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_super_parallax_speed)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    /* Actual non-indexed RenderPriorityID #18608 typed constructor with
     * its genuine source literal. Shared String provider still required. */
    bool (*new_render_priority_id)(void *,const char *,MarvelOriginalRepresentativeRef *);
    bool (*write_priority)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    const MarvelOriginalLayerCtorOps *base;
    bool (*new_tilemap)(void *,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*write_tilemap_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*read_tilemap_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*new_tile_row)(void *,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*store_map_row)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef);
    bool (*read_map_row)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    /* Genuine newobj allocation only, shared Tile #16564 below. */
    bool (*new_tile_receiver)(void *,MarvelOriginalRepresentativeRef *,const MarvelOriginalTileCtorOps **);
    bool (*store_row_tile)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef);
    bool (*color_white)(void *,MarvelOriginalCameraColor *);
    bool (*write_color_tint)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCameraColor);
} MarvelOriginalTileLayerCtorOps;
static inline bool motlc_owned(const MarvelOriginalLayerCtorRef*r,const MarvelOriginalTileLayerCtorOps*o)
{return r&&o&&o->owns_constructor&&marvel_original_representative_valid(r->layer)&&marvel_original_representative_valid(r->occurrence)&&o->owns_constructor(o->ctx,r);}
#define MOTLC(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&motlc_owned(r,o))
#define MOTLC_VALID(v) marvel_original_representative_valid(v)
/* Shared actual identical initializers IL0000–0066 in #16601/#16602.
 * Source lists are empty metadata collections, no texture creation. */
static inline MarvelOriginalRepresentativeResult marvel_original_tile_layer_construct_prefix(const MarvelOriginalLayerCtorRef*r,const MarvelOriginalTileLayerCtorOps*o)
{
    if(!motlc_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef v={0};MarvelOriginalScreenVec2 zero;
    if(!MOTLC(write_tile_size,r->layer,8)||!MOTLC(write_empty_tileset_filename,r->layer)||
       !MOTLC(new_texture_list,&v)||!MOTLC_VALID(v)||!MOTLC(write_texture_list,r->layer,v)||
       !MOTLC(write_tile_scale,r->layer,8)||!MOTLC(new_index_list,&v)||!MOTLC_VALID(v)||!MOTLC(write_index_list,r->layer,v)||
       !MOTLC(vector2_zero,&zero)||!MOTLC(write_super_parallax_position,r->layer,zero)||
       !MOTLC(write_empty_tileset_info_path,r->layer)||!MOTLC(vector2_zero,&zero)||!MOTLC(write_super_parallax_speed,r->layer,zero)||
       !MOTLC(new_render_priority_id,"Background",&v)||!MOTLC_VALID(v)||!MOTLC(write_priority,r->layer,v)||
       !o->base||o->base->ctx!=o->ctx||marvel_original_layer_construct(r,o->base)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!motlc_owned(r,o))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* Original #16601 bool constructor. False stops after prefix. True
 * new jagged array length1, publish, fresh map capture for row publication,
 * fresh map+row capture before actual new Tile(0), store retained row. */
static inline MarvelOriginalRepresentativeResult marvel_original_tile_layer_construct_bool(const MarvelOriginalLayerCtorRef*r,const MarvelOriginalTileLayerCtorOps*o,bool make_map)
{
    MarvelOriginalRepresentativeResult status=marvel_original_tile_layer_construct_prefix(r,o);
    if(status!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!make_map)return status;
    MarvelOriginalRepresentativeRef map={0},row={0},tile={0};const MarvelOriginalTileCtorOps*t=NULL;
    if(!MOTLC(new_tilemap,1,&map)||!MOTLC_VALID(map)||!MOTLC(write_tilemap_field,r->layer,map)||
       !MOTLC(read_tilemap_field,r->layer,&map)||!MOTLC_VALID(map)||!MOTLC(new_tile_row,1,&row)||!MOTLC_VALID(row)||
       !MOTLC(store_map_row,map,0,row)||!MOTLC(read_tilemap_field,r->layer,&map)||!MOTLC_VALID(map)||
       !MOTLC(read_map_row,map,0,&row)||!MOTLC_VALID(row)||
       !MOTLC(new_tile_receiver,&tile,&t)||!t||t->ctx!=o->ctx||
       marvel_original_tile_construct(tile,t,0)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!motlc_owned(r,o)||
       !MOTLC(store_row_tile,row,0,tile))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #16600 parameterless: invokes bool true then actual White and tint
 * backing #16626. The bool overload itself does not set white. */
static inline MarvelOriginalRepresentativeResult marvel_original_tile_layer_construct_default(const MarvelOriginalLayerCtorRef*r,const MarvelOriginalTileLayerCtorOps*o)
{
    MarvelOriginalRepresentativeResult status=marvel_original_tile_layer_construct_bool(r,o,true);
    if(status!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)return status;
    MarvelOriginalCameraColor color;
    return MOTLC(color_white,&color)&&MOTLC(write_color_tint,r->layer,color)?
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOTLC_VALID
#undef MOTLC
#endif
