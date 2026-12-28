#include "marvel_source_actionset_generic_enumerator.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceActionSetGenericEnumeratorOps *o)
{
    const MarvelSourceInputActionLookupOps *l=o?o->lookup:0;
    if(!l||!l->actionset||!l->actionset->lifecycle||!o->wrappers||!o->wrappers->set||
       !o->wrappers->set->membership||o->wrappers->set->membership->lookup!=l)return 0;
    return l->actionset->lifecycle->scalar;
}
typedef struct BeginContext {const MarvelSourceActionSetGenericEnumeratorOps *ops;} BeginContext;
static bool begin(void *ctx,const MarvelSourceInputDirectionCollection *c,MarvelSourceInputDirectionEnumerator **out)
{
    const MarvelSourceActionSetGenericEnumeratorOps *o=((BeginContext *)ctx)->ops;
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceJsonObservableCollectionOps *g=o->wrappers->direction_actions;
    const MarvelSourceObservableCollection *w=0;
    const MarvelSourceObservableListInterfaceEnumerator *e=0;
    MarvelSourceInputDirectionEnumerator *projected=0;
    if(!s||!g||g->ctx!=s->ctx||!g->type||!c||!out||!o->wrappers->qualify_direction_actions||
       !o->project_direction_enumerator||!o->dispose_unprojected||
       !o->wrappers->qualify_direction_actions(s->ctx,c,g->type,&w)||!w||
       !marvel_source_json_observable_get_enumerator(g,w,&e)||!e)return false;
    if(!o->project_direction_enumerator(s->ctx,e,g->type,&projected)||!projected){
        /* Adapter failure only, not an original branch: retire the actual
         * unprojected enumerator rather than strand it. */
        (void)o->dispose_unprojected(s->ctx,e);return false;
    }
    *out=projected;return true;
}
bool marvel_source_input_set_get_direction_name_generic(const MarvelSourceActionSetGenericEnumeratorOps *o,const MarvelSourceInputActionSet *set,const MarvelSourceInputSetName *name,const MarvelSourceDirectionAction **out)
{BeginContext c={o};return scalar(o)&&marvel_source_input_set_get_direction_by_name_with_wrapper(o->lookup,set,name,&c,begin,out);}
bool marvel_source_input_set_init_generic_enumerator(const MarvelSourceActionSetGenericEnumeratorOps *o,const MarvelSourceInputActionInitOps *init,const MarvelSourceInputActionSet *set,void *child_ctx,MarvelSourceDirectionInitVisit child)
{BeginContext c={o};return scalar(o)&&init&&init->lookup==o->lookup&&marvel_source_input_action_set_init_with_wrapper(init,set,&c,begin,child_ctx,child);}
bool marvel_source_input_manager_init_generic_enumerator(const MarvelSourceActionSetGenericEnumeratorOps *o,const MarvelSourceInputActionInitOps *init,const MarvelSourceInputActionManager *manager,void *child_ctx,MarvelSourceDirectionInitVisit child)
{BeginContext c={o};return scalar(o)&&init&&init->lookup==o->lookup&&marvel_source_input_action_manager_init_with_wrapper(init,manager,&c,begin,child_ctx,child);}
