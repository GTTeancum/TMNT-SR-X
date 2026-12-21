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

typedef struct MarvelPartnerTargetReadOps {
    void *ctx;
    bool (*read_grab_instigator)(void *, MarvelPartnerIdentity, MarvelPartnerIdentity *);
    bool (*read_backing_target)(void *, MarvelPartnerIdentity, MarvelPartnerIdentity *);
    /* Confirm the retained actual object's Enemy runtime ancestry. A
     * rejected cast is not an authentic null and cannot use backing. */
    bool (*is_enemy)(void *, MarvelPartnerIdentity, bool *);
} MarvelPartnerTargetReadOps;

/* Live getter counterpart. GrabInstigator is observed twice only when the
 * first observation is nonnull. A second null is the successful null cast,
 * not a reason to read the private backing field. Retain each actual object
 * while its observation is used; do not accept a reused registry address. */
static inline bool marvel_partner_read_target(const MarvelPartnerTargetReadOps *o,
                                               MarvelPartnerIdentity actor,
                                               MarvelPartnerIdentity *out)
{
    MarvelPartnerIdentity target;
    if (!o || !actor || !out || !o->read_grab_instigator ||
        !o->read_grab_instigator(o->ctx, actor, &target))
        return false;
    if (!target) {
        if (!o->read_backing_target ||
            !o->read_backing_target(o->ctx, actor, &target))
            return false;
    } else {
        if (!o->read_grab_instigator(o->ctx, actor, &target))
            return false;
        if (target) {
            bool enemy = false;
            if (!o->is_enemy || !o->is_enemy(o->ctx, target, &enemy) || !enemy)
                return false;
        }
    }
    *out = target;
    return true;
}

#endif
