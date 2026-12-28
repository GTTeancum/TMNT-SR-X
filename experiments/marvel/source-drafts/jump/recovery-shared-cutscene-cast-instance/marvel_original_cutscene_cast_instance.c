#include "marvel_original_cutscene_cast_instance.h"
static bool same(MOOriginalGenericValue a,MOOriginalGenericValue b)
{return a.type_identity==b.type_identity&&a.carrier==b.carrier&&a.null_reference==b.null_reference;}
bool mo_original_cutscene_get_cast_instance(const MOOriginalCutsceneCastInstanceOps*o,const MOOriginalCutsceneCastInstanceCall*c,MOOriginalGenericValue*out)
{
 if(!o||!c||!c->cutscene||!c->source_visit||!c->guid.type_identity||!c->guid.carrier||c->guid.null_reference||!out||
  !o->owns_body||!o->owns_body(o->ctx,c,18796))return false;
 MOOriginalDictionaryRef map=0;
 if(!o->read_casting_map_field||!o->read_casting_map_field(o->ctx,c,0x04002963u,&map))return false;
 MOOriginalDictionaryGetValueCall child={0};
 if(!o->claim_dictionary_child||!o->claim_dictionary_child(o->ctx,c,map,0x0008,0x2b000402u,0x01000063u,0x02000bdcu,&child)||
  child.dictionary!=map||!child.source_visit||child.method_spec!=0x2b000402u||child.key_type!=c->guid.type_identity||!same(child.key,c->guid)||
  !child.value_type||child.default_value.type_identity!=child.value_type||!child.default_value.null_reference||child.default_value.carrier)return false;
 return mo_original_helpers_get_value_or_default(o->dictionary,&child,out);
}
