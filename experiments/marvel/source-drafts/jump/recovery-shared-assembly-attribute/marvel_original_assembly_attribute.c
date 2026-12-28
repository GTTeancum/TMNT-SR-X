#include "marvel_original_assembly_attribute.h"
#define DO(name,...) do{if(!o->name||!o->name(o->ctx,__VA_ARGS__))return false;}while(0)
bool mo_original_assembly_info_get_assembly_attribute(const MOOriginalAssemblyAttributeOps*o,const MOOriginalAssemblyAttributeCall*c,MOOriginalAssemblyMetadataRef*out)
{
 if(!o||!c||!c->source_visit||!c->type_handle||!out||!o->owns_closed_generic_body||!o->owns_closed_generic_body(o->ctx,c,9909))return false;
 MOOriginalAssemblyMetadataRef type=0,attribute=0,typed=0,boxed=0,str=0;
 DO(type_from_handle,c,c->type_handle,&type);if(!type)return false;
 DO(get_custom_attribute,c,c->assembly,type,&attribute);
 DO(unbox_any_t,c,attribute,c->type_handle,&typed);
 DO(box_t,c,typed,c->type_handle,&boxed);
 if(boxed){
  if(!c->selector)return false;
  DO(invoke_selector,c,c->selector,typed,&str);
 }else{
  DO(interned_empty_string,c,&str);if(!str)return false;
 }
 *out=str;return true;
}
#undef DO
