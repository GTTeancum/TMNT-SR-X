#include "marvel_source_actionset_generic_membership.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceActionSetGenericMembershipOps *o)
{
    const MarvelSourceInputActionLookupOps *l=o&&o->membership?o->membership->lookup:0;
    if(!l||!l->actionset||!l->actionset->lifecycle||!o->wrappers||!o->wrappers->set||
       o->wrappers->set->membership!=o->membership)return 0;
    return l->actionset->lifecycle->scalar;
}
typedef struct MutationContext {const MarvelSourceActionSetGenericMembershipOps *o;} MutationContext;
static bool valid_generic(const MarvelSourceInputScalarOps *s,const MarvelSourceJsonObservableCollectionOps *g)
{return s&&g&&g->ctx==s->ctx&&g->type;}
/* Direct shared generic owner; typed wrapper and nonnull element expose
 * the same actual source objects, no copies/unchecked ref casts.
 * Actual null argument to Remove remains the genuine null T reference. */
#define BRIDGE(fn,Collection,Item,member,qual_wrap,qual_item) \
static bool fn(MutationContext *ctx,const Collection *c,const Item *a,bool remove,bool *out) \
{const MarvelSourceActionSetGenericMembershipOps *o=ctx->o;const MarvelSourceInputScalarOps *s=scalar(o); \
 const MarvelSourceJsonObservableCollectionOps *g=o->wrappers->member;const MarvelSourceObservableCollection *w=0;const MarvelSourceObservableValue *v=0; \
 if(!valid_generic(s,g)||!c||!o->wrappers->qual_wrap||!o->wrappers->qual_wrap(s->ctx,c,g->type,&w)||!w)return false; \
 if(a&&(!o->qual_item||!o->qual_item(s->ctx,a,g->type,&v)||!v))return false; \
 return remove?marvel_source_json_observable_remove(g,w,v,out):marvel_source_json_observable_add(g,w,v);}
BRIDGE(mutate_scalar,MarvelSourceInputActionCollection,MarvelSourceScalarAction,scalar_actions,qualify_scalar_actions,qualify_scalar_value)
BRIDGE(mutate_direction,MarvelSourceInputDirectionCollection,MarvelSourceDirectionAction,direction_actions,qualify_direction_actions,qualify_direction_value)
static bool add_scalar(void *ctx,const MarvelSourceInputActionCollection *c,const MarvelSourceScalarAction *a)
{return mutate_scalar(ctx,c,a,false,0);}
static bool remove_scalar(void *ctx,const MarvelSourceInputActionCollection *c,const MarvelSourceScalarAction *a,bool *out)
{return mutate_scalar(ctx,c,a,true,out);}
static bool add_direction(void *ctx,const MarvelSourceInputDirectionCollection *c,const MarvelSourceDirectionAction *a)
{return mutate_direction(ctx,c,a,false,0);}
static bool remove_direction(void *ctx,const MarvelSourceInputDirectionCollection *c,const MarvelSourceDirectionAction *a,bool *out)
{return mutate_direction(ctx,c,a,true,out);}
bool marvel_source_input_set_add_action_generic(const MarvelSourceActionSetGenericMembershipOps *o,const MarvelSourceInputActionSet *set,const MarvelSourceScalarAction *a)
{MutationContext c={o};return scalar(o)&&marvel_source_input_set_add_action_with_wrapper(o->membership,set,a,&c,add_scalar);}
bool marvel_source_input_set_remove_action_generic(const MarvelSourceActionSetGenericMembershipOps *o,const MarvelSourceInputActionSet *set,const MarvelSourceScalarAction *a)
{MutationContext c={o};return scalar(o)&&marvel_source_input_set_remove_action_with_wrapper(o->membership,set,a,&c,remove_scalar);}
bool marvel_source_input_set_add_direction_generic(const MarvelSourceActionSetGenericMembershipOps *o,const MarvelSourceInputActionSet *set,const MarvelSourceDirectionAction *a)
{MutationContext c={o};return scalar(o)&&marvel_source_input_set_add_direction_action_with_wrapper(o->membership,set,a,&c,add_direction);}
bool marvel_source_input_set_remove_direction_generic(const MarvelSourceActionSetGenericMembershipOps *o,const MarvelSourceInputActionSet *set,const MarvelSourceDirectionAction *a)
{MutationContext c={o};return scalar(o)&&marvel_source_input_set_remove_direction_action_with_wrapper(o->membership,set,a,&c,remove_direction);}
