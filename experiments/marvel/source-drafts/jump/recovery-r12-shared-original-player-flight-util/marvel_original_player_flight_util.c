#include "marvel_original_player_flight_util.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool owns(const MOOriginalPlayerFlightOps*p,MOJumpActor*a,const MOFlightOccurrence*q,MOFlightMethod method){return p&&p->shared&&a&&q&&p->owns_method&&p->owns_method(p->shared->ctx,a,q,method);}
bool marvel_original_player_is_on_ground(const MOOriginalPlayerFlightOps*p,MOJumpActor*a,const MOFlightOccurrence*q,bool*out){
 if(!out||!owns(p,a,q,MO_FLIGHT_IS_ON_GROUND))return false;
 void*ctx=p->shared->ctx;bool b;GET(p,actor2d_is_on_ground_base,a,&b);if(!b)GET(p,get_is_flying,a,&b);*out=b;return true;
}
bool marvel_original_player_can_quick_toggle_to_flight_hero(const MOOriginalPlayerFlightOps*p,MOJumpActor*a,const MOFlightOccurrence*q,bool*out){
 if(!out||!owns(p,a,q,MO_FLIGHT_CAN_QUICK_TOGGLE_PLAYER))return false;
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;MOJumpCharacterInfo*info;bool b=false;
 GET(o,current_character_info,a,&info);if(info)GET(o,can_double_jump,info,&b);*out=!b;return true;
}
bool marvel_original_web_can_quick_toggle_to_flight_hero(const MOOriginalPlayerFlightOps*p,MOJumpActor*a,const MOFlightOccurrence*q,bool*out){
 if(!out||!owns(p,a,q,MO_FLIGHT_CAN_QUICK_TOGGLE_WEB))return false;
 *out=false;return true;
}
bool marvel_original_player_ground_position(const MOOriginalPlayerFlightOps*p,MOJumpActor*a,const MOFlightOccurrence*q,MOJumpVec3*out){
 if(!out||!owns(p,a,q,MO_FLIGHT_GROUND_POSITION))return false;
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;MOJumpVec3 pos;MOJumpBody*b;
 GET(o,position,a,&pos);GET(o,body_component,a,&b);if(!b)return false;
 GET(p,floor_height_ignoring_pits,b,&pos.z);*out=pos;return true;
}
bool marvel_original_player_flight_floor_offset(const MOOriginalPlayerFlightOps*p,MOJumpActor*a,const MOFlightOccurrence*q,float*out){
 if(!out||!owns(p,a,q,MO_FLIGHT_FLOOR_OFFSET))return false;
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;MOJumpSettings*s;float v;
 GET(o,game_settings,&s);if(!s)return false;GET(p,flight_floor_offset,s,&v);*out=v;return true;
}
bool marvel_original_player_toggle_flying(const MOOriginalPlayerFlightOps*p,MOJumpActor*a,const MOFlightOccurrence*q){
 if(!owns(p,a,q,MO_FLIGHT_TOGGLE))return false;
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;bool v;
 GET(o,clear_back_buffer_virtual,a,3);GET(p,get_is_flying,a,&v);GET(p,set_is_flying,a,!v);GET(p,setup_flying_speeds,a);return true;
}
#undef GET
