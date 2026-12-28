#ifndef MARVEL_ORIGINAL_PLAYER_RESET_RETAINED_TAIL_H
#define MARVEL_ORIGINAL_PLAYER_RESET_RETAINED_TAIL_H
#include "marvel_original_player_reset_prefix.h"
#include "marvel_original_player_start_state.h"
typedef struct MOPlayerSpecialWaitingIDs MOPlayerSpecialWaitingIDs;
typedef struct MOPlayerSpecialInstanceSetOccurrence MOPlayerSpecialInstanceSetOccurrence;
typedef enum {
 MO_RESET_DEATH_COMPLETED=0x126d,MO_RESET_SPECIAL_IS_HELD=0x1296,MO_RESET_SPECIAL_WAS_HELD=0x1297,
 MO_RESET_SPECIAL_ALREADY_RELEASED=0x1298,MO_RESET_SPECIAL_READY_TEAM_UP=0x129c,MO_RESET_SPECIAL_TEAM_UP_BONUS=0x129d
} MOPlayerResetTailBoolField;
typedef enum {
 MO_RESET_SPECIAL_HOLD_TIMER=0x129b,MO_RESET_AMMO_REFRESH_COOLDOWN=0x128e,MO_RESET_DODGE_ELAPSED=0x12c3,MO_RESET_GRAB_REACTION_TIMER=0x1292
} MOPlayerResetTailFloatField;
typedef enum {
 MO_RESET_OLD_ENERGY=0x128c,MO_RESET_OLD_AMMO=0x128d,MO_PLAYER_SPECIAL_ATTACK_INSTANCE_ID=0x12d2
} MOPlayerResetTailIntField;
typedef struct {
 void*ctx;
 bool (*owns_special_instance_set)(void*,MOJumpActor*,const MOPlayerSpecialInstanceSetOccurrence*);
 bool (*write_int_field)(void*,MOJumpActor*,MOPlayerResetTailIntField,int32_t);
} MOOriginalPlayerSpecialInstanceSetOps;
typedef struct {
 void*ctx;
 const MOOriginalPlayerSpecialInstanceSetOps*integer;
 const MOOriginalPlayerStartStateOps*start_state;
 bool (*owns_reset_phase)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,unsigned);
 bool (*write_bool_field)(void*,MOJumpActor*,MOPlayerResetTailBoolField,bool);
 bool (*write_float_field)(void*,MOJumpActor*,MOPlayerResetTailFloatField,float);
 bool (*read_special_waiting_ids_field)(void*,MOJumpActor*,MOPlayerSpecialWaitingIDs**);
 bool (*clear_list_byte)(void*,MOPlayerSpecialWaitingIDs*);
 bool (*claim_special_instance_set)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,const MOPlayerSpecialInstanceSetOccurrence**);
 bool (*claim_select_start_state)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,const MOStartStateOccurrence**);
} MOOriginalPlayerResetRetainedTailOps;
bool mo_original_player_set_special_attack_instance_id(const MOOriginalPlayerSpecialInstanceSetOps*,MOJumpActor*,const MOPlayerSpecialInstanceSetOccurrence*,int32_t);
bool mo_original_player_reset_special_retained_fields(const MOOriginalPlayerResetRetainedTailOps*,MOJumpActor*,const MOPlayerResetOccurrence*);
bool mo_original_player_reset_final_retained_fields(const MOOriginalPlayerResetRetainedTailOps*,MOJumpActor*,const MOPlayerResetOccurrence*);
#endif
