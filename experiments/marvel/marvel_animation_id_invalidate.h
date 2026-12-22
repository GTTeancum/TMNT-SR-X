#ifndef MARVEL_ANIMATION_ID_INVALIDATE_H
#define MARVEL_ANIMATION_ID_INVALIDATE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ANIMATION_ID_INVALIDATE_UNAVAILABLE,
    MARVEL_ANIMATION_ID_INVALIDATE_INCOMPLETE,
    MARVEL_ANIMATION_ID_INVALIDATE_COMPLETE
} MarvelAnimationIDInvalidateResult;

typedef struct {
    void *ctx;
    /* The actual original inherited UpdateList work/event, not an
     * assertion of notification or a deferred equivalent. */
    bool (*base_update_list)(void *, uint64_t id);
} MarvelAnimationIDInvalidateOps;

/* Exact #17052 override tail on the retained AnimationID. The real
 * cache cell belongs to that same ID through inline callbacks. The
 * old cache is still observable inside inherited UpdateList; write
 * -1 only after it returns, even if the callback changed the cache.
 * No Source setter choreography, lookup, or event replay. */
static inline MarvelAnimationIDInvalidateResult marvel_animation_id_invalidate(
    const MarvelAnimationIDInvalidateOps *ops,uint64_t id,int32_t *real_cache_index)
{
    if (!ops || !id || !real_cache_index || !ops->base_update_list)
        return MARVEL_ANIMATION_ID_INVALIDATE_UNAVAILABLE;
    if (!ops->base_update_list(ops->ctx,id))
        return MARVEL_ANIMATION_ID_INVALIDATE_INCOMPLETE;
    *real_cache_index = -1;
    return MARVEL_ANIMATION_ID_INVALIDATE_COMPLETE;
}

#endif
