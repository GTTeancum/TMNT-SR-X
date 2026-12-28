#ifndef MARVEL_ORIGINAL_PLAYER_RESET_CUTSCENE_TAIL_H
#define MARVEL_ORIGINAL_PLAYER_RESET_CUTSCENE_TAIL_H
#include "marvel_original_player_reset_prefix.h"
#include "marvel_original_player_reset_util.h"
#include "marvel_original_player_detect_cutscene_lock.h"
typedef struct MOCharacterGrabRecoverySetOccurrence MOCharacterGrabRecoverySetOccurrence;
typedef enum {
 MO_RESET_CUTSCENE_HIDDEN=0x125c,MO_CHARACTER_GRAB_RECOVERY=0x0c14,MO_RESET_FINISH_CELEBRATION=0x127a,
 MO_RESET_SHOULD_CELEBRATE=0x128a,MO_RESET_CELEBRATE_WITH_VO=0x128b,
 MO_RESET_SPECIAL_FREEZE_REQUESTED=0x1275,MO_RESET_SPECIAL_FREEZE_ACTIVE=0x1276,MO_RESET_SPECIAL_FREEZE_CAN_HOLD=0x129e
} MOResetCutsceneBoolField;
typedef enum {MO_RESET_GRAB_ABORT_TARGET=0x1265,MO_RESET_SPECIAL_SPARK_FX=0x1274} MOResetCutsceneRefField;
typedef enum {MO_RESET_CLIMB_REPOSITION_DELAY=0x1294,MO_RESET_SPECIAL_FREEZE_TIMER=0x1278} MOResetCutsceneFloatField;
typedef struct {
 void*ctx;
 bool (*owns_grab_recovery_set)(void*,MOJumpActor*,const MOCharacterGrabRecoverySetOccurrence*);
 bool (*write_bool_field)(void*,MOJumpActor*,MOResetCutsceneBoolField,bool);
} MOOriginalCharacterGrabRecoverySetOps;
typedef struct {
 void*ctx;
 const MOOriginalCharacterGrabRecoverySetOps*boolean;
 const MOOriginalPlayerDetectCutsceneOps*detect;
 const MOOriginalPlayerCameraTargetOps*camera;
 bool (*owns_reset_cutscene_tail)(void*,MOJumpActor*,const MOPlayerResetOccurrence*);
 bool (*clear_ref_field)(void*,MOJumpActor*,MOResetCutsceneRefField);
 bool (*write_float_field)(void*,MOJumpActor*,MOResetCutsceneFloatField,float);
 bool (*claim_grab_recovery_set)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,const MOOriginalCharacterGrabRecoverySetOps*,const MOCharacterGrabRecoverySetOccurrence**);
 bool (*claim_detect_cutscene)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,const MOOriginalPlayerDetectCutsceneOps*,const MOPlayerDetectCutsceneOccurrence**);
 bool (*claim_camera_target)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,const MOOriginalPlayerCameraTargetOps*,const MOCameraTargetOccurrence**);
} MOOriginalPlayerResetCutsceneTailOps;
bool mo_original_character_set_grab_recovery(const MOOriginalCharacterGrabRecoverySetOps*,MOJumpActor*,const MOCharacterGrabRecoverySetOccurrence*,bool);
bool mo_original_player_reset_cutscene_tail(const MOOriginalPlayerResetCutsceneTailOps*,MOJumpActor*,const MOPlayerResetOccurrence*);
#endif
