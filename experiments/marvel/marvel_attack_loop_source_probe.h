#ifndef MARVEL_ATTACK_LOOP_SOURCE_PROBE_H
#define MARVEL_ATTACK_LOOP_SOURCE_PROBE_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    MARVEL_LOOP_SOURCE_PROBE_UNAVAILABLE,
    MARVEL_LOOP_SOURCE_PROBE_INCOMPLETE,
    MARVEL_LOOP_SOURCE_PROBE_NO_CLIP,
    MARVEL_LOOP_SOURCE_PROBE_CLIP
} MarvelLoopSourceProbeResult;

typedef struct {
    void *ctx;
    bool (*read_original_source)(void *, uint64_t loop_id, uint64_t *);
    bool (*read_original_source_data)(void *, uint64_t loop_id, uint64_t *);
    bool (*set_original_source)(void *, uint64_t loop_id, uint64_t);
    bool (*set_original_source_data)(void *, uint64_t loop_id, uint64_t);
    /* Ordinary lookup, including a successful negative index on genuine
     * miss. False means provider/attempt failure, not a name miss. */
    bool (*resolve_original_loop_index)(void *, uint64_t loop_id, int32_t *);
} MarvelLoopSourceProbeOps;

/* Repeat-duration #861, the admitted mutable AnimLoop ordinary path.
 * Capture the original Source and SourceData, temporarily set animation
 * source, resolve the loop, then restore via the actual original
 * property. Check the index only after normal restoration. These are
 * real property operations (including their callbacks), not pointer
 * swaps. Keep ID, requested Animator and both old references alive.
 * A false provider after mutation is incomplete; don't invent unwind
 * handling, replay or publish an index. The actual duration calculation
 * and the unsupported null-Animator path are outside this helper. */
static inline MarvelLoopSourceProbeResult marvel_attack_probe_loop_source(
    const MarvelLoopSourceProbeOps *ops, uint64_t loop_id,
    uint64_t animator, int32_t *out_index)
{
    if (!ops || !loop_id || !animator || !out_index ||
        !ops->read_original_source || !ops->read_original_source_data ||
        !ops->set_original_source || !ops->set_original_source_data ||
        !ops->resolve_original_loop_index)
        return MARVEL_LOOP_SOURCE_PROBE_UNAVAILABLE;
    uint64_t old_source, old_data;
    if (!ops->read_original_source(ops->ctx,loop_id,&old_source) ||
        !ops->read_original_source_data(ops->ctx,loop_id,&old_data))
        return MARVEL_LOOP_SOURCE_PROBE_UNAVAILABLE;

    int32_t index;
    if (!ops->set_original_source(ops->ctx,loop_id,animator) ||
        !ops->resolve_original_loop_index(ops->ctx,loop_id,&index))
        return MARVEL_LOOP_SOURCE_PROBE_INCOMPLETE;
    const bool restored = old_source ?
        ops->set_original_source(ops->ctx,loop_id,old_source) :
        ops->set_original_source_data(ops->ctx,loop_id,old_data);
    if (!restored)
        return MARVEL_LOOP_SOURCE_PROBE_INCOMPLETE;
    if (index < 0)
        return MARVEL_LOOP_SOURCE_PROBE_NO_CLIP;
    *out_index = index;
    return MARVEL_LOOP_SOURCE_PROBE_CLIP;
}

#endif
