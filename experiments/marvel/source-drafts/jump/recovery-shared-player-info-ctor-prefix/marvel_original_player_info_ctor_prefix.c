#include "marvel_original_player_info_ctor_prefix.h"
#define DO(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool owns(const MOOriginalPlayerInfoCtorPrefixOps*o,const MOOriginalPlayerInfoLifecycleCall*c,unsigned m)
{return o&&o->life&&c&&c->info&&c->source_visit&&o->life->owns_body&&o->life->owns_body(o->life->ctx,c,m);}
bool mo_original_player_info_ctor_prefix(const MOOriginalPlayerInfoCtorPrefixOps*o,const MOOriginalPlayerInfoLifecycleCall*c,int32_t input_type,uint8_t id)
{
 if(!owns(o,c,10245))return false;
 const MOOriginalPlayerInfoLifecycleOps*l=o->life;void*ctx=l->ctx;
 DO(o,write_local_field,c,true);
 MOOriginalPlayerInfoStringRef empty=0;DO(l,interned_empty_string,c,&empty);if(!empty)return false;
 DO(l,write_ready_context_field,c,empty);
 DO(o,base_object_ctor,c);
 DO(o,write_local_field,c,input_type!=8);
 DO(o,write_player_id_field,c,id);
 return true;
}
static bool local(const MOOriginalPlayerInfoCtorPrefixOps*o,const MOOriginalPlayerInfoLifecycleCall*c,unsigned m,bool invert,bool*out)
{
 if(!out||!owns(o,c,m))return false;
 void*ctx=o->life->ctx;bool x;DO(o,read_local_field,c,&x);*out=invert?!x:x;return true;
}
bool mo_original_player_info_get_is_local(const MOOriginalPlayerInfoCtorPrefixOps*o,const MOOriginalPlayerInfoLifecycleCall*c,bool*out)
{return local(o,c,10263,false,out);}
bool mo_original_player_info_get_is_network(const MOOriginalPlayerInfoCtorPrefixOps*o,const MOOriginalPlayerInfoLifecycleCall*c,bool*out)
{return local(o,c,10264,true,out);}
bool mo_original_player_info_get_player_id(const MOOriginalPlayerInfoCtorPrefixOps*o,const MOOriginalPlayerInfoLifecycleCall*c,uint8_t*out)
{
 if(!out||!owns(o,c,10258))return false;
 void*ctx=o->life->ctx;uint8_t x;DO(o,read_player_id_field,c,&x);*out=x;return true;
}
bool mo_original_player_info_force_player_id(const MOOriginalPlayerInfoCtorPrefixOps*o,const MOOriginalPlayerInfoLifecycleCall*c,uint8_t x)
{
 if(!owns(o,c,10278))return false;
 void*ctx=o->life->ctx;DO(o,write_player_id_field,c,x);return true;
}
#undef DO
