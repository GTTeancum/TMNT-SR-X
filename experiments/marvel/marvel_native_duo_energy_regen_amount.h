#ifndef MARVEL_NATIVE_DUO_ENERGY_REGEN_AMOUNT_H
#define MARVEL_NATIVE_DUO_ENERGY_REGEN_AMOUNT_H

#include "marvel_fixed_hero_slot.h"

typedef struct {
    void *ctx;
    /* Actual virtual Player.EnergyRegenAmount, even when both requests
       turn out to address the same retained physical Player. */
    bool (*read_virtual_amount)(void *, MarvelHeroIdentity actor, int32_t *);
    /* Real SecondaryPlayer lookup from actual scene enrollment and this
       actor's PlayerInfo. Its relation is from the seat's selected index,
       not the executing body's fixed index or a second-scene active list. */
    bool (*read_secondary_player)(void *, MarvelHeroIdentity actor, MarvelHeroIdentity *);
} MarvelNativeDuoEnergyAmountOps;

/* Exact ordinary signed Max composition at GetDuoEnergyRegenAmount.
   Determine the executing actor's virtual value first, then the actual
   secondary lookup and its virtual value. Keep both observations live;
   never skip/reuse the second call on same-actor identity. No fallback,
   profile admission, stat storage, table lookup or pulse scheduling.
   Failure leaves output unchanged; no replay of a partial original visit. */
static inline bool marvel_native_duo_energy_regen_amount(
    const MarvelNativeDuoEnergyAmountOps *ops, MarvelHeroIdentity actor, int32_t *out)
{
    int32_t current = 0, alternate = 0;
    MarvelHeroIdentity secondary = 0;
    if (!ops || !actor || !out || !ops->read_virtual_amount ||
        !ops->read_virtual_amount(ops->ctx, actor, &current) ||
        !ops->read_secondary_player ||
        !ops->read_secondary_player(ops->ctx, actor, &secondary) || !secondary ||
        !ops->read_virtual_amount(ops->ctx, secondary, &alternate))
        return false;
    *out = current < alternate ? alternate : current;
    return true;
}

#endif
