#ifndef MARVEL_ANIMATION_ID_SOURCE_SET_H
#define MARVEL_ANIMATION_ID_SOURCE_SET_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ANIMATION_ID_SOURCE_SET_UNAVAILABLE,
    MARVEL_ANIMATION_ID_SOURCE_SET_INCOMPLETE,
    MARVEL_ANIMATION_ID_SOURCE_SET_COMPLETE
} MarvelAnimationIDSourceSetResult;

typedef struct {
    void *ctx;
    bool (*unsubscribe_original_old_source)(void *, uint64_t id);
    bool (*store_original_incoming_source)(void *, uint64_t id, uint64_t incoming);
    bool (*raise_original_property_changed)(void *, uint64_t id);
    /* Observe the actual current Source after notification and perform
     * the original subscription operation on that receiver, not incoming
     * by default. Owner implements the real absent/positive branches. */
    bool (*subscribe_original_current_source)(void *, uint64_t id);
    /* Take data from the original incoming Animator, even if current
     * Source changed above. Use the original data assignment operation,
     * not an inferred call to the separate SourceData setter. */
    bool (*copy_original_incoming_data)(void *, uint64_t id, uint64_t incoming);
    bool (*invalidate_original_id)(void *, uint64_t id);
} MarvelAnimationIDSourceSetOps;

/* Actual nonnull incoming Source mutation arm only. Retain the real ID
 * and original incoming Animator across every inline callback. Admission,
 * mixed null transitions, each real callback's internal getter branches,
 * and native attachment are outside this source sequence. Incomplete may
 * follow an effect; neither rollback nor restart this mutation. */
static inline MarvelAnimationIDSourceSetResult marvel_animation_id_set_source(
    const MarvelAnimationIDSourceSetOps *ops, uint64_t id, uint64_t incoming)
{
    if (!ops || !id || !incoming || !ops->unsubscribe_original_old_source ||
        !ops->store_original_incoming_source || !ops->raise_original_property_changed ||
        !ops->subscribe_original_current_source || !ops->copy_original_incoming_data ||
        !ops->invalidate_original_id)
        return MARVEL_ANIMATION_ID_SOURCE_SET_UNAVAILABLE;
    if (!ops->unsubscribe_original_old_source(ops->ctx, id) ||
        !ops->store_original_incoming_source(ops->ctx, id, incoming) ||
        !ops->raise_original_property_changed(ops->ctx, id) ||
        !ops->subscribe_original_current_source(ops->ctx, id) ||
        !ops->copy_original_incoming_data(ops->ctx, id, incoming) ||
        !ops->invalidate_original_id(ops->ctx, id))
        return MARVEL_ANIMATION_ID_SOURCE_SET_INCOMPLETE;
    return MARVEL_ANIMATION_ID_SOURCE_SET_COMPLETE;
}

#endif
