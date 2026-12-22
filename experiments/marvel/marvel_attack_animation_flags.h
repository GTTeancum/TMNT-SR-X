#ifndef MARVEL_ATTACK_ANIMATION_FLAGS_H
#define MARVEL_ATTACK_ANIMATION_FLAGS_H

#include <stdbool.h>
#include <stdint.h>

/* The verified #5459/#5460 authored flag calculation only. Obtain both
 * inputs from the actual attack's own fields at their source phase:
 * started_airborne is the latched attack-start value, not current
 * grounding, and alternate_counter is the original signed counter.
 * The source movement observation remains owner's work, but both
 * movement flag outcomes are zero in the ordinary owned implementation.
 * This function neither reevaluates that observation nor updates the
 * counter, selects an animation, or switches actors. */
static inline unsigned marvel_attack_animation_flags(
    bool started_airborne, int32_t alternate_counter)
{
    return (started_airborne ? 1u : 0u) |
           (alternate_counter % INT32_C(2) == 0 ? 2u : 0u);
}

#endif
