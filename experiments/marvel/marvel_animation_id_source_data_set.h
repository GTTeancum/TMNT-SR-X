#ifndef MARVEL_ANIMATION_ID_SOURCE_DATA_SET_H
#define MARVEL_ANIMATION_ID_SOURCE_DATA_SET_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ANIMATION_ID_SOURCE_DATA_SET_UNAVAILABLE,
    MARVEL_ANIMATION_ID_SOURCE_DATA_SET_INCOMPLETE,
    MARVEL_ANIMATION_ID_SOURCE_DATA_SET_COMPLETE
} MarvelAnimationIDSourceDataSetResult;

typedef struct {
    void *ctx;
    /* Store the actual incoming reference, including genuine null. */
    bool (*store_original_source_data)(void *, uint64_t id, uint64_t source_data);
    bool (*raise_original_property_changed)(void *, uint64_t id);
    /* Original post-notification effective Source unsubscribe/clear
     * operation. Resolve at this phase; do not use a pre-event snapshot.
     * Actual internal receiver/branch behavior remains in this provider. */
    bool (*detach_original_effective_source)(void *, uint64_t id);
    /* Original invalidation, not an early raw cache sentinel write. */
    bool (*invalidate_original_id)(void *, uint64_t id);
} MarvelAnimationIDSourceDataSetOps;

/* Only the admitted #16783 SourceData mutation sequence. Retain the
 * same actual ID across inline notification/invalidation; data is a
 * retained incoming identity, zero only for genuine null. No mutable
 * Source setter, new subscriptions, mount lookup or replay. */
static inline MarvelAnimationIDSourceDataSetResult marvel_animation_id_set_source_data(
    const MarvelAnimationIDSourceDataSetOps *ops, uint64_t id, uint64_t source_data)
{
    if (!ops || !id || !ops->store_original_source_data ||
        !ops->raise_original_property_changed || !ops->detach_original_effective_source ||
        !ops->invalidate_original_id)
        return MARVEL_ANIMATION_ID_SOURCE_DATA_SET_UNAVAILABLE;
    if (!ops->store_original_source_data(ops->ctx, id, source_data) ||
        !ops->raise_original_property_changed(ops->ctx, id) ||
        !ops->detach_original_effective_source(ops->ctx, id) ||
        !ops->invalidate_original_id(ops->ctx, id))
        return MARVEL_ANIMATION_ID_SOURCE_DATA_SET_INCOMPLETE;
    return MARVEL_ANIMATION_ID_SOURCE_DATA_SET_COMPLETE;
}

#endif
