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
