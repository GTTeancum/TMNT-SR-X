#include "marvel_source_direction_id_constructors.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceInputDirectionIdBindingOps *o)
{return o&&o->lookup&&o->lookup->actionset&&o->lookup->actionset->lifecycle?o->lookup->actionset->lifecycle->scalar:0;}
/* #11601–04 direct fields. Actual logical metadata, no resolved handle. */
bool marvel_source_logical_steam_handle_get_action_name(const MarvelSourceLogicalSteamInputHandleOps *o,const MarvelSourceLogicalSteamInputHandle *h,const MarvelSourceInputSetName **out)
{
    const MarvelSourceInputScalarOps *s=o?scalar(o->owner):0;
    const MarvelSourceInputSetName *v=0;
    if(!s||!h||!out||!o->read_action_name||!o->read_action_name(s->ctx,h,&v))return false;
    *out=v;return true;
}
bool marvel_source_logical_steam_handle_set_action_name(const MarvelSourceLogicalSteamInputHandleOps *o,const MarvelSourceLogicalSteamInputHandle *h,const MarvelSourceInputSetName *v)
{const MarvelSourceInputScalarOps *s=o?scalar(o->owner):0;return s&&h&&o->write_action_name&&o->write_action_name(s->ctx,h,v);}
bool marvel_source_logical_steam_handle_get_source(const MarvelSourceLogicalSteamInputHandleOps *o,const MarvelSourceLogicalSteamInputHandle *h,int32_t *out)
{
    const MarvelSourceInputScalarOps *s=o?scalar(o->owner):0;
    int32_t v;
    if(!s||!h||!out||!o->read_handle_source||!o->read_handle_source(s->ctx,h,&v))return false;
    *out=v;return true;
}
bool marvel_source_logical_steam_handle_set_source(const MarvelSourceLogicalSteamInputHandleOps *o,const MarvelSourceLogicalSteamInputHandle *h,int32_t v)
{const MarvelSourceInputScalarOps *s=o?scalar(o->owner):0;return s&&h&&o->write_handle_source&&o->write_handle_source(s->ctx,h,v);}
/* #11607 exact Object, incoming String.ToLower (actual managed culture,
 * no guessed case fold), ActionName store, HandleSource store. Null input
 * fails at callvirt only after Object. Never asks Steam for anything. */
bool marvel_source_logical_steam_handle_ctor(const MarvelSourceLogicalSteamInputHandleOps *o,const MarvelSourceLogicalSteamInputHandle *h,const MarvelSourceInputSetName *name,int32_t source)
{
    const MarvelSourceInputScalarOps *s=o?scalar(o->owner):0;
    const MarvelSourceInputSetName *v=0;
    return s&&h&&o->object_ctor&&o->object_ctor(s->ctx,h)&&name&&
        o->string_to_lower&&o->string_to_lower(s->ctx,name,&v)&&v&&
        marvel_source_logical_steam_handle_set_action_name(o,h,v)&&
        marvel_source_logical_steam_handle_set_source(o,h,source);
}
/* #11595/#11596 original two distinct Vector2.Zero source getter visits and
 * direct constructor field stores, then actual -1.0f deadzone sentinel. */
static bool prefix(const MarvelSourceDirectionIdCtorOps *o,const MarvelSourceDirectionId *id)
{
    const MarvelSourceInputScalarOps *s=o?scalar(o->base):0;
    MarvelSourceDirectionVector z;
    return s&&id&&o->get_vector2_zero&&o->get_vector2_zero(s->ctx,&z)&&
        o->write_previous_direction&&o->write_previous_direction(s->ctx,id,z)&&
        o->get_vector2_zero(s->ctx,&z)&&o->write_current_direction&&o->write_current_direction(s->ctx,id,z)&&
        o->write_deadzone&&o->write_deadzone(s->ctx,id,-1.0f);
}
/* Noarg original never constructs logical handle or binds action itself. */
bool marvel_source_direction_id_ctor(const MarvelSourceDirectionIdCtorOps *o,const MarvelSourceDirectionId *id)
{return prefix(o,id)&&marvel_source_direction_id_base_ctor(o->base,id);}
/* Named original base #11844, then new logical #11607 with ORIGINAL
 * incoming name and source literal3, not repaired current ID string. */
bool marvel_source_direction_id_ctor_string(const MarvelSourceDirectionIdCtorOps *o,const MarvelSourceDirectionId *id,const MarvelSourceInputSetName *name)
{
    const MarvelSourceInputScalarOps *s=o?scalar(o->base):0;
    const MarvelSourceLogicalSteamInputHandle *h=0;
    return s&&prefix(o,id)&&marvel_source_direction_id_base_ctor_string(o->base,id,name)&&
        o->logical_handle&&o->logical_handle->owner==o->base&&o->reserve_logical_handle&&
        o->reserve_logical_handle(s->ctx,&h)&&h&&
        marvel_source_logical_steam_handle_ctor(o->logical_handle,h,name,3)&&
        o->write_logical_handle&&o->write_logical_handle(s->ctx,id,h);
}
