#ifndef MARVEL_ENEMY_DEATH_STATUS_ORDER_H
#define MARVEL_ENEMY_DEATH_STATUS_ORDER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ENEMY_DEATH_UNAVAILABLE,
    MARVEL_ENEMY_DEATH_INCOMPLETE,
    MARVEL_ENEMY_DEATH_COMPLETE
} MarvelEnemyDeathResult;

typedef struct {
    void *ctx;
    bool (*read_deactivate_in_wave_when_dead)(void *, uint64_t actor, bool *);
    bool (*set_inactive_in_wave)(void *, uint64_t actor);
} MarvelEnemyDeathWaveOps;

/* A read at each *actual* occurrence. Do not share its observation between
 * the ordinary KO state's first write and the virtual override's second. */
static inline bool marvel_enemy_death_wave(const MarvelEnemyDeathWaveOps *w, uint64_t actor)
{
    bool deactivate;
    return w && w->read_deactivate_in_wave_when_dead &&
        w->read_deactivate_in_wave_when_dead(w->ctx, actor, &deactivate) &&
        (!deactivate || (w->set_inactive_in_wave && w->set_inactive_in_wave(w->ctx, actor)));
}

typedef struct {
    void *ctx;
    /* Actual base Character.StartDeath. It runs the original ClearStatusEffects
     * with no exclusions, not Reset.List.Clear or a replacement status tick. */
    bool (*base_character_start_death)(void *, uint64_t actor);
    MarvelEnemyDeathWaveOps wave;
} MarvelEnemyStartDeathOps;

/* Only the actual Enemy.StartDeath override, not a default for other classes.
 * Run base status teardown before the override's own live wave observation. */
static inline MarvelEnemyDeathResult marvel_enemy_start_death(
    const MarvelEnemyStartDeathOps *o, uint64_t actor)
{
    if (!o || !actor || !o->base_character_start_death)
        return MARVEL_ENEMY_DEATH_UNAVAILABLE;
    if (!o->base_character_start_death(o->ctx, actor) || !marvel_enemy_death_wave(&o->wave, actor))
        return MARVEL_ENEMY_DEATH_INCOMPLETE;
    return MARVEL_ENEMY_DEATH_COMPLETE;
}

typedef struct {
    void *ctx;
    bool (*character_die)(void *, uint64_t actor);
    MarvelEnemyDeathWaveOps wave;
    bool (*virtual_start_death)(void *, uint64_t actor);
    bool (*start_death_fx)(void *, uint64_t actor);
    bool (*drop_pickup)(void *, uint64_t actor);
} MarvelEnemyOrdinaryKODeathOps;

/* Starting at the direct Character.Die operation in ordinary Enemy.StateKO
 * only. Neither a KO admission predicate nor a replacement for earlier state
 * work. Use the genuine virtual StartDeath (not always the helper above).
 * Actor/incarnation retained through synchronous status effects and later
 * callbacks. INCOMPLETE may follow real writes and must never be replayed. */
static inline MarvelEnemyDeathResult marvel_enemy_ordinary_ko_death(
    const MarvelEnemyOrdinaryKODeathOps *o, uint64_t actor)
{
    if (!o || !actor || !o->character_die)
        return MARVEL_ENEMY_DEATH_UNAVAILABLE;
    if (!o->character_die(o->ctx, actor) || !marvel_enemy_death_wave(&o->wave, actor) ||
        !o->virtual_start_death || !o->virtual_start_death(o->ctx, actor) ||
        !o->start_death_fx || !o->start_death_fx(o->ctx, actor) ||
        !o->drop_pickup || !o->drop_pickup(o->ctx, actor))
        return MARVEL_ENEMY_DEATH_INCOMPLETE;
    return MARVEL_ENEMY_DEATH_COMPLETE;
}

#endif
