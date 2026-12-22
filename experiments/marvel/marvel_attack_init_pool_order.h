#ifndef MARVEL_ATTACK_INIT_POOL_ORDER_H
#define MARVEL_ATTACK_INIT_POOL_ORDER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ATTACK_INIT_POOL_UNAVAILABLE,
    MARVEL_ATTACK_INIT_POOL_INCOMPLETE,
    MARVEL_ATTACK_INIT_POOL_COMPLETE
} MarvelAttackInitPoolResult;

typedef struct {
    void *ctx;
    /* These operations own each source path's exact typed template and
     * admission. Successful no-op means an actual original no-op, not
     * missing assets, provider, or pool identity. */
    bool (*ensure_original_slow_pool)(void *, uint64_t attack);
    bool (*ensure_original_cosmic_hold_pool)(void *, uint64_t attack);
    /* Original ordered initialization of the already-bound steps. Keep
     * their own subtype/Init/pool behavior, including further effects.
     * This is not a passive inventory or a fresh AttackID resolution. */
    bool (*init_original_bound_projectile_steps)(void *, uint64_t attack);
} MarvelAttackInitPoolOps;

/* Scoped ordinary AttackStats.Init pool/step operations only. Caller
 * supplies the actual retained attack and real original pool owners; no
 * allocation, checkout or guessed key/capacity here. Do not use the
 * native animation preload as an effect receipt. Failure can follow
 * earlier accepted pool effects and does not permit replay/fallback. */
static inline MarvelAttackInitPoolResult marvel_attack_init_pools(
    const MarvelAttackInitPoolOps *ops, uint64_t attack)
{
    if (!ops || !attack || !ops->ensure_original_slow_pool ||
        !ops->ensure_original_cosmic_hold_pool || !ops->init_original_bound_projectile_steps)
        return MARVEL_ATTACK_INIT_POOL_UNAVAILABLE;
    if (!ops->ensure_original_slow_pool(ops->ctx,attack) ||
        !ops->ensure_original_cosmic_hold_pool(ops->ctx,attack) ||
        !ops->init_original_bound_projectile_steps(ops->ctx,attack))
        return MARVEL_ATTACK_INIT_POOL_INCOMPLETE;
    return MARVEL_ATTACK_INIT_POOL_COMPLETE;
}

#endif
