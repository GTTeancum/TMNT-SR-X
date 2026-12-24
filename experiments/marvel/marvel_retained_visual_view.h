#ifndef MARVEL_RETAINED_VISUAL_VIEW_H
#define MARVEL_RETAINED_VISUAL_VIEW_H
#include "marvel_retained_anim_owner.h"
/* Source-backed bridge from actual independently accepted VisualPackage
 * native material blob to the SAME retained native master as other
 * original actors. No duplicate texture allocation and no diagnostic
 * success used as actual resource owner. */
typedef struct MarvelRetainedVisualViewOps {
 void *ctx;
 bool (*owns_original_animator)(void *,MarvelCookedBytes source_key,MarvelCookedBytes decoded,uint64_t);
 bool (*owns_visual_material)(void *,const char *exact_native_key,const void *blob,size_t extent,uint64_t visual_generation);
 bool (*owns_consumer)(void *,const void *actual_actor,uint64_t allocation_generation);
 bool (*owns_retired_consumer)(void *,const void *actual_actor,uint64_t allocation_generation);
} MarvelRetainedVisualViewOps;
typedef struct MarvelRetainedVisualView {
 const MarvelRetainedAnimOwner *master;
 const MarvelRetainedVisualViewOps *ops;
 const void *consumer,*visual_blob;
 const char *native_key;
 size_t extent;
 uint64_t visual_generation,allocation_generation;
 MarvelRetainedAnimView view;
 bool live;
} MarvelRetainedVisualView;
bool marvel_retained_visual_view_bind(MarvelRetainedVisualView *,const MarvelRetainedAnimOwner *,
 const MarvelRetainedVisualViewOps *,const void *actual_consumer,uint64_t actual_allocation,
 const char *exact_native_key,const void *accepted_visual_blob,size_t actual_extent,uint64_t actual_visual_generation,
 int32_t original_palette,int32_t original_variant);
bool marvel_retained_visual_view_live(const MarvelRetainedVisualView *);
const AnimSet *marvel_retained_visual_view_anim(const MarvelRetainedVisualView *);
/* Actual consumer and completed GPU/render-reference retirement required;
 * release only this tracked draw view, not another actor/master. */
bool marvel_retained_visual_view_retire(MarvelRetainedVisualView *);
#endif
