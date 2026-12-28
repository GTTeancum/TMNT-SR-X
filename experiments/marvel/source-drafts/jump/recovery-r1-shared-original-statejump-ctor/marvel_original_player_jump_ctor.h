#ifndef MARVEL_ORIGINAL_PLAYER_JUMP_CTOR_H
#define MARVEL_ORIGINAL_PLAYER_JUMP_CTOR_H
#include <stdbool.h>
#include <stdint.h>
/* Original shared method contracts; opaque references identify retained
 * source objects. A failed callback leaves reached source effects intact. */
typedef struct MOJumpActor MOJumpActor;
typedef struct MOJumpBody MOJumpBody;
typedef struct MOJumpDisplacement MOJumpDisplacement;
typedef struct MOJumpAnimation MOJumpAnimation;
typedef struct MOJumpController MOJumpController;
typedef struct MOJumpAction MOJumpAction;
typedef struct MOJumpCharacterInfo MOJumpCharacterInfo;
typedef struct MOJumpPlayerInfo MOJumpPlayerInfo;
typedef struct MOJumpSettings MOJumpSettings;
typedef struct MOJumpSprint MOJumpSprint;
typedef struct MOActionBuffer MOActionBuffer;
typedef struct {float x,y;} MOJumpVec2;
typedef struct {float x,y,z;} MOJumpVec3;
typedef enum {MO_JUMP_START_Z,MO_CHARACTER_STARTING_JUMP_HEIGHT,MO_EXTRA_JUMP_DOUBLE_TAP_TIMER} MOJumpFloatField;
typedef enum {MO_IS_SPRINT_JUMP,MO_IS_DOUBLE_JUMP,MO_IS_SUPER_JUMP,MO_IS_JUMP_HELD} MOJumpBoolField;
typedef enum {MO_CLEAR_PLAYER_BASE,MO_CLEAR_WEB_OVERRIDE} MOClearMethod;
typedef struct {
 void *ctx;
 bool (*owns_clear_method)(void*,MOJumpActor*,MOClearMethod);
 bool (*action_back_buffers)(void*,MOJumpActor*,MOActionBuffer**);
 bool (*write_float_cell)(void*,MOActionBuffer*,int32_t,float);
} MOOriginalClearOps;
bool marvel_original_player_clear_back_buffer(const MOOriginalClearOps*,MOJumpActor*,int32_t);
bool marvel_original_web_clear_back_buffer(const MOOriginalClearOps*,MOJumpActor*,int32_t);
typedef struct {
 void *ctx;
 /* Qualification visits have no source effects: actual base method and same retained actor. */
 bool (*owns_player_jump_ctor)(void*,MOJumpActor*);
 bool (*owns_character_start_jump)(void*,MOJumpActor*);
 bool (*position)(void*,MOJumpActor*,MOJumpVec3*);
 bool (*write_float)(void*,MOJumpActor*,MOJumpFloatField,float);
 bool (*write_bool)(void*,MOJumpActor*,MOJumpBoolField,bool);
 bool (*read_bool)(void*,MOJumpActor*,MOJumpBoolField,bool*);
 bool (*clear_back_buffer_virtual)(void*,MOJumpActor*,int32_t);
 bool (*jump_up_anim)(void*,MOJumpActor*,MOJumpAnimation**);
 bool (*animation_id)(void*,MOJumpAnimation*,const char**);
 bool (*play_animation_virtual)(void*,MOJumpActor*,const char*,bool,float);
 bool (*handle_movement)(void*,MOJumpActor*,float,bool,bool,bool*);
 bool (*previous_state)(void*,MOJumpActor*,uint8_t*);
 bool (*current_character_info)(void*,MOJumpActor*,MOJumpCharacterInfo**);
 bool (*can_double_jump)(void*,MOJumpCharacterInfo*,bool*);
 bool (*was_in_aerial_attack)(void*,MOJumpActor*,bool*);
 bool (*get_direction)(void*,MOJumpActor*,MOJumpVec2*);
 bool (*get_sprint)(void*,MOJumpActor*,MOJumpSprint**);
 bool (*sprint_dir)(void*,MOJumpSprint*,float*);
 bool (*direction_length)(void*,MOJumpVec2,float*);
 bool (*body_component)(void*,MOJumpActor*,MOJumpBody**);
 bool (*displacement)(void*,MOJumpBody*,MOJumpDisplacement**);
 bool (*current_walk_speed)(void*,MOJumpActor*,float*);
 bool (*read_speed)(void*,MOJumpDisplacement*,MOJumpVec3*);
 bool (*write_speed)(void*,MOJumpDisplacement*,MOJumpVec3);
 bool (*read_acceleration)(void*,MOJumpDisplacement*,MOJumpVec3*);
 bool (*write_acceleration)(void*,MOJumpDisplacement*,MOJumpVec3);
 bool (*jump_gravity_acceleration_virtual)(void*,MOJumpActor*,float*);
 bool (*get_controller)(void*,MOJumpActor*,MOJumpController**);
 bool (*controller_jump_action)(void*,MOJumpController*,MOJumpAction**);
 bool (*is_triggered)(void*,MOJumpActor*,MOJumpAction*,bool*);
 bool (*game_settings)(void*,MOJumpSettings**);
 bool (*super_jump_impulse_sprint)(void*,MOJumpSettings*,float*);
 bool (*jump_impulse)(void*,MOJumpSettings*,float*);
 bool (*extra_jump_double_tap_time)(void*,MOJumpSettings*,float*);
 bool (*get_player_info)(void*,MOJumpActor*,MOJumpPlayerInfo**);
 bool (*jumps_performed)(void*,MOJumpPlayerInfo*,int32_t*);
 bool (*write_jumps_performed)(void*,MOJumpPlayerInfo*,int32_t);
} MOOriginalJumpOps;
bool marvel_original_character_start_jump(const MOOriginalJumpOps*,MOJumpActor*,float);
/* #9781 original constructor only; no native binding, Tick or destructor. */
bool marvel_original_player_state_jump_ctor(const MOOriginalJumpOps*,MOJumpActor*);
#endif
