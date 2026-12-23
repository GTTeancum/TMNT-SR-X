#ifndef MARVEL_XBOX_LIVE_RAW_INPUT_HISTORY_H
#define MARVEL_XBOX_LIVE_RAW_INPUT_HISTORY_H

#include "marvel_gameplay_controller_refs.h"
#include "marvel_pad_history_prefix.h"
#include "marvel_xbox_accepted_raw_pad.h"

typedef enum MarvelXboxRawHistoryRole {
    MARVEL_XBOX_RAW_HISTORY_OLD = 1,
    MARVEL_XBOX_RAW_HISTORY_CURRENT
} MarvelXboxRawHistoryRole;

/* One original operand's physical provenance, recorded by the actual
 * owner that sampled and copied it. Do not create this record by matching
 * numeric pad values or by looking up a neighbouring HID scan. */
typedef struct MarvelXboxRawHistoryOrigin {
    const MarvelPadHistoryActivePair *visit; /* exact retained active prefix receipt */
    MarvelXboxRawHistoryRole role;
    unsigned logical_slot;
    MarvelGameplayController controller;
    MarvelPadHistoryValue stored_operand;
    MarvelXboxAcceptedRawPad accepted;
} MarvelXboxRawHistoryOrigin;

typedef struct MarvelXboxLiveRawInputHistory {
    unsigned logical_slot;
    MarvelGameplayController controller;
    MarvelXboxAcceptedRawPad old_pad,current_pad;
} MarvelXboxLiveRawInputHistory;

static inline bool marvel_xbox_raw_history_matches_operand(
    const MarvelXboxRawHistoryOrigin *origin,const MarvelPadHistoryActivePair *visit,
    MarvelXboxRawHistoryRole role,MarvelGameplayController controller,MarvelPadHistoryValue value)
{
    return origin && visit && origin->visit==visit && origin->role==role && value.value &&
           origin->logical_slot==visit->slot &&
           origin->controller.value==controller.value &&
           origin->stored_operand.value==value.value;
}

/* Only a genuine enabled InputManager prefix, with the actual controller
 * independently bound to this logical slot and both exact copied operands
 * already traced to accepted physical acquisitions. The actual issuer
 * retains the receipt, both immutable origins and the current controller/
 * attachment scope without reuse through the original consumer. Matching
 * handles are not themselves authentication, pinning or a lease.
 *
 * Supports two distinct accepted acquisitions on one uninterrupted
 * attachment. A scan gap is valid: the Old operand, not scan adjacency,
 * is the gameplay predecessor. A default/disconnected Old, a repeated
 * scan, unknown history or a changed incarnation is outside this scope,
 * not an invented release. Output is separate and changes only on success.
 * No role, edge, software state, polling or Level eligibility is decided. */
static inline bool marvel_xbox_join_live_raw_input_history(
    const MarvelPadHistoryActivePair *visit,MarvelGameplayController current_controller,
    const MarvelXboxRawHistoryOrigin *old_origin,const MarvelXboxRawHistoryOrigin *current_origin,
    MarvelXboxLiveRawInputHistory *out)
{
    if (!visit || !out || !current_controller.value ||
        !marvel_xbox_raw_history_matches_operand(old_origin,visit,
            MARVEL_XBOX_RAW_HISTORY_OLD,current_controller,visit->old_value) ||
        !marvel_xbox_raw_history_matches_operand(current_origin,visit,
            MARVEL_XBOX_RAW_HISTORY_CURRENT,current_controller,visit->current_value))
        return false;

    const MarvelXboxAcceptedRawPad *old=&old_origin->accepted,*now=&current_origin->accepted;
    if (!old->scan_epoch || now->scan_epoch<=old->scan_epoch ||
        !old->attachment_generation || old->attachment_generation!=now->attachment_generation ||
        old->instance<0 || old->instance!=now->instance ||
        old->native_seat!=now->native_seat || old->root_port!=now->root_port)
        return false;

    *out=(MarvelXboxLiveRawInputHistory){
        .logical_slot=visit->slot,.controller=current_controller,
        .old_pad=*old,.current_pad=*now
    };
    return true;
}

#endif
