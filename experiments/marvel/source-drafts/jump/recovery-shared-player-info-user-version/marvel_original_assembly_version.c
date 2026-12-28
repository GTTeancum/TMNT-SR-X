#include "marvel_original_assembly_version.h"
static bool own(const MOOriginalAssemblyVersionOps*o,const MOOriginalAssemblyMetadataCall*c,unsigned m)
{return o&&c&&c->assembly&&c->source_visit&&o->owns_body&&o->owns_body(o->ctx,c,m);}
#define DO(name,...) do{if(!o->name||!o->name(o->ctx,__VA_ARGS__))return false;}while(0)
bool mo_original_assembly_info_version(const MOOriginalAssemblyVersionOps*o,const MOOriginalAssemblyMetadataCall*c,MOOriginalAssemblyMetadataRef*out)
{
 if(!out||!own(o,c,9903))return false;
 MOOriginalAssemblyMetadataRef name=0,version=0;
 DO(get_assembly_name,c,&name);if(!name)return false;
 DO(assembly_name_version,name,&version);*out=version;return true;
}
bool mo_original_assembly_info_version_revision(const MOOriginalAssemblyVersionOps*o,const MOOriginalAssemblyMetadataCall*c,MOOriginalAssemblyMetadataRef*out)
{
 if(!out||!own(o,c,9908))return false;
 MOOriginalAssemblyMetadataCall child={0};DO(claim_version_child,c,0x0001,9903,&child);
 if(child.assembly!=c->assembly||!child.source_visit||child.source_visit==c->source_visit)return false;
 MOOriginalAssemblyMetadataRef version=0,str=0;int32_t revision;
 if(!mo_original_assembly_info_version(o,&child,&version)||!version)return false;
 DO(get_version_revision,version,&revision);DO(int32_to_string,revision,&str);if(!str)return false;
 *out=str;return true;
}
#undef DO
