#include "marvel_original_player_sprint_reset.h"
bool marvel_original_player_sprint_reset(const MOOriginalSprintResetOps*p,MOJumpSprint*s,const MOSprintResetOccurrence*q){
 if(!p||!s||!q||!p->owns_reset||!p->owns_reset(p->ctx,s,q))return false;
 return p->write_float&&p->write_float(p->ctx,s,MO_SPRINT_ANALOG_FLICK_TIMER,0.0f)&&
        p->write_float(p->ctx,s,MO_SPRINT_ANALOG_DOUBLE_TAP_TIMER,0.0f)&&
        p->write_bool&&p->write_bool(p->ctx,s,MO_SPRINT_ANALOG_CHECK_DOUBLE_TAP,false)&&
        p->write_float(p->ctx,s,MO_SPRINT_DIGITAL_DOUBLE_TAP_TIMER,0.0f)&&
        p->write_bool(p->ctx,s,MO_SPRINT_DIGITAL_CHECK_DOUBLE_TAP,false)&&
        p->write_float(p->ctx,s,MO_SPRINT_DIR,0.0f);
}
