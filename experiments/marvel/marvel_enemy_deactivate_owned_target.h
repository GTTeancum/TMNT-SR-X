#ifndef MARVEL_ENEMY_DEACTIVATE_OWNED_TARGET_H
#define MARVEL_ENEMY_DEACTIVATE_OWNED_TARGET_H

#include <stddef.h>
#include <stdbool.h>

typedef struct MarvelDeactivateEnemy MarvelDeactivateEnemy;
typedef struct MarvelDeactivateEnemyTarget MarvelDeactivateEnemyTarget;

typedef enum {
    MARVEL_ENEMY_OWNED_TARGET_UNAVAILABLE,
    MARVEL_ENEMY_OWNED_TARGET_INCOMPLETE,
    MARVEL_ENEMY_OWNED_TARGET_COMPLETE
} MarvelEnemyOwnedTargetStatus;

typedef struct {
    void *context;
    bool (*release_actual_held_token)(
        void *, MarvelDeactivateEnemy *, MarvelDeactivateEnemyTarget *, bool cooldown);
    bool (*original_set_target)(
        void *, MarvelDeactivateEnemy *, MarvelDeactivateEnemyTarget *, bool);
    bool (*original_release_current_slot)(void *, MarvelDeactivateEnemy *);
} MarvelEnemyOwnedTargetOps;

/* One positively reached original Enemy.set_Active(false) cleanup:
 * actual authority, actual old target and actual held token are already
 * established at this visit. Both identities and immutable ops must stay
 * valid. This does not admit a missing token, infer reads of authority,
 * modify the base Active store or replace the genuine SetTarget internals.
 * Original SetTarget may recheck current ownership and retains its actual
 * replication effects. Original slot release is called separately, with
 * its own authority and field logic; do not synthesize a slot-release
 * message. An incomplete return may follow effects; do not replay. */
static inline MarvelEnemyOwnedTargetStatus marvel_enemy_deactivate_visit_owned_target(
    MarvelDeactivateEnemy *actual_enemy, MarvelDeactivateEnemyTarget *actual_old_target,
    const MarvelEnemyOwnedTargetOps *ops)
{
    if (!actual_enemy || !actual_old_target || !ops || !ops->release_actual_held_token)
        return MARVEL_ENEMY_OWNED_TARGET_UNAVAILABLE;

    if (!ops->release_actual_held_token(ops->context, actual_enemy, actual_old_target, true) ||
        !ops->original_set_target ||
        !ops->original_set_target(ops->context, actual_enemy, NULL, false) ||
        !ops->original_release_current_slot ||
        !ops->original_release_current_slot(ops->context, actual_enemy))
        return MARVEL_ENEMY_OWNED_TARGET_INCOMPLETE;

    return MARVEL_ENEMY_OWNED_TARGET_COMPLETE;
}

#endif
