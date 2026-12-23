#ifndef MARVEL_ENEMY_VAMPIRE_KO_REWARD_TAIL_H
#define MARVEL_ENEMY_VAMPIRE_KO_REWARD_TAIL_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_ENEMY_VAMPIRE_KO_UNAVAILABLE,
    MARVEL_ENEMY_VAMPIRE_KO_INCOMPLETE,
    MARVEL_ENEMY_VAMPIRE_KO_TAIL_RETURNED
} MarvelEnemyVampireKoResult;

typedef struct {
    void *ctx;
    /* The actual Vampire condition in this reached Enemy reward phase.
       True supplies the original live condition including false. */
    bool (*read_original_vampire_active)(void *, bool *);
    /* Original local Vampire reward to this actual credited Player
       from this Enemy. True means returned, not HP gain or revive. */
    bool (*visit_original_vampire_ko_reward)(void *, MarvelHeroIdentity enemy,
                                              MarvelHeroIdentity credited_player);
    /* Original ordinary score continuation of this same award.
       Its real conditions, amount, and other effects stay with it. */
    bool (*visit_original_score_reward)(void *, MarvelHeroIdentity enemy,
                                         MarvelHeroIdentity credited_player);
} MarvelEnemyVampireKoOps;

/* Already-reached Enemy.RewardPlayerKO with genuine credited Player,
   after its original instigator latch, kill count, sound and notice.
   Do not resolve damage owner again or change recipients. If active,
   finish the original Vampire reward before visiting ordinary score.
   Inactive skips only Vampire. Keep both original owners retained.
   No score calculation, actual message or HP writes, lifecycle policy,
   extra authority test, or permission to replay the original award. */
static inline MarvelEnemyVampireKoResult marvel_enemy_vampire_ko_reward_tail(
    const MarvelEnemyVampireKoOps *ops, MarvelHeroIdentity enemy,
    MarvelHeroIdentity credited_player)
{
    if (!ops || !enemy || !credited_player || !ops->read_original_vampire_active)
        return MARVEL_ENEMY_VAMPIRE_KO_UNAVAILABLE;

    bool vampire = false;
    if (!ops->read_original_vampire_active(ops->ctx, &vampire))
        return MARVEL_ENEMY_VAMPIRE_KO_INCOMPLETE;
    if (vampire && (!ops->visit_original_vampire_ko_reward ||
                    !ops->visit_original_vampire_ko_reward(ops->ctx, enemy, credited_player)))
        return MARVEL_ENEMY_VAMPIRE_KO_INCOMPLETE;
    if (!ops->visit_original_score_reward ||
        !ops->visit_original_score_reward(ops->ctx, enemy, credited_player))
        return MARVEL_ENEMY_VAMPIRE_KO_INCOMPLETE;
    return MARVEL_ENEMY_VAMPIRE_KO_TAIL_RETURNED;
}

#endif
