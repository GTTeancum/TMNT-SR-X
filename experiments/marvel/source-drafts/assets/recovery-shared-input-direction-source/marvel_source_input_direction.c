#include "marvel_source_input_direction.h"
#include <math.h>

static const MarvelSourceDirectionVector zero_direction = {0.0f, 0.0f};

/* Original InputDirectionAction.IsSmooth (#11820): network/debug map to
 * Controller1 for this lookup only. Up is read twice on nonnull branch.
 * Actual enumerator is disposed on both source early return and exhaustion,
 * and on operational failure after a successful begin (source finally). */
bool marvel_source_direction_action_is_smooth(const MarvelSourceInputDirectionOps *ops,
                                              const MarvelSourceDirectionAction *action,
                                              int32_t type, bool *smooth)
{
    const MarvelSourceDirectionScalarId *up = 0;
    const MarvelSourceDirectionScalarAction *up_action = 0;
    const MarvelSourceDirectionInputs *inputs = 0;
    MarvelSourceDirectionEnumerator *enumerator = 0;
    bool result = false, completed = false;
    if (!ops || !action || !smooth || !ops->get_axis_id)
        return false;
    if (type == MARVEL_SOURCE_DIRECTION_NETWORK || type == MARVEL_SOURCE_DIRECTION_DEBUG)
        type = MARVEL_SOURCE_DIRECTION_CONTROLLER_1;
    if (!ops->get_axis_id(ops->ctx, action, MARVEL_SOURCE_DIRECTION_UP, &up))
        return false;
    if (!up) {
        *smooth = false;
        return true;
    }
    up = 0;
    if (!ops->get_axis_id(ops->ctx, action, MARVEL_SOURCE_DIRECTION_UP, &up) || !up ||
        !ops->read_scalar_action || !ops->read_scalar_action(ops->ctx, up, &up_action) || !up_action ||
        !ops->get_inputs || !ops->get_inputs(ops->ctx, up_action, type, &inputs) || !inputs ||
        !ops->begin_inputs || !ops->dispose_inputs ||
        !ops->begin_inputs(ops->ctx, inputs, &enumerator) || !enumerator)
        return false;
    for (;;) {
        bool next, input_smooth;
        const MarvelSourceDirectionInputData *input = 0;
        if (!ops->move_next_input || !ops->move_next_input(ops->ctx, enumerator, &next))
            break;
        if (!next) {
            completed = true;
            break;
        }
        if (!ops->get_current_input || !ops->get_current_input(ops->ctx, enumerator, &input) || !input ||
            !ops->get_input_smooth || !ops->get_input_smooth(ops->ctx, input, &input_smooth))
            break;
        if (input_smooth) {
            result = true;
            completed = true;
            break;
        }
    }
    if (!ops->dispose_inputs(ops->ctx, enumerator) || !completed)
        return false;
    *smooth = result;
    return true;
}

static bool get_axis_value(const MarvelSourceInputDirectionOps *ops,
                           const MarvelSourceDirectionAction *action,
                           MarvelSourceDirectionAxis axis, int32_t type,
                           bool just_pressed, bool smooth, float *value)
{
    const MarvelSourceDirectionScalarId *id = 0;
    return ops->get_axis_id && ops->get_axis_id(ops->ctx, action, axis, &id) && id &&
           ops->get_scalar_value && ops->get_scalar_value(ops->ctx, id, type, just_pressed, smooth, value);
}

/* Source Math.Abs(Single) -> convert double -> Math.Ceiling(Double) ->
 * convert Single -> Math.Sign(Single) -> convert Single -> multiply.
 * Original Sign(NaN) throws; do not turn unavailable/exception into zero.
 * Infinite source values otherwise follow original arithmetic. */
static bool digital_component(float value, float *out)
{
    const float magnitude = (float)ceil((double)fabsf(value));
    int sign;
    if (isnan(value))
        return false;
    sign = value > 0.0f ? 1 : value < 0.0f ? -1 : 0;
    *out = magnitude * (float)sign;
    return true;
}

/* InputDirectionAction.GetDirection (#11822): each actual scalar ID getter
 * immediately followed by actual GetValue. The authored action type is read
 * only after both differences, and only Digital (source enum0) rounds. */
