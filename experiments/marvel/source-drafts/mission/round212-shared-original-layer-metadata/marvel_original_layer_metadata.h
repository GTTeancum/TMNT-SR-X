#ifndef MARVEL_ORIGINAL_LAYER_METADATA_H
#define MARVEL_ORIGINAL_LAYER_METADATA_H
#include "marvel_original_scene_screen_visibility.h"
typedef struct MarvelOriginalTileLayerMetadataOps {
    void *ctx;
    bool (*owns_layer)(void *,MarvelOriginalRepresentativeRef);
    bool (*tilemap_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*array_length)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*row_zero)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*tile_scale)(void *,MarvelOriginalRepresentativeRef,int32_t *);
} MarvelOriginalTileLayerMetadataOps;
static inline bool motlm_owned(MarvelOriginalRepresentativeRef layer,const MarvelOriginalTileLayerMetadataOps*o)
{return o&&o->owns_layer&&marvel_original_representative_valid(layer)&&o->owns_layer(o->ctx,layer);}
#define MOTLM(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&motlm_owned(layer,o))
/* #16627 Width: actual first field length zero => zero; otherwise fresh
 * field read, row at index zero, row length. No rectangularity padding. */
static inline MarvelOriginalRepresentativeResult marvel_original_tile_layer_width(MarvelOriginalRepresentativeRef layer,const MarvelOriginalTileLayerMetadataOps*o,int32_t*out)
{
    if(!out||!motlm_owned(layer,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef map={0},row={0};int32_t n=0;
    if(!MOTLM(tilemap_field,layer,&map)||!marvel_original_representative_valid(map)||
       !MOTLM(array_length,map,&n)||n<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(n&&(!MOTLM(tilemap_field,layer,&map)||!marvel_original_representative_valid(map)||
       !MOTLM(row_zero,map,&row)||!marvel_original_representative_valid(row)||!MOTLM(array_length,row,&n)||n<0))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=n;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #16628 Height is one actual field and ldlen. */
static inline MarvelOriginalRepresentativeResult marvel_original_tile_layer_height(MarvelOriginalRepresentativeRef layer,const MarvelOriginalTileLayerMetadataOps*o,int32_t*out)
{
    if(!out||!motlm_owned(layer,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef map={0};int32_t n=0;
    if(!MOTLM(tilemap_field,layer,&map)||!marvel_original_representative_valid(map)||
       !MOTLM(array_length,map,&n)||n<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=n;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #16631 Size: Width then Height converted to source single precision. */
static inline MarvelOriginalRepresentativeResult marvel_original_tile_layer_size(MarvelOriginalRepresentativeRef layer,const MarvelOriginalTileLayerMetadataOps*o,MarvelOriginalScreenVec2*out)
{
    if(!out||!motlm_owned(layer,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    int32_t w,h;
    if(marvel_original_tile_layer_width(layer,o,&w)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       marvel_original_tile_layer_height(layer,o,&h)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=(MarvelOriginalScreenVec2){(float)w,(float)h};return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline int32_t motlm_unchecked_mul(int32_t a,int32_t b)
{
    uint32_t bits=(uint32_t)a*(uint32_t)b;
    return bits<=INT32_MAX?(int32_t)bits:(int32_t)((int64_t)bits-INT64_C(4294967296));
}
/* #16668 GetLayerRect: origin zero, Width * fresh TileScale then Height *
 * fresh TileScale; original unchecked Int32 multiply (no clamp). */
static inline MarvelOriginalRepresentativeResult marvel_original_tile_layer_rect(MarvelOriginalRepresentativeRef layer,const MarvelOriginalTileLayerMetadataOps*o,MarvelOriginalScreenRect*out)
{
    if(!out||!motlm_owned(layer,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    int32_t w,h,s;
    if(marvel_original_tile_layer_width(layer,o,&w)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !MOTLM(tile_scale,layer,&s))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    w=motlm_unchecked_mul(w,s);
    if(marvel_original_tile_layer_height(layer,o,&h)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !MOTLM(tile_scale,layer,&s))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=(MarvelOriginalScreenRect){0,0,w,motlm_unchecked_mul(h,s)};
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MOTLM
typedef struct MarvelOriginalNullableLayerRect {
    bool has_value;MarvelOriginalScreenRect value;
} MarvelOriginalNullableLayerRect;
typedef struct MarvelOriginalLayerBoundsMetadataOps {
    void *ctx;
    bool (*owns_layer)(void *,MarvelOriginalRepresentativeRef);
    bool (*read_override)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalNullableLayerRect *);
    bool (*rectangle_inequality)(void *,MarvelOriginalScreenRect,MarvelOriginalScreenRect,bool *);
    bool (*write_override)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalNullableLayerRect);
    bool (*write_collision_bounds_dirty)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalLayerBoundsMetadataOps;
static inline bool molbm_owned(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerBoundsMetadataOps*o)
{return o&&o->owns_layer&&marvel_original_representative_valid(layer)&&o->owns_layer(o->ctx,layer);}
#define MOLBM(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&molbm_owned(layer,o))
/* #16420: actual nullable Rectangle snapshots. Mismatching HasValue is
 * unequal; both absent equal; both present original Rectangle inequality.
 * Actual override write then dirty=true only if different. */
static inline MarvelOriginalRepresentativeResult marvel_original_layer_set_override_bounds(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerBoundsMetadataOps*o,MarvelOriginalNullableLayerRect requested)
{
    if(!molbm_owned(layer,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalNullableLayerRect current={0};bool different;
    if(!MOLBM(read_override,layer,&current))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    different=current.has_value!=requested.has_value;
    if(!different&&current.has_value&&!MOLBM(rectangle_inequality,current.value,requested.value,&different))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!different)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    return MOLBM(write_override,layer,requested)&&MOLBM(write_collision_bounds_dirty,layer,true)?
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOLBM
#endif
