#include "marvel_source_input_action_lookup.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputActionLookupOps *ops)
{
    return ops && ops->actionset && ops->actionset->lifecycle ? ops->actionset->lifecycle->scalar : 0;
}

/* #11904 string scalar lookup and #11873 inner reference lookup. Same actual
 * collection enumeration, but the latter uses identity instead of Name and
 * intentionally compares even null actual Current with null caller action. */
static bool scalar_search(const MarvelSourceInputActionLookupOps *ops,const MarvelSourceInputActionSet *set,
                          bool by_reference,const MarvelSourceInputSetName *query,const MarvelSourceScalarAction *wanted,
                          bool *found,const MarvelSourceScalarAction **result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionCollection *collection=0;
    MarvelSourceInputActionEnumerator *enumerator=0;
    const MarvelSourceScalarAction *match=0;
    bool matched=false,completed=false;
    if (!s || !set || !ops->actionset->get_actions || !ops->actionset->get_actions(s->ctx,set,&collection) || !collection ||
        !ops->actionset->begin_actions || !ops->actionset->dispose_actions ||
        !ops->actionset->begin_actions(s->ctx,collection,&enumerator) || !enumerator)
        return false;
    for (;;) {
        bool next,equal;
        const MarvelSourceScalarAction *action=0;
        if (!ops->actionset->move_next_action || !ops->actionset->move_next_action(s->ctx,enumerator,&next))break;
        if (!next) {completed=true;break;}
        if (!ops->actionset->current_action || !ops->actionset->current_action(s->ctx,enumerator,&action))break;
        if (by_reference) {
            equal=action==wanted;
        } else {
            const MarvelSourceInputSetName *name=0;
            int32_t compare;
            if (!action || !ops->get_scalar_name || !ops->get_scalar_name(s->ctx,action,&name) ||
                !ops->compare_name || !ops->compare_name(s->ctx,name,query,true,&compare))break;
            equal=compare==0;
        }
        if (equal) {match=action;matched=true;completed=true;break;}
    }
    if (!ops->actionset->dispose_actions(s->ctx,enumerator) || !completed)return false;
    *found=matched;
    *result=match;
    return true;
}

bool marvel_source_input_set_get_action_by_name(const MarvelSourceInputActionLookupOps *ops,
                                                const MarvelSourceInputActionSet *set,
                                                const MarvelSourceInputSetName *query,
                                                const MarvelSourceScalarAction **result)
{
    bool found;
    return result && scalar_search(ops,set,false,query,0,&found,result);
}

/* #11909 actual direction collection enumeration and String.Compare(true)
 * for each actual direction action, first equality returns that identity. */
bool marvel_source_input_set_get_direction_by_name(const MarvelSourceInputActionLookupOps *ops,
                                                   const MarvelSourceInputActionSet *set,
                                                   const MarvelSourceInputSetName *query,
                                                   const MarvelSourceDirectionAction **result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputDirectionCollection *collection=0;
    MarvelSourceInputDirectionEnumerator *enumerator=0;
    const MarvelSourceDirectionAction *match=0;
    bool completed=false;
    if (!s || !set || !result || !ops->get_directions || !ops->get_directions(s->ctx,set,&collection) || !collection ||
        !ops->begin_directions || !ops->dispose_directions || !ops->begin_directions(s->ctx,collection,&enumerator) || !enumerator)
        return false;
    for (;;) {
        bool next;
        const MarvelSourceDirectionAction *action=0;
        const MarvelSourceInputSetName *name=0;
        int32_t compare;
        if (!ops->move_next_direction || !ops->move_next_direction(s->ctx,enumerator,&next))break;
        if (!next) {completed=true;break;}
        if (!ops->current_direction || !ops->current_direction(s->ctx,enumerator,&action) || !action ||
            !ops->get_direction_name || !ops->get_direction_name(s->ctx,action,&name) ||
            !ops->compare_name || !ops->compare_name(s->ctx,name,query,true,&compare))break;
        if (compare==0) {match=action;completed=true;break;}
    }
    if (!ops->dispose_directions(s->ctx,enumerator) || !completed)return false;
    *result=match;
    return true;
}

/* Exact common prefix for index overloads #11903 and #11908. Original
 * direction overload ALSO checks _actions.Count, not _directionActions.Count.
 * Preserve that source behavior; never invent a corrected bound. */
static bool index_allowed(const MarvelSourceInputActionLookupOps *ops,const MarvelSourceInputActionSet *set,
                          int32_t index,bool *allowed)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionCollection *collection=0;
    int32_t count;
    if (!s || !set)return false;
    if (index<0) {*allowed=false;return true;}
    if (!ops->actionset->get_actions || !ops->actionset->get_actions(s->ctx,set,&collection) || !collection ||
        !ops->get_scalar_count || !ops->get_scalar_count(s->ctx,collection,&count) || count<0)return false;
    *allowed=index<count;
    return true;
}

bool marvel_source_input_set_get_action_by_index(const MarvelSourceInputActionLookupOps *ops,
                                                 const MarvelSourceInputActionSet *set,int32_t index,
                                                 const MarvelSourceScalarAction **result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionCollection *collection=0;
    const MarvelSourceScalarAction *action=0;
    bool allowed;
    if (!result || !index_allowed(ops,set,index,&allowed))return false;
    if (allowed && (!ops->actionset->get_actions(s->ctx,set,&collection) || !collection ||
                    !ops->get_scalar_item || !ops->get_scalar_item(s->ctx,collection,index,&action)))return false;
    *result=action;return true;
}

