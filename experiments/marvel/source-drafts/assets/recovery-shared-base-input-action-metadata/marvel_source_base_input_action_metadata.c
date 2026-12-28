#include "marvel_source_base_input_action_metadata.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceBaseInputActionMetadataOps *o)
{return o&&o->base&&o->base->owner&&o->base->owner->lifecycle?o->base->owner->lifecycle->scalar:0;}
/* #11755 capture event handler once; null short-circuit before new args. */
bool marvel_source_base_input_action_notify(const MarvelSourceBaseInputActionMetadataOps *o,const MarvelSourceBaseInputAction *a,const MarvelSourceInputSetName *p)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputActionChangedHandler *h=0;
    const MarvelSourceInputActionChangedArgs *args=0;
    if(!s||!a||!o->read_property_changed||!o->read_property_changed(s->ctx,a,&h))return false;
    return !h||(o->construct_args&&o->construct_args(s->ctx,p,&args)&&args&&
        o->invoke&&o->invoke(s->ctx,h,a,args));
}
static bool property(const MarvelSourceBaseInputActionMetadataOps *o,const MarvelSourceBaseInputAction *a,MarvelSourceBaseInputProperty p)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputSetName *v=0;
    return s&&o->get_property_literal&&o->get_property_literal(s->ctx,p,&v)&&v&&
        marvel_source_base_input_action_notify(o,a,v);
}
/* #11746 writes original name; captures actual LocID, evaluates String.Concat
 * even if LocID is null, then virtual set_ID, then Name notification. */
bool marvel_source_base_input_action_set_name(const MarvelSourceBaseInputActionMetadataOps *o,const MarvelSourceBaseInputAction *a,const MarvelSourceInputSetName *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputActionLocId *id=0;
    const MarvelSourceInputSetName *loc_name=0;
    return s&&a&&o->write_name&&o->write_name(s->ctx,a,v)&&
        o->read_name_loc_id&&o->read_name_loc_id(s->ctx,a,&id)&&
        o->concat_input_name&&o->concat_input_name(s->ctx,v,&loc_name)&&loc_name&&
        id&&o->virtual_set_loc_id&&o->virtual_set_loc_id(s->ctx,id,loc_name)&&
        property(o,a,MARVEL_SOURCE_BASE_INPUT_NAME);
}
/* #11749/#11751 direct write then exact source notification (glyph name
 * literal differs from alternate field name, intentionally). */
bool marvel_source_base_input_action_set_type(const MarvelSourceBaseInputActionMetadataOps *o,const MarvelSourceBaseInputAction *a,int32_t v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&a&&o->write_type&&o->write_type(s->ctx,a,v)&&property(o,a,MARVEL_SOURCE_BASE_INPUT_ACTION_TYPE);
}
bool marvel_source_base_input_action_set_alternate(const MarvelSourceBaseInputActionMetadataOps *o,const MarvelSourceBaseInputAction *a,const MarvelSourceInputSetName *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&a&&o->write_alternate&&o->write_alternate(s->ctx,a,v)&&property(o,a,MARVEL_SOURCE_BASE_INPUT_ALTERNATE_GLYPH_NAME);
}
#define GETTER(fn,field,T) \
bool fn(const MarvelSourceBaseInputActionMetadataOps *o,const MarvelSourceBaseInputAction *a,T *out) \
{const MarvelSourceInputScalarOps *s=scalar(o);T v=0; \
 if(!s||!a||!out||!o->field||!o->field(s->ctx,a,&v))return false; \
 *out=v;return true;}
GETTER(marvel_source_base_input_action_get_name,read_name,const MarvelSourceInputSetName *)
GETTER(marvel_source_base_input_action_get_name_loc_id,read_name_loc_id,const MarvelSourceInputActionLocId *)
GETTER(marvel_source_base_input_action_get_type,read_type,int32_t)
GETTER(marvel_source_base_input_action_get_alternate,read_alternate,const MarvelSourceInputSetName *)
