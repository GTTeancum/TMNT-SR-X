#ifndef MARVEL_CAMBLOCK_GROUP_RESET_MEMBER_H
#define MARVEL_CAMBLOCK_GROUP_RESET_MEMBER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_GROUP_RESET_MEMBER_UNAVAILABLE,
    MARVEL_GROUP_RESET_MEMBER_INCOMPLETE,
    MARVEL_GROUP_RESET_MEMBER_COMPLETE
} MarvelGroupResetMemberResult;

typedef struct {
    void *ctx;
    /* Actual original Active(false) operation with its real side effects;
     * no claim about callsite dispatch or a raw store. */
    bool (*clear_actual_active)(void *, uint64_t member);
    bool (*clear_actual_start_active)(void *, uint64_t member);
    /* Actual symbolic Wave Reset (original #35) to this very member,
     * retaining the original sender/arguments at the true owner. */
    bool (*send_original_wave_reset)(void *, uint64_t member);
} MarvelGroupResetMemberOps;

/* One already-qualified registered group member in original ResetWave:
 * resolve actual duplicate and row/member desired flag policy upstream.
 * True preserves both actuation values, not an implicit activation.
 * False clears Active then StartActive (no second eligibility check).
 * Both branches deliver the same original Reset message. Keep the same
 * member retained through inline callbacks; incomplete is not replayable.
 * No loop, starting wave dispatch, native numeric message, or binding. */
static inline MarvelGroupResetMemberResult marvel_camblock_reset_group_member(
    const MarvelGroupResetMemberOps *ops, uint64_t member, bool source_keeps_flags)
{
    if (!ops || !member || !ops->send_original_wave_reset ||
        (!source_keeps_flags && (!ops->clear_actual_active || !ops->clear_actual_start_active)))
        return MARVEL_GROUP_RESET_MEMBER_UNAVAILABLE;
    if (!source_keeps_flags && (!ops->clear_actual_active(ops->ctx, member) ||
                                !ops->clear_actual_start_active(ops->ctx, member)))
        return MARVEL_GROUP_RESET_MEMBER_INCOMPLETE;
    return ops->send_original_wave_reset(ops->ctx, member)
        ? MARVEL_GROUP_RESET_MEMBER_COMPLETE : MARVEL_GROUP_RESET_MEMBER_INCOMPLETE;
}

#endif
