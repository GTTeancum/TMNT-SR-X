#include "marvel_source_scalar_logical_handle_update.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceScalarLogicalHandleUpdateOps *o)
{return o&&o->binding&&o->binding->lookup&&o->binding->lookup->actionset&&o->binding->lookup->actionset->lifecycle?o->binding->lookup->actionset->lifecycle->scalar:0;}
bool marvel_source_scalar_update_logical_handle(const MarvelSourceScalarLogicalHandleUpdateOps *o,const MarvelSourceScalarId *id)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceLogicalSteamInputHandle *h=0;
    const MarvelSourceInputSetName *name=0,*lower=0,*alternate=0;
    const MarvelSourceScalarAction *a=0;
    const MarvelSourceInputActionNameModifierMap *map=0;
    bool empty,has_alt=false,contains;
    if(!s||!id||!o->read_logical_handle||!o->read_logical_handle(s->ctx,id,&h))return false;
    if(h)return true;
    if(!o->get_is_empty||!o->get_is_empty(s->ctx,id,&empty))return false;
    if(empty)return true;
    if(!o->logical_handle||o->logical_handle->owner!=o->binding->lookup->actionset||
       !o->binding->lookup->read_id_name||!o->binding->lookup->read_id_name(s->ctx,id,&name)||!name||
       !o->logical_handle->string_to_lower||!o->logical_handle->string_to_lower(s->ctx,name,&lower)||!lower||
       !s->read_id_action||!s->read_id_action(s->ctx,id,&a))return false;
    /* Actual Action field read again for alternate existence and third time
     * for actual alternate value, preserving original repeated reads. */
    if(a){
        a=0;
        if(!s->read_id_action(s->ctx,id,&a)||!a||!o->get_alternate_action_name||
           !o->get_alternate_action_name(s->ctx,a,&alternate)||
           !o->string_is_null_or_empty||!o->string_is_null_or_empty(s->ctx,alternate,&empty))return false;
        if(!empty){
            a=0;alternate=0;
            if(!s->read_id_action(s->ctx,id,&a)||!a||
               !o->get_alternate_action_name(s->ctx,a,&alternate)||!alternate||
               !o->logical_handle->string_to_lower(s->ctx,alternate,&lower)||!lower)return false;
            has_alt=true;
        }
    }
    /* No alternate: exact current ActionNameModifiers dictionary,
     * ContainsKey then prioritized literal substring checks. */
    if(!has_alt){
        if(!o->read_modifier_map||!o->read_modifier_map(s->ctx,&map)||!map||
           !o->map_contains||!o->map_contains(s->ctx,map,lower,&contains))return false;
        if(contains){
            for(int32_t i=0;i<4;++i){
                if(!o->string_contains_literal||
                   !o->string_contains_literal(s->ctx,lower,(MarvelSourceInputModifierLiteral)i,&contains))return false;
                if(contains){
                    if(!o->write_modifier||!o->write_modifier(s->ctx,id,i+1))return false;
                    break;
                }
            }
            /* Original dictionary reread before indexer, even if none
             * of the four strings matched. No default modifier write. */
            map=0;
            if(!o->read_modifier_map(s->ctx,&map)||!map||!o->map_get_item||
               !o->map_get_item(s->ctx,map,lower,&name))return false;
            lower=name;
        }
    }
    /* Exact shared #11607 logical constructor will itself evaluate actual
     * String.ToLower again, then parent field published. No actual handle. */
    return o->reserve_logical_handle&&o->reserve_logical_handle(s->ctx,&h)&&h&&
        marvel_source_logical_steam_handle_ctor(o->logical_handle,h,lower,3)&&
        o->write_logical_handle&&o->write_logical_handle(s->ctx,id,h);
}
