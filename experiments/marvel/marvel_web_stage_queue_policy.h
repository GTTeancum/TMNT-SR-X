#ifndef MARVEL_WEB_STAGE_QUEUE_POLICY_H
#define MARVEL_WEB_STAGE_QUEUE_POLICY_H
#include "marvel_web_presentation_geometry.h"
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

struct MarvelWebPullSlices; /* defined only by a real ordered slice provider */
typedef enum {
    MARVEL_WEB_AFTER_BODY_FSM,
    MARVEL_WEB_AFTER_FRONT_EQUIP_COMPONENT,
    MARVEL_WEB_AFTER_PLAYER_RENDER_TIP
} MarvelWebDrawPhase;
typedef enum {
    MARVEL_WEB_USE_OWNER_ITEM_KEY,
    MARVEL_WEB_USE_VERIFIED_NATIVE_RANK
} MarvelWebRankRoute;
typedef enum {
    MARVEL_WEB_QUEUE_SKIP, MARVEL_WEB_QUEUE_ADMIT, MARVEL_WEB_QUEUE_UNSUPPORTED
} MarvelWebQueueResult;
typedef enum {
    MARVEL_WEB_TIP_UNOBSERVED,
    MARVEL_WEB_TIP_SUPPRESSED,
    MARVEL_WEB_TIP_VISIBLE_WITH_DATA
} MarvelWebTipVisibility;
typedef struct { float left, top, right, bottom; } MarvelWebDrawBounds;

typedef struct {
    MarvelWebDrawPhase phase;
    union {
        const MarvelWebSwingDrawSource *swing;
        const struct MarvelWebPullSlices *pull_slices;
        const MarvelWebPullTip *tip;
    } source;
    bool actual_stock_phase_invoked;
    bool exact_native_phase_available;
    bool authored_resource_and_payload_retained;
    bool final_bounds_known;
    MarvelWebDrawBounds bounds;
    MarvelWebRankRoute route;
    uint16_t native_layer;
    double owner_existing_key;
    bool actual_owner_key_resolved;
    /* Tip-only late animator observation, never rope/owner visibility. */
    MarvelWebTipVisibility tip_visibility;
} MarvelWebStagePayload;

typedef bool (*MarvelWebExistingRankKey)(const void *stage, uint16_t layer, float rank, double *key);
typedef struct {
    double existing_key;
    uint16_t native_layer;
    const MarvelWebStagePayload *payload;
} MarvelWebQueueAdmission;

