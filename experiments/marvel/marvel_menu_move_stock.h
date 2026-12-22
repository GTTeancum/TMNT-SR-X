#ifndef MARVEL_MENU_MOVE_STOCK_H
#define MARVEL_MENU_MOVE_STOCK_H

#include <stdbool.h>
#include <stdint.h>

enum {
    MARVEL_MENU_UP, MARVEL_MENU_DOWN, MARVEL_MENU_LEFT, MARVEL_MENU_RIGHT,
    MARVEL_MENU_CARDINALS
};

/* Caller supplies physical D-pad levels for the authenticated stock button IDs
 * and actual SDL LEFTX/LEFTY before Xbox integer quantization, not edges. */
typedef struct {
    int16_t left_x, left_y;
    bool connected;
    bool dpad[MARVEL_MENU_CARDINALS];
} MarvelMenuRawPad;

typedef struct {
    float x, y;
    bool connected;
    bool dpad[MARVEL_MENU_CARDINALS];
} MarvelMenuPad;

typedef enum {
    MARVEL_MENU_DPAD_UNAVAILABLE,
    MARVEL_MENU_DPAD_NOT_TRIGGERED,
    MARVEL_MENU_DPAD_TRIGGERED
} MarvelMenuDpadObservation;

/* One already-resolved stock MenuMove D-pad contribution, not a whole
 * action or its reset/priority/combo logic. Supply actual projected
 * snapshots for the same logical binding and sampled button at the
 * original fixed-step boundary. A null snapshot is unavailable, not a
 * disconnect. A genuine disconnected or released current snapshot gives
 * no contribution. Only a just query on current down needs the actual
 * old button level. No native repoll, merged virtual bits, synthetic old,
 * source getter ordering or reconnect policy is implied. */
static inline MarvelMenuDpadObservation marvel_menu_dpad_observed(
    const MarvelMenuPad *current, const MarvelMenuPad *previous,
    unsigned cardinal, bool just_triggered)
{
    if (!current || cardinal >= MARVEL_MENU_CARDINALS)
        return MARVEL_MENU_DPAD_UNAVAILABLE;
    if (!current->connected || !current->dpad[cardinal])
        return MARVEL_MENU_DPAD_NOT_TRIGGERED;
    if (!just_triggered)
        return MARVEL_MENU_DPAD_TRIGGERED;
    if (!previous)
        return MARVEL_MENU_DPAD_UNAVAILABLE;
    return previous->dpad[cardinal] ? MARVEL_MENU_DPAD_NOT_TRIGGERED :
                                    MARVEL_MENU_DPAD_TRIGGERED;
}

typedef enum {
    MARVEL_MENU_STICK_UNAVAILABLE,
    MARVEL_MENU_STICK_NOT_TRIGGERED,
    MARVEL_MENU_STICK_TRIGGERED
} MarvelMenuStickObservation;

/* One positively resolved stock MenuMove stick contribution. Use the
 * actual authored component deadzone and genuine projected FNA snapshots
 * of this binding at the original fixed-step boundary. A known neutral
 * snapshot is a value, not a missing sample. Do not feed raw Xbox axis,
 * merged virtual directions, guessed old input, other action types, or
 * smoothing. This does not set repeat state, combine actions, or poll. */
static inline MarvelMenuStickObservation marvel_menu_stick_observed(
    const MarvelMenuPad *current, const MarvelMenuPad *previous,
    unsigned cardinal, float authored_deadzone, bool just_triggered)
{
    if (!current || cardinal >= MARVEL_MENU_CARDINALS ||
        !(authored_deadzone > 0.f && authored_deadzone < 1.f))
        return MARVEL_MENU_STICK_UNAVAILABLE;

    const bool horizontal = cardinal == MARVEL_MENU_LEFT || cardinal == MARVEL_MENU_RIGHT;
    const bool reverse = cardinal == MARVEL_MENU_LEFT || cardinal == MARVEL_MENU_DOWN;
    const float value = horizontal ? current->x : current->y;
    if (!((reverse ? -value : value) > authored_deadzone))
        return MARVEL_MENU_STICK_NOT_TRIGGERED;
    if (!just_triggered)
        return MARVEL_MENU_STICK_TRIGGERED;
    if (!previous)
        return MARVEL_MENU_STICK_UNAVAILABLE;

    const float old = horizontal ? previous->x : previous->y;
    return (reverse ? -old : old) < authored_deadzone ?
           MARVEL_MENU_STICK_TRIGGERED : MARVEL_MENU_STICK_NOT_TRIGGERED;
}

typedef struct {
    float deadzone, initial_delay, repeat_delay;
} MarvelMenuMoveRow;

/* Use the real four action-ID children and their controller-type identity.
 * Callers must not clear or replace this per context, slot, focus or render. */
typedef struct {
    bool armed;
    float remaining;
} MarvelMenuRepeat;
typedef struct {
    MarvelMenuRepeat row[MARVEL_MENU_CARDINALS];
} MarvelMenuMoveRepeat;

/* Stock SDL FNA local-left-stick projection only. Pass actual disconnected/
 * inactive/disabled state, never treat a retained stale axis as live. */
MarvelMenuPad marvel_menu_pad_project(MarvelMenuRawPad raw);

/* Requires stock unmodified local controller binding and real typed values
 * for the four menu rows. action_reset is the shared current InputAction flag
 * snapshot for these four actions, not the ID wrapper's nullable timer. */
void marvel_menu_move_just(MarvelMenuMoveRepeat *repeat,
    const MarvelMenuMoveRow rows[MARVEL_MENU_CARDINALS],
    const bool action_reset[MARVEL_MENU_CARDINALS],
    const MarvelMenuPad *previous, const MarvelMenuPad *current,
    float *x, float *y);

/* Only at the actual MenuController.Tick wrapper phase, after context reads.
 * The wrapper's underlying InputAction.Tick has cleared WasJustReset before
 * checking held state. Each actual wrapper/controller tick is significant. */
void marvel_menu_move_tick(MarvelMenuMoveRepeat *repeat,
    const MarvelMenuMoveRow rows[MARVEL_MENU_CARDINALS],
    const MarvelMenuPad *current, float dt);

#endif
