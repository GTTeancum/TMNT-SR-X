#ifndef MARVEL_ATTACK_ANIMATION_CHOICE_H
#define MARVEL_ATTACK_ANIMATION_CHOICE_H

#include <stdbool.h>

typedef enum {
    MARVEL_ATTACK_ANIMATION_START,
    MARVEL_ATTACK_ANIMATION_LOOP,
    MARVEL_ATTACK_ANIMATION_RECOVERY
} MarvelAttackAnimationPhase;

typedef enum {
    MARVEL_ATTACK_ANIMATION_UNAVAILABLE,
    MARVEL_ATTACK_ANIMATION_NORMAL,
    MARVEL_ATTACK_ANIMATION_NORMAL_ALT,
    MARVEL_ATTACK_ANIMATION_AERIAL,
    MARVEL_ATTACK_ANIMATION_AERIAL_ALT
} MarvelAttackAnimationChoice;

typedef struct {
    void *ctx;
    /* Each call performs the actual selected group/phase IsEmpty read.
     * True/empty is a genuine source observation, not an unmounted ID. */
    bool (*read_empty)(void *, MarvelAttackAnimationChoice,
                       MarvelAttackAnimationPhase, bool *);
} MarvelAttackAnimationChoiceOps;

/* The verified #5458 group-choice predicates for one phase only.
 * flags come from the actual original attack animation flag read: bit 0
 * aerial, bit 1 alternate, and original moving mask is always zero. Call
 * independently for Loop and for LoopDuration (with LOOP), whose authored
 * group choice is not held across callbacks. This never returns an ID or
 * asserts that the selected group's eventual value is present. */
static inline MarvelAttackAnimationChoice marvel_attack_choose_animation_group(
    const MarvelAttackAnimationChoiceOps *o, unsigned flags, MarvelAttackAnimationPhase phase)
{
    if (phase != MARVEL_ATTACK_ANIMATION_START && phase != MARVEL_ATTACK_ANIMATION_LOOP &&
        phase != MARVEL_ATTACK_ANIMATION_RECOVERY)
        return MARVEL_ATTACK_ANIMATION_UNAVAILABLE;

    const bool alternate = (flags & 2u) != 0;
    bool empty;
    if (flags & 1u) {
        if (!o || !o->read_empty ||
            !o->read_empty(o->ctx, MARVEL_ATTACK_ANIMATION_AERIAL, phase, &empty))
            return MARVEL_ATTACK_ANIMATION_UNAVAILABLE;
        if (!empty) {
            if (!alternate)
                return MARVEL_ATTACK_ANIMATION_AERIAL;
            if (!o->read_empty(o->ctx, MARVEL_ATTACK_ANIMATION_AERIAL_ALT, phase, &empty))
                return MARVEL_ATTACK_ANIMATION_UNAVAILABLE;
            return empty ? MARVEL_ATTACK_ANIMATION_AERIAL : MARVEL_ATTACK_ANIMATION_AERIAL_ALT;
        }
    }
    if (!alternate)
        return MARVEL_ATTACK_ANIMATION_NORMAL;
    if (!o || !o->read_empty ||
        !o->read_empty(o->ctx, MARVEL_ATTACK_ANIMATION_NORMAL_ALT, phase, &empty))
        return MARVEL_ATTACK_ANIMATION_UNAVAILABLE;
    return empty ? MARVEL_ATTACK_ANIMATION_NORMAL : MARVEL_ATTACK_ANIMATION_NORMAL_ALT;
}

#endif
