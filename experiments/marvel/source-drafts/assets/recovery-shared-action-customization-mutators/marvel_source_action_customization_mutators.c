#include "marvel_source_action_customization_mutators.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceActionCustomizationMutatorOps *o)
{
    return o && o->defaults && o->defaults->bindings && o->defaults->bindings->owner &&
        o->defaults->bindings->owner->lifecycle ?
        o->defaults->bindings->owner->lifecycle->scalar : 0;
}
/* #11780 actual list Add then true reset field. Null item is legal List.Add. */
bool marvel_source_action_add_customization(const MarvelSourceActionCustomizationMutatorOps *o,const MarvelSourceScalarAction *a,int32_t b,const MarvelSourceDirectionInputData *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceDirectionInputs *list=0;
    return s && a && marvel_source_action_get_custom_inputs(o->defaults->bindings,a,b,&list) &&
        list && o->add && o->add(s->ctx,list,v) &&
        o->defaults->bindings->owner->lifecycle->set_was_just_reset &&
        o->defaults->bindings->owner->lifecycle->set_was_just_reset(s->ctx,a,true);
}
/* #11781 actual enumerable, same Add per item, finally disposes nonnull.
 * Prior source writes survive any later callback failure. */
bool marvel_source_action_add_customizations(const MarvelSourceActionCustomizationMutatorOps *o,const MarvelSourceScalarAction *a,int32_t b,const MarvelSourceInputEnumerable *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    MarvelSourceInputCustomizationEnumerator *e=0;
    bool ok=true,more;
    if(!s||!a||!v||!o->begin||!o->begin(s->ctx,v,&e)||!e)return false;
    for(;;){
        const MarvelSourceDirectionInputData *item=0;
        if(!o->move||!o->move(s->ctx,e,&more)){ok=false;break;}
        if(!more)break;
        if(!o->current||!o->current(s->ctx,e,&item)||
           !marvel_source_action_add_customization(o,a,b,item)){ok=false;break;}
    }
    if(!o->dispose||!o->dispose(s->ctx,e))ok=false;
    return ok;
}
/* #11782/#11783 capture actual default controller's type and actual manager
 * button type once, then direct clear followed by the matching Add overload.
 * Genuine null default host/controller is source no-op. */
static bool replace(const MarvelSourceActionCustomizationMutatorOps *o,const MarvelSourceScalarAction *a,const MarvelSourceDirectionInputData *v,const MarvelSourceInputEnumerable *vs,bool many)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceScalarController *c=0;
    const MarvelSourceInputManager *m=0;
    int32_t t,b;
    if(!s||!a||!marvel_source_action_get_default_controller(o->defaults,&c))return false;
    if(!c)return true;
    if(!s->get_controller_type||!s->get_controller_type(s->ctx,c,&t)||
       !o->defaults->bindings->owner->get_manager_singleton||
       !o->defaults->bindings->owner->get_manager_singleton(s->ctx,&m)||!m||
       !o->defaults->bindings->get_button_type||
       !o->defaults->bindings->get_button_type(s->ctx,m,t,&b)||
       !marvel_source_action_clear_custom_inputs(o->defaults->bindings,a,b))return false;
    if(many)return marvel_source_action_add_customizations(o,a,b,vs);
    return marvel_source_action_add_customization(o,a,b,v);
}
bool marvel_source_action_replace_customization(const MarvelSourceActionCustomizationMutatorOps *o,const MarvelSourceScalarAction *a,const MarvelSourceDirectionInputData *v)
{return replace(o,a,v,0,false);}
bool marvel_source_action_replace_customizations(const MarvelSourceActionCustomizationMutatorOps *o,const MarvelSourceScalarAction *a,const MarvelSourceInputEnumerable *v)
{return replace(o,a,0,v,true);}
