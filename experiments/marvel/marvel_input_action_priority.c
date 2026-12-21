#include "marvel_input_action_priority.h"

MarvelInputPriorityResult marvel_input_action_priority(const MarvelInputPriorityOps *ops,
    MarvelInputActionObject action, MarvelInputPriorityQuery query, int32_t input_kind)
{
    if (!ops || !ops->read_current_priority || !action.value ||
        (query!=MARVEL_INPUT_PRIORITY_HELD && query!=MARVEL_INPUT_PRIORITY_JUST_PRESSED &&
         query!=MARVEL_INPUT_PRIORITY_JUST_RELEASED))
        return MARVEL_INPUT_PRIORITY_UNAVAILABLE;

    MarvelInputActionObject priority;
    if (!ops->read_current_priority(ops->ctx,action,&priority))
        return MARVEL_INPUT_PRIORITY_UNAVAILABLE;
    if (!priority.value)
        return MARVEL_INPUT_PRIORITY_CONTINUE;

    /* The first observation only chooses the branch. Read the property
       again for the actual call; a late null is not an ordinary miss. */
    if (!ops->read_current_priority(ops->ctx,action,&priority) || !priority.value ||
        !ops->query_priority)
        return MARVEL_INPUT_PRIORITY_UNAVAILABLE;
    bool blocked;
    if (!ops->query_priority(ops->ctx,priority,query,input_kind,&blocked))
        return MARVEL_INPUT_PRIORITY_UNAVAILABLE;
    return blocked ? MARVEL_INPUT_PRIORITY_SUPPRESSED : MARVEL_INPUT_PRIORITY_CONTINUE;
}
