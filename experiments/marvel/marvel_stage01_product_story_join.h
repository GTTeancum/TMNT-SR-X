#ifndef MARVEL_STAGE01_PRODUCT_STORY_JOIN_H
#define MARVEL_STAGE01_PRODUCT_STORY_JOIN_H
#include "marvel_stage_data_catalog_owner.h"
#include "marvel_stage01_room_owner.h"

/* Use in actual composite RoomOps.read_stage_selection and
 * GameRunProductSessionOps.qualify_room_selection. The same live Story
 * owner and durable exact source catalog are rechecked on every visit.
 * These helpers never enter or confirm a context or create a room. */
bool marvel_stage01_product_story_selection(const MarvelStageDataCatalogOwner *,
    MarvelStage01SelectionVisit *);
bool marvel_stage01_product_story_join(const MarvelStageDataCatalogOwner *,
    const MarvelStage01RoomOwner *,const GameRunProductLaunchView *);
/* Camera seed from the actual authored typed camera occurrence and its
 * exact emitted Level row, after the same native Stage bytes were admitted.
 * No stock name lookup or zero fallback. */
bool marvel_stage01_product_camera_seed(const MarvelStageDataCatalogOwner *,
    const MarvelStage01RoomOwner *,const GameRunProductLaunchView *,
    const Stage *,size_t native_stage_bytes,float *x,float *y);
#endif
