#include "marvel_original_player_info_user_version.h"
#define DO(name,...) do{if(!o->name||!o->name(ctx,__VA_ARGS__))return false;}while(0)
bool mo_original_player_info_get_user_version(const MOOriginalPlayerInfoUserVersionOps*o,const MOOriginalPlayerInfoLifecycleCall*c,int32_t*out)
{
 if(!o||!o->local||!o->local->life||!c||!c->info||!c->source_visit||!out)return false;
 const MOOriginalPlayerInfoLifecycleOps*l=o->local->life;void*ctx=l->ctx;
 if(!l->owns_body||!l->owns_body(ctx,c,10261))return false;
 MOOriginalPlayerInfoLifecycleCall sub={0};DO(claim_local_getter,c,0x0001,10263,&sub);
 bool local;if(sub.info!=c->info||!sub.source_visit||sub.source_visit==c->source_visit||!mo_original_player_info_get_is_local(o->local,&sub,&local))return false;
 int32_t v;
 if(!local){DO(read_version_field,c,&v);*out=v;return true;}
 MOOriginalAssemblyMetadataRef assembly=0,str=0;DO(get_entry_assembly,c,&assembly);if(!assembly)return false;
 MOOriginalAssemblyMetadataCall a={0};DO(claim_version_revision,c,assembly,0x000d,9908,&a);
 if(a.assembly!=assembly||!a.source_visit||a.source_visit==c->source_visit||a.source_visit==sub.source_visit||!mo_original_assembly_info_version_revision(o->assembly,&a,&str))return false;
 DO(convert_string_to_int32,str,&v);*out=v;return true;
}
#undef DO
