#include "marvel_original_player_movement_getters.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool movement_getter_core(const MOOriginalMovementGetterOps*p,MOJumpActor*a,const MOMovementGetterOccurrence*q,MOMovementGetter method,void*factor_ctx,bool (*factor_cb)(void*,MOJumpActor*,float*),float*out){
 if(!p||!p->shared||!a||!q||!out||method<MO_GET_WALK_SPEED||method>MO_GET_SPRINT_MAXIMUM)return false;
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;float value;
 GET(p,owns_getter,a,q,method);
 if(method==MO_GET_SPRINT_MAXIMUM){*out=0.0f;return true;}
 if(method==MO_GET_SPRINT_MINIMUM){MOJumpSettings*s;GET(o,game_settings,&s);if(!s)return false;GET(p,sprint_minimum_duration,s,&value);*out=value;return true;}
 MOJumpHeroInfo*hero;MOJumpCharacterInfo*info;
 GET(p,current_hero_info,a,&hero);if(!hero)return false;
 GET(p,hero_character_info,hero,&info);if(!info)return false;
 switch(method){
 case MO_GET_WALK_SPEED:GET(p,walk_speed,info,&value);break;
 case MO_GET_WALK_ACCELERATION:GET(p,walk_acceleration,info,&value);break;
 case MO_GET_RUN_SPEED:GET(p,run_speed,info,&value);break;
 case MO_GET_RUN_ACCELERATION:GET(p,run_acceleration,info,&value);break;
 default:return false;
 }
 if(method==MO_GET_WALK_SPEED||method==MO_GET_RUN_SPEED){float factor;if(!factor_cb||!factor_cb(factor_ctx,a,&factor))return false;value=value*factor;}
 *out=value;return true;
}
bool marvel_original_player_movement_getter(const MOOriginalMovementGetterOps*p,MOJumpActor*a,const MOMovementGetterOccurrence*q,MOMovementGetter method,float*out){
 if(!p||!p->shared)return false;
 return movement_getter_core(p,a,q,method,p->shared->ctx,p->movement_speed_factor_virtual,out);
}
bool marvel_original_player_movement_getter_with_factor(const MOOriginalMovementGetterOps*p,MOJumpActor*a,const MOMovementGetterOccurrence*q,MOMovementGetter method,void*factor_ctx,bool (*factor_cb)(void*,MOJumpActor*,float*),float*out){
 return movement_getter_core(p,a,q,method,factor_ctx,factor_cb,out);
}
#undef GET
