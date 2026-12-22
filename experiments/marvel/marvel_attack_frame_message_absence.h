#ifndef MARVEL_ATTACK_FRAME_MESSAGE_ABSENCE_H
#define MARVEL_ATTACK_FRAME_MESSAGE_ABSENCE_H

#include "marvel_attack_native_anim.h"
#include "stock_animation_catalog.h"

typedef enum {
    MARVEL_ATTACK_FRAME_MESSAGES_UNAVAILABLE = 0,
    MARVEL_ATTACK_FRAME_MESSAGES_PRESENT, /* at least one stored count is nonzero */
    MARVEL_ATTACK_FRAME_MESSAGES_ABSENT_BOTH
} MarvelAttackFrameMessageAbsence;

/* One independently proven matching cooked/native frame occurrence.
 * The caller supplies the actual frame within both matched clips and
 * keeps typed catalog, Animator, binding and native backing retained.
 * Equal row counts or this evidence alone do not prove the pairing.
 * Compare only existing stored message counts. Nonzero does not prove
 * validity, equality, permissions, dispatch or callback behavior.
 * No setter, frame selection/replay prediction, timer, or integration.
 * Internal count body: pack is the already-validated live AnimSet. */
static inline MarvelAttackFrameMessageAbsence marvel_attack_frame_message_absence_checked(
    const MarvelStockAnimCatalog *authored, size_t authored_clip, size_t exact_local_frame,
    const AnimSet *pack, int32_t native_clip)
{
    if (!authored || !authored->clips || !authored->frames || authored_clip >= authored->nclips ||
        !marvel_attack_anim_valid_clip(pack, native_clip))
        return MARVEL_ATTACK_FRAME_MESSAGES_UNAVAILABLE;

    const MarvelStockAnimClipRecord *source = &authored->clips[authored_clip];
    const TanmAnim *native = &pack->anims[native_clip];
    const size_t count = source->value.frame_count;
    if (!count || count != native->frameCount || exact_local_frame >= count ||
        source->first_frame > authored->nframes ||
        count > authored->nframes - source->first_frame)
        return MARVEL_ATTACK_FRAME_MESSAGES_UNAVAILABLE;

    const MarvelStockAnimFrameRecord *src = &authored->frames[source->first_frame + exact_local_frame];
    const TanmFrame *dst = &pack->frames[(size_t)native->firstFrame + exact_local_frame];
    return src->messages.count || dst->msgCount
        ? MARVEL_ATTACK_FRAME_MESSAGES_PRESENT : MARVEL_ATTACK_FRAME_MESSAGES_ABSENT_BOTH;
}

static inline MarvelAttackFrameMessageAbsence marvel_attack_frame_message_absence(
    const MarvelStockAnimCatalog *authored, size_t authored_clip, size_t exact_local_frame,
    const Animator *animator, const MarvelAttackAnimBinding *binding, int32_t native_clip)
{
    if (!authored || !authored->clips || !authored->frames || authored_clip >= authored->nclips)
        return MARVEL_ATTACK_FRAME_MESSAGES_UNAVAILABLE;
    const AnimSet *pack;
    if (marvel_attack_anim_pack(animator, binding, &pack) != MARVEL_ATTACK_ANIM_READY)
        return MARVEL_ATTACK_FRAME_MESSAGES_UNAVAILABLE;
    return marvel_attack_frame_message_absence_checked(authored, authored_clip,
        exact_local_frame, pack, native_clip);
}

/* Same count witness scoped to the frame the existing native Replay would
 * select now from the actual currently bound clip. The caller still
 * independently qualifies the matching authored frame occurrence and
 * retains the same Animator/binding through this read. This does not
 * predict that Replay will be reached, infer managed replay direction
 * or messages, or permit a later dispatch from stale state. */
static inline MarvelAttackFrameMessageAbsence marvel_attack_native_replay_message_absence(
    const MarvelStockAnimCatalog *authored, size_t authored_clip,
    const Animator *animator, const MarvelAttackAnimBinding *binding, int32_t matched_native_clip)
{
    const AnimSet *pack;
    if (marvel_attack_anim_current(animator, binding, &pack) != MARVEL_ATTACK_ANIM_READY ||
        animator->anim != matched_native_clip)
        return MARVEL_ATTACK_FRAME_MESSAGES_UNAVAILABLE;

    const size_t count = pack->anims[matched_native_clip].frameCount;
    const size_t local = animator->reversed ? count - 1u : 0u;
    return marvel_attack_frame_message_absence_checked(authored, authored_clip,
        local, pack, matched_native_clip);
}

/* One ordinary nonterminal Tick advance on an independently paired
 * current attack clip. The source position/direction are the actual
 * retained observations from that same authored animator, not guessed
 * from the native state. Both owners and backing stay stable for this
 * read. This witnesses the two stored message counts at the common
 * destination only; it does not say that either clock reaches the arm,
 * relate duration/callback state, or authorize Tick, Replay or wrap. */
static inline MarvelAttackFrameMessageAbsence marvel_attack_nonterminal_advance_message_absence(
    const MarvelStockAnimCatalog *authored, size_t authored_clip,
    int32_t actual_authored_frame, bool actual_authored_reversed,
    const Animator *animator, const MarvelAttackAnimBinding *binding, int32_t matched_native_clip)
{
    const AnimSet *pack;
    if (marvel_attack_anim_current(animator, binding, &pack) != MARVEL_ATTACK_ANIM_READY ||
        animator->anim != matched_native_clip || animator->frame != actual_authored_frame ||
        animator->reversed != actual_authored_reversed)
        return MARVEL_ATTACK_FRAME_MESSAGES_UNAVAILABLE;

    const size_t count = pack->anims[matched_native_clip].frameCount;
    const size_t local = (size_t)animator->frame;
    if (actual_authored_reversed ? local == 0 : local == count - 1u)
        return MARVEL_ATTACK_FRAME_MESSAGES_UNAVAILABLE;

    const size_t destination = actual_authored_reversed ? local - 1u : local + 1u;
    return marvel_attack_frame_message_absence_checked(authored, authored_clip,
        destination, pack, matched_native_clip);
}

#endif
