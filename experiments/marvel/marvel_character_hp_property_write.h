#ifndef MARVEL_CHARACTER_HP_PROPERTY_WRITE_H
#define MARVEL_CHARACTER_HP_PROPERTY_WRITE_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_CHARACTER_HP_WRITE_UNAVAILABLE,
    MARVEL_CHARACTER_HP_WRITE_INCOMPLETE,
    MARVEL_CHARACTER_HP_WRITE_FORWARDED
} MarvelCharacterHpWriteResult;

typedef struct {
    void *ctx;
    /* Obtain the actual DamageTaker receiver and raw Character.MinHP/
       MaxHP operands for this one original property call. The provider
       preserves the genuine relative evaluation of receiver and bounds.
       Do not use effective Prologue minimum or a selected roster row. */
    bool (*observe_original_operands)(void *, MarvelHeroIdentity actor,
                                       MarvelHeroIdentity *damage_taker,
                                       int32_t *raw_minimum, int32_t *maximum);
    /* Genuine DamageTaker.HP property on that very receiver, forwarding
       to its installed HealthStat as source dictates. Keep it alive. */
    bool (*write_original_damage_taker_hp)(void *, MarvelHeroIdentity damage_taker, int32_t);
} MarvelCharacterHpWriteOps;

/* Actual ordinary Character.HP assignment with confirmed ordered bounds.
   This leaf applies the outer clamp only, then invokes the real setter.
   It neither handles inverted intervals nor substitutes for direct
   DamageTaker.Hurt, fixed adapter refill or raw HeroInfo resource writes.
   FORWARDED does not mean requested HP survived the inner setter.
   UNAVAILABLE is a missing call shape before visiting any provider.
   INCOMPLETE may follow original getter or setter effects (including
   unusable operands); never retry or use a fallback. */
static inline MarvelCharacterHpWriteResult marvel_character_write_outer_hp(
    const MarvelCharacterHpWriteOps *ops, MarvelHeroIdentity actor, int32_t requested)
{
    MarvelHeroIdentity damage_taker = 0;
    int32_t lo = 0, hi = 0;
    if (!ops || !actor || !ops->observe_original_operands ||
        !ops->write_original_damage_taker_hp)
        return MARVEL_CHARACTER_HP_WRITE_UNAVAILABLE;
    if (!ops->observe_original_operands(ops->ctx, actor, &damage_taker, &lo, &hi) ||
        !damage_taker || lo > hi)
        return MARVEL_CHARACTER_HP_WRITE_INCOMPLETE;

    const int32_t clamped = requested < lo ? lo : (requested > hi ? hi : requested);
    return ops->write_original_damage_taker_hp(ops->ctx, damage_taker, clamped)
        ? MARVEL_CHARACTER_HP_WRITE_FORWARDED : MARVEL_CHARACTER_HP_WRITE_INCOMPLETE;
}

#endif
