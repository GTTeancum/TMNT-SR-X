#ifndef MARVEL_ANIMATION_ID_CACHE_PREFIX_H
#define MARVEL_ANIMATION_ID_CACHE_PREFIX_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ANIMATION_ID_PREFIX_UNAVAILABLE,
    MARVEL_ANIMATION_ID_PREFIX_INCOMPLETE,
    MARVEL_ANIMATION_ID_PREFIX_EMPTY,
    MARVEL_ANIMATION_ID_PREFIX_CACHED,
    MARVEL_ANIMATION_ID_PREFIX_COLD
} MarvelAnimationIDPrefixResult;

typedef struct {
    void *ctx;
    bool (*read_actual_id_empty)(void *, uint64_t id, bool *);
    bool (*read_actual_cached_index)(void *, uint64_t id, int32_t *);
} MarvelAnimationIDPrefixOps;

/* Source AnimationID.TryGetAnimID prefix only. The output is the real
 * synchronous out location, separate from the retained ID cells.
 * Initialize it before IsEmpty, then access the cache only on nonempty.
 * No native animFind or mount lookup. A cached value other than -1 is
 * observed here, not a claim that the current Animator has that clip.
 * COLD retains the -1 output and enters the original unresolved owner
 * path; it is not a completed missing-name lookup. */
static inline MarvelAnimationIDPrefixResult marvel_animation_id_cache_prefix(
    const MarvelAnimationIDPrefixOps *ops, uint64_t id, int32_t *out)
{
    if (!ops || !id || !out || !ops->read_actual_id_empty)
        return MARVEL_ANIMATION_ID_PREFIX_UNAVAILABLE;
    *out = -1;
    bool empty;
    if (!ops->read_actual_id_empty(ops->ctx, id, &empty))
        return MARVEL_ANIMATION_ID_PREFIX_INCOMPLETE;
    if (empty)
        return MARVEL_ANIMATION_ID_PREFIX_EMPTY;
    int32_t index;
    if (!ops->read_actual_cached_index ||
        !ops->read_actual_cached_index(ops->ctx, id, &index))
        return MARVEL_ANIMATION_ID_PREFIX_INCOMPLETE;
    if (index == -1)
        return MARVEL_ANIMATION_ID_PREFIX_COLD;
    *out = index;
    return MARVEL_ANIMATION_ID_PREFIX_CACHED;
}

#endif
