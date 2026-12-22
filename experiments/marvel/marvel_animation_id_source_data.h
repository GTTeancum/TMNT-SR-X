#ifndef MARVEL_ANIMATION_ID_SOURCE_DATA_H
#define MARVEL_ANIMATION_ID_SOURCE_DATA_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    void *ctx;
    /* Each success fills the actual property value; 0 means genuine null. */
    bool (*read_source)(void *, uint64_t id, uint64_t *);
    bool (*read_animator_data)(void *, uint64_t animator, uint64_t *);
    bool (*read_source_data)(void *, uint64_t id, uint64_t *);
} MarvelAnimationIDSourceDataOps;

/* Original #16788 root-data selection. Keep the actual ID and the
 * selected live receiver retained through their reads. Success may
 * write genuine null; unavailable/fault leaves output untouched. The
 * positive Source arm never retries using SourceData, even on null
 * AnimationData. It does not resolve the animation name or cache. */
static inline bool marvel_animation_id_source_data(
    const MarvelAnimationIDSourceDataOps *ops, uint64_t id, uint64_t *out)
{
    if (!ops || !id || !out || !ops->read_source)
        return false;

    uint64_t source = 0, data = 0;
    if (!ops->read_source(ops->ctx, id, &source))
        return false;
    if (source) {
        if (!ops->read_source(ops->ctx, id, &source) || !source ||
            !ops->read_animator_data ||
            !ops->read_animator_data(ops->ctx, source, &data))
            return false;
    } else {
        if (!ops->read_source_data ||
            !ops->read_source_data(ops->ctx, id, &data))
            return false;
        if (data && !ops->read_source_data(ops->ctx, id, &data))
            return false;
    }
    *out = data;
    return true;
}

#endif
