#ifndef MARVEL_VAMPIRE_HEAL_MESSAGE_RECEIVER_H
#define MARVEL_VAMPIRE_HEAL_MESSAGE_RECEIVER_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_VAMPIRE_HEAL_MESSAGE_UNAVAILABLE,
    MARVEL_VAMPIRE_HEAL_MESSAGE_INCOMPLETE,
    MARVEL_VAMPIRE_HEAL_MESSAGE_HEAL_RETURNED
} MarvelVampireHealMessageResult;

typedef struct {
    void *ctx;
    /* Read the corresponding actual authored GameSettings value for
       this reached message visit. True supplies its signed amount. */
    bool (*read_original_boss_hit_amount)(void *, int32_t *);
    bool (*read_original_enemy_defeat_amount)(void *, int32_t *);
    /* Perform the original one-argument Character.Heal(int) call on
       the exact addressed receiver. True certifies the call returned,
       not the gameplay bool which this message discards. Exact call
       semantics remain original; do not substitute a flagged overload,
       another hero, or a directly computed HP write. */
    bool (*invoke_original_heal)(void *, MarvelHeroIdentity addressed_player, int32_t);
} MarvelVampireHealMessageOps;

/* Reached typed VampireHeal receiver branch only, after the actual
   inherited ProcessMessage and actual Arcade/Vampire confirmation.
   Retain the real addressed Player throughout. Read only the chosen
   authored setting: positive payload is boss hit; zero and negative
   are enemy defeat. The original signed amount is not preclamped.
   No message admission, result dispatch, health/revive implementation,
   or permission to replay the enclosing message on any outcome. */
static inline MarvelVampireHealMessageResult marvel_vampire_heal_delivered_message_tail(
    const MarvelVampireHealMessageOps *ops, MarvelHeroIdentity addressed_player,
    int32_t original_payload)
{
    if (!ops || !addressed_player)
        return MARVEL_VAMPIRE_HEAL_MESSAGE_UNAVAILABLE;

    bool (*read_amount)(void *, int32_t *) = original_payload > 0
        ? ops->read_original_boss_hit_amount : ops->read_original_enemy_defeat_amount;
    if (!read_amount)
        return MARVEL_VAMPIRE_HEAL_MESSAGE_UNAVAILABLE;

    int32_t amount = 0;
    if (!read_amount(ops->ctx, &amount) || !ops->invoke_original_heal ||
        !ops->invoke_original_heal(ops->ctx, addressed_player, amount))
        return MARVEL_VAMPIRE_HEAL_MESSAGE_INCOMPLETE;

    return MARVEL_VAMPIRE_HEAL_MESSAGE_HEAL_RETURNED;
}

#endif
