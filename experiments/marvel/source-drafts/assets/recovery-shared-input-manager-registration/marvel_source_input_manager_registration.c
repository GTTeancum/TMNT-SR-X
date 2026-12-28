#include "marvel_source_input_manager_registration.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputManagerRegistrationOps *ops)
{
    return ops&&ops->lookup&&ops->lookup->actionset&&ops->lookup->actionset->lifecycle?
        ops->lookup->actionset->lifecycle->scalar:0;
}

/* Source synchronous closure capture of incoming Set, no fabricated
 * retained C/managed registry object. Original #11879 candidate.Name
 * first, then captured set.Name on each invocation, then String.op_Equality.
 * Null candidate or captured source fails at its original callvirt point. */
typedef struct FindPredicateCtx {
    const MarvelSourceInputManagerRegistrationOps *ops;
    const MarvelSourceInputActionSet *incoming;
} FindPredicateCtx;
static bool same_source_name(void *ctx,const MarvelSourceInputActionSet *candidate,bool *out)
{
    const FindPredicateCtx *capture=ctx;
    const MarvelSourceInputActionLookupOps *lookup=capture->ops->lookup;
    const MarvelSourceInputScalarOps *s=source_ops(capture->ops);
    const MarvelSourceInputSetName *left=0,*right=0;
    bool equal;
    if(!s||!candidate||!out||!lookup->get_set_name||
        !lookup->get_set_name(s->ctx,candidate,&left)||
        !capture->incoming||!lookup->get_set_name(s->ctx,capture->incoming,&right)||
        !lookup->string_equals||!lookup->string_equals(s->ctx,left,right,&equal))return false;
    *out=equal;return true;
}

/* Original #11872: actual _actionSets field + List.Find(predicate), if
 * result nonnull re-read field and List.Remove(result), ignore bool; third
 * distinct field read and Add original captured incoming set. Incoming null
 * is not pre-rejected: an empty actual list never invokes the predicate. */
bool marvel_source_input_manager_add_action_set(const MarvelSourceInputManagerRegistrationOps *ops,
                                                const MarvelSourceInputActionManager *manager,
                                                const MarvelSourceInputActionSet *incoming)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceControllerActionSetOps *owner;
    const MarvelSourceInputActionSetList *list=0;
    const MarvelSourceInputActionSet *found=0;
    FindPredicateCtx capture={ops,incoming};
    bool ignored;
    if(!s||!manager)return false;
    owner=ops->lookup->actionset;
    if(!owner->read_action_sets||!owner->read_action_sets(s->ctx,manager,&list)||!list||
        !ops->find_set||!ops->find_set(s->ctx,list,same_source_name,&capture,&found))
        return false;
    if(found){
        list=0;
        if(!owner->read_action_sets(s->ctx,manager,&list)||!list||
            !ops->remove_set||!ops->remove_set(s->ctx,list,found,&ignored))return false;
    }
    list=0;
    return owner->read_action_sets(s->ctx,manager,&list)&&list&&
        ops->add_set&&ops->add_set(s->ctx,list,incoming);
}
