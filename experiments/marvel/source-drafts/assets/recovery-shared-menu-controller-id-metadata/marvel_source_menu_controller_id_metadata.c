#include "marvel_source_menu_controller_id_metadata.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceMenuControllerIdMetadataOps *o)
{return o&&o->base&&o->base->owner&&o->base->owner->lifecycle?o->base->owner->lifecycle->scalar:0;}
/* #19911–36 exact nullable InputActionID field getters/setters;
 * field enum qualification only, no synthesized or activated action. */
bool marvel_source_menu_controller_get_scalar_id(const MarvelSourceMenuControllerIdMetadataOps *o,const MarvelSourceScalarController *c,MarvelSourceMenuScalarIdField f,const MarvelSourceScalarId **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceScalarId *v=0;
    if(!s||!c||!out||f<MARVEL_SOURCE_MENU_ACCEPT||f>MARVEL_SOURCE_MENU_RB||
       !o->read_scalar_id||!o->read_scalar_id(s->ctx,c,f,&v))return false;
    *out=v;return true;
}
bool marvel_source_menu_controller_set_scalar_id(const MarvelSourceMenuControllerIdMetadataOps *o,const MarvelSourceScalarController *c,MarvelSourceMenuScalarIdField f,const MarvelSourceScalarId *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&c&&f>=MARVEL_SOURCE_MENU_ACCEPT&&f<=MARVEL_SOURCE_MENU_RB&&
        o->write_scalar_id&&o->write_scalar_id(s->ctx,c,f,v);
}
/* #19907–10 distinct InputDirectionActionID field references. */
bool marvel_source_menu_controller_get_direction_id(const MarvelSourceMenuControllerIdMetadataOps *o,const MarvelSourceScalarController *c,MarvelSourceMenuDirectionIdField f,const MarvelSourceDirectionId **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceDirectionId *v=0;
    if(!s||!c||!out||f<MARVEL_SOURCE_MENU_MOVE||f>MARVEL_SOURCE_MENU_MOVE_SECONDARY||
       !o->read_direction_id||!o->read_direction_id(s->ctx,c,f,&v))return false;
    *out=v;return true;
}
bool marvel_source_menu_controller_set_direction_id(const MarvelSourceMenuControllerIdMetadataOps *o,const MarvelSourceScalarController *c,MarvelSourceMenuDirectionIdField f,const MarvelSourceDirectionId *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&c&&f>=MARVEL_SOURCE_MENU_MOVE&&f<=MARVEL_SOURCE_MENU_MOVE_SECONDARY&&
        o->write_direction_id&&o->write_direction_id(s->ctx,c,f,v);
}
/* #19939 exact original MenuAction switch. Value7 and all default values
 * construct a fresh actual InputActionID #11585, not null or cached ID.
 * Retained selected fields are returned exactly even null. Metadata only. */
bool marvel_source_menu_controller_get_action_id_from_menu_action(const MarvelSourceMenuControllerIdMetadataOps *o,const MarvelSourceScalarController *c,int32_t action,const MarvelSourceScalarId **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceScalarId *id=0;
    if(!s||!c||!out)return false;
    switch(action){
    case 0:return marvel_source_menu_controller_get_scalar_id(o,c,MARVEL_SOURCE_MENU_ACCEPT,out);
    case 1:return marvel_source_menu_controller_get_scalar_id(o,c,MARVEL_SOURCE_MENU_CANCEL,out);
    case 2:return marvel_source_menu_controller_get_scalar_id(o,c,MARVEL_SOURCE_MENU_PAUSE,out);
    case 3:return marvel_source_menu_controller_get_scalar_id(o,c,MARVEL_SOURCE_MENU_START,out);
    case 4:return marvel_source_menu_controller_get_scalar_id(o,c,MARVEL_SOURCE_MENU_BACK,out);
    case 5:return marvel_source_menu_controller_get_scalar_id(o,c,MARVEL_SOURCE_MENU_X,out);
    case 6:return marvel_source_menu_controller_get_scalar_id(o,c,MARVEL_SOURCE_MENU_Y,out);
    case 8:return marvel_source_menu_controller_get_scalar_id(o,c,MARVEL_SOURCE_MENU_LB,out);
    case 9:return marvel_source_menu_controller_get_scalar_id(o,c,MARVEL_SOURCE_MENU_RB,out);
    default:
        if(!o->id_ctor||!o->id_ctor->base||!o->id_ctor->base->binding||
           !o->id_ctor->base->binding->lookup||
           o->id_ctor->base->binding->lookup->actionset!=o->base->owner||
           !o->reserve_scalar_id||!o->reserve_scalar_id(s->ctx,&id)||!id||
           !marvel_source_input_action_id_ctor(o->id_ctor,id))return false;
        *out=id;return true;
    }
}
