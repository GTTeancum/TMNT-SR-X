#include "marvel_original_player_reset_prefix.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
bool marvel_original_player_reset_prefix(const MOOriginalPlayerResetPrefixOps*p,MOJumpActor*a,const MOPlayerResetOccurrence*q){
 if(!p||!p->shared||!p->animation||!p->flight||!p->sprint_reset||!a||!q)return false;
 const MOOriginalJumpOps*o=p->shared;if(p->animation->shared!=o||p->flight->shared!=o)return false;void*ctx=o->ctx;
 GET(p,owns_reset_prefix,a,q);
 GET(p,clear_ref_field,a,MO_RESET_PLAYER_INFO);GET(p,clear_ref_field,a,MO_RESET_HERO_INFO);
 GET(p,clear_ref_field,a,MO_RESET_ALT_HERO_INFO);GET(p,clear_ref_field,a,MO_RESET_CHARACTER_INFO);GET(p,clear_ref_field,a,MO_RESET_ALT_CHARACTER_INFO);
 GET(p,set_is_leaving_game,a,false);
 MOJumpPlayerInfo*i,*again_i;GET(o,get_player_info,a,&i);
 if(i){GET(o,get_player_info,a,&again_i);if(!again_i||again_i!=i)return false;GET(p,set_just_swapped,again_i,false);}
 MOPlayerResetTrail*trail,*again_t;MOJumpAnimator*anim;
 GET(p,hero_swap_trail_field,a,&trail);if(!trail)return false;GET(p,trail_reset,trail);
 GET(p,hero_swap_trail_field,a,&again_t);GET(p->animation,animator,a,&anim);
 if(!again_t||again_t!=trail)return false;
 GET(p,trail_setup,again_t,anim);
 GET(p,clear_ref_field,a,MO_RESET_TEAM_SWAP_SETTINGS);GET(p,write_float_field,a,MO_RESET_CRUSHED_TIMER,0.0f);
 GET(p,clear_ref_field,a,MO_RESET_ROOM_EXIT);GET(p,write_float_field,a,MO_RESET_ROOM_EXIT_TIMER,0.0f);
 GET(o,write_bool,a,MO_IS_DOUBLE_JUMP,false);GET(p,write_bool_field,a,MO_RESET_WAS_STATE_INTERRUPTED,false);
 GET(o,write_bool,a,MO_IS_SPRINT_JUMP,false);GET(o,write_bool,a,MO_IS_SUPER_JUMP,false);
 GET(p->flight,set_is_flying,a,false);GET(p,write_float_field,a,MO_RESET_FLYING_Z_OFFSET,0.0f);
 MOFlyDoubleTapAction*action;GET(p,fly_double_tap_field,a,&action);if(!action)return false;GET(p,fly_double_tap_reset,action);
 GET(p,write_int_field,a,MO_RESET_FALL_IN_HOLE_DAMAGE,0);GET(p,write_int_field,a,MO_RESET_ATTACK_MOVEMENT_STATE,0);
 GET(p,write_bool_field,a,MO_RESET_FORCE_HEAVY_FULL,false);GET(p,write_bool_field,a,MO_RESET_HEAVY_FULL,false);
 GET(p,write_float_field,a,MO_RESET_BLOCK_START_TIMER,0.0f);GET(p,write_state_before_deactivated,a,UINT8_C(255));
 MOJumpSettings*settings;float value;GET(o,game_settings,&settings);if(!settings)return false;
 GET(p,hero_swap_attack_link_time_window,settings,&value);GET(p,write_float_field,a,MO_RESET_TIME_SINCE_LAST_ATTACK,value);
 GET(p,write_bool_field,a,MO_RESET_HERO_SWAP_ATTACKED,false);GET(p,write_float_field,a,MO_RESET_HERO_SWAP_CANCEL_WINDOW,0.0f);
 MOJumpVec3 zero;GET(p,vector3_zero,&zero);GET(p,write_previous_speed,a,zero);
 MOJumpSprint*s;const MOSprintResetOccurrence*child;GET(p,sprint_field,a,&s);if(!s)return false;
 GET(p,claim_sprint_reset,a,q,s,p->sprint_reset,&child);if(!child)return false;
 return marvel_original_player_sprint_reset(p->sprint_reset,s,child);
}
#undef GET
