#ifndef MARVEL_ORIGINAL_PLAYER_RESET_PREFIX_H
#define MARVEL_ORIGINAL_PLAYER_RESET_PREFIX_H
#include "marvel_original_player_flight_util.h"
#include "marvel_original_player_jump_tick_body.h"
#include "marvel_original_player_sprint_reset.h"
typedef struct MOPlayerResetOccurrence MOPlayerResetOccurrence;
typedef struct MOPlayerResetTrail MOPlayerResetTrail;
typedef struct MOFlyDoubleTapAction MOFlyDoubleTapAction;
typedef enum {MO_RESET_PLAYER_INFO=0x127f,MO_RESET_HERO_INFO=0x1280,MO_RESET_ALT_HERO_INFO=0x1281,MO_RESET_CHARACTER_INFO=0x1282,MO_RESET_ALT_CHARACTER_INFO=0x1283,MO_RESET_TEAM_SWAP_SETTINGS=0x1252,MO_RESET_ROOM_EXIT=0x127b} MOPlayerResetRefField;
typedef enum {MO_RESET_CRUSHED_TIMER=0x1251,MO_RESET_ROOM_EXIT_TIMER=0x127c,MO_RESET_FLYING_Z_OFFSET=0x12a5,MO_RESET_BLOCK_START_TIMER=0x126f,MO_RESET_TIME_SINCE_LAST_ATTACK=0x126b,MO_RESET_HERO_SWAP_CANCEL_WINDOW=0x126a} MOPlayerResetFloatField;
typedef enum {MO_RESET_WAS_STATE_INTERRUPTED=0x0b74,MO_RESET_FORCE_HEAVY_FULL=0x12a8,MO_RESET_HEAVY_FULL=0x126c,MO_RESET_HERO_SWAP_ATTACKED=0x1269} MOPlayerResetBoolField;
typedef enum {MO_RESET_FALL_IN_HOLE_DAMAGE=0x12a6,MO_RESET_ATTACK_MOVEMENT_STATE=0x12aa} MOPlayerResetIntField;
typedef struct {
 const MOOriginalJumpOps*shared;
 const MOOriginalJumpTickBodyOps*animation;
 const MOOriginalPlayerFlightOps*flight;
 const MOOriginalSprintResetOps*sprint_reset;
 bool (*owns_reset_prefix)(void*,MOJumpActor*,const MOPlayerResetOccurrence*);
 bool (*clear_ref_field)(void*,MOJumpActor*,MOPlayerResetRefField);
 bool (*write_float_field)(void*,MOJumpActor*,MOPlayerResetFloatField,float);
 bool (*write_bool_field)(void*,MOJumpActor*,MOPlayerResetBoolField,bool);
 bool (*write_int_field)(void*,MOJumpActor*,MOPlayerResetIntField,int32_t);
 bool (*set_is_leaving_game)(void*,MOJumpActor*,bool);
 bool (*set_just_swapped)(void*,MOJumpPlayerInfo*,bool);
 bool (*hero_swap_trail_field)(void*,MOJumpActor*,MOPlayerResetTrail**);
 bool (*trail_reset)(void*,MOPlayerResetTrail*);
 bool (*trail_setup)(void*,MOPlayerResetTrail*,MOJumpAnimator*);
 bool (*fly_double_tap_field)(void*,MOJumpActor*,MOFlyDoubleTapAction**);
 bool (*fly_double_tap_reset)(void*,MOFlyDoubleTapAction*);
 bool (*write_state_before_deactivated)(void*,MOJumpActor*,uint8_t);
 bool (*hero_swap_attack_link_time_window)(void*,MOJumpSettings*,float*);
 bool (*vector3_zero)(void*,MOJumpVec3*);
 bool (*write_previous_speed)(void*,MOJumpActor*,MOJumpVec3);
 bool (*sprint_field)(void*,MOJumpActor*,MOJumpSprint**);
 bool (*claim_sprint_reset)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,MOJumpSprint*,const MOOriginalSprintResetOps*,const MOSprintResetOccurrence**);
} MOOriginalPlayerResetPrefixOps;
/* True = qualified original #9595 IL0000..0120 reached IL0121 ONLY.
 * Missing complete Character.Reset #5379 remains explicit next boundary. */
bool marvel_original_player_reset_prefix(const MOOriginalPlayerResetPrefixOps*,MOJumpActor*,const MOPlayerResetOccurrence*);
#endif
