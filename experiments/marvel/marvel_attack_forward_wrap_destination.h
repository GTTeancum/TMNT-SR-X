#ifndef MARVEL_ATTACK_FORWARD_WRAP_DESTINATION_H
#define MARVEL_ATTACK_FORWARD_WRAP_DESTINATION_H

#include "marvel_attack_frame_message_absence.h"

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

typedef enum {
    MARVEL_ATTACK_FORWARD_WRAP_MESSAGES_UNAVAILABLE,
    MARVEL_ATTACK_FORWARD_WRAP_MESSAGES_DISTINCT_DESTINATION,
    MARVEL_ATTACK_FORWARD_WRAP_MESSAGES_PRESENT,
    MARVEL_ATTACK_FORWARD_WRAP_MESSAGES_ABSENT_BOTH
} MarvelAttackForwardWrapMessages;

/* Only a genuine paired forward wrap with the same local destination
 * qualifies for the two stored count checks at that occurrence.
 * Preserve a known different destination without sampling counts: it
 * never becomes a no-message claim. The caller retains a coherent,
 * immutable Animator/pack binding and original authored observations
 * throughout both reads. This neither authorizes a Tick nor proves when
 * a wrap is reached, message parity, callback or overlap behavior. */
static inline MarvelAttackForwardWrapMessages marvel_attack_forward_wrap_messages(
    const MarvelStockAnimCatalog *authored, size_t authored_clip,
    int32_t actual_latched_loop_frame,
    const Animator *animator, const MarvelAttackAnimBinding *binding, int32_t matched_native_clip)
{
    const MarvelAttackForwardWrapDestination destination = marvel_attack_forward_wrap_destination(
        authored, authored_clip, actual_latched_loop_frame, animator, binding, matched_native_clip);
    if (destination == MARVEL_ATTACK_FORWARD_WRAP_DIFFERENT)
        return MARVEL_ATTACK_FORWARD_WRAP_MESSAGES_DISTINCT_DESTINATION;
    if (destination != MARVEL_ATTACK_FORWARD_WRAP_SAME_DESTINATION)
        return MARVEL_ATTACK_FORWARD_WRAP_MESSAGES_UNAVAILABLE;

    /* Same destination in this scope is necessarily original local 0. */
    const MarvelAttackFrameMessageAbsence messages = marvel_attack_frame_message_absence(
        authored, authored_clip, 0, animator, binding, matched_native_clip);
    if (messages == MARVEL_ATTACK_FRAME_MESSAGES_ABSENT_BOTH)
        return MARVEL_ATTACK_FORWARD_WRAP_MESSAGES_ABSENT_BOTH;
    if (messages == MARVEL_ATTACK_FRAME_MESSAGES_PRESENT)
        return MARVEL_ATTACK_FORWARD_WRAP_MESSAGES_PRESENT;
    return MARVEL_ATTACK_FORWARD_WRAP_MESSAGES_UNAVAILABLE;
}

#endif
