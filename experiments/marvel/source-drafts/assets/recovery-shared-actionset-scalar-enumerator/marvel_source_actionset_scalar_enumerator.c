#include "marvel_source_actionset_scalar_enumerator.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceActionSetScalarEnumeratorOps *o)
{
    const MarvelSourceInputActionLookupOps *l=o?o->lookup:0;
    if(!l||!l->actionset||!l->actionset->lifecycle||!o->wrappers||!o->wrappers->set||
       !o->wrappers->set->membership||o->wrappers->set->membership->lookup!=l)return 0;
    return l->actionset->lifecycle->scalar;
}
typedef struct BeginContext {const MarvelSourceActionSetScalarEnumeratorOps *ops;} BeginContext;
static bool begin(void *ctx,const MarvelSourceInputActionCollection *c,MarvelSourceInputActionEnumerator **out)
{
    const MarvelSourceActionSetScalarEnumeratorOps *o=((BeginContext *)ctx)->ops;
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceJsonObservableCollectionOps *g=o->wrappers->scalar_actions;
    const MarvelSourceObservableCollection *w=0;
    const MarvelSourceObservableListInterfaceEnumerator *e=0;
    MarvelSourceInputActionEnumerator *projected=0;
    if(!s||!g||g->ctx!=s->ctx||!g->type||!c||!out||!o->wrappers->qualify_scalar_actions||
       !o->project_scalar_enumerator||!o->dispose_unprojected||
       !o->wrappers->qualify_scalar_actions(s->ctx,c,g->type,&w)||!w||
       !marvel_source_json_observable_get_enumerator(g,w,&e)||!e)return false;
    if(!o->project_scalar_enumerator(s->ctx,e,g->type,&projected)||!projected){
        (void)o->dispose_unprojected(s->ctx,e);return false;
    }
    *out=projected;return true;
}
bool marvel_source_input_set_get_action_name_generic(const MarvelSourceActionSetScalarEnumeratorOps *o,const MarvelSourceInputActionSet *set,const MarvelSourceInputSetName *name,const MarvelSourceScalarAction **out)
{BeginContext c={o};return scalar(o)&&marvel_source_input_set_get_action_by_name_with_wrapper(o->lookup,set,name,&c,begin,out);}
bool marvel_source_input_manager_get_action_name_generic(const MarvelSourceActionSetScalarEnumeratorOps *o,const MarvelSourceInputActionManager *m,const MarvelSourceInputSetName *name,const MarvelSourceScalarAction **out)
{BeginContext c={o};return scalar(o)&&marvel_source_input_manager_get_action_by_name_with_wrapper(o->lookup,m,name,&c,begin,out);}
bool marvel_source_input_manager_get_action_id_generic(const MarvelSourceActionSetScalarEnumeratorOps *o,const MarvelSourceInputActionManager *m,const MarvelSourceScalarId *id,const MarvelSourceScalarAction **out)
{BeginContext c={o};return scalar(o)&&marvel_source_input_manager_get_action_by_id_with_wrapper(o->lookup,m,id,&c,begin,out);}
bool marvel_source_input_manager_get_set_action_generic(const MarvelSourceActionSetScalarEnumeratorOps *o,const MarvelSourceInputActionManager *m,const MarvelSourceScalarAction *action,const MarvelSourceInputActionSet **out)
{BeginContext c={o};return scalar(o)&&marvel_source_input_manager_get_set_by_action_with_wrapper(o->lookup,m,action,&c,begin,out);}
