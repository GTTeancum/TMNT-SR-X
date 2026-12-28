#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_ID_METADATA_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_ID_METADATA_H
#include "marvel_original_button_display_constructor_arrays.h"
#include "marvel_original_animation_id.h"

/* Original ButtonDisplay retained logical array/ID metadata only.
 * Actual typed array cells and virtual AnimationID source owners
 * mandatory. No actual input, localization, rendering or assets. */
typedef struct MarvelOriginalButtonDisplayIdMetadataOps {
    void *ctx;
    const MarvelOriginalAnimationIDOps *animation;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*array_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayArrayField,MarvelOriginalAnimatorRef *);
    bool (*most_significant_bit_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
    /* Actual typed stelem.ref detects bounds/type/source failure;
     * nullable original LocID or String value preserved unchanged. */
    bool (*store_ref_cell)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayArrayField,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimatorRef);
    bool (*read_icon_cell)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimationIDRef *);
    bool (*icon_id_setter_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimationIDRef,MarvelOriginalAnimationIDCall *);
    bool (*store_layout_dirty)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
} MarvelOriginalButtonDisplayIdMetadataOps;
bool marvel_original_button_display_find_most_significant_bit(const MarvelOriginalButtonDisplayIdMetadataOps *,const MarvelOriginalAnimatedObjectCall *,int32_t,int32_t *);
bool marvel_original_button_display_set_loc_id(const MarvelOriginalButtonDisplayIdMetadataOps *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalAnimatorRef);
bool marvel_original_button_display_set_override_text(const MarvelOriginalButtonDisplayIdMetadataOps *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalAnimatorRef);
bool marvel_original_button_display_set_icon(const MarvelOriginalButtonDisplayIdMetadataOps *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalAnimationIDRef);
#endif
