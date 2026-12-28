#include "marvel_original_player_reset_cutscene_tail.h"
#define DO(name,...) do{if(!o->name||!o->name(o->ctx,__VA_ARGS__))return false;}while(0)
static bool wb(const MOOriginalCharacterGrabRecoverySetOps*o,MOJumpActor*a,MOResetCutsceneBoolField f,bool x)
{return o&&o->write_bool_field&&o->write_bool_field(o->ctx,a,f,x);}
bool mo_original_character_set_grab_recovery(const MOOriginalCharacterGrabRecoverySetOps*o,MOJumpActor*a,const MOCharacterGrabRecoverySetOccurrence*p,bool x)
{if(!o||!a||!p)return false;DO(owns_grab_recovery_set,a,p);return wb(o,a,MO_CHARACTER_GRAB_RECOVERY,x);}
bool mo_original_player_reset_cutscene_tail(const MOOriginalPlayerResetCutsceneTailOps*o,MOJumpActor*a,const MOPlayerResetOccurrence*p)
{
 if(!o||!a||!p)return false;
 DO(owns_reset_cutscene_tail,a,p);
 const MOOriginalCharacterGrabRecoverySetOps*b=o->boolean;
 if(!wb(b,a,MO_RESET_CUTSCENE_HIDDEN,false))return false;
 DO(clear_ref_field,a,MO_RESET_GRAB_ABORT_TARGET);
 const MOCharacterGrabRecoverySetOccurrence*g=0;DO(claim_grab_recovery_set,a,p,b,&g);
 if(!mo_original_character_set_grab_recovery(b,a,g,false))return false;
 DO(write_float_field,a,MO_RESET_CLIMB_REPOSITION_DELAY,0.f);
 const MOPlayerDetectCutsceneOccurrence*d=0;DO(claim_detect_cutscene,a,p,o->detect,&d);
 if(!marvel_original_player_detect_cutscene_lock(o->detect,a,d))return false;
 if(!wb(b,a,MO_RESET_FINISH_CELEBRATION,false)||!wb(b,a,MO_RESET_SHOULD_CELEBRATE,false)||!wb(b,a,MO_RESET_CELEBRATE_WITH_VO,false))return false;
 DO(clear_ref_field,a,MO_RESET_SPECIAL_SPARK_FX);
 if(!wb(b,a,MO_RESET_SPECIAL_FREEZE_REQUESTED,false)||!wb(b,a,MO_RESET_SPECIAL_FREEZE_ACTIVE,false)||!wb(b,a,MO_RESET_SPECIAL_FREEZE_CAN_HOLD,false))return false;
 DO(write_float_field,a,MO_RESET_SPECIAL_FREEZE_TIMER,0.f);
 const MOCameraTargetOccurrence*c=0;DO(claim_camera_target,a,p,o->camera,&c);
 return marvel_original_player_add_as_camera_target(o->camera,a,c);
}
#undef DO
