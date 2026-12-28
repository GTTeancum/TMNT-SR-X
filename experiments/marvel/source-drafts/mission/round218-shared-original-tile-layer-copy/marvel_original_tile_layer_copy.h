#ifndef MARVEL_ORIGINAL_TILE_LAYER_COPY_H
#define MARVEL_ORIGINAL_TILE_LAYER_COPY_H
#include "marvel_original_tile_layer_construction.h"
typedef struct MarvelOriginalTileLayerCopyOps {
    void *ctx;
    bool (*owns_copy)(void *,const MarvelOriginalLayerCtorRef*,MarvelOriginalRepresentativeRef);
    const MarvelOriginalTileLayerCtorOps *ctor;
    bool (*source_tilemap)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*array_length)(void *,MarvelOriginalRepresentativeRef,int32_t*);
    bool (*source_row)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef*);
    bool (*source_tile_size)(void *,MarvelOriginalRepresentativeRef,int32_t*);
    bool (*source_tile_scale)(void *,MarvelOriginalRepresentativeRef,int32_t*);
    bool (*source_tileset_filename)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
} MarvelOriginalTileLayerCopyOps;
typedef struct MarvelOriginalTileLayerCopyBoundary {
    MarvelOriginalLayerCtorRef destination;
    MarvelOriginalRepresentativeRef source,filename;
    uint32_t source_method,call_il,callee_method;
} MarvelOriginalTileLayerCopyBoundary;
typedef enum MarvelOriginalTileLayerCopyResult {
    MARVEL_ORIGINAL_TILE_COPY_UNAVAILABLE,
    MARVEL_ORIGINAL_TILE_COPY_INCOMPLETE,
    MARVEL_ORIGINAL_TILE_COPY_AWAIT_TILESET_FILENAME
} MarvelOriginalTileLayerCopyResult;
static inline bool motlcopy_current(const MarvelOriginalLayerCtorRef*r,MarvelOriginalRepresentativeRef source,const MarvelOriginalTileLayerCopyOps*o)
{
    return r&&o&&o->owns_copy&&o->ctor&&o->ctor->ctx==o->ctx&&
       marvel_original_representative_nullable(source)&&o->owns_copy(o->ctx,r,source)&&motlc_owned(r,o->ctor);
}
#define COPY_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&motlcopy_current(r,source,o))
#define COPY_CTOR(op,...) (o->ctor->op&&o->ctor->op(o->ctx,__VA_ARGS__)&&motlcopy_current(r,source,o))
static inline bool motlcopy_source_map_length(const MarvelOriginalLayerCtorRef*r,MarvelOriginalRepresentativeRef source,const MarvelOriginalTileLayerCopyOps*o,int32_t*out)
{
    MarvelOriginalRepresentativeRef map={0};
    return source.object&&COPY_CALL(source_tilemap,source,&map)&&marvel_original_representative_valid(map)&&
       COPY_CALL(array_length,map,out)&&*out>=0;
}
static inline bool motlcopy_source_row_length(const MarvelOriginalLayerCtorRef*r,MarvelOriginalRepresentativeRef source,const MarvelOriginalTileLayerCopyOps*o,int32_t i,int32_t*out)
{
    MarvelOriginalRepresentativeRef map={0},row={0};
    return source.object&&COPY_CALL(source_tilemap,source,&map)&&marvel_original_representative_valid(map)&&
       COPY_CALL(source_row,map,i,&row)&&marvel_original_representative_valid(row)&&COPY_CALL(array_length,row,out)&&*out>=0;
}
/* #16602 up to original IL00e7 call to #16605. Distinct copy source
 * constructs fresh blank Tiles, not copies of source tile IDs. Actual
 * source filename setter can perform asset/graphics work; this method
 * deliberately stops before that invocation and does not claim return. */
static inline MarvelOriginalTileLayerCopyResult marvel_original_tile_layer_construct_copy_before_filename(
    const MarvelOriginalLayerCtorRef*r,MarvelOriginalRepresentativeRef source,const MarvelOriginalTileLayerCopyOps*o,MarvelOriginalTileLayerCopyBoundary*out)
{
    if(!out||!motlcopy_current(r,source,o))return MARVEL_ORIGINAL_TILE_COPY_UNAVAILABLE;
    if(marvel_original_tile_layer_construct_prefix(r,o->ctor)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!motlcopy_current(r,source,o))
        return MARVEL_ORIGINAL_TILE_COPY_INCOMPLETE;
    MarvelOriginalRepresentativeRef map={0},row={0},tile={0};int32_t n,v;
    if(!motlcopy_source_map_length(r,source,o,&n)||!COPY_CTOR(new_tilemap,n,&map)||!marvel_original_representative_valid(map)||
       !COPY_CTOR(write_tilemap_field,r->layer,map))goto incomplete;
    for(int32_t i=0;;++i){
        if(!motlcopy_source_map_length(r,source,o,&n))goto incomplete;
        if(i>=n)break;
        /* Destination map captured before source's fresh row length. */
        if(!COPY_CTOR(read_tilemap_field,r->layer,&map)||!marvel_original_representative_valid(map)||
           !motlcopy_source_row_length(r,source,o,i,&n)||!COPY_CTOR(new_tile_row,n,&row)||
           !marvel_original_representative_valid(row)||!COPY_CTOR(store_map_row,map,i,row))goto incomplete;
        for(int32_t j=0;;++j){
            if(!motlcopy_source_row_length(r,source,o,i,&n))goto incomplete;
            if(j>=n)break;
            const MarvelOriginalTileCtorOps*t=NULL;
            if(!COPY_CTOR(read_tilemap_field,r->layer,&map)||!marvel_original_representative_valid(map)||
               !COPY_CTOR(read_map_row,map,i,&row)||!marvel_original_representative_valid(row)||
               !COPY_CTOR(new_tile_receiver,&tile,&t)||!t||t->ctx!=o->ctx||
               marvel_original_tile_construct(tile,t,0)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!motlcopy_current(r,source,o)||
               !COPY_CTOR(store_row_tile,row,j,tile))goto incomplete;
        }
    }
    if(!COPY_CALL(source_tile_size,source,&v)||!COPY_CTOR(write_tile_size,r->layer,v)||
       !COPY_CALL(source_tile_scale,source,&v)||!COPY_CTOR(write_tile_scale,r->layer,v)||
       !COPY_CALL(source_tileset_filename,source,&tile)||!marvel_original_representative_nullable(tile))
        goto incomplete;
    *out=(MarvelOriginalTileLayerCopyBoundary){*r,source,tile,16602u,0xe7u,16605u};
    return MARVEL_ORIGINAL_TILE_COPY_AWAIT_TILESET_FILENAME;
incomplete:return MARVEL_ORIGINAL_TILE_COPY_INCOMPLETE;
}
#undef COPY_CTOR
#undef COPY_CALL
#endif
