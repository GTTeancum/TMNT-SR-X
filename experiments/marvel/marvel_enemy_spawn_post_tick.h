#ifndef MARVEL_ENEMY_SPAWN_POST_TICK_H
#define MARVEL_ENEMY_SPAWN_POST_TICK_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ENEMY_POST_TICK_UNAVAILABLE,
    MARVEL_ENEMY_POST_TICK_INCOMPLETE,
    MARVEL_ENEMY_POST_TICK_COMPLETE
} MarvelEnemyPostTickResult;

typedef struct {
    void *ctx;
    /* Same actual Enemy's inherited Character.PostTick. The real owner
     * handles its current main FSM dispatch, including any spawn action. */
    bool (*post_tick_original_character)(void *, uint64_t enemy);
    /* Actual nested spawn-motion FSM PostTick at this later phase;
     * don't reuse an earlier state/body observation after base callbacks. */
    bool (*post_tick_original_nested_motion)(void *, uint64_t enemy);
    bool (*check_original_enemy_grab)(void *, uint64_t enemy);
} MarvelEnemyPostTickOps;

/* Only the original Enemy PostTick sequence after genuine surrounding
 * body synchronization. Keep this real actor alive through normal inline
 * state changes; providers retain original arguments and receivers.
 * No extra engine visit, changed eligibility, copied dt or spawn timer.
 * An incomplete result may follow effects; never restart the frame. */
static inline MarvelEnemyPostTickResult marvel_enemy_run_original_post_tick(
    const MarvelEnemyPostTickOps *ops, uint64_t enemy)
{
    if (!ops || !enemy || !ops->post_tick_original_character ||
        !ops->post_tick_original_nested_motion || !ops->check_original_enemy_grab)
        return MARVEL_ENEMY_POST_TICK_UNAVAILABLE;
    if (!ops->post_tick_original_character(ops->ctx, enemy) ||
        !ops->post_tick_original_nested_motion(ops->ctx, enemy) ||
        !ops->check_original_enemy_grab(ops->ctx, enemy))
        return MARVEL_ENEMY_POST_TICK_INCOMPLETE;
    return MARVEL_ENEMY_POST_TICK_COMPLETE;
}

#endif
