#include "marvel_source_input_id_provider_metadata.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceInputIdProviderMetadataOps *o)
{return o&&o->binding&&o->binding->lookup&&o->binding->lookup->actionset&&o->binding->lookup->actionset->lifecycle?o->binding->lookup->actionset->lifecycle->scalar:0;}
/* #11829/30/31 exact direct retained fields and nonnull validity. */
bool marvel_source_scalar_id_get_action(const MarvelSourceInputIdProviderMetadataOps *o,const MarvelSourceScalarId *id,const MarvelSourceScalarAction **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceScalarAction *a=0;
    if(!s||!id||!out||!s->read_id_action||!s->read_id_action(s->ctx,id,&a))return false;
    *out=a;return true;
}
bool marvel_source_scalar_id_get_valid(const MarvelSourceInputIdProviderMetadataOps *o,const MarvelSourceScalarId *id,bool *out)
{const MarvelSourceScalarAction *a=0;if(!out||!marvel_source_scalar_id_get_action(o,id,&a))return false;*out=a!=0;return true;}
bool marvel_source_scalar_id_get_set(const MarvelSourceInputIdProviderMetadataOps *o,const MarvelSourceScalarId *id,const MarvelSourceInputActionSet **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputActionSet *a=0;
    if(!s||!id||!out||!o->read_set||!o->read_set(s->ctx,id,&a))return false;
    *out=a;return true;
}
/* #11845/46 exact distinct direction field; same typed source owner. */
bool marvel_source_direction_id_get_action(const MarvelSourceInputIdProviderMetadataOps *o,const MarvelSourceDirectionId *id,const MarvelSourceDirectionAction **out)
{
    const MarvelSourceDirectionAction *a=0;
    if(!scalar(o)||!id||!out||!o->direction||!o->direction->read_direction_action||
       !o->direction->read_direction_action(o->direction->ctx,id,&a))return false;
    *out=a;return true;
}
bool marvel_source_direction_id_get_valid(const MarvelSourceInputIdProviderMetadataOps *o,const MarvelSourceDirectionId *id,bool *out)
{const MarvelSourceDirectionAction *a=0;if(!out||!marvel_source_direction_id_get_action(o,id,&a))return false;*out=a!=0;return true;}
/* #11842 original new List<String>, actual Set read and null check,
 * independent Set reread then Actions enum, append exact Name including
 * null. Dispose; no sort, duplicate removal or inferred fallback. */
bool marvel_source_scalar_id_get_values(const MarvelSourceInputIdProviderMetadataOps *o,const MarvelSourceScalarId *id,MarvelSourceInputIdValueList **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    MarvelSourceInputIdValueList *values=0;
    const MarvelSourceInputActionSet *set=0;
    const MarvelSourceInputActionCollection *actions=0;
    MarvelSourceInputActionEnumerator *en=0;
    bool ok=false,more;
    if(!s||!id||!out||!o->construct_values||!o->construct_values(s->ctx,&values)||!values||
       !marvel_source_scalar_id_get_set(o,id,&set))return false;
    if(!set){*out=values;return true;}
    const MarvelSourceControllerActionSetOps *owner=o->binding->lookup->actionset;
    if(!marvel_source_scalar_id_get_set(o,id,&set)||!set||!owner->get_actions||
       !owner->get_actions(s->ctx,set,&actions)||!actions||!owner->begin_actions||
       !owner->begin_actions(s->ctx,actions,&en)||!en)return false;
    for(;;){
        const MarvelSourceScalarAction *a=0;
        const MarvelSourceInputSetName *name=0;
        if(!owner->move_next_action||!owner->move_next_action(s->ctx,en,&more))break;
        if(!more){ok=true;break;}
        if(!owner->current_action||!owner->current_action(s->ctx,en,&a)||!a||
           !o->binding->lookup->get_scalar_name||!o->binding->lookup->get_scalar_name(s->ctx,a,&name)||
           !o->add_value||!o->add_value(s->ctx,values,name))break;
    }
    if(!owner->dispose_actions||!owner->dispose_actions(s->ctx,en)||!ok)return false;
    *out=values;return true;
}
/* #11850 new original named InputActionID first, THEN source isinst and
 * conditional cast, old actual Set copy into same fresh ID via #11832.
 * The fresh constructor's Action is not rebound by this Set copy. */
bool marvel_source_input_id_provider_create(const MarvelSourceInputIdProviderMetadataOps *o,const MarvelSourceInputIdProvider *p,const MarvelSourceGenericCollectionId *old,const MarvelSourceInputSetName *name,const MarvelSourceScalarId **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceScalarId *id=0,*previous=0;
    const MarvelSourceInputActionSet *set=0;
    bool typed;
    if(!s||!p||!out||!o->ctor||!o->ctor->base||o->ctor->base->binding!=o->binding||
       !o->logical_update||o->logical_update->binding!=o->binding||
       !o->reserve_scalar_id||!o->reserve_scalar_id(s->ctx,&id)||!id||
       !marvel_source_input_action_id_ctor_string_logical(o->ctor,o->logical_update,id,name)||
       !o->is_input_action_id||!o->is_input_action_id(s->ctx,old,&typed))return false;
    if(typed&&(!o->cast_input_action_id||!o->cast_input_action_id(s->ctx,old,&previous)||!previous||
        !marvel_source_scalar_id_get_set(o,previous,&set)||
        !marvel_source_scalar_id_set_set(o->binding,id,set)))return false;
    *out=id;return true;
}
/* #11851 null produces new empty List; nonnull actual cast then original
 * source GetValues. Wrong type is failure, not empty. */
bool marvel_source_input_id_provider_get_values(const MarvelSourceInputIdProviderMetadataOps *o,const MarvelSourceInputIdProvider *p,const MarvelSourceGenericCollectionId *id,MarvelSourceInputIdValueList **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceScalarId *a=0;
    MarvelSourceInputIdValueList *values=0;
    if(!s||!p||!out)return false;
    if(id){
        if(!o->cast_input_action_id||!o->cast_input_action_id(s->ctx,id,&a)||!a)return false;
        return marvel_source_scalar_id_get_values(o,a,out);
    }
    if(!o->construct_values||!o->construct_values(s->ctx,&values)||!values)return false;
    *out=values;return true;
}
/* #11852 actual Type.GetTypeFromHandle(InputActionID) then Type.IsAssignableFrom. */
bool marvel_source_input_id_provider_is_type_supported(const MarvelSourceInputIdProviderMetadataOps *o,const MarvelSourceInputIdProvider *p,const MarvelSourceInputIdRuntimeType *t,bool *out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputIdRuntimeType *a=0;
    bool v;
    if(!s||!p||!out||!o->get_input_action_id_type||!o->get_input_action_id_type(s->ctx,&a)||!a||
       !o->is_assignable_from||!o->is_assignable_from(s->ctx,a,t,&v))return false;
    *out=v;return true;
}
/* #11853 base #9177 then actual Object ctor: no fields or event. */
bool marvel_source_input_id_provider_ctor(const MarvelSourceInputIdProviderMetadataOps *o,const MarvelSourceInputIdProvider *p)
{const MarvelSourceInputScalarOps *s=scalar(o);return s&&p&&o->object_ctor_provider&&o->object_ctor_provider(s->ctx,p);}
