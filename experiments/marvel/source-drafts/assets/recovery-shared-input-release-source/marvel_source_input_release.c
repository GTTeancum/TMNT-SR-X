#include "marvel_source_input_release.h"

/* InputAction.IsReleased (#11789). Caller for the direct body must have
 * qualified this actual original inherited method. */
bool marvel_source_input_action_is_released(const MarvelSourceInputReleaseOps *ops,
                                            const MarvelSourceReleaseAction *action,
                                            int32_t type,
                                            bool *released)
{
    bool reset, triggered;
    if (!ops || !action || !released || !ops->get_was_just_reset ||
        !ops->get_was_just_reset(ops->ctx, action, &reset))
        return false;
    if (reset || type == MARVEL_SOURCE_RELEASE_NETWORK ||
        type == MARVEL_SOURCE_RELEASE_DEBUG) {
        *released = false;
        return true;
    }
    /* #11787 dispatches the actual virtual #11786 overload with -1. */
    if (!ops->action_is_triggered ||
        !ops->action_is_triggered(ops->ctx, action, type, -1, &triggered))
        return false;
    *released = !triggered;
    return true;
}

/* InputActionIDBase.IsReleased (#11840). get_IsValid (#11829) reads _action;
 * the reached callvirt separately reads that same receiver's current field.
 * Do not replace either with a fabricated action or cached controller hit. */
bool marvel_source_input_action_id_base_is_released(const MarvelSourceInputReleaseOps *ops,
                                                    const MarvelSourceReleaseActionId *id,
                                                    int32_t type,
                                                    bool *released)
{
    const MarvelSourceReleaseAction *action = 0;
    MarvelSourceReleaseActionBody body;
    if (!ops || !id || !released || !ops->read_id_action_ref ||
        !ops->read_id_action_ref(ops->ctx, id, &action))
        return false;
    if (!action) {
        *released = false;
        return true;
    }
    action = 0;
    if (!ops->read_id_action_ref(ops->ctx, id, &action) || !action ||
        !ops->resolve_action_body ||
        !ops->resolve_action_body(ops->ctx, action, &body) ||
        body != MARVEL_SOURCE_RELEASE_ACTION_BASE)
        return false;
    return marvel_source_input_action_is_released(ops, action, type, released);
}

/* InputActionID.IsReleased (#11593). Non-CustomPlatformControllers calls
 * base directly. For the special type, a genuine null Action is permitted by
 * the original branch; it consults actual _currentPressed, not base validity.
 * A nonnull Action is read again for the reset getter. */
bool marvel_source_input_action_id_is_released(const MarvelSourceInputReleaseOps *ops,
                                               const MarvelSourceReleaseActionId *id,
                                               int32_t type,
                                               bool *released)
{
    const MarvelSourceReleaseAction *action = 0;
    bool reset, pressed;
    if (!ops || !id || !released)
        return false;
    if (type != MARVEL_SOURCE_RELEASE_CUSTOM_PLATFORM)
        return marvel_source_input_action_id_base_is_released(ops, id, type, released);
    if (!ops->read_id_action_ref ||
        !ops->read_id_action_ref(ops->ctx, id, &action))
        return false;
    if (action) {
        action = 0;
        if (!ops->read_id_action_ref(ops->ctx, id, &action) || !action ||
            !ops->get_was_just_reset ||
            !ops->get_was_just_reset(ops->ctx, action, &reset))
            return false;
        if (reset) {
            *released = false;
            return true;
        }
    }
    if (!ops->read_id_current_pressed ||
        !ops->read_id_current_pressed(ops->ctx, id, &pressed))
        return false;
    *released = !pressed;
    return true;
}

/* BaseController.IsReleased (#19890): actual current virtual GetControllerType
 * followed by this actual ActionID's virtual IsReleased body. */
bool marvel_source_controller_is_released(const MarvelSourceInputReleaseOps *ops,
                                          const MarvelSourceReleaseController *controller,
                                          const MarvelSourceReleaseActionId *id,
                                          bool *released)
{
    int32_t type;
    MarvelSourceReleaseIdBody body;
    if (!ops || !controller || !id || !released ||
        !ops->get_controller_type ||
        !ops->get_controller_type(ops->ctx, controller, &type) ||
        !ops->resolve_id_body ||
        !ops->resolve_id_body(ops->ctx, id, &body))
        return false;
    switch (body) {
    case MARVEL_SOURCE_RELEASE_ID_BASE:
        return marvel_source_input_action_id_base_is_released(ops, id, type, released);
    case MARVEL_SOURCE_RELEASE_ID_INPUT_ACTION:
        return marvel_source_input_action_id_is_released(ops, id, type, released);
    default:
        return false;
    }
}
