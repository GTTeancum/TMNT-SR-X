#ifndef MARVEL_PLAYER_DIRECTION_H
#define MARVEL_PLAYER_DIRECTION_H
#include <stdbool.h>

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
#endif