static inline bool marvel_web_bounds_finite(const MarvelWebDrawBounds *b)
{
    return b && isfinite(b->left) && isfinite(b->top) && isfinite(b->right) &&
           isfinite(b->bottom) && b->left <= b->right && b->top <= b->bottom;
}
static inline MarvelWebQueueResult marvel_web_queue_admit(const MarvelWebStagePayload *p,
    const MarvelWebDrawBounds *viewport, const void *stage,
    MarvelWebExistingRankKey existing_native_direct_key, MarvelWebQueueAdmission *out)
{
    if (!p || !out) return MARVEL_WEB_QUEUE_UNSUPPORTED;
    if (!p->actual_stock_phase_invoked) return MARVEL_WEB_QUEUE_SKIP;
    if (!p->exact_native_phase_available) return MARVEL_WEB_QUEUE_UNSUPPORTED;
    if (p->phase == MARVEL_WEB_AFTER_PLAYER_RENDER_TIP) {
        if (p->tip_visibility == MARVEL_WEB_TIP_SUPPRESSED)
            return MARVEL_WEB_QUEUE_SKIP;
        if (p->tip_visibility != MARVEL_WEB_TIP_VISIBLE_WITH_DATA)
            return MARVEL_WEB_QUEUE_UNSUPPORTED;
    }
    if (!p->authored_resource_and_payload_retained) return MARVEL_WEB_QUEUE_UNSUPPORTED;
    switch (p->phase) {
    case MARVEL_WEB_AFTER_BODY_FSM:
        if (!p->source.swing || p->route != MARVEL_WEB_USE_OWNER_ITEM_KEY)
            return MARVEL_WEB_QUEUE_UNSUPPORTED;
        break;
    case MARVEL_WEB_AFTER_FRONT_EQUIP_COMPONENT:
        if (!p->source.pull_slices || p->route != MARVEL_WEB_USE_OWNER_ITEM_KEY)
            return MARVEL_WEB_QUEUE_UNSUPPORTED;
        break;
    case MARVEL_WEB_AFTER_PLAYER_RENDER_TIP:
        if (!p->source.tip || p->route != MARVEL_WEB_USE_VERIFIED_NATIVE_RANK)
            return MARVEL_WEB_QUEUE_UNSUPPORTED;
        break;
    default:
        return MARVEL_WEB_QUEUE_UNSUPPORTED;
    }
    if (p->final_bounds_known && viewport) {
        const MarvelWebDrawBounds *b = &p->bounds;
        if (!marvel_web_bounds_finite(b) || !marvel_web_bounds_finite(viewport))
            return MARVEL_WEB_QUEUE_UNSUPPORTED;
        if (b->left == b->right || b->top == b->bottom ||
            viewport->left == viewport->right || viewport->top == viewport->bottom ||
            b->right <= viewport->left || b->left >= viewport->right ||
            b->bottom <= viewport->top || b->top >= viewport->bottom)
            return MARVEL_WEB_QUEUE_SKIP;
    }
    double key;
    if (p->route == MARVEL_WEB_USE_OWNER_ITEM_KEY) {
        if (!p->actual_owner_key_resolved || !isfinite(p->owner_existing_key))
            return MARVEL_WEB_QUEUE_UNSUPPORTED;
        key = p->owner_existing_key;
    } else {
        if (!existing_native_direct_key || !stage || !isfinite(p->source.tip->render_priority) ||
            !existing_native_direct_key(stage, p->native_layer, p->source.tip->render_priority, &key) ||
            !isfinite(key)) return MARVEL_WEB_QUEUE_UNSUPPORTED;
    }
    *out = (MarvelWebQueueAdmission){key, p->native_layer, p};
    return MARVEL_WEB_QUEUE_ADMIT;
}

typedef enum {
    MARVEL_WEB_STAGE_FOLLOW_UNOBSERVED,
    MARVEL_WEB_STAGE_FOLLOW_ITEM,
    MARVEL_WEB_STAGE_FOLLOW_END
} MarvelWebStageFollowing;

/* Strict adjacent-key witness only. Caller authenticates the complete
 * existing native item sequence as actually ordered with finite comparable
 * keys. A returned sort call alone does not prove that. Use the actual
 * owner item and its immediate next item (or known end) in that same
 * pass, and an already admitted tip.
 * In this subset, inserting the tip at its real key would place it
 * immediately after the owner. Same layer keeps the native layer shift.
 * Equal-key/unknown ranks are refused, not assigned guessed tie order.
 * No enqueue, permission to move other work, chosen draw phase/depth,
 * blend/visibility, or source-to-native sort equivalence is inferred. */
static inline bool marvel_web_tip_strict_after_owner_gap(
    const MarvelWebQueueAdmission *tip, uint16_t actual_owner_layer,
    double actual_owner_key, MarvelWebStageFollowing following, double actual_following_key)
{
    if (!tip || !tip->payload || tip->payload->phase != MARVEL_WEB_AFTER_PLAYER_RENDER_TIP ||
        tip->payload->route != MARVEL_WEB_USE_VERIFIED_NATIVE_RANK ||
        tip->native_layer != actual_owner_layer || !isfinite(tip->existing_key) ||
        !isfinite(actual_owner_key) || !(actual_owner_key < tip->existing_key))
        return false;
    if (following == MARVEL_WEB_STAGE_FOLLOW_END)
        return true;
    return following == MARVEL_WEB_STAGE_FOLLOW_ITEM && isfinite(actual_following_key) &&
        tip->existing_key < actual_following_key;
}

#endif
