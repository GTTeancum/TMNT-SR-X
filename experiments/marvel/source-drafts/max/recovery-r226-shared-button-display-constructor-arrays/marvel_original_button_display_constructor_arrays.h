#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_ARRAYS_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_ARRAYS_H
#include "marvel_original_animator_play_request.h"

/* Exact original typed newarr fields, no actual input, UI, graphics or
 * resource. Same element type does not imply same array allocation. */
typedef enum MarvelOriginalButtonDisplayArrayField {
    MARVEL_BUTTON_DISPLAY_HELD_TIMER,             /* Single[] */
    MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID,          /* LocID[] */
    MARVEL_BUTTON_DISPLAY_BUTTON_CACHED_TEXT,     /* String[] */
    MARVEL_BUTTON_DISPLAY_SECONDARY_CACHED_TEXT,  /* String[] */
    MARVEL_BUTTON_DISPLAY_OVERRIDE_TEXT,          /* String[] */
    MARVEL_BUTTON_DISPLAY_ICON_ID,                /* AnimationID[] */
    MARVEL_BUTTON_DISPLAY_SECONDARY_LOC_IDS,      /* List<LocID>[] */
    MARVEL_BUTTON_DISPLAY_SECONDARY_LOC_INDICES,  /* Int32[] */
    MARVEL_BUTTON_DISPLAY_SECONDARY_COLOR,        /* Nullable<Color>[] */
    MARVEL_BUTTON_DISPLAY_ARRAY_FIELD_COUNT
} MarvelOriginalButtonDisplayArrayField;
typedef struct MarvelOriginalButtonDisplayCtorArrayOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*completed_constructor_style_settings)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*default_order_static_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Actual static MenuButtons[] ldlen and original conv.i4 result. */
    bool (*array_length_conv_i4)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t *);
    /* Exact typed zero-initialized newarr action (not list/element
     * construction). Genuine distinct array/occurrence and no prior
     * object alias; callback provides actual typed allocation receipt. */
    bool (*new_array)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayArrayField,int32_t,MarvelOriginalAnimatedObjectCall *);
    bool (*owns_array_allocation)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayArrayField,int32_t,const MarvelOriginalAnimatedObjectCall *);
    bool (*store_array_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayArrayField,MarvelOriginalAnimatorRef);
} MarvelOriginalButtonDisplayCtorArrayOps;
bool marvel_original_button_display_constructor_arrays(const MarvelOriginalButtonDisplayCtorArrayOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
