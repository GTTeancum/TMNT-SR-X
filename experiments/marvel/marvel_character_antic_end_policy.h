#ifndef MARVEL_CHARACTER_ANTIC_END_POLICY_H
#define MARVEL_CHARACTER_ANTIC_END_POLICY_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ANTIC_END_UNAVAILABLE,
    MARVEL_ANTIC_END_INCOMPLETE,
    MARVEL_ANTIC_END_COMPLETE
} MarvelAnticEndResult;

typedef struct {
    void *ctx;
    /* Real base #5297 phase; operation is the first effect of #5462. */
    bool (*enter_attack_delivery)(void *, uint64_t actor);
    bool (*read_current_attack_present)(void *, uint64_t actor, bool *);
    /* Run the actual original ground/bypass, displacement emptiness and
     * stationary policy in its native source order; true supplies eligibility.
     * This leaf does not reconstruct their internal getter/reentry order. */
    bool (*read_horizontal_eligibility)(void *, uint64_t actor, bool *);
    /* The real horizontal effect, with original late authored displacement
     * and actual facing. Do not reuse the earlier IsEmpty value as input. */
    bool (*apply_horizontal)(void *, uint64_t actor);
    /* Actual fresh authored delivery flag at this post-horizontal phase,
     * not an earlier snapshot from the CurrentAttack presence check. */
    bool (*read_vertical_delivery_enabled)(void *, uint64_t actor, bool *);
    /* Invoke actual delivery movement (#5453); do not reuse the earlier
     * attack presence test in place of its own CurrentAttack read. */
    bool (*apply_vertical)(void *, uint64_t actor);
} MarvelAnticEndOps;

/* Base Character #5462 after actual virtual selection; not a substitute for
 * subclass effects. Keep one retained actor across all later reads. Each
 * callback uses the actual source operand at its own phase; this helper
 * neither inspects nor caches an AttackStats reference or physics result.
 * INCOMPLETE can follow the first phase write; do not fall back or replay. */
static inline MarvelAnticEndResult marvel_character_antic_end(
    const MarvelAnticEndOps *o, uint64_t actor)
{
    if (!o || !actor || !o->enter_attack_delivery)
        return MARVEL_ANTIC_END_UNAVAILABLE;
    if (!o->enter_attack_delivery(o->ctx, actor))
        return MARVEL_ANTIC_END_INCOMPLETE;
    bool present;
    if (!o->read_current_attack_present || !o->read_current_attack_present(o->ctx, actor, &present))
        return MARVEL_ANTIC_END_INCOMPLETE;
    if (!present)
        return MARVEL_ANTIC_END_COMPLETE;

    bool horizontal;
    if (!o->read_horizontal_eligibility ||
        !o->read_horizontal_eligibility(o->ctx, actor, &horizontal))
        return MARVEL_ANTIC_END_INCOMPLETE;
    if (horizontal && (!o->apply_horizontal || !o->apply_horizontal(o->ctx, actor)))
        return MARVEL_ANTIC_END_INCOMPLETE;

    bool vertical;
    if (!o->read_vertical_delivery_enabled || !o->read_vertical_delivery_enabled(o->ctx, actor, &vertical))
        return MARVEL_ANTIC_END_INCOMPLETE;
    if (vertical && (!o->apply_vertical || !o->apply_vertical(o->ctx, actor)))
        return MARVEL_ANTIC_END_INCOMPLETE;
    return MARVEL_ANTIC_END_COMPLETE;
}

#endif
