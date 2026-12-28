#include "marvel_original_player_lifecycle_properties.h"
#define DO(name,...) do{if(!o->name||!o->name(o->ctx,__VA_ARGS__))return false;}while(0)
static bool owns(const MOOriginalPlayerLifecyclePropertyOps*o,const MOPlayerLifecyclePropertyCall*c,unsigned m)
{return o&&c&&c->actor&&c->source_visit&&o->owns_body&&o->owns_body(o->ctx,c,m);}
#define BOOL_GET(name,method,field) \
 bool mo_original_player_get_##name(const MOOriginalPlayerLifecyclePropertyOps*o,const MOPlayerLifecyclePropertyCall*c,bool*out){ \
 if(!out||!owns(o,c,method)){return false;}bool x;DO(read_bool_field,c->actor,field,&x);*out=x;return true;}
BOOL_GET(is_leaving_game,9439,MO_PLAYER_LEAVING_GAME)
BOOL_GET(finish_celebration,9450,MO_PLAYER_FINISH_CELEBRATION)
#undef BOOL_GET
bool mo_original_player_set_is_leaving_game(const MOOriginalPlayerLifecyclePropertyOps*o,const MOPlayerLifecyclePropertyCall*c,bool x)
{if(!owns(o,c,9440))return false;DO(write_bool_field,c->actor,MO_PLAYER_LEAVING_GAME,x);return true;}
bool mo_original_player_set_finish_celebration(const MOOriginalPlayerLifecyclePropertyOps*o,const MOPlayerLifecyclePropertyCall*c,bool x)
{
 if(!owns(o,c,9451))return false;
 DO(write_bool_field,c->actor,MO_PLAYER_FINISH_CELEBRATION,x);bool actual;
 DO(read_bool_field,c->actor,MO_PLAYER_FINISH_CELEBRATION,&actual);
 if(actual)DO(write_bool_field,c->actor,MO_PLAYER_SHOULD_CELEBRATE,false);
 return true;
}
#define PROPERTY(name,type,getm,setm,read,write) \
 bool mo_original_player_get_##name(const MOOriginalPlayerLifecyclePropertyOps*o,const MOPlayerLifecyclePropertyCall*c,type*out){ \
 if(!out||!owns(o,c,getm)){return false;}type x;DO(read,c->actor,&x);*out=x;return true;} \
 bool mo_original_player_set_##name(const MOOriginalPlayerLifecyclePropertyOps*o,const MOPlayerLifecyclePropertyCall*c,type x){ \
 if(!owns(o,c,setm)){return false;}DO(write,c->actor,x);return true;}
PROPERTY(player_index,uint8_t,9442,9443,read_player_index_field,write_player_index_field)
PROPERTY(combat_ring,MOCombatRing*,9514,9515,read_combat_ring_field,write_combat_ring_field)
#undef PROPERTY
static bool player_info(const MOOriginalPlayerLifecyclePropertyOps*o,const MOPlayerLifecyclePropertyCall*c,unsigned m,MOJumpPlayerInfo**out)
{if(!out||!owns(o,c,m))return false;MOJumpPlayerInfo*x=0;DO(read_player_info_field,c->actor,&x);*out=x;return true;}
bool mo_original_player_get_player_info(const MOOriginalPlayerLifecyclePropertyOps*o,const MOPlayerLifecyclePropertyCall*c,MOJumpPlayerInfo**out)
{return player_info(o,c,9471,out);}
bool mo_original_iplayer_get_player_info(const MOOriginalPlayerLifecyclePropertyOps*o,const MOPlayerLifecyclePropertyCall*c,MOJumpPlayerInfo**out)
{return player_info(o,c,9470,out);}
bool mo_original_player_get_current_save(const MOOriginalPlayerLifecyclePropertyOps*o,const MOPlayerLifecyclePropertyCall*c,MOPlayerGameSave**out)
{
 if(!out||!owns(o,c,9478))return false;
 MOJumpPlayerInfo*info=0;MOPlayerBaseSave*base=0;MOPlayerGameSave*save=0;
 DO(read_player_info_field,c->actor,&info);if(info)DO(base_player_info_get_save,info,&base);
 DO(cast_save_game,base,&save);if(!!base!=!!save)return false;
 *out=save;return true;
}
#undef DO
