#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_STATIC_ORDER_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_STATIC_ORDER_H
#include "marvel_original_animator_play_request.h"

/* Original #14633 ButtonDisplay static ctor source, actual
 * RuntimeHelpers.InitializeArray metadata. No actual input or UI. */
typedef struct MarvelOriginalButtonDisplayStaticOrderOps {
    void *ctx;
    bool (*owns_static_constructor)(void *,uint64_t,unsigned);
    /* Actual typed MenuButtons[] newarr, distinct allocation occurrence. */
    bool (*reserve_order_array)(void *,uint64_t,int32_t,MarvelOriginalAnimatedObjectCall *);
    /* Actual RuntimeFieldHandle for original FieldDef token. No external
     * resource mapping or generic enum ordering guessed. */
    bool (*runtime_field_handle)(void *,uint64_t,uint32_t,MarvelOriginalAnimatorRef *);
    /* Exact InitializeArray invocation on genuine same typed array and
     * actual source field handle. Recovered values establish the source
     * data contract; provider performs the actual typed initialization. */
    bool (*initialize_array)(void *,uint64_t,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,const int32_t *,int32_t);
    bool (*store_default_order_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef);
} MarvelOriginalButtonDisplayStaticOrderOps;
bool marvel_original_button_display_construct_static_order(const MarvelOriginalButtonDisplayStaticOrderOps *,uint64_t);
#endif
