#include "marvel_source_input_scalar.h"

static bool read_action(const MarvelSourceInputScalarOps *ops, const MarvelSourceScalarId *id,
                        const MarvelSourceScalarAction **action)
{
    *action = 0;
    return ops->read_id_action && ops->read_id_action(ops->ctx, id, action);
}
static bool read_map(const MarvelSourceInputScalarOps *ops, const MarvelSourceScalarId *id,
                     MarvelSourceScalarRepeatMap **map)
{
    *map = 0;
    return ops->read_repeat_map && ops->read_repeat_map(ops->ctx, id, map);
}

/* Common original nullable repeat-window prefix of #11837 and #11839.
 * Three actual field reads: ContainsKey, first Item.HasValue, and separately
 * reread Item.HasValue && GetValueOrDefault <= 0 (unordered false). */
static bool repeat_window(const MarvelSourceInputScalarOps *ops, const MarvelSourceScalarId *id,
                          int32_t type, bool *eligible)
{
    MarvelSourceScalarRepeatMap *map;
    MarvelSourceScalarNullableFloat item;
    bool contains;
    if (!read_map(ops, id, &map) || !map || !ops->repeat_contains ||
        !ops->repeat_contains(ops->ctx, map, type, &contains))
        return false;
    if (!contains) {
        *eligible = false;
        return true;
    }
    if (!read_map(ops, id, &map) || !map || !ops->repeat_get ||
        !ops->repeat_get(ops->ctx, map, type, &item))
        return false;
    if (!item.has_value) {
        *eligible = false;
        return true;
    }
    if (!read_map(ops, id, &map) || !map || !ops->repeat_get(ops->ctx, map, type, &item))
        return false;
    *eligible = item.has_value && item.value <= 0.0f;
    return true;
}

/* The reached increment path captures the actual fourth map ref, then its
 * item, then the actual action cast/get_RepeatDelay, then stores to the SAME
 * captured map and key, preserving lifted nullable addition. RepeatDelay is
 * still read when that third Item read has no value. */
static bool increment_repeat(const MarvelSourceInputScalarOps *ops, const MarvelSourceScalarId *id,
                             int32_t type)
{
    MarvelSourceScalarRepeatMap *map;
    MarvelSourceScalarNullableFloat item, next = {false, 0.0f};
    const MarvelSourceScalarAction *action;
    float delay;
    if (!read_map(ops, id, &map) || !map || !ops->repeat_get ||
        !ops->repeat_get(ops->ctx, map, type, &item) ||
        !read_action(ops, id, &action) || !action || !ops->get_held_repeat_delay ||
        !ops->get_held_repeat_delay(ops->ctx, action, &delay))
        return false;
    if (item.has_value) {
        next.has_value = true;
        next.value = item.value + delay;
    }
    return ops->repeat_set && ops->repeat_set(ops->ctx, map, type, next);
}

/* #11839's original successful action edge on a HeldInputAction: source
 * evaluates map/ref/actual cast/InitialDelay before the set_Item callvirt.
 * No ContainsKey prerequisite. A null map only fails that reached set call. */
static bool initialize_repeat(const MarvelSourceInputScalarOps *ops, const MarvelSourceScalarId *id,
                              int32_t type)
{
    MarvelSourceScalarRepeatMap *map;
    const MarvelSourceScalarAction *action;
    MarvelSourceScalarNullableFloat next;
    if (!read_map(ops, id, &map) || !read_action(ops, id, &action) || !action ||
        !ops->get_held_initial_delay ||
        !ops->get_held_initial_delay(ops->ctx, action, &next.value))
        return false;
    next.has_value = true;
    return map && ops->repeat_set && ops->repeat_set(ops->ctx, map, type, next);
}

static bool read_is_held(const MarvelSourceInputScalarOps *ops, const MarvelSourceScalarId *id,
                         bool *held)
{
    const MarvelSourceScalarAction *action;
    if (!read_action(ops, id, &action))
        return false;
    if (!action) { /* original isinst on null */
        *held = false;
        return true;
    }
    return ops->action_is_held_class && ops->action_is_held_class(ops->ctx, action, held);
}

/* Actual #11839. On source fresh edge, optional held class initial delay.
 * Otherwise repeat eligible produces true even for a non-Held class (only
 * the mutation is conditional on isinst). No input query or edge is inferred. */
bool marvel_source_scalar_id_base_is_just_triggered(const MarvelSourceInputScalarOps *ops,
                                                    const MarvelSourceScalarId *id,
                                                    int32_t type, bool *triggered)
{
    const MarvelSourceScalarAction *action;
    bool is_just, held, eligible;
    if (!ops || !id || !triggered || !read_action(ops, id, &action))
        return false;
    if (!action) {
        *triggered = false;
        return true;
    }
    if (!read_action(ops, id, &action) || !action || !ops->action_is_just_triggered ||
        !ops->action_is_just_triggered(ops->ctx, action, type, &is_just))
        return false;
    if (is_just) {
        if (!read_is_held(ops, id, &held) || (held && !initialize_repeat(ops, id, type)))
            return false;
        *triggered = true;
        return true;
    }
    if (!repeat_window(ops, id, type, &eligible))
        return false;
    if (!eligible) {
        *triggered = false;
        return true;
    }
    if (!read_is_held(ops, id, &held) || (held && !increment_repeat(ops, id, type)))
        return false;
    *triggered = true;
    return true;
}

