#ifndef MARVEL_ENEMY_POST_RESET_INIT_H
#define MARVEL_ENEMY_POST_RESET_INIT_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ENEMY_POST_RESET_UNAVAILABLE,
    MARVEL_ENEMY_POST_RESET_INCOMPLETE,
    MARVEL_ENEMY_POST_RESET_COMPLETE
} MarvelEnemyPostResetResult;

typedef struct {
    void *ctx;
    /* Actual inherited Character.PostReset for this same Enemy. */
    bool (*post_reset_original_character)(void *, uint64_t enemy);
    /* Actual virtual Enemy.InitState. The real implementation chooses
     * its owned main-state branch from genuine current inputs. */
    bool (*init_original_enemy_state)(void *, uint64_t enemy);
} MarvelEnemyPostResetOps;

/* Actual already-admitted ordinary Enemy.PostReset only, after its
 * genuine Reset. Preserve inherited work before the actual virtual
 * InitState on the same retained Enemy. No raw state number, substitute
 * stock strategy Reset, synthetic spawn, or extra PostReset visit.
 * Incomplete may follow source effects and is not replayable. */
static inline MarvelEnemyPostResetResult marvel_enemy_post_reset_init_state(
    const MarvelEnemyPostResetOps *ops, uint64_t enemy)
{
    if (!ops || !enemy || !ops->post_reset_original_character ||
        !ops->init_original_enemy_state)
        return MARVEL_ENEMY_POST_RESET_UNAVAILABLE;
    if (!ops->post_reset_original_character(ops->ctx, enemy) ||
        !ops->init_original_enemy_state(ops->ctx, enemy))
        return MARVEL_ENEMY_POST_RESET_INCOMPLETE;
    return MARVEL_ENEMY_POST_RESET_COMPLETE;
}

#endif
