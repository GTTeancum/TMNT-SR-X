#ifndef MARVEL_FRONTEND_RETAINED_ANIM_OWNER_H
#define MARVEL_FRONTEND_RETAINED_ANIM_OWNER_H
#include "marvel_stage01_native_frontend_presenter.h"
#include "marvel_retained_anim_owner.h"
/* Actual separate native draw-view occurrence for each acquired source
 * frontend control; no forced character art or resource alias. */
typedef struct MarvelFrontendRetainedAnimEntry {
 MarvelCookedBytes source_key,texture_id;
 uint8_t *owned_source_key; /* actual dynamic menu path remains stable through view lifetime */
 MarvelRetainedAnimView view;
 MarvelFrontendAnimLease lease;
 bool used;
} MarvelFrontendRetainedAnimEntry;
typedef struct MarvelFrontendRetainedAnimOwner {
 MarvelRetainedAnimOwner *source;
 void *content_ctx;
 bool (*owns_original_asset)(void *,MarvelCookedBytes canonical,MarvelCookedBytes decoded,uint64_t source_generation);
 MarvelFrontendRetainedAnimEntry *entries;
 size_t capacity;
 bool ready;
} MarvelFrontendRetainedAnimOwner;
bool marvel_frontend_retained_anim_prepare(MarvelFrontendRetainedAnimOwner*,MarvelRetainedAnimOwner*,void*,
 bool (*owns_original_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),size_t capacity);
bool marvel_frontend_retained_anim_acquire(void*,MarvelCookedBytes key,MarvelCookedBytes texture_id,int32_t palette,MarvelFrontendAnimLease*);
bool marvel_frontend_retained_anim_owns(void*,MarvelCookedBytes key,const MarvelFrontendAnimLease*);
/* Before real draw: actual current clip/variant backing, not merely
 * source-owned metadata. Both paged and strict owner modes supported. */
bool marvel_frontend_retained_anim_prepare_clip(void*,const MarvelFrontendAnimLease*,unsigned);
bool marvel_frontend_retained_anim_release(void*,const MarvelFrontendAnimLease*);
bool marvel_frontend_retained_anim_finish(MarvelFrontendRetainedAnimOwner*);
#endif