/* #11591. For type13 actual Action-if-present reset short circuit, followed
 * by actual currentPressed and only if true actual previousPressed. This
 * genuine null-action branch is not the base validity check. Other types
 * directly invoke #11839. */
bool marvel_source_scalar_id_standard_is_just_triggered(const MarvelSourceInputScalarOps *ops,
                                                        const MarvelSourceScalarId *id,
                                                        int32_t type, bool *triggered)
{
    const MarvelSourceScalarAction *action;
    bool reset, current, previous;
    if (!ops || !id || !triggered)
        return false;
    if (type != MARVEL_SOURCE_SCALAR_CUSTOM_PLATFORM)
        return marvel_source_scalar_id_base_is_just_triggered(ops, id, type, triggered);
    if (!read_action(ops, id, &action))
        return false;
    if (action) {
        if (!read_action(ops, id, &action) || !action || !ops->get_was_just_reset ||
            !ops->get_was_just_reset(ops->ctx, action, &reset))
            return false;
        if (reset) {
            *triggered = false;
            return true;
        }
    }
    if (!ops->read_id_current_pressed || !ops->read_id_current_pressed(ops->ctx, id, &current))
        return false;
    if (!current) {
        *triggered = false;
        return true;
    }
    if (!ops->read_id_previous_pressed || !ops->read_id_previous_pressed(ops->ctx, id, &previous))
        return false;
    *triggered = !previous;
    return true;
}

bool marvel_source_scalar_id_virtual_is_just_triggered(const MarvelSourceInputScalarOps *ops,
                                                       const MarvelSourceScalarId *id,
                                                       int32_t type, bool *triggered)
{
    MarvelSourceScalarIdBody body;
    if (!ops || !id || !triggered || !ops->resolve_id_just_body ||
        !ops->resolve_id_just_body(ops->ctx, id, &body))
        return false;
    switch (body) {
    case MARVEL_SOURCE_SCALAR_ID_BASE:
        return marvel_source_scalar_id_base_is_just_triggered(ops, id, type, triggered);
    case MARVEL_SOURCE_SCALAR_ID_STANDARD:
        return marvel_source_scalar_id_standard_is_just_triggered(ops, id, type, triggered);
    default:
        return false;
    }
}

/* Source #11837. Only valid actual source ID may read timer/underlying value.
 * On repeat success the HeldInputAction cast is unconditional here (unlike
 * #11839), then original value query with justPressed=false. Fallback just
 * query's result is discarded, but all actual source side effects remain. */
bool marvel_source_scalar_id_base_get_value(const MarvelSourceInputScalarOps *ops,
                                            const MarvelSourceScalarId *id,
                                            int32_t type, bool just_pressed, bool smooth,
                                            float *value)
{
    const MarvelSourceScalarAction *action;
    bool eligible, ignored;
    float result;
    if (!ops || !id || !value || !read_action(ops, id, &action))
        return false;
    if (!action) {
        *value = 0.0f;
        return true;
    }
    if (just_pressed) {
        if (!repeat_window(ops, id, type, &eligible))
            return false;
        if (eligible) {
            if (!increment_repeat(ops, id, type))
                return false;
            just_pressed = false;
        } else if (!marvel_source_scalar_id_virtual_is_just_triggered(ops, id, type, &ignored)) {
            return false;
        }
    }
    if (!read_action(ops, id, &action) || !action || !ops->action_get_value ||
        !ops->action_get_value(ops->ctx, action, type, just_pressed, smooth, &result))
        return false;
    *value = result;
    return true;
}

/* Both known virtual GetValue bodies: #11837 or #11589 (direct base call,
 * no special type13 branch). Unsupported actual overrides fail closed. */
bool marvel_source_scalar_id_virtual_get_value(const MarvelSourceInputScalarOps *ops,
                                               const MarvelSourceScalarId *id,
                                               int32_t type, bool just_pressed, bool smooth,
                                               float *value)
{
    MarvelSourceScalarIdBody body;
    if (!ops || !id || !value || !ops->resolve_id_value_body ||
        !ops->resolve_id_value_body(ops->ctx, id, &body))
        return false;
    if (body != MARVEL_SOURCE_SCALAR_ID_BASE && body != MARVEL_SOURCE_SCALAR_ID_STANDARD)
        return false;
    return marvel_source_scalar_id_base_get_value(ops, id, type, just_pressed, smooth, value);
}

/* #19891, actual current controller type then actual virtual ID GetValue. */
bool marvel_source_scalar_controller_get_value(const MarvelSourceInputScalarOps *ops,
                                               const MarvelSourceScalarController *controller,
                                               const MarvelSourceScalarId *id,
                                               bool just_pressed, bool smooth, float *value)
{
    int32_t type;
    if (!ops || !controller || !id || !value || !ops->get_controller_type ||
        !ops->get_controller_type(ops->ctx, controller, &type))
        return false;
    return marvel_source_scalar_id_virtual_get_value(ops, id, type, just_pressed, smooth, value);
}
