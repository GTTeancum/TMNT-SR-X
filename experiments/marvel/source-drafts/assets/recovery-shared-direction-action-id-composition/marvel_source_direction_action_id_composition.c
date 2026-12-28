#include "marvel_source_direction_action_id_composition.h"
static const MarvelSourceDirectionActionSetBindingOps *binding(const MarvelSourceDirectionActionIdCompositionOps *o)
{return o&&o->action&&o->action->direction?o->action->direction->binding:0;}
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceDirectionActionIdCompositionOps *o)
{
    const MarvelSourceDirectionActionSetBindingOps *b=binding(o);
    const MarvelSourceInputIdBindingOps *id=b?b->scalar_binding:0;
    if(!id||!id->lookup||!id->lookup->actionset||!id->lookup->actionset->lifecycle||
       !o->id||!o->id->base||o->id->base->binding!=id||
       !o->action->base||o->action->base->owner!=id->lookup->actionset)return 0;
    const MarvelSourceInputScalarOps *s=id->lookup->actionset->lifecycle->scalar;
    return s&&b->direction&&b->direction->ctx==s->ctx?s:0;
}
typedef struct AxisContext {const MarvelSourceDirectionActionIdCompositionOps *o;} AxisContext;
/* Same actual reserved reference through qualified axis/scalar view,
 * no unchecked C cast, new synthetic ID or duplicate constructor. */
static bool construct(const AxisContext *c,const MarvelSourceInputSetName *name,bool named,const MarvelSourceDirectionScalarId **out)
{
    const MarvelSourceDirectionActionIdCompositionOps *o=c->o;
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceDirectionScalarId *axis=0;
    const MarvelSourceScalarId *id=0;
    if(!s||!out||!o->reserve_axis_id||!o->reserve_axis_id(s->ctx,&axis)||!axis||
       !binding(o)->qualify_axis_id||!binding(o)->qualify_axis_id(s->ctx,axis,&id)||!id)return false;
    if(named){
        if(!o->logical_update||o->logical_update->binding!=binding(o)->scalar_binding||
           !marvel_source_input_action_id_ctor_string_logical(o->id,o->logical_update,id,name))return false;
    }else if(!marvel_source_input_action_id_ctor(o->id,id))return false;
    *out=axis;return true;
}
static bool noarg(void *ctx,const MarvelSourceDirectionScalarId **out)
{return construct(ctx,0,false,out);}
static bool named(void *ctx,const MarvelSourceInputSetName *name,const MarvelSourceDirectionScalarId **out)
{return construct(ctx,name,true,out);}
bool marvel_source_direction_action_ctor_composed(const MarvelSourceDirectionActionIdCompositionOps *o,const MarvelSourceDirectionAction *a)
{AxisContext c={o};return scalar(o)&&marvel_source_direction_action_ctor_with_noarg(o->action,a,&c,noarg);}
bool marvel_source_recordable_direction_action_ctor_composed(const MarvelSourceDirectionActionIdCompositionOps *o,const MarvelSourceDirectionAction *a)
{return marvel_source_direction_action_ctor_composed(o,a);}
bool marvel_source_direction_action_init_actions_composed(const MarvelSourceDirectionActionIdCompositionOps *o,const MarvelSourceDirectionAction *a)
{AxisContext c={o};return scalar(o)&&marvel_source_direction_action_init_actions_with_ctor(o->action->direction,a,&c,named);}
bool marvel_source_direction_action_virtual_init_composed(const MarvelSourceDirectionActionIdCompositionOps *o,const MarvelSourceDirectionAction *a)
{AxisContext c={o};return scalar(o)&&marvel_source_direction_action_virtual_init_with_ctor(o->action->direction,a,&c,named);}
bool marvel_source_direction_action_set_actions_composed(const MarvelSourceDirectionActionIdCompositionOps *o,const MarvelSourceDirectionAction *a,const MarvelSourceDirectionActionNameArray *arr)
{AxisContext c={o};return scalar(o)&&marvel_source_direction_action_set_actions_with_ctor(o->action,a,arr,&c,named);}
