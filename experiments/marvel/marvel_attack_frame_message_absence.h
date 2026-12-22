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
 * No setter, frame selection/replay prediction, timer, or integration. */
static inline MarvelAttackFrameMessageAbsence marvel_attack_frame_message_absence(
    const MarvelStockAnimCatalog *authored, size_t authored_clip, size_t exact_local_frame,
    const Animator *animator, const MarvelAttackAnimBinding *binding, int32_t native_clip)
{
    if (!authored || !authored->clips || !authored->frames || authored_clip >= authored->nclips)
        return MARVEL_ATTACK_FRAME_MESSAGES_UNAVAILABLE;
    const AnimSet *pack;
    if (marvel_attack_anim_pack(animator, binding, &pack) != MARVEL_ATTACK_ANIM_READY ||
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

#endif
