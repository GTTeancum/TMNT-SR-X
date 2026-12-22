#ifndef MARVEL_DAMAGE_TAKER_SETUP_OWNER_H
#define MARVEL_DAMAGE_TAKER_SETUP_OWNER_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_DAMAGE_TAKER_SETUP_UNAVAILABLE,
    MARVEL_DAMAGE_TAKER_SETUP_INCOMPLETE,
    MARVEL_DAMAGE_TAKER_SETUP_OWNER_BOUND
} MarvelDamageTakerSetupResult;

typedef struct {
    void *ctx;
    /* Borrow the actual DamageTaker's genuine AnimatedGameObject owner
       cell for this setup call, not its HealthStat or a roster slot.
       Keep the selected DamageTaker and cell alive through assignment. */
    bool (*borrow_original_owner_field)(void *, MarvelHeroIdentity damage_taker,
                                         MarvelHeroIdentity **owner_field);
} MarvelDamageTakerSetupOps;

/* Ordinary positively admitted DamageTaker.Setup(this) call inside
   Character.Init. The actual DamageTaker has its already-created
   HealthStat; the AnimatedGameObject is only the nonnull owner reference
   being bound. Write this one receiver field without allocating,
   replacing or mutating any health stat.
   Provider failure after its attempt isn't proof of original completion. */
static inline MarvelDamageTakerSetupResult marvel_damage_taker_setup_original_owner(
    const MarvelDamageTakerSetupOps *ops, MarvelHeroIdentity damage_taker,
    MarvelHeroIdentity animated_owner)
{
    if (!ops || !damage_taker || !animated_owner || !ops->borrow_original_owner_field)
        return MARVEL_DAMAGE_TAKER_SETUP_UNAVAILABLE;

    MarvelHeroIdentity *owner_field = 0;
    if (!ops->borrow_original_owner_field(ops->ctx, damage_taker, &owner_field) ||
        !owner_field)
        return MARVEL_DAMAGE_TAKER_SETUP_INCOMPLETE;

    *owner_field = animated_owner;
    return MARVEL_DAMAGE_TAKER_SETUP_OWNER_BOUND;
}

#endif
