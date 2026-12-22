#ifndef MARVEL_INPUT_ACTION_RESET_EFFECTS_H
#define MARVEL_INPUT_ACTION_RESET_EFFECTS_H

#include "marvel_gameplay_controller_refs.h"
#include "marvel_input_action_catalog.h"

typedef enum {
    MARVEL_INPUT_ACTION_RESET_FLAG_WRITE,
    MARVEL_INPUT_ACTION_TICK_FLAG_WRITE
} MarvelInputActionFlagVisit;

/* Only the source field write of the genuine shared InputAction's
 * Reset or Tick. Borrow that action's actual WasJustReset cell, not
 * a per-wrapper, per-kind, context or device snapshot. This is not
 * the complete method and cannot change any wrapper repeat timer. */
static inline bool marvel_input_action_apply_reset_flag_write(
    MarvelInputActionObject action, bool *actual_was_just_reset, MarvelInputActionFlagVisit visit)
{
    if (!action.value || !actual_was_just_reset)
        return false;

    switch (visit) {
    case MARVEL_INPUT_ACTION_RESET_FLAG_WRITE:
        *actual_was_just_reset=true;
        return true;
    case MARVEL_INPUT_ACTION_TICK_FLAG_WRITE:
        *actual_was_just_reset=false;
        return true;
    default:
        return false;
    }
}

typedef bool (*MarvelInputClearActualRepeatKeys)(void *, MarvelGameplayActionRef);

/* Only the actual ID wrapper Reset's clear operation. Clear the
 * genuine wrapper's entire nullable timer map, not just the current
 * controller kind. No shared-action flag write, relative Reset
 * order, synthetic context/focus reset or new wrapper/map here. */
static inline bool marvel_input_repeat_clear_keys_on_wrapper_reset(
    void *owner, MarvelGameplayActionRef wrapper, MarvelInputClearActualRepeatKeys clear_actual)
{
    return wrapper.value && clear_actual && clear_actual(owner, wrapper);
}

#endif
