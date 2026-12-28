#include "marvel_source_menu_controller_named_id_composition.h"
bool marvel_source_input_action_id_ctor_string_logical(const MarvelSourceInputActionIdCtorOps *ctor,const MarvelSourceScalarLogicalHandleUpdateOps *update,const MarvelSourceScalarId *id,const MarvelSourceInputSetName *name)
{
    return ctor&&ctor->base&&update&&ctor->base->binding==update->binding&&
        marvel_source_input_action_id_ctor_named_prefix(ctor,id,name)&&
        marvel_source_scalar_update_logical_handle(update,id);
}
static const MarvelSourceInputScalarOps *source(const MarvelSourceMenuNamedIdCompositionOps *o)
{
    const MarvelSourceControllerActionSetOps *owner=o&&o->reset&&o->reset->metadata&&o->reset->metadata->base?
        o->reset->metadata->base->owner:0;
    if(!owner||!owner->lifecycle||!o->direction||!o->direction->base||
       !o->direction->base->lookup||o->direction->base->lookup->actionset!=owner||
       !o->scalar||o->reset->metadata->id_ctor!=o->scalar||!o->scalar->base||
       !o->scalar->base->binding||!o->scalar->base->binding->lookup||
       o->scalar->base->binding->lookup->actionset!=owner||
       !o->logical_update||o->logical_update->binding!=o->scalar->base->binding)return 0;
    return owner->lifecycle->scalar;
}
typedef struct ConstructorContext {const MarvelSourceMenuNamedIdCompositionOps *ops;} ConstructorContext;
static bool construct_direction(void *ctx,const MarvelSourceInputSetName *name,const MarvelSourceDirectionId **out)
{
    const MarvelSourceMenuNamedIdCompositionOps *o=((const ConstructorContext*)ctx)->ops;
    const MarvelSourceInputScalarOps *s=source(o);
    const MarvelSourceDirectionId *id=0;
    if(!s||!out||!o->reserve_direction_id||!o->reserve_direction_id(s->ctx,&id)||!id||
       !marvel_source_direction_id_ctor_string(o->direction,id,name))return false;
    *out=id;return true;
}
static bool construct_scalar(void *ctx,const MarvelSourceInputSetName *name,const MarvelSourceScalarId **out)
{
    const MarvelSourceMenuNamedIdCompositionOps *o=((const ConstructorContext*)ctx)->ops;
    const MarvelSourceInputScalarOps *s=source(o);
    const MarvelSourceScalarId *id=0;
    if(!s||!out||!o->reserve_scalar_id||!o->reserve_scalar_id(s->ctx,&id)||!id||
       !marvel_source_input_action_id_ctor_string_logical(o->scalar,o->logical_update,id,name))return false;
    *out=id;return true;
}
bool marvel_source_menu_controller_reset_ids_composed(const MarvelSourceMenuNamedIdCompositionOps *o,const MarvelSourceScalarController *c)
{
    ConstructorContext ctx={o};
    return source(o)&&marvel_source_menu_controller_reset_ids_with_constructors(o->reset,c,&ctx,construct_direction,construct_scalar);
}
