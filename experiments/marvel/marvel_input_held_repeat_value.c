#include "marvel_input_held_repeat_value.h"

bool marvel_input_held_repeat_read_just_value(const MarvelInputHeldRepeatValueOps *ops,
    MarvelGameplayActionRef wrapper, int32_t kind, uint64_t handle, float *out)
{
    MarvelHeldRepeatTimer timer;
    if (!ops || !wrapper.value || !out || !ops->read_actual_timer ||
        !ops->read_actual_timer(ops->ctx, wrapper, kind, &timer))
        return false;

    MarvelHeldRepeatValueQuery query;
    if (timer.armed && timer.remaining <= 0.0f) {
        if (!ops->advance_actual_due_once ||
            !ops->advance_actual_due_once(ops->ctx, wrapper, kind))
            return false;
        query=MARVEL_HELD_REPEAT_VALUE_HELD;
    } else {
        if (!ops->visit_actual_wrapper_just ||
            !ops->visit_actual_wrapper_just(ops->ctx, wrapper, kind, handle))
            return false;
        query=MARVEL_HELD_REPEAT_VALUE_JUST;
    }

    float result;
    if (!ops->read_actual_underlying_value ||
        !ops->read_actual_underlying_value(ops->ctx, wrapper, kind, handle, query, &result))
        return false;
    *out=result;
    return true;
}

bool marvel_input_held_repeat_tick_armed(const MarvelInputHeldRepeatArmedTickOps *ops,
    MarvelGameplayActionRef wrapper, int32_t kind, uint64_t handle, float dt)
{
    bool held;
    if (!ops || !wrapper.value || !ops->read_actual_held ||
        !ops->read_actual_held(ops->ctx, wrapper, kind, handle, &held))
        return false;

    if (held)
        return ops->decrement_actual_remainder_once &&
               ops->decrement_actual_remainder_once(ops->ctx, wrapper, kind, dt);
    return ops->clear_actual_kind_timer_to_null &&
           ops->clear_actual_kind_timer_to_null(ops->ctx, wrapper, kind);
}

bool marvel_input_held_repeat_visit_just_arm(const MarvelInputHeldRepeatJustArmOps *ops,
    MarvelGameplayActionRef wrapper, int32_t kind, uint64_t handle)
{
    bool edge;
    if (!ops || !wrapper.value || !ops->read_actual_underlying_just_edge ||
        !ops->read_actual_underlying_just_edge(ops->ctx, wrapper, kind, handle, &edge))
        return false;

    if (!edge)
        return true;
    return ops->arm_actual_initial_delay &&
           ops->arm_actual_initial_delay(ops->ctx, wrapper, kind);
}
