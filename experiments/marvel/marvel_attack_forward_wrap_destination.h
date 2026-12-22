#ifndef MARVEL_ATTACK_FORWARD_WRAP_DESTINATION_H
#define MARVEL_ATTACK_FORWARD_WRAP_DESTINATION_H

#include "marvel_attack_native_anim.h"
#include "stock_animation_catalog.h"

typedef enum {
    MARVEL_ATTACK_FORWARD_WRAP_UNAVAILABLE,
    MARVEL_ATTACK_FORWARD_WRAP_DIFFERENT,
    MARVEL_ATTACK_FORWARD_WRAP_SAME_DESTINATION
} MarvelAttackForwardWrapDestination;

/* Destination only, for one independently paired current attack clip and
 * already-qualified ordinary forward boundary wrap on both sides. The
 * source operand is the actual latched LoopFrame for this visit, not a
 * guessed default. Use this subset only when it agrees with the same
 * authentic cooked clip. Retain the exact catalog, Animator, binding and
 * mounted backing throughout; equality alone proves neither pairing nor
 * reachability, timing, message behavior or full Tick equivalence.
 * Native animatorTick wraps this forward arm to local zero. No state
 * mutation, Replay, timer invocation, mapping or stock fallback. */
static inline MarvelAttackForwardWrapDestination marvel_attack_forward_wrap_destination(
    const MarvelStockAnimCatalog *authored, size_t authored_clip,
    int32_t actual_latched_loop_frame,
    const Animator *animator, const MarvelAttackAnimBinding *binding, int32_t matched_native_clip)
{
    if (!authored || !authored->clips || authored_clip >= authored->nclips ||
        actual_latched_loop_frame < 0)
        return MARVEL_ATTACK_FORWARD_WRAP_UNAVAILABLE;

    const AnimSet *pack;
    if (marvel_attack_anim_current(animator, binding, &pack) != MARVEL_ATTACK_ANIM_READY ||
        animator->anim != matched_native_clip || animator->reversed)
        return MARVEL_ATTACK_FORWARD_WRAP_UNAVAILABLE;

    const MarvelStockAnimClipRecord *src = &authored->clips[authored_clip];
    const TanmAnim *dst = &pack->anims[matched_native_clip];
    const size_t count = src->value.frame_count;
    if (!count || count != dst->frameCount || src->first_frame > authored->nframes ||
        count > authored->nframes - src->first_frame ||
        actual_latched_loop_frame != src->value.loop_frame ||
        (size_t)actual_latched_loop_frame >= count)
        return MARVEL_ATTACK_FORWARD_WRAP_UNAVAILABLE;

    return actual_latched_loop_frame == 0
        ? MARVEL_ATTACK_FORWARD_WRAP_SAME_DESTINATION : MARVEL_ATTACK_FORWARD_WRAP_DIFFERENT;
}

#endif
