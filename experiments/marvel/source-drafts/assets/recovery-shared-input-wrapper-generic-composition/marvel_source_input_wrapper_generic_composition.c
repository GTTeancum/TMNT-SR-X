#include "marvel_source_input_wrapper_generic_composition.h"
static const MarvelSourceInputScalarOps *action_scalar(const MarvelSourceInputWrapperGenericCompositionOps *o)
{
    const MarvelSourceInputActionCtorOps *a=o?o->action:0;
    return a&&a->base&&a->base->owner&&a->bindings&&a->bindings->owner==a->base->owner&&a->base->owner->lifecycle?
        a->base->owner->lifecycle->scalar:0;
}
static const MarvelSourceInputScalarOps *set_scalar(const MarvelSourceInputWrapperGenericCompositionOps *o)
{
    const MarvelSourceInputActionLookupOps *l=o&&o->set&&o->set->membership?o->set->membership->lookup:0;
    return l&&l->actionset&&l->actionset->lifecycle?l->actionset->lifecycle->scalar:0;
}
typedef struct WrapperContext {const MarvelSourceInputWrapperGenericCompositionOps *o;const MarvelSourceInputScalarOps *s;} WrapperContext;
static bool generic_valid(const WrapperContext *c,const MarvelSourceJsonObservableCollectionOps *g)
{return c&&c->s&&g&&g->ctx==c->s->ctx&&g->type;}
/* All three exact original closed generic newobj and view paths share
 * one #17396/#17399 implementation. Typed bridge is representational
 * qualification only; actual input-specific field types remain distinct. */
#define BRIDGE(make,get,Typed,View,member,reserve,qualify,qual_view) \
static bool make(void *ctx,const Typed **out) \
{const WrapperContext *c=ctx;const MarvelSourceInputWrapperGenericCompositionOps *o=c->o; \
 const MarvelSourceJsonObservableCollectionOps *g=o->member;const Typed *w=0;const MarvelSourceObservableCollection *generic=0; \
 if(!out||!generic_valid(c,g)||!o->reserve||!o->reserve(c->s->ctx,&w)||!w||!o->qualify|| \
    !o->qualify(c->s->ctx,w,g->type,&generic)||!generic||!marvel_source_json_observable_collection_ctor(g,generic))return false; \
 *out=w;return true;} \
static bool get(void *ctx,const Typed *w,const View **out) \
{const WrapperContext *c=ctx;const MarvelSourceInputWrapperGenericCompositionOps *o=c->o; \
 const MarvelSourceJsonObservableCollectionOps *g=o->member;const MarvelSourceObservableCollection *generic=0;const MarvelSourceObservableView *v=0;const View *typed=0; \
 if(!out||!w||!generic_valid(c,g)||!o->qualify||!o->qualify(c->s->ctx,w,g->type,&generic)||!generic|| \
    !marvel_source_json_observable_get_collection(g,generic,&v))return false; \
 if(v&&(!o->qual_view||!o->qual_view(c->s->ctx,v,g->type,&typed)||!typed))return false; \
 *out=typed;return true;}
BRIDGE(make_data,get_data,MarvelSourceActionDefaultInputCollection,MarvelSourceActionObservableInputCollection,input_data,reserve_input_data,qualify_input_data,qualify_input_view)
BRIDGE(make_scalar,get_scalar,MarvelSourceInputActionCollection,MarvelSourceActionSetScalarObservable,scalar_actions,reserve_scalar_actions,qualify_scalar_actions,qualify_scalar_view)
BRIDGE(make_direction,get_direction,MarvelSourceInputDirectionCollection,MarvelSourceActionSetDirectionObservable,direction_actions,reserve_direction_actions,qualify_direction_actions,qualify_direction_view)
bool marvel_source_input_action_ctor_generic(const MarvelSourceInputWrapperGenericCompositionOps *o,const MarvelSourceScalarAction *a)
{
    WrapperContext c={o,action_scalar(o)};
    if(!c.s||!generic_valid(&c,o->input_data))return false;
    return marvel_source_input_action_base_ctor_with_wrapper(o->action,a,&c,make_data,get_data);
}
bool marvel_source_input_action_set_ctor_generic(const MarvelSourceInputWrapperGenericCompositionOps *o,const MarvelSourceInputActionSet *set)
{
    WrapperContext c={o,set_scalar(o)};
    if(!c.s||!generic_valid(&c,o->scalar_actions)||!generic_valid(&c,o->direction_actions)||
       o->scalar_actions->type==o->direction_actions->type)return false;
    return marvel_source_input_action_set_ctor_with_wrappers(o->set,set,&c,make_scalar,make_direction,get_scalar,get_direction);
}
bool marvel_source_input_action_set_ctor_name_generic(const MarvelSourceInputWrapperGenericCompositionOps *o,const MarvelSourceInputActionSet *set,const MarvelSourceInputSetName *name)
{return marvel_source_input_action_set_ctor_generic(o,set)&&marvel_source_input_action_set_set_name(o->set,set,name);}
