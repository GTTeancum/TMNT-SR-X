#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_SECONDARY_METADATA_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_SECONDARY_METADATA_H
#include "marvel_original_button_display_id_metadata.h"
#include "marvel_original_scene_get_player.h"

/* Original logical #14628/#14629. No actual list/array allocation,
 * localization evaluation, device/input/menu/render. R236 providers
 * and actual same original index source reused. */
typedef struct MarvelOriginalButtonDisplaySecondaryMetadataOps {
    void *ctx;
    const MarvelOriginalButtonDisplayIdMetadataOps *common;
    /* Exact completed original List<LocID>(IEnumerable<LocID>) newobj.
     * Nullable source enumerable forwarded unchanged; actual ctor
     * failure must not be disguised as empty list. */
    bool (*new_secondary_loc_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatedObjectCall *);
    bool (*owns_completed_list_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,const MarvelOriginalAnimatedObjectCall *);
    bool (*store_list_cell)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimatorRef);
    bool (*store_index_cell)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t,int32_t);
    /* Actual copied Nullable<Color> source value token (including
     * HasValue=false), not a nullable reference or guessed Color. */
    bool (*store_nullable_color_cell)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalRepresentativeRef);
} MarvelOriginalButtonDisplaySecondaryMetadataOps;
bool marvel_original_button_display_set_secondary_loc_ids(const MarvelOriginalButtonDisplaySecondaryMetadataOps *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalAnimatorRef);
bool marvel_original_button_display_set_secondary_loc_id_index(const MarvelOriginalButtonDisplaySecondaryMetadataOps *,const MarvelOriginalAnimatedObjectCall *,int32_t,int32_t,MarvelOriginalRepresentativeRef);
#endif
