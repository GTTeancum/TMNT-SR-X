#ifndef MARVEL_HEALTH_ATTACHMENT_H
#define MARVEL_HEALTH_ATTACHMENT_H

#include "marvel_player_health_reset.h"

/* This single installed reference lives with actual native player storage,
   not with Scene.players, a borrowed scene ID, or the current participant row. */
typedef struct {
    uint64_t allocation_lifetime;
    MarvelHealthStatIdentity installed;
} MarvelHealthAttachment;

typedef struct {
    void *ctx;
    /* Real new PlayerHealthStat equivalent for this fixed slot. Constructor
       reads and reclamps slot HP. Success transfers one fresh uninstalled
       reference; failure transfers no ownership and cleans pending storage.
       Construction never publishes the returned reference itself. */
    bool (*construct_fixed_and_reclamp_hp)(void *, MarvelHeroSlotRef, MarvelHealthStatIdentity *);
    /* Release a successfully constructed reference that could not be
       published. Not Character.Uninit, displaced-stat cleanup, or HP rollback. */
    void (*release_uninstalled_fixed)(void *, MarvelHealthStatIdentity);
} MarvelHealthAttachOps;

/* For the genuine new DamageTaker lifetime, using the allocator's already
   created default HealthStat. Zero-initialize the sidecar once. */
bool marvel_health_install_default(MarvelHealthAttachment *, uint64_t allocation_lifetime,
                                   MarvelHealthStatIdentity real_default);

/* Borrow only the matching lifetime's installed identity; no transfer.
   Output is separate storage, not either sidecar field, and is unchanged
   on failure. This operation never writes the sidecar. */
bool marvel_health_read_attachment(const MarvelHealthAttachment *, uint64_t allocation_lifetime,
                                   MarvelHealthStatIdentity *);

/* Used from MarvelFixedHeroOps.attach_native_health_owner. A real actor's
   borrowed identity is validated separately against this allocator record.
   Keep attachment storage and ops alive throughout construction and release,
   even if the observed generation or installed reference changes. The real
   owner must serialize access and exclude reference/generation reuse or an
   undetected change-away-and-back; these local checks do not prove that.
   Displaced must be separate output storage, not either sidecar field; it is
   unchanged on failure. On success it receives the old installed reference
   for the provider's lifetime owner. On failure the
   constructor's prior slot HP effects remain; do not replay or roll back. */
bool marvel_health_replace_with_fixed(MarvelHealthAttachment *, uint64_t allocation_lifetime,
                                      MarvelHeroIdentity checked_actor, const MarvelFixedHeroBinding *,
                                      const MarvelHealthAttachOps *, MarvelHealthStatIdentity *displaced);

/* Call only after genuine Character.Uninit completes. Not at Reset, LoseFocus,
   Active=false, pooled Unspawn, or removal from scene participant records.
   Displaced must be separate output storage, not either sidecar field.
   On success it receives the old installed reference after the sidecar is
   cleared. On failure neither output nor sidecar changes. */
bool marvel_health_clear_after_character_uninit(MarvelHealthAttachment *, uint64_t allocation_lifetime,
                                                MarvelHealthStatIdentity *displaced);

#endif
