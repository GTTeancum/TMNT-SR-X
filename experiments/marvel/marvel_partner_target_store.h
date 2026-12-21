#ifndef MARVEL_PARTNER_TARGET_STORE_H
#define MARVEL_PARTNER_TARGET_STORE_H

#include "marvel_partner_policy.h"

typedef struct MarvelPartnerTargetStoreOps {
    void *ctx;
    /* Write the backing field on the actual Player, not its grab-aware
     * target getter. Target zero is authentic null, never lookup failure. */
    bool (*write_backing_target)(void *, MarvelPartnerIdentity, MarvelPartnerIdentity);
    bool (*read_live_authored_timer)(void *, MarvelPartnerIdentity, float *);
    bool (*write_timer)(void *, MarvelPartnerIdentity, float);
} MarvelPartnerTargetStoreOps;

/* Synchronous setter primitive only. Keep the actor incarnation alive for
 * the whole operation. A failure after target write is not reversible or
 * retryable; do not convert it into a null target or repair it by guessing
 * the timer. No comparison with the previous target: assigning the same
 * object refreshes the timer just like changing the target. */
static inline bool marvel_partner_publish_target(const MarvelPartnerTargetStoreOps *o,
                                                  MarvelPartnerIdentity actor,
                                                  MarvelPartnerIdentity target)
{
    if (!o || !actor || !o->write_backing_target ||
        !o->write_backing_target(o->ctx, actor, target))
        return false;

    float timer = 0.0f;
    if (target && (!o->read_live_authored_timer ||
                   !o->read_live_authored_timer(o->ctx, actor, &timer)))
        return false;
    return o->write_timer && o->write_timer(o->ctx, actor, timer);
}

#endif
