#ifndef MARVEL_ORIGINAL_SPECIAL_LAYER_PREFIX_H
#define MARVEL_ORIGINAL_SPECIAL_LAYER_PREFIX_H
#include "marvel_original_playfield_construction.h"
#include "marvel_original_tile_layer_construction.h"
typedef struct MarvelOriginalSpecialLayerCallRef {
    MarvelOriginalRepresentativeRef playfield,occurrence;
    int32_t index;
    MarvelOriginalRepresentativeRef description,filename;
} MarvelOriginalSpecialLayerCallRef;
typedef struct MarvelOriginalSpecialLayerPrefixOps {
    void *ctx;
    /* Actual #16527 method occurrence, retained receiver and original
     * arguments. A constructor's structural boundary alone is not this. */
    bool (*owns_call)(void *,const MarvelOriginalSpecialLayerCallRef*);
    bool (*owns_ctor_call)(void *,const MarvelOriginalPlayfieldSpecialLayerBoundary*,const MarvelOriginalSpecialLayerCallRef*);
    /* Actual unconstructed TileLayer receiver for source newobj #16601,
     * and precise same-object constructor authority. */
    bool (*new_tile_layer_receiver)(void *,const MarvelOriginalSpecialLayerCallRef*,MarvelOriginalLayerCtorRef*,const MarvelOriginalTileLayerCtorOps**);
    bool (*owns_new_receiver)(void *,const MarvelOriginalSpecialLayerCallRef*,const MarvelOriginalLayerCtorRef*);
} MarvelOriginalSpecialLayerPrefixOps;
typedef struct MarvelOriginalSpecialLayerFilenameBoundary {
    MarvelOriginalSpecialLayerCallRef actual;
    MarvelOriginalLayerCtorRef tile_layer;
    uint32_t method,call_il,callee;
} MarvelOriginalSpecialLayerFilenameBoundary;
typedef enum MarvelOriginalSpecialLayerPrefixResult {
    MARVEL_ORIGINAL_SPECIAL_LAYER_UNAVAILABLE,
    MARVEL_ORIGINAL_SPECIAL_LAYER_INCOMPLETE,
    MARVEL_ORIGINAL_SPECIAL_LAYER_AWAIT_FILENAME
} MarvelOriginalSpecialLayerPrefixResult;
static inline bool moslp_same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object&&a.lifetime==b.lifetime;}
static inline bool moslp_owned(const MarvelOriginalSpecialLayerCallRef*r,const MarvelOriginalSpecialLayerPrefixOps*o)
{
    return r&&o&&o->owns_call&&marvel_original_representative_valid(r->playfield)&&marvel_original_representative_valid(r->occurrence)&&
       marvel_original_representative_nullable(r->description)&&marvel_original_representative_nullable(r->filename)&&o->owns_call(o->ctx,r);
}
/* Original #16527 IL0000–0009: direct new TileLayer(true) #16601
 * (NOT parameterless #16600 which adds White). Retain constructed local
 * Layer. Stop before virtual #16605 resource-dependent setter at IL0009.
 * No Description, LayerList.Insert or returned source object. */
static inline MarvelOriginalSpecialLayerPrefixResult marvel_original_playfield_special_layer_prefix(
    const MarvelOriginalSpecialLayerCallRef*r,const MarvelOriginalSpecialLayerPrefixOps*o,MarvelOriginalSpecialLayerFilenameBoundary*out)
{
    if(!out||!moslp_owned(r,o))return MARVEL_ORIGINAL_SPECIAL_LAYER_UNAVAILABLE;
    MarvelOriginalLayerCtorRef receiver={0};const MarvelOriginalTileLayerCtorOps*t=NULL;
    if(!o->new_tile_layer_receiver||!o->owns_new_receiver||
       !o->new_tile_layer_receiver(o->ctx,r,&receiver,&t)||!moslp_owned(r,o)||!t||t->ctx!=o->ctx||
       !marvel_original_representative_valid(receiver.layer)||!marvel_original_representative_valid(receiver.occurrence)||
       !o->owns_new_receiver(o->ctx,r,&receiver)||
       marvel_original_tile_layer_construct_bool(&receiver,t,true)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !moslp_owned(r,o)||!o->owns_new_receiver(o->ctx,r,&receiver))
        return MARVEL_ORIGINAL_SPECIAL_LAYER_INCOMPLETE;
    *out=(MarvelOriginalSpecialLayerFilenameBoundary){*r,receiver,16527u,0x9u,16605u};
    return MARVEL_ORIGINAL_SPECIAL_LAYER_AWAIT_FILENAME;
}
/* Direct optional R220→#16527 composition only when actual provider
 * confirms the actual nested call occurrence and exact same retained
 * source arguments. R220's structural next-call info alone never
 * launches or proves invocation. No fake constructor receipt. */
static inline MarvelOriginalSpecialLayerPrefixResult marvel_original_playfield_ctor_special_layer_prefix(
    const MarvelOriginalPlayfieldSpecialLayerBoundary*b,const MarvelOriginalSpecialLayerCallRef*r,
    const MarvelOriginalSpecialLayerPrefixOps*o,MarvelOriginalSpecialLayerFilenameBoundary*out)
{
    if(!out||!b||!moslp_owned(r,o)||!o->owns_ctor_call||
       !marvel_original_representative_valid(b->actual.occurrence)||!moslp_same(b->actual.playfield,r->playfield)||
       b->method!=16502u||b->call_il!=0x82u||b->callee!=16527u||b->index!=0||r->index!=b->index||
       !moslp_same(b->description,r->description)||!moslp_same(b->filename,r->filename)||
       !o->owns_ctor_call(o->ctx,b,r)||!moslp_owned(r,o))
        return MARVEL_ORIGINAL_SPECIAL_LAYER_UNAVAILABLE;
    MarvelOriginalSpecialLayerFilenameBoundary next={0};
    MarvelOriginalSpecialLayerPrefixResult status=marvel_original_playfield_special_layer_prefix(r,o,&next);
    if(status!=MARVEL_ORIGINAL_SPECIAL_LAYER_AWAIT_FILENAME)return status;
    if(!o->owns_ctor_call(o->ctx,b,r)||!moslp_owned(r,o))return MARVEL_ORIGINAL_SPECIAL_LAYER_INCOMPLETE;
    *out=next;return MARVEL_ORIGINAL_SPECIAL_LAYER_AWAIT_FILENAME;
}
#endif
