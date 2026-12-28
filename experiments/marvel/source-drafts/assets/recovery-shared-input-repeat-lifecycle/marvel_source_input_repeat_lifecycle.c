#include "marvel_source_input_repeat_lifecycle.h"

static bool read_action(const MarvelSourceInputScalarOps *scalar,
                        const MarvelSourceScalarId *id,
                        const MarvelSourceScalarAction **action)
{
    *action = 0;
    return scalar->read_id_action && scalar->read_id_action(scalar->ctx, id, action);
}
static bool read_map(const MarvelSourceInputScalarOps *scalar,
                     const MarvelSourceScalarId *id,
                     MarvelSourceScalarRepeatMap **map)
{
    *map = 0;
    return scalar->read_repeat_map && scalar->read_repeat_map(scalar->ctx, id, map);
}

/* InputAction.Tick #11784: original deltaTime unused; only actual true
 * WasJustReset reaches the actual backing property setter (#11770). */
bool marvel_source_scalar_action_tick_base(const MarvelSourceInputRepeatLifecycleOps *ops,
                                           const MarvelSourceScalarAction *action,
                                           float delta_time)
{
    bool reset;
    (void)delta_time;
    if (!ops || !ops->scalar || !action || !ops->scalar->get_was_just_reset ||
        !ops->scalar->get_was_just_reset(ops->scalar->ctx, action, &reset))
        return false;
    return !reset || (ops->set_was_just_reset &&
                      ops->set_was_just_reset(ops->scalar->ctx, action, false));
}

static bool action_tick(const MarvelSourceInputRepeatLifecycleOps *ops,
                        const MarvelSourceScalarAction *action, float delta_time)
{
    MarvelSourceScalarActionTickBody body;
    if (!ops->resolve_action_tick_body ||
        !ops->resolve_action_tick_body(ops->scalar->ctx, action, &body) ||
        body != MARVEL_SOURCE_SCALAR_ACTION_TICK_BASE)
        return false;
    return marvel_source_scalar_action_tick_base(ops, action, delta_time);
}

/* Base ID IsTriggered #11838: actual validity first then reread _action for
 * #11787 wrapper -> actual virtual #11786(type,-1). Original null validity
 * false is distinct from a null receiver reached by callvirt. */
bool marvel_source_scalar_id_base_is_triggered(const MarvelSourceInputRepeatLifecycleOps *ops,
                                               const MarvelSourceScalarId *id, int32_t type,
                                               bool *triggered)
{
    const MarvelSourceScalarAction *action;
    bool result;
    if (!ops || !ops->scalar || !id || !triggered || !read_action(ops->scalar, id, &action))
        return false;
    if (!action) {
        *triggered = false;
        return true;
    }
    if (!read_action(ops->scalar, id, &action) || !action || !ops->action_is_triggered ||
        !ops->action_is_triggered(ops->scalar->ctx, action, type, -1, &result))
        return false;
    *triggered = result;
    return true;
}

/* #11594 override: type13 only actual Action-if-present reset test, then
 * same actual ID _currentPressed; genuine null Action skips reset. Other
 * types directly invoke original base. No negated release or prior edge. */
bool marvel_source_scalar_id_standard_is_triggered(const MarvelSourceInputRepeatLifecycleOps *ops,
                                                   const MarvelSourceScalarId *id, int32_t type,
                                                   bool *triggered)
{
    const MarvelSourceScalarAction *action;
    bool result, reset;
    if (!ops || !ops->scalar || !id || !triggered)
        return false;
    if (type != MARVEL_SOURCE_SCALAR_CUSTOM_PLATFORM)
        return marvel_source_scalar_id_base_is_triggered(ops, id, type, triggered);
    if (!read_action(ops->scalar, id, &action))
        return false;
    if (action) {
        if (!read_action(ops->scalar, id, &action) || !action || !ops->scalar->get_was_just_reset ||
            !ops->scalar->get_was_just_reset(ops->scalar->ctx, action, &reset))
            return false;
        if (reset) {
            *triggered = false;
            return true;
        }
    }
    if (!ops->scalar->read_id_current_pressed ||
        !ops->scalar->read_id_current_pressed(ops->scalar->ctx, id, &result))
        return false;
    *triggered = result;
    return true;
}

