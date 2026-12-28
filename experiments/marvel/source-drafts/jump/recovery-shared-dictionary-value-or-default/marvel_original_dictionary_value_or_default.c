#include "marvel_original_dictionary_value_or_default.h"
static bool typed(MOOriginalGenericValue v,uint64_t expected)
{return expected&&v.type_identity==expected&&(v.null_reference?!v.carrier:v.carrier!=0);}
bool mo_original_helpers_get_value_or_default(const MOOriginalDictionaryGetValueOps*o,const MOOriginalDictionaryGetValueCall*c,MOOriginalGenericValue*out)
{
 if(!o||!c||!c->source_visit||!c->method_spec||!out||!typed(c->key,c->key_type)||!typed(c->default_value,c->value_type)||
  !o->owns_closed_body||!o->owns_closed_body(o->ctx,c,12246))return false;
 if(!c->dictionary)return false;
 bool found;MOOriginalGenericValue value={0};
 if(!o->try_get_value||!o->try_get_value(o->ctx,c,0x0a00075du,&found,&value))return false;
 if(found){if(!typed(value,c->value_type))return false;*out=value;}
 else {*out=c->default_value;}
 return true;
}
