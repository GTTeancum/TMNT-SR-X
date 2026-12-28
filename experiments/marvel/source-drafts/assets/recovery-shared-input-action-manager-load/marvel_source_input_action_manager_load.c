#include "marvel_source_input_action_manager_load.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputActionManagerLoadOps *ops)
{
    const MarvelSourceControllerActionSetOps *owner=ops&&ops->manager?ops->manager->owner:0;
    const MarvelSourceInputActionLookupOps *lookup=ops&&ops->registry?ops->registry->lookup:0;
    return owner&&lookup&&lookup->actionset==owner&&owner->lifecycle?owner->lifecycle->scalar:0;
}

/* #12513 PathManager.RemoveFileExtension: source String.LastIndexOf("."),
 * if -1 return original String ref, else actual Substring(0,index).
 * Original has no path separator or format logic in this method. */
bool marvel_source_input_action_remove_extension(const MarvelSourceInputActionManagerLoadOps *ops,
                                                 const MarvelSourceInputSetName *path,const MarvelSourceInputSetName **out)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputSetName *name=0;
    int32_t index;
    if(!s||!path||!out||!ops->last_index_of_dot||!ops->last_index_of_dot(s->ctx,path,&index))return false;
    if(index==-1){*out=path;return true;}
    if(!ops->substring||!ops->substring(s->ctx,path,0,index,&name)||!name)return false;
    *out=name;return true;
}

/* #11860 original private Serializing=true BEFORE input enumerable.
 * Each actual path -> ContextManager.Singleton -> remove extension -> exact
 * typed LoadContent -> current _actionSets.Add. Direct add, not duplicate
 * registry method #11872. Source false is set only AFTER normal Dispose;
 * a failure leaves serializing true and previous actual adds intact. */
bool marvel_source_input_action_manager_load_sets(const MarvelSourceInputActionManagerLoadOps *ops,
                                                  const MarvelSourceInputActionManager *manager,
                                                  const MarvelSourceInputActionPathEnumerable *paths)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceControllerActionSetOps *owner;
    MarvelSourceInputActionPathEnumerator *en=0;
    bool completed=false;
    if(!s||!manager||!marvel_source_input_action_manager_set_serializing(ops->manager,manager,true)||
        !paths||!ops->begin_paths||!ops->dispose_paths||!ops->begin_paths(s->ctx,paths,&en)||!en)return false;
    owner=ops->manager->owner;
    for(;;){
        bool next;
        const MarvelSourceInputSetName *path=0,*name=0;
        const MarvelSourceDirectionContextManager *context=0;
        const MarvelSourceInputActionSet *set=0;
        const MarvelSourceInputActionSetList *list=0;
        if(!ops->move_next_path||!ops->move_next_path(s->ctx,en,&next))break;
        if(!next){completed=true;break;}
        /* Null context callvirt checks only after argument expression. */
        if(!ops->current_path||!ops->current_path(s->ctx,en,&path)||
            !ops->manager->get_context_manager||!ops->manager->get_context_manager(s->ctx,&context)||
            !marvel_source_input_action_remove_extension(ops,path,&name)||!context||
            !ops->load_input_action_set||!ops->load_input_action_set(s->ctx,context,name,&set)||
            !owner->read_action_sets||!owner->read_action_sets(s->ctx,manager,&list)||!list||
            !ops->registry->add_set||!ops->registry->add_set(s->ctx,list,set))break;
    }
    if(!ops->dispose_paths(s->ctx,en)||!completed)return false;
    return marvel_source_input_action_manager_set_serializing(ops->manager,manager,false);
}
