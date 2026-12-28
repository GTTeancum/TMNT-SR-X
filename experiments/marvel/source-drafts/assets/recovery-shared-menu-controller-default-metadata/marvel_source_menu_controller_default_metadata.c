#include "marvel_source_menu_controller_default_metadata.h"
/* #19906 first actual static read. Existing nonnull skips creation/reset,
 * then final static reread. Null creates fresh exact MenuController ctor,
 * publishes static field BEFORE reread and original virtual Reset; final
 * reread returns actual value, even null. No rollback after publication. */
bool marvel_source_menu_controller_get_default(const MarvelSourceMenuControllerDefaultMetadataOps *o,const MarvelSourceScalarController **out)
{
    const MarvelSourceControllerActionSetOps *owner=o&&o->ctor&&o->ctor->base?o->ctor->base->owner:0;
    const MarvelSourceInputScalarOps *s=owner&&owner->lifecycle?owner->lifecycle->scalar:0;
    const MarvelSourceScalarController *c=0;
    if(!s||!out||!o->read_default_field||!o->read_default_field(s->ctx,&c))return false;
    if(!c){
        if(!o->reserve_menu_controller||!o->reserve_menu_controller(s->ctx,&c)||!c||
           !marvel_source_menu_controller_ctor(o->ctor,c)||
           !o->write_default_field||!o->write_default_field(s->ctx,c))return false;
        c=0;
        if(!o->read_default_field(s->ctx,&c)||!c||!o->qualify_menu_reset_body||
           !o->qualify_menu_reset_body(s->ctx,c)||!o->reset||!o->reset->reset||
           !o->reset->reset->metadata||o->reset->reset->metadata->base!=o->ctor->base||
           !marvel_source_menu_controller_reset_ids_composed(o->reset,c))return false;
    }
    c=0;
    if(!o->read_default_field(s->ctx,&c))return false;
    *out=c;return true;
}
