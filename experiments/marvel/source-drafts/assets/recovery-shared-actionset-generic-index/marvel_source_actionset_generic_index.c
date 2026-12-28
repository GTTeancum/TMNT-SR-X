#include "marvel_source_actionset_generic_index.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceActionSetGenericIndexOps *o)
{
    const MarvelSourceInputActionLookupOps *l=o?o->lookup:0;
    if(!l||!l->actionset||!l->actionset->lifecycle||!o->wrappers||!o->wrappers->set||
       !o->wrappers->set->membership||o->wrappers->set->membership->lookup!=l)return 0;
    return l->actionset->lifecycle->scalar;
}
typedef struct IndexContext {const MarvelSourceActionSetGenericIndexOps *ops;} IndexContext;
static bool common(const MarvelSourceInputScalarOps *s,const MarvelSourceJsonObservableCollectionOps *g)
{return s&&g&&g->ctx==s->ctx&&g->type;}
static bool count(void *ctx,const MarvelSourceInputActionCollection *c,int32_t *out)
{
    const MarvelSourceActionSetGenericIndexOps *o=((IndexContext *)ctx)->ops;
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceJsonObservableCollectionOps *g=o->wrappers->scalar_actions;
    const MarvelSourceObservableCollection *w=0;
    return common(s,g)&&c&&o->wrappers->qualify_scalar_actions&&
        o->wrappers->qualify_scalar_actions(s->ctx,c,g->type,&w)&&w&&
        marvel_source_json_observable_count(g,w,out);
}
#define ITEM(fn,Collection,Action,member,qualify,project) \
static bool fn(void *ctx,const Collection *c,int32_t i,const Action **out) \
{const MarvelSourceActionSetGenericIndexOps *o=((IndexContext *)ctx)->ops; \
 const MarvelSourceInputScalarOps *s=scalar(o); \
 const MarvelSourceJsonObservableCollectionOps *g=o->wrappers->member; \
 const MarvelSourceObservableCollection *w=0;const MarvelSourceObservableValue *v=0;const Action *a=0; \
 if(!common(s,g)||!c||!o->wrappers->qualify||!o->wrappers->qualify(s->ctx,c,g->type,&w)||!w|| \
    !marvel_source_json_observable_get_item(g,w,i,&v))return false; \
 if(v&&(!o->project||!o->project(s->ctx,v,g->type,&a)||!a))return false; \
 *out=a;return true;}
ITEM(scalar_item,MarvelSourceInputActionCollection,MarvelSourceScalarAction,scalar_actions,qualify_scalar_actions,project_scalar)
ITEM(direction_item,MarvelSourceInputDirectionCollection,MarvelSourceDirectionAction,direction_actions,qualify_direction_actions,project_direction)
bool marvel_source_input_set_get_action_index_generic(const MarvelSourceActionSetGenericIndexOps *o,const MarvelSourceInputActionSet *set,int32_t i,const MarvelSourceScalarAction **out)
{IndexContext c={o};return scalar(o)&&marvel_source_input_set_get_action_by_index_with_wrapper(o->lookup,set,i,&c,count,scalar_item,out);}
bool marvel_source_input_set_get_direction_index_generic(const MarvelSourceActionSetGenericIndexOps *o,const MarvelSourceInputActionSet *set,int32_t i,const MarvelSourceDirectionAction **out)
{IndexContext c={o};return scalar(o)&&marvel_source_input_set_get_direction_by_index_with_wrapper(o->lookup,set,i,&c,count,direction_item,out);}