bool marvel_source_scalar_id_virtual_is_triggered(const MarvelSourceInputRepeatLifecycleOps *ops,
                                                  const MarvelSourceScalarId *id, int32_t type,
                                                  bool *triggered)
{
    MarvelSourceScalarIdBody body;
    if (!ops || !ops->scalar || !id || !triggered || !ops->resolve_id_trigger_body ||
        !ops->resolve_id_trigger_body(ops->scalar->ctx, id, &body))
        return false;
    switch (body) {
    case MARVEL_SOURCE_SCALAR_ID_BASE:
        return marvel_source_scalar_id_base_is_triggered(ops, id, type, triggered);
    case MARVEL_SOURCE_SCALAR_ID_STANDARD:
        return marvel_source_scalar_id_standard_is_triggered(ops, id, type, triggered);
    default:
        return false;
    }
}

/* #11833: clear the actual ID's retained repeat map, no Action/type test,
 * no extra action Reset, no invented map or default timer. */
bool marvel_source_scalar_id_base_reset(const MarvelSourceInputRepeatLifecycleOps *ops,
                                        const MarvelSourceScalarId *id)
{
    MarvelSourceScalarRepeatMap *map;
    return ops && ops->scalar && id && read_map(ops->scalar, id, &map) && map &&
           ops->repeat_clear && ops->repeat_clear(ops->scalar->ctx, map);
}

/* #11834: skip Network8 before Action, reread actual Action for virtual
 * Tick(deltaTime), then exact repeat map/key/nullable eligibility. Only
 * nonnull item reaches actual virtual ID IsTriggered. True rereads/captures
 * actual map and item, lifted subtraction; false writes null without item
 * reread. Same captured original map/key used for each reached set_Item.
 * Original UInt64 handle is not read in this base body. */
bool marvel_source_scalar_id_base_tick(const MarvelSourceInputRepeatLifecycleOps *ops,
                                       const MarvelSourceScalarId *id, int32_t type,
                                       uint64_t handle, float delta_time)
{
    const MarvelSourceInputScalarOps *scalar;
    const MarvelSourceScalarAction *action;
    MarvelSourceScalarRepeatMap *map;
    MarvelSourceScalarNullableFloat item, next = {false, 0.0f};
    bool contains, triggered;
    (void)handle;
    if (!ops || !ops->scalar || !id)
        return false;
    scalar = ops->scalar;
    if (type == MARVEL_SOURCE_SCALAR_NETWORK)
        return true;
    if (!read_action(scalar, id, &action))
        return false;
    if (!action)
        return true;
    if (!read_action(scalar, id, &action) || !action || !action_tick(ops, action, delta_time))
        return false;
    if (!read_map(scalar, id, &map) || !map || !scalar->repeat_contains ||
        !scalar->repeat_contains(scalar->ctx, map, type, &contains))
        return false;
    if (!contains)
        return true;
    if (!read_map(scalar, id, &map) || !map || !scalar->repeat_get ||
        !scalar->repeat_get(scalar->ctx, map, type, &item))
        return false;
    if (!item.has_value)
        return true;
    if (!marvel_source_scalar_id_virtual_is_triggered(ops, id, type, &triggered))
        return false;
    if (!read_map(scalar, id, &map) || !map)
        return false;
    if (triggered) {
        if (!scalar->repeat_get || !scalar->repeat_get(scalar->ctx, map, type, &item))
            return false;
        if (item.has_value) {
            next.has_value = true;
            next.value = item.value - delta_time;
        }
    }
    return scalar->repeat_set && scalar->repeat_set(scalar->ctx, map, type, next);
}