bool marvel_source_input_set_get_direction_by_index(const MarvelSourceInputActionLookupOps *ops,
                                                    const MarvelSourceInputActionSet *set,int32_t index,
                                                    const MarvelSourceDirectionAction **result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputDirectionCollection *collection=0;
    const MarvelSourceDirectionAction *action=0;
    bool allowed;
    if (!result || !index_allowed(ops,set,index,&allowed))return false;
    if (allowed && (!ops->get_directions || !ops->get_directions(s->ctx,set,&collection) || !collection ||
                    !ops->get_direction_item || !ops->get_direction_item(s->ctx,collection,index,&action)))return false;
    *result=action;return true;
}

typedef enum SearchKind {SEARCH_SCALAR,SEARCH_DIRECTION,SEARCH_SET_REFERENCE,SEARCH_SET_NAME} SearchKind;
typedef struct SearchResult {
    const MarvelSourceScalarAction *action;
    const MarvelSourceDirectionAction *direction;
    const MarvelSourceInputActionSet *set;
} SearchResult;

/* Shared actual manager list short-circuit traversal of #11866, #11867,
 * #11873 and #11874. Same real owner/list/enumerator as lifecycle package;
 * each original method supplies its exact distinct search body. */
static bool manager_search(const MarvelSourceInputActionLookupOps *ops,const MarvelSourceInputActionManager *manager,
                           SearchKind kind,const MarvelSourceInputSetName *query,const MarvelSourceScalarAction *wanted,
                           SearchResult *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionSetList *list=0;
    MarvelSourceInputSetEnumerator *enumerator=0;
    SearchResult found={0};
    bool completed=false;
    if (!s || !manager || !ops->actionset->read_action_sets || !ops->actionset->read_action_sets(s->ctx,manager,&list) || !list ||
        !ops->actionset->begin_sets || !ops->actionset->dispose_sets || !ops->actionset->begin_sets(s->ctx,list,&enumerator) || !enumerator)
        return false;
    for (;;) {
        bool next,matched=false;
        const MarvelSourceInputActionSet *set=0;
        if (!ops->actionset->move_next_set || !ops->actionset->move_next_set(s->ctx,enumerator,&next))break;
        if (!next) {completed=true;break;}
        if (!ops->actionset->current_set || !ops->actionset->current_set(s->ctx,enumerator,&set) || !set)break;
        switch (kind) {
        case SEARCH_SCALAR:
            if (!marvel_source_input_set_get_action_by_name(ops,set,query,&found.action))goto done;
            matched=found.action!=0;
            break;
        case SEARCH_DIRECTION:
            if (!marvel_source_input_set_get_direction_by_name(ops,set,query,&found.direction))goto done;
            matched=found.direction!=0;
            break;
        case SEARCH_SET_REFERENCE: {
            const MarvelSourceScalarAction *actual=0;
            if (!scalar_search(ops,set,true,0,wanted,&matched,&actual))goto done;
            if (matched)found.set=set;
            break;
        }
        case SEARCH_SET_NAME: {
            const MarvelSourceInputSetName *name=0;
            if (!ops->get_set_name || !ops->get_set_name(s->ctx,set,&name) ||
                !ops->string_equals || !ops->string_equals(s->ctx,name,query,&matched))goto done;
            if (matched)found.set=set;
            break;
        }
        }
        if (matched) {completed=true;break;}
    }
done:
    if (!ops->actionset->dispose_sets(s->ctx,enumerator) || !completed)return false;
    *result=found;return true;
}

bool marvel_source_input_manager_get_action_by_name(const MarvelSourceInputActionLookupOps *ops,
                                                    const MarvelSourceInputActionManager *manager,
                                                    const MarvelSourceInputSetName *query,
                                                    const MarvelSourceScalarAction **result)
{
    SearchResult found;
    if (!result || !manager_search(ops,manager,SEARCH_SCALAR,query,0,&found))return false;
    *result=found.action;return true;
}
/* #11865 actual ID getter then direct string overload. */
bool marvel_source_input_manager_get_action_by_id(const MarvelSourceInputActionLookupOps *ops,
                                                  const MarvelSourceInputActionManager *manager,
                                                  const MarvelSourceScalarId *id,
                                                  const MarvelSourceScalarAction **result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputSetName *name=0;
    if (!s || !manager || !id || !result || !ops->read_id_name || !ops->read_id_name(s->ctx,id,&name))return false;
    return marvel_source_input_manager_get_action_by_name(ops,manager,name,result);
}
bool marvel_source_input_manager_get_direction_by_name(const MarvelSourceInputActionLookupOps *ops,
                                                       const MarvelSourceInputActionManager *manager,
                                                       const MarvelSourceInputSetName *query,
                                                       const MarvelSourceDirectionAction **result)
{
    SearchResult found;
    if (!result || !manager_search(ops,manager,SEARCH_DIRECTION,query,0,&found))return false;
    *result=found.direction;return true;
}
bool marvel_source_input_manager_get_set_by_action(const MarvelSourceInputActionLookupOps *ops,
                                                   const MarvelSourceInputActionManager *manager,
                                                   const MarvelSourceScalarAction *action,
                                                   const MarvelSourceInputActionSet **result)
{
    SearchResult found;
    if (!result || !manager_search(ops,manager,SEARCH_SET_REFERENCE,0,action,&found))return false;
    *result=found.set;return true;
}
bool marvel_source_input_manager_get_set_by_name(const MarvelSourceInputActionLookupOps *ops,
                                                 const MarvelSourceInputActionManager *manager,
                                                 const MarvelSourceInputSetName *query,
                                                 const MarvelSourceInputActionSet **result)
{
    SearchResult found;
    if (!result || !manager_search(ops,manager,SEARCH_SET_NAME,query,0,&found))return false;
    *result=found.set;return true;
}