bool marvel_source_direction_action_get(const MarvelSourceInputDirectionOps *ops,
                                       const MarvelSourceDirectionAction *action,
                                       int32_t type, bool just_pressed, bool smooth,
                                       MarvelSourceDirectionVector *direction)
{
    float right, left, up, down;
    int32_t action_type;
    MarvelSourceDirectionVector result;
    if (!ops || !action || !direction ||
        !get_axis_value(ops, action, MARVEL_SOURCE_DIRECTION_RIGHT, type, just_pressed, smooth, &right) ||
        !get_axis_value(ops, action, MARVEL_SOURCE_DIRECTION_LEFT, type, just_pressed, smooth, &left))
        return false;
    result.x = right - left;
    if (!get_axis_value(ops, action, MARVEL_SOURCE_DIRECTION_UP, type, just_pressed, smooth, &up) ||
        !get_axis_value(ops, action, MARVEL_SOURCE_DIRECTION_DOWN, type, just_pressed, smooth, &down))
        return false;
    result.y = up - down;
    if (!ops->get_action_type || !ops->get_action_type(ops->ctx, action, &action_type))
        return false;
    if (action_type == MARVEL_SOURCE_DIRECTION_DIGITAL &&
        (!digital_component(result.x, &result.x) || !digital_component(result.y, &result.y)))
        return false;
    *direction = result;
    return true;
}

/* #11848 checks actual ID _action validity and separately rereads same field
 * for the nonvirtual action GetDirection body (callvirt null check). */
bool marvel_source_direction_id_base_get(const MarvelSourceInputDirectionOps *ops,
                                        const MarvelSourceDirectionId *id, int32_t type,
                                        bool just_pressed, bool smooth,
                                        MarvelSourceDirectionVector *direction)
{
    const MarvelSourceDirectionAction *action = 0;
    if (!ops || !id || !direction || !ops->read_direction_action ||
        !ops->read_direction_action(ops->ctx, id, &action))
        return false;
    if (!action) {
        *direction = zero_direction;
        return true;
    }
    action = 0;
    if (!ops->read_direction_action(ops->ctx, id, &action) || !action)
        return false;
    return marvel_source_direction_action_get(ops, action, type, just_pressed, smooth, direction);
}

/* #11599 override: only actual type13 has a retained current/previous vector;
 * justPressed tests previous.LengthSquared()==0, otherwise no previous read.
 * Original non-type13 directly invokes base body. */
bool marvel_source_direction_id_get(const MarvelSourceInputDirectionOps *ops,
                                   const MarvelSourceDirectionId *id, int32_t type,
                                   bool just_pressed, bool smooth,
                                   MarvelSourceDirectionVector *direction)
{
    MarvelSourceDirectionVector current;
    if (!ops || !id || !direction)
        return false;
    if (type != MARVEL_SOURCE_DIRECTION_CUSTOM_PLATFORM)
        return marvel_source_direction_id_base_get(ops, id, type, just_pressed, smooth, direction);
    if (just_pressed) {
        float length_squared;
        if (!ops->get_previous_length_squared ||
            !ops->get_previous_length_squared(ops->ctx, id, &length_squared))
            return false;
        if (length_squared != 0.0f) {
            *direction = zero_direction;
            return true;
        }
    }
    if (!ops->read_current_direction || !ops->read_current_direction(ops->ctx, id, &current))
        return false;
    *direction = current;
    return true;
}

/* #19876: actual validity first, first controller type for eventual virtual
 * direction call, actual Action reference, second controller type for smooth
 * lookup, then actual source IsSmooth, then virtual ID GetDirection. The
 * shouldGetMouseDelta argument is not read by this original method. */
bool marvel_source_controller_get_direction(const MarvelSourceInputDirectionOps *ops,
                                            const MarvelSourceDirectionController *controller,
                                            const MarvelSourceDirectionId *id,
                                            bool just_pressed, bool should_get_mouse_delta,
                                            MarvelSourceDirectionVector *direction)
{
    const MarvelSourceDirectionAction *action = 0;
    int32_t direction_type, smooth_type;
    bool smooth;
    MarvelSourceDirectionIdBody body;
    (void)should_get_mouse_delta;
    if (!ops || !controller || !id || !direction || !ops->read_direction_action ||
        !ops->read_direction_action(ops->ctx, id, &action))
        return false;
    if (!action) {
        *direction = zero_direction;
        return true;
    }
    action = 0;
    if (!ops->get_controller_type || !ops->get_controller_type(ops->ctx, controller, &direction_type) ||
        !ops->read_direction_action(ops->ctx, id, &action) ||
        !ops->get_controller_type(ops->ctx, controller, &smooth_type) || !action ||
        !marvel_source_direction_action_is_smooth(ops, action, smooth_type, &smooth) ||
        !ops->resolve_id_body || !ops->resolve_id_body(ops->ctx, id, &body))
        return false;
    switch (body) {
    case MARVEL_SOURCE_DIRECTION_ID_BASE:
        return marvel_source_direction_id_base_get(ops, id, direction_type, just_pressed, smooth, direction);
    case MARVEL_SOURCE_DIRECTION_ID_STANDARD:
        return marvel_source_direction_id_get(ops, id, direction_type, just_pressed, smooth, direction);
    default:
        return false;
    }
}
