#include "marvel_input_action_release.h"

bool marvel_input_action_released(const MarvelInputReleaseOps *ops, MarvelInputActionObject action,
                                  int32_t input_kind, bool *out)
{
    if (!out)
        return false;
    if (!action.value) {
        *out=false;
        return true;
    }

    bool reset;
    if (!ops || !ops->read_just_reset || !ops->read_just_reset(ops->ctx, action, &reset))
        return false;
    /* The original method suppresses these two input kinds after checking
       action reset; neither is a genuine observed release. */
    if (reset || input_kind==8 || input_kind==9) {
        *out=false;
        return true;
    }

    bool triggered;
    if (!ops->read_triggered || !ops->read_triggered(ops->ctx, action, input_kind, &triggered))
        return false;
    *out=!triggered;
    return true;
}
