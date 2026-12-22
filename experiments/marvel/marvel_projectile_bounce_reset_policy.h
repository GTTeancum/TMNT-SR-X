#ifndef MARVEL_PROJECTILE_BOUNCE_RESET_POLICY_H
#define MARVEL_PROJECTILE_BOUNCE_RESET_POLICY_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_PROJECTILE_BOUNCE_RESET_UNAVAILABLE,
    MARVEL_PROJECTILE_BOUNCE_RESET_INCOMPLETE,
    MARVEL_PROJECTILE_BOUNCE_RESET_COMPLETE
} MarvelProjectileBounceResetResult;

typedef struct {
    void *ctx;
    /* One actual Range.GetRandomInt visit using the source's live
     * authored BounceCount Range and original shared RNG. */
    bool (*draw_original_reset_bounce_count)(void *, uint64_t projectile, int32_t *);
    /* The actual resulting runtime counter, not the authored Range. */
    bool (*store_original_reset_bounce_count)(void *, uint64_t projectile, int32_t);
} MarvelProjectileBounceCountOps;

/* Original count draw/store portion of base Projectile.Reset. Do not
 * gate on later damage creation/editor/minimum or choose a fixed value.
 * Keep other Reset operations at their original positions. */
static inline MarvelProjectileBounceResetResult marvel_projectile_reset_bounce_count(
    const MarvelProjectileBounceCountOps *ops, uint64_t projectile)
{
    if (!ops || !projectile || !ops->draw_original_reset_bounce_count ||
        !ops->store_original_reset_bounce_count)
        return MARVEL_PROJECTILE_BOUNCE_RESET_UNAVAILABLE;
    int32_t count;
    if (!ops->draw_original_reset_bounce_count(ops->ctx,projectile,&count) ||
        !ops->store_original_reset_bounce_count(ops->ctx,projectile,count))
        return MARVEL_PROJECTILE_BOUNCE_RESET_INCOMPLETE;
    return MARVEL_PROJECTILE_BOUNCE_RESET_COMPLETE;
}

typedef struct {
    void *ctx;
    bool (*read_actual_bounce_attack_empty)(void *, uint64_t projectile, bool *);
    /* Real empty-attack DamageInfoEx construction and original binding,
     * using the authored signed sentinel, not a nil/no-damage path. */
    bool (*create_original_empty_bounce_damage)(void *, uint64_t projectile, int32_t attack_id);
    bool (*create_original_selected_bounce_damage)(void *, uint64_t projectile);
} MarvelProjectileBounceDamageOps;

/* Only the actual admitted base Projectile.Reset damage branch:
 * already non-editor with authored BounceCount.Min > 0. No claim of
 * source order between that branch and other Reset operations. Actor
 * and real asset/attack binding stay retained through all operations.
 * Partial attempted source effects are not retryable. */
static inline MarvelProjectileBounceResetResult marvel_projectile_reset_bounce_damage(
    const MarvelProjectileBounceDamageOps *ops, uint64_t projectile)
{
    if (!ops || !projectile || !ops->read_actual_bounce_attack_empty)
        return MARVEL_PROJECTILE_BOUNCE_RESET_UNAVAILABLE;
    bool empty;
    if (!ops->read_actual_bounce_attack_empty(ops->ctx, projectile, &empty))
        return MARVEL_PROJECTILE_BOUNCE_RESET_INCOMPLETE;
    const bool ok = empty ?
        ops->create_original_empty_bounce_damage &&
        ops->create_original_empty_bounce_damage(ops->ctx,projectile,INT32_MIN) :
        ops->create_original_selected_bounce_damage &&
        ops->create_original_selected_bounce_damage(ops->ctx,projectile);
    return ok ? MARVEL_PROJECTILE_BOUNCE_RESET_COMPLETE : MARVEL_PROJECTILE_BOUNCE_RESET_INCOMPLETE;
}

#endif
