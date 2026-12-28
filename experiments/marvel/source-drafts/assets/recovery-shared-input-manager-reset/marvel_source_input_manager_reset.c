#include "marvel_source_input_manager_reset.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputManagerResetOps *ops)
{
    return ops&&ops->owner&&ops->owner->lifecycle?ops->owner->lifecycle->scalar:0;
}

/* #12060 actual current keyboard value load then old-state value store,
 * then current fullscreen bool load then prior bool store. No other source
 * state is reset; no virtual action/keyboard/controller queries. */
bool marvel_source_input_manager_reset(const MarvelSourceInputManagerResetOps *ops,
                                       const MarvelSourceInputManager *manager)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceKeyboardStateValue *captured=0;
    bool fullscreen;
    return s&&manager&&ops->read_keyboard_state&&
        ops->read_keyboard_state(s->ctx,manager,&captured)&&captured&&
        ops->write_keyboard_old_state&&
        ops->write_keyboard_old_state(s->ctx,manager,captured)&&
        ops->read_fullscreen_pressed&&
        ops->read_fullscreen_pressed(s->ctx,manager,&fullscreen)&&
        ops->write_fullscreen_was_pressed&&
        ops->write_fullscreen_was_pressed(s->ctx,manager,fullscreen);
}

/* #12071 retained logical state only. Current false returns false before
 * previous-state read; no polling, held negation, or fullscreen event. */
bool marvel_source_input_manager_fullscreen_just_pressed(const MarvelSourceInputManagerResetOps *ops,
                                                         const MarvelSourceInputManager *manager,bool *out)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    bool current,previous;
    if(!s||!manager||!out||!ops->read_fullscreen_pressed||
        !ops->read_fullscreen_pressed(s->ctx,manager,&current))return false;
    if(!current){*out=false;return true;}
    if(!ops->read_fullscreen_was_pressed||
        !ops->read_fullscreen_was_pressed(s->ctx,manager,&previous))return false;
    *out=!previous;return true;
}
