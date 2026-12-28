#include "marvel_source_input_manager_static_metadata.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceInputManagerStaticMetadataOps *o)
{return o&&o->owner&&o->owner->lifecycle?o->owner->lifecycle->scalar:0;}
/* #11621 actual shared static ActionNameModifiers field; no map creation
 * on getter and no inferred entries. Reuse prior #11587 map-read provider. */
bool marvel_source_input_manager_get_action_name_modifiers(const MarvelSourceInputManagerStaticMetadataOps *o,const MarvelSourceInputActionNameModifierMap **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputActionNameModifierMap *m=0;
    if(!s||!out||!o->modifier_update||!o->modifier_update->binding||
       !o->modifier_update->binding->lookup||o->modifier_update->binding->lookup->actionset!=o->owner||
       !o->modifier_update->read_modifier_map||!o->modifier_update->read_modifier_map(s->ctx,&m))return false;
    *out=m;return true;
}
/* #11622 sole static map reference store, including actual null. */
bool marvel_source_input_manager_set_action_name_modifiers(const MarvelSourceInputManagerStaticMetadataOps *o,const MarvelSourceInputActionNameModifierMap *m)
{const MarvelSourceInputScalarOps *s=scalar(o);return s&&o->write_modifier_dictionary&&o->write_modifier_dictionary(s->ctx,m);}
/* #11639 exact static ctor: direct literal 0 to retained
 * ControllerTakenOver enum field, then original new Dictionary<String,
 * String> and static ActionNameModifiers field store. Neither hardware
 * input manager instance ctor nor actual source registration here. */
bool marvel_source_input_manager_static_ctor(const MarvelSourceInputManagerStaticMetadataOps *o)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputActionNameModifierMap *m=0;
    return s&&o->write_controller_taken_over_field&&o->write_controller_taken_over_field(s->ctx,0)&&
        o->construct_modifier_dictionary&&o->construct_modifier_dictionary(s->ctx,&m)&&m&&
        o->write_modifier_dictionary&&o->write_modifier_dictionary(s->ctx,m);
}
/* #12001 original actual static input manager singleton field only. */
bool marvel_source_input_manager_base_get_singleton(const MarvelSourceInputManagerStaticMetadataOps *o,const MarvelSourceInputManager **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputManager *m=0;
    if(!s||!out||!o->owner->get_manager_singleton||!o->owner->get_manager_singleton(s->ctx,&m))return false;
    *out=m;return true;
}
