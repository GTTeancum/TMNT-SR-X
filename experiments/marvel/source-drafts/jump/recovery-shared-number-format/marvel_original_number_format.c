#include "marvel_original_number_format.h"
#define DO(name,...) do{if(!o->name||!o->name(o->ctx,__VA_ARGS__))return false;}while(0)
bool mo_original_helpers_get_number_format(const MOOriginalNumberFormatOps*o,const MOOriginalNumberFormatCall*c,MOOriginalNumberFormatRef*out)
{
 if(!o||!c||!c->source_visit||!out||!o->owns_body||!o->owns_body(o->ctx,c,12236))return false;
 const uint32_t field=0x04001de7u;
 MOOriginalNumberFormatRef cached=0;DO(read_number_format_cache,c,field,&cached);
 if(!cached){
  MOOriginalNumberFormatRef culture=0,number=0,cloned=0,typed=0,separator=0;
  DO(get_installed_ui_culture,c,&culture);if(!culture)return false;
  DO(culture_get_number_format,culture,&number);if(!number)return false;
  DO(number_format_clone,number,&cloned);
  DO(cast_number_format_info,cloned,&typed);
  DO(write_number_format_cache,c,field,typed);
  DO(read_number_format_cache,c,field,&cached);
  DO(interned_source_literal,c,0x70001b5bu,&separator);if(!separator||!cached)return false;
  DO(set_number_decimal_separator,cached,separator);
 }
 DO(read_number_format_cache,c,field,&cached);*out=cached;return true;
}
#undef DO
