#ifndef MARVEL_ENEMY_ORIGINAL_LOSE_FOCUS_H
#define MARVEL_ENEMY_ORIGINAL_LOSE_FOCUS_H

#include <stdbool.h>

typedef struct MarvelOriginalFocusEnemy MarvelOriginalFocusEnemy;

typedef enum {
    MARVEL_ENEMY_FOCUS_UNOBSERVED,
    MARVEL_ENEMY_FOCUS_LIVE,
    MARVEL_ENEMY_FOCUS_DEAD
} MarvelEnemyFocusLife;

typedef enum {
    MARVEL_ENEMY_FOCUS_UNAVAILABLE,
    MARVEL_ENEMY_FOCUS_INCOMPLETE,
    MARVEL_ENEMY_FOCUS_DEACTIVATED,
    MARVEL_ENEMY_FOCUS_RESET
} MarvelEnemyFocusStatus;

typedef struct {
    void *context;
    bool (*original_virtual_active)(void *, MarvelOriginalFocusEnemy *, bool);
    bool (*original_virtual_reset)(void *, MarvelOriginalFocusEnemy *);
    bool (*original_virtual_post_reset)(void *, MarvelOriginalFocusEnemy *);
} MarvelEnemyFocusOps;

/* Only an already-reached non-editor, active NonPlayerCharacter.LoseFocus
 * branch. The life observation belongs to this actual retained receiver at
 * that branch; this does not evaluate editor, Active or death getters.
 * Original virtual operations keep their own receiver and effects, including
 * any authority and target cleanup. Live Reset must return before PostReset
 * is attempted. Keep the receiver and immutable ops valid throughout; an
 * incomplete result may follow real effects and is not replay permission. */
static inline MarvelEnemyFocusStatus marvel_enemy_visit_original_lose_focus(
    const MarvelEnemyFocusOps *ops, MarvelOriginalFocusEnemy *actual_enemy,
    MarvelEnemyFocusLife actual_life)
{
    if (!ops || !actual_enemy)
        return MARVEL_ENEMY_FOCUS_UNAVAILABLE;

    if (actual_life == MARVEL_ENEMY_FOCUS_DEAD) {
        if (!ops->original_virtual_active)
            return MARVEL_ENEMY_FOCUS_UNAVAILABLE;
        return ops->original_virtual_active(ops->context, actual_enemy, false)
            ? MARVEL_ENEMY_FOCUS_DEACTIVATED : MARVEL_ENEMY_FOCUS_INCOMPLETE;
    }

    if (actual_life != MARVEL_ENEMY_FOCUS_LIVE || !ops->original_virtual_reset)
        return MARVEL_ENEMY_FOCUS_UNAVAILABLE;
    if (!ops->original_virtual_reset(ops->context, actual_enemy) ||
        !ops->original_virtual_post_reset ||
        !ops->original_virtual_post_reset(ops->context, actual_enemy))
        return MARVEL_ENEMY_FOCUS_INCOMPLETE;
    return MARVEL_ENEMY_FOCUS_RESET;
}

#endif
