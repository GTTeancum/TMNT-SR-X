#ifndef MARVEL_PLAYER_DIRECTION_H
#define MARVEL_PLAYER_DIRECTION_H
#include <stdbool.h>
#include "marvel_gameplay_controller_refs.h"

typedef struct MarvelMovementBinding {
    /* present=false is a positively qualified zero contribution, not an
     * unavailable owner or unvalidated null. For a real present action,
     * resolved_valid confirms its actual supplied values. */
    bool present,resolved_valid,digital_action_type;
    /* Original InputAction GetValue outputs after active device mapping.
     * Deadzone, smoothing and platform axis conversion happen upstream. */
    float right,left,up,down;
} MarvelMovementBinding;

typedef struct MarvelPlayerDirectionInput {
    bool local_normal,has_controller,has_scene,is_ko,cutscene,active_hero;
    bool is_main_hud,main_hud_paused,room_exit,nonzero_bot_direction;
    MarvelMovementBinding analog,digital;
} MarvelPlayerDirectionInput;

/* Source GamePlayerController sums both resolved action vectors;
 * Player.GetDirection negates Y and normalizes once. With the actual
 * admission gates assumed, true fills both distinct output cells with real
 * world direction or observed zero. False leaves both untouched. No
 * inference of missing action, raw mapping, or original getter ordering. */
bool marvel_player_direction(MarvelPlayerDirectionInput a,float *world_dx,float *world_dy);

typedef struct { uint64_t value; } MarvelGameplayMoveVisit;

typedef enum MarvelGameplayMoveObservation {
    MARVEL_MOVE_UNOBSERVED,
    MARVEL_MOVE_OBSERVED_ZERO,
    MARVEL_MOVE_OBSERVED_VALUES
} MarvelGameplayMoveObservation;

typedef struct MarvelGameplayMoveOperand {
    MarvelGameplayController controller;
    MarvelGameplayMoveVisit visit; /* actual source read occurrence, not a frame or scan */
    MarvelGameplayRefSlot role;
    MarvelGameplayMoveObservation observation;
    bool digital_action_type; /* actual type at this source operand; not inferred from role */
    float right,left,up,down; /* exact reached GetValue outputs, when applicable */
} MarvelGameplayMoveOperand;

/* Only at the already admitted ordinary Player.GetDirection local-human
 * controller route, with the caller holding the actual current controller,
 * source read occurrence and both its resolved operands through use. The
 * real source owner records known zero only for a genuine no-contribution
 * result, not for an unavailable binding. Tokens are comparisons, not
 * ownership or proof of activation. Do not substitute a later controller
 * Tick, another query in the frame, raw axes, guessed bindings or a cached
 * input value. This neither visits the getters nor chooses their order.
 * Only a qualified combined result writes the two separate output cells.
 * No Player state, direction scheduling, movement or Level gate. */
bool marvel_player_direction_from_live_move(
    MarvelGameplayController actual_controller, MarvelGameplayMoveVisit actual_visit,
    const MarvelGameplayMoveOperand *analog, const MarvelGameplayMoveOperand *digital,
    float *world_dx,float *world_dy);

#endif
