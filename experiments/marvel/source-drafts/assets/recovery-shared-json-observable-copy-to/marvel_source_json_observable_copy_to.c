#include "marvel_source_json_observable_copy_to.h"
/* #17413 original getter then List<T>.CopyTo(array,index); the actual
 * destination and signed index pass unchanged, including null or invalid
 * values. Actual List provider supplies original argument validation.
 * No list duplication, copied state, or inferred capacity. */
bool marvel_source_json_observable_copy_to(const MarvelSourceJsonObservableCopyOps *o,const MarvelSourceObservableCollection *c,const MarvelSourceObservableValueArray *array,int32_t index)
{
    const MarvelSourceObservableList *list=0;
    return o&&marvel_source_json_observable_get_list(o->collection,c,&list)&&list&&
        o->list_copy_to&&o->list_copy_to(o->collection->ctx,list,array,index);
}
