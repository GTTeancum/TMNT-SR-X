#include "marvel_original_player_info_lifecycle.h"
#define DO(name,...) do{if(!o->name||!o->name(o->ctx,__VA_ARGS__))return false;}while(0)
static bool owns(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c,unsigned method)
{return o&&c&&c->info&&c->source_visit&&o->owns_body&&o->owns_body(o->ctx,c,method);}
static bool child(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c,unsigned il,unsigned method,MOOriginalPlayerInfoLifecycleCall*out)
{
 *out=(MOOriginalPlayerInfoLifecycleCall){0};
 return o->claim_child&&o->claim_child(o->ctx,c,il,method,out)&&out->info==c->info&&out->source_visit&&out->source_visit!=c->source_visit;
}
bool mo_original_player_info_get_ready_context(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c,MOOriginalPlayerInfoStringRef*out)
{if(!out||!owns(o,c,10250))return false;MOOriginalPlayerInfoStringRef x=0;DO(read_ready_context_field,c,&x);*out=x;return true;}
bool mo_original_player_info_set_ready_context(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c,MOOriginalPlayerInfoStringRef x)
{if(!owns(o,c,10251))return false;DO(write_ready_context_field,c,x);return true;}
bool mo_original_player_info_get_ready(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c,bool*out)
{
 if(!out||!owns(o,c,10249))return false;
 MOOriginalPlayerInfoLifecycleCall sub;MOOriginalPlayerInfoStringRef x;
 if(!child(o,c,0x0001,10250,&sub)||!mo_original_player_info_get_ready_context(o,&sub,&x)||!x)return false;
 int32_t n;DO(string_length,c,x,&n);if(n<0)return false;*out=n>0;return true;
}
bool mo_original_player_info_reset_ready(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c)
{
 if(!owns(o,c,10275))return false;
 MOOriginalPlayerInfoStringRef empty=0;DO(interned_empty_string,c,&empty);if(!empty)return false;
 MOOriginalPlayerInfoLifecycleCall sub;return child(o,c,0x0006,10251,&sub)&&mo_original_player_info_set_ready_context(o,&sub,empty);
}
bool mo_original_player_info_get_started_game(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c,bool*out)
{if(!out||!owns(o,c,10252))return false;bool x;DO(read_started_game_field,c,&x);*out=x;return true;}
bool mo_original_player_info_set_started_game(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c,bool x)
{if(!owns(o,c,10253))return false;DO(write_started_game_field,c,x);return true;}
static bool base_started(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c,unsigned method,bool x)
{
 if(!owns(o,c,method))return false;
 MOOriginalPlayerInfoLifecycleCall sub;return child(o,c,0x0002,10253,&sub)&&mo_original_player_info_set_started_game(o,&sub,x);
}
bool mo_original_player_info_base_reset(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c)
{return base_started(o,c,10266,false);}
bool mo_original_player_info_base_start_game(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c)
{return base_started(o,c,10268,true);}
bool mo_original_player_info_base_reset_in_between_levels(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c)
{return owns(o,c,10267);}
bool mo_original_player_info_base_start_level(const MOOriginalPlayerInfoLifecycleOps*o,const MOOriginalPlayerInfoLifecycleCall*c)
{return owns(o,c,10269);}
#undef DO
