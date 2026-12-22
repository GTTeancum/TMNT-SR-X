#ifndef MARVEL_CHARACTER_HEALTH_RESET_DELEGATE_H
#define MARVEL_CHARACTER_HEALTH_RESET_DELEGATE_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_CHARACTER_HEALTH_RESET_UNAVAILABLE,
    MARVEL_CHARACTER_HEALTH_RESET_INCOMPLETE,
    MARVEL_CHARACTER_HEALTH_RESET_FORWARDED
} MarvelCharacterHealthResetDelegateResult;

typedef struct {
    void *ctx;
    /* Actual DamageTaker and actual virtual Character.ResetHPOnReset
       result for this same Character, in their original operand order.
       The ordinary Player override yields false; do not hard-code that
       for other Characters or derive it from old PlayerInfo/seat state. */
    bool (*observe_original_reset_operands)(void *, MarvelHeroIdentity character,
                                             MarvelHeroIdentity *damage_taker,
                                             bool *reset_hp_on_reset);
    /* Genuine DamageTaker.Reset on the observed retained receiver.
       Its actual virtual stat and later hurtability/invulnerability/
       blink work remain part of that provider, not this delegation. */
    bool (*reset_original_damage_taker)(void *, MarvelHeroIdentity damage_taker,
                                        bool reset_hp_on_reset);
} MarvelCharacterHealthResetDelegateOps;

/* Original Character.Reset health delegation only, at its already
   qualified visit. No old PlayerInfo lookup, HP rewrite, cache/stat
   detach, or substitute default Character reset here. Keep Character
   and DamageTaker identities retained through all callbacks. Failed
   actual operand observation or reset attempt must not be replayed. */
static inline MarvelCharacterHealthResetDelegateResult marvel_character_forward_health_reset(
    const MarvelCharacterHealthResetDelegateOps *ops, MarvelHeroIdentity character)
{
    if (!ops || !character || !ops->observe_original_reset_operands ||
        !ops->reset_original_damage_taker)
        return MARVEL_CHARACTER_HEALTH_RESET_UNAVAILABLE;

    MarvelHeroIdentity damage_taker = 0;
    bool reset_hp_on_reset = false;
    if (!ops->observe_original_reset_operands(ops->ctx, character,
                                               &damage_taker, &reset_hp_on_reset) ||
        !damage_taker)
        return MARVEL_CHARACTER_HEALTH_RESET_INCOMPLETE;
    return ops->reset_original_damage_taker(ops->ctx, damage_taker, reset_hp_on_reset)
        ? MARVEL_CHARACTER_HEALTH_RESET_FORWARDED : MARVEL_CHARACTER_HEALTH_RESET_INCOMPLETE;
}

#endif
