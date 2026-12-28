#include "marvel_original_player_defense.h"
#include <stddef.h>
#define U MARVEL_DEFENSE_UNAVAILABLE
#define F MARVEL_DEFENSE_FALSE
#define T MARVEL_DEFENSE_TRUE
static bool qualified(const MarvelDefenseOps*o,void*c,MarvelDefensePlayer*p,MarvelDefenseMethod m){return o&&p&&o->qualify&&o->qualify(c,p,m);}
static MarvelDefenseResult base_can(const MarvelDefenseOps*o,void*c,MarvelDefensePlayer*p){
 bool v;if(!o->fsm_is_in_state||!o->fsm_is_in_state(c,p,21,&v))return U;if(v)return F;
 if(!o->fsm_is_in_state(c,p,25,&v))return U;
 if(v)return F;
 if(!o->fsm_is_in_state(c,p,13,&v))return U;
 return v?F:T;
}
static MarvelDefenseResult has_shield(const MarvelDefenseOps*o,void*c,MarvelDefensePlayer*p){
 const MarvelDefenseReference*r;if(!o->shield_projectile||!o->shield_projectile(c,p,&r))return U;return r==NULL?T:F;
}
static MarvelDefenseResult captain_can(const MarvelDefenseOps*o,void*c,MarvelDefensePlayer*p){MarvelDefenseResult r=has_shield(o,c,p);return r==T?base_can(o,c,p):r;}
static MarvelDefenseResult buffer_active(const MarvelDefenseOps*o,void*c,MarvelDefensePlayer*p,int32_t slot,bool clear){
 float v;if(!o->read_buffer||!o->read_buffer(c,p,slot,&v))return U;if(!(v>0.0f))return F;
 if(clear&&(!o->write_buffer||!o->write_buffer(c,p,slot,0.0f)))return U;
 return T;
}
MarvelDefenseResult marvel_original_player_can_defend(const MarvelDefenseOps*o,void*c,MarvelDefensePlayer*p){return qualified(o,c,p,MARVEL_DEFENSE_PLAYER_CAN)?base_can(o,c,p):U;}
MarvelDefenseResult marvel_original_captain_has_shield(const MarvelDefenseOps*o,void*c,MarvelDefensePlayer*p){return qualified(o,c,p,MARVEL_DEFENSE_CAPTAIN_HAS_SHIELD)?has_shield(o,c,p):U;}
MarvelDefenseResult marvel_original_captain_can_defend(const MarvelDefenseOps*o,void*c,MarvelDefensePlayer*p){return qualified(o,c,p,MARVEL_DEFENSE_CAPTAIN_CAN)?captain_can(o,c,p):U;}
MarvelDefenseResult marvel_original_player_back_buffer_active(const MarvelDefenseOps*o,void*c,MarvelDefensePlayer*p,int32_t slot,bool clear){return qualified(o,c,p,MARVEL_DEFENSE_PLAYER_BACK_BUFFER)?buffer_active(o,c,p,slot,clear):U;}
MarvelDefenseResult marvel_original_player_should_defend(const MarvelDefenseOps*o,void*c,MarvelDefensePlayer*p){
 bool v;const MarvelDefenseReference*r;MarvelDefenseMethod m;MarvelDefenseResult x;
 if(!qualified(o,c,p,MARVEL_DEFENSE_PLAYER_SHOULD))return U;
 if(!o->has_authority||!o->has_authority(c,p,&v))return U;
 if(!v)return F;
 if(!o->is_ko||!o->is_ko(c,p,&v))return U;
 if(v)return F;
 if(!o->room_exit||!o->room_exit(c,p,&r))return U;
 if(r!=NULL)return F;
 if(!o->virtual_has_control||!o->virtual_has_control(c,p,&v))return U;
 if(!v)return F;
 if(!o->virtual_is_on_ground||!o->virtual_is_on_ground(c,p,&v))return U;
 if(!v)return F;
 if(!o->grab_target||!o->grab_target(c,p,&r))return U;
 if(r!=NULL)return F;
 if(!o->resolve_virtual_can||!o->resolve_virtual_can(c,p,&m))return U;
 switch(m){case MARVEL_DEFENSE_PLAYER_CAN:x=base_can(o,c,p);break;case MARVEL_DEFENSE_CAPTAIN_CAN:x=captain_can(o,c,p);break;default:return U;}
 if(x!=T)return x;
 x=buffer_active(o,c,p,5,false);
 if(x!=F)return x==T?F:U;
 return buffer_active(o,c,p,4,true);
}
