#ifndef MARVEL_BOSS_VAMPIRE_HIT_TAIL_H
#define MARVEL_BOSS_VAMPIRE_HIT_TAIL_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_BOSS_VAMPIRE_HIT_UNAVAILABLE,
    MARVEL_BOSS_VAMPIRE_HIT_INCOMPLETE,
    MARVEL_BOSS_VAMPIRE_HIT_INACTIVE,
    MARVEL_BOSS_VAMPIRE_HIT_TAIL_RETURNED
} MarvelBossVampireHitResult;

typedef struct {
    void *ctx;
    /* Actual SendUpdateBossHPMessage latch write on this Boss, not a
       packet, health write or inferred positive HP delta. */
    bool (*set_original_boss_hp_update_latch)(void *, MarvelHeroIdentity boss);
    /* Actual fresh Arcade/Vampire condition at this point. On success
       fill the genuine condition including false. No cached profile. */
    bool (*read_original_vampire_active)(void *, bool *);
    /* Actual existing reached boss-hit reward tail, on the same real
       Boss/result. A genuine no-recipient return counts as returned. */
    bool (*visit_original_boss_hit_reward)(void *, MarvelHeroIdentity boss,
                                           MarvelHeroIdentity original_result);
} MarvelBossVampireHitOps;

/* Already-reached Boss.ProcessAttackResult after its original inherited
   Enemy call and genuine authority/virtual DidDamage success. This is
   neither a separate MasterMoldHand entry nor a new gate implementation.
   The Boss latch is set even if the actual later Vampire condition is
   false. Keep Boss and attack result retained throughout. No HP/FX,
   network or targeted dispatch implementation. No replay on failure
   following an attempt, and no retry of the enclosing AttackResult. */
static inline MarvelBossVampireHitResult marvel_boss_vampire_hit_result_tail(
    const MarvelBossVampireHitOps *ops, MarvelHeroIdentity boss,
    MarvelHeroIdentity original_result)
{
    if (!ops || !boss || !original_result || !ops->set_original_boss_hp_update_latch)
        return MARVEL_BOSS_VAMPIRE_HIT_UNAVAILABLE;

    bool vampire = false;
    if (!ops->set_original_boss_hp_update_latch(ops->ctx, boss) ||
        !ops->read_original_vampire_active ||
        !ops->read_original_vampire_active(ops->ctx, &vampire))
        return MARVEL_BOSS_VAMPIRE_HIT_INCOMPLETE;
    if (!vampire)
        return MARVEL_BOSS_VAMPIRE_HIT_INACTIVE;

    if (!ops->visit_original_boss_hit_reward ||
        !ops->visit_original_boss_hit_reward(ops->ctx, boss, original_result))
        return MARVEL_BOSS_VAMPIRE_HIT_INCOMPLETE;
    return MARVEL_BOSS_VAMPIRE_HIT_TAIL_RETURNED;
}

#endif
