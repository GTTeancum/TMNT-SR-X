#include "marvel_source_controller_base_metadata.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceControllerBaseMetadataOps *o)
{return o&&o->owner&&o->owner->lifecycle?o->owner->lifecycle->scalar:0;}
/* #19882 actual retained ActiveSet getter. #19883 sole field write;
 * Controller activation is not part of this setter. */
bool marvel_source_controller_get_active_set(const MarvelSourceControllerBaseMetadataOps *o,const MarvelSourceScalarController *c,const MarvelSourceInputSetName **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputSetName *v=0;
    if(!s||!c||!out||!o->owner->get_active_set||!o->owner->get_active_set(s->ctx,c,&v))return false;
    *out=v;return true;
}
bool marvel_source_controller_set_active_set(const MarvelSourceControllerBaseMetadataOps *o,const MarvelSourceScalarController *c,const MarvelSourceInputSetName *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&c&&o->write_active_set_field&&o->write_active_set_field(s->ctx,c,v);
}
/* #19893 literal Menu backing-field store before inherited Object ctor.
 * No activation, hardware handle, input type, notification or manager call. */
bool marvel_source_controller_base_ctor(const MarvelSourceControllerBaseMetadataOps *o,const MarvelSourceScalarController *c)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputSetName *v=0;
    return s&&c&&o->get_menu_literal&&o->get_menu_literal(s->ctx,&v)&&v&&
        o->write_active_set_field&&o->write_active_set_field(s->ctx,c,v)&&
        o->object_ctor&&o->object_ctor(s->ctx,c);
}
/* #19872 direct field read. This is the base implementation, not a
 * substitute for other original overrides. */
bool marvel_source_controller_base_get_type(const MarvelSourceControllerBaseMetadataOps *o,const MarvelSourceScalarController *c,int32_t *out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    int32_t v;
    if(!s||!c||!out||!o->read_input_type_field||!o->read_input_type_field(s->ctx,c,&v))return false;
    *out=v;return true;
}
/* #19873 literal zero on genuine base body only. No inferred device type. */
bool marvel_source_controller_base_get_button_type(const MarvelSourceControllerBaseMetadataOps *o,const MarvelSourceScalarController *c,int32_t *out)
{
    if(!scalar(o)||!c||!out)return false;
    *out=0;return true;
}
