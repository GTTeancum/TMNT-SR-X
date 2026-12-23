#ifndef MARVEL_ENEMY_HURT_NEW_KO_CREDIT_H
#define MARVEL_ENEMY_HURT_NEW_KO_CREDIT_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_ENEMY_HURT_KO_UNAVAILABLE,
    MARVEL_ENEMY_HURT_KO_INCOMPLETE,
    MARVEL_ENEMY_HURT_KO_NOT_DEAD,
    MARVEL_ENEMY_HURT_KO_CREDIT_VISIT_RETURNED
} MarvelEnemyHurtKoResult;

typedef struct {
    void *ctx;
    /* Read the genuine post-Hurt IsDead on that same actual Enemy.
       True supplies its real value, not a pre-Hurt flag or HP delta. */
    bool (*read_original_is_dead)(void *, MarvelHeroIdentity enemy, bool *);
    /* Actual GetDamageOwner and RewardPlayerKO entry with the original
       admitted hit and same Enemy. It owns null/typed/credited lookup
       and its latch. Returned does not certify any credited player. */
    bool (*visit_original_ko_credit)(void *, MarvelHeroIdentity enemy,
                                      MarvelHeroIdentity original_hit);
} MarvelEnemyHurtKoOps;

/* Only the already-reached original Enemy.Hurt branch with an actual
   previously living Enemy and accepted inherited Hurt. The original
   earlier alive read and inherited call are not repeated or inferred.
   Keep the genuine Enemy and original hit alive throughout. Actual
   IsDead=false skips credit; true visits the authentic credit path.
   No HP/damage calculation, new recipient selection or added effects.
   The original credit visit keeps its own behavior. No result permits
   replaying the enclosing Hurt. */
static inline MarvelEnemyHurtKoResult marvel_enemy_hurt_new_ko_credit(
    const MarvelEnemyHurtKoOps *ops, MarvelHeroIdentity enemy,
    MarvelHeroIdentity original_hit)
{
    if (!ops || !enemy || !original_hit || !ops->read_original_is_dead)
        return MARVEL_ENEMY_HURT_KO_UNAVAILABLE;

    bool dead = false;
    if (!ops->read_original_is_dead(ops->ctx, enemy, &dead))
        return MARVEL_ENEMY_HURT_KO_INCOMPLETE;
    if (!dead)
        return MARVEL_ENEMY_HURT_KO_NOT_DEAD;

    if (!ops->visit_original_ko_credit ||
        !ops->visit_original_ko_credit(ops->ctx, enemy, original_hit))
        return MARVEL_ENEMY_HURT_KO_INCOMPLETE;
    return MARVEL_ENEMY_HURT_KO_CREDIT_VISIT_RETURNED;
}

#endif
