#ifndef MARVEL_SOURCE_INPUT_MANAGER_RESET_H
#define MARVEL_SOURCE_INPUT_MANAGER_RESET_H
#include "marvel_source_controller_actionset_lifecycle.h"

/* Actual original KeyboardState is a value type. This opaque handle is
 * the captured complete value, not a new keyboard/device or alias of
 * mutable current state. Write callback copies the captured value into the
 * actual old field, never a guessed key/neutral state or second input scan. */
typedef struct MarvelSourceKeyboardStateValue MarvelSourceKeyboardStateValue;
typedef struct MarvelSourceInputManagerResetOps {
    const MarvelSourceControllerActionSetOps *owner;
    bool (*read_keyboard_state)(void *,const MarvelSourceInputManager *,const MarvelSourceKeyboardStateValue **);
    bool (*write_keyboard_old_state)(void *,const MarvelSourceInputManager *,const MarvelSourceKeyboardStateValue *);
    bool (*read_fullscreen_pressed)(void *,const MarvelSourceInputManager *,bool *);
    bool (*read_fullscreen_was_pressed)(void *,const MarvelSourceInputManager *,bool *);
    bool (*write_fullscreen_was_pressed)(void *,const MarvelSourceInputManager *,bool);
} MarvelSourceInputManagerResetOps;

/* Exact direct source bodies #12060/#12071. No device queries, event
 * dispatch, fullscreen activation, or fabricated keyboard state. Earlier
 * writes remain committed on failure; bool output unchanged on failure. */
bool marvel_source_input_manager_reset(const MarvelSourceInputManagerResetOps *,const MarvelSourceInputManager *);
bool marvel_source_input_manager_fullscreen_just_pressed(const MarvelSourceInputManagerResetOps *,const MarvelSourceInputManager *,bool *);
#endif
