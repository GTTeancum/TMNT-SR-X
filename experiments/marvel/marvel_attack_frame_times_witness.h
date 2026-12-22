#ifndef MARVEL_ATTACK_FRAME_TIMES_WITNESS_H
#define MARVEL_ATTACK_FRAME_TIMES_WITNESS_H

#include "marvel_attack_native_anim.h"
#include "stock_animation_catalog.h"
#include <string.h>

typedef enum {
    MARVEL_FRAME_TIMES_UNAVAILABLE,
    MARVEL_FRAME_TIMES_UNEQUAL,
    MARVEL_FRAME_TIMES_EQUAL
} MarvelAttackFrameTimesWitness;

/* Positive equality witness for one independently established authored
 * clip to mounted clip relation. Keep the accepted typed catalog and
 * checked native Animator/pack generation retained and immutable. The
 * caller qualifies both stored cells as genuine native binary32; sizeof
 * below is only a size bound, not an encoding test. Equal
 * duration bytes do NOT prove this relation, frame messages, or native
 * animation playback equivalence. No file read, attach, duration sum,
 * new animation state, or fallback. */
static inline MarvelAttackFrameTimesWitness marvel_attack_frame_times_witness(
    const MarvelStockAnimCatalog *authored, size_t authored_clip,
    const Animator *animator, const MarvelAttackAnimBinding *binding, int32_t native_clip)
{
    if (sizeof(float) != 4 || !authored || !authored->clips || !authored->frames ||
        authored_clip >= authored->nclips)
        return MARVEL_FRAME_TIMES_UNAVAILABLE;
    const AnimSet *pack;
    if (marvel_attack_anim_pack(animator, binding, &pack) != MARVEL_ATTACK_ANIM_READY ||
        !marvel_attack_anim_valid_clip(pack, native_clip))
        return MARVEL_FRAME_TIMES_UNAVAILABLE;
    const MarvelStockAnimClipRecord *s = &authored->clips[authored_clip];
    const TanmAnim *d = &pack->anims[native_clip];
    const size_t count = s->value.frame_count;
    if (!count || s->first_frame > authored->nframes ||
        count > authored->nframes - s->first_frame)
        return MARVEL_FRAME_TIMES_UNAVAILABLE;
    if (count != d->frameCount)
        return MARVEL_FRAME_TIMES_UNEQUAL;

    for (size_t i = 0; i < count; ++i) {
        const float *src = &authored->frames[s->first_frame + i].value.duration;
        const float *dst = &pack->frames[(size_t)d->firstFrame + i].duration;
        if (memcmp(src, dst, sizeof *src) != 0)
            return MARVEL_FRAME_TIMES_UNEQUAL;
    }
    return MARVEL_FRAME_TIMES_EQUAL;
}

#endif
