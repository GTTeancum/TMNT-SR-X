#ifndef MARVEL_ENEMY_KO_CREDIT_LATCH_GATE_H
#define MARVEL_ENEMY_KO_CREDIT_LATCH_GATE_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_ENEMY_KO_LATCH_UNOBSERVED,
    MARVEL_ENEMY_KO_LATCH_KNOWN_EMPTY,
    MARVEL_ENEMY_KO_LATCH_KNOWN_PRESENT
} MarvelEnemyKoLatchObservation;

typedef enum {
    MARVEL_ENEMY_KO_LATCH_UNAVAILABLE,
    MARVEL_ENEMY_KO_LATCH_INCOMPLETE,
    MARVEL_ENEMY_KO_ALREADY_LATCHED,
    MARVEL_ENEMY_KO_UNLATCHED_VISIT_RETURNED
} MarvelEnemyKoLatchResult;

typedef struct {
    void *ctx;
    /* Authentic RewardPlayerKO continuation for the actual original
       Enemy and credit inputs. The original owner still decides any
       credit, latch write and side effects; returned isn't awarded. */
    bool (*visit_original_unlatched_reward)(void *, MarvelHeroIdentity enemy);
} MarvelEnemyKoLatchOps;

/* Use only at the reached RewardPlayerKO latch decision. The passed
   observation is the actual _koInstigator result on this same retained
   Enemy for this visit, not another lookup or a count. Existing nonnull
   blocks a repeat reward. Confirmed null only allows the authentic
   original continuation; it is not proof of a credit or a new latch.
   No latch storage, reset, sender/recipient resolution, HP, score,
   global count, or permission to replay the enclosing award. */
static inline MarvelEnemyKoLatchResult marvel_enemy_ko_credit_latch_gate(
    const MarvelEnemyKoLatchOps *ops, MarvelHeroIdentity enemy,
    MarvelEnemyKoLatchObservation observed)
{
    if (!enemy)
        return MARVEL_ENEMY_KO_LATCH_UNAVAILABLE;
    if (observed == MARVEL_ENEMY_KO_LATCH_KNOWN_PRESENT)
        return MARVEL_ENEMY_KO_ALREADY_LATCHED;
    if (observed != MARVEL_ENEMY_KO_LATCH_KNOWN_EMPTY ||
        !ops || !ops->visit_original_unlatched_reward)
        return MARVEL_ENEMY_KO_LATCH_UNAVAILABLE;
    return ops->visit_original_unlatched_reward(ops->ctx, enemy)
        ? MARVEL_ENEMY_KO_UNLATCHED_VISIT_RETURNED : MARVEL_ENEMY_KO_LATCH_INCOMPLETE;
}

#endif
