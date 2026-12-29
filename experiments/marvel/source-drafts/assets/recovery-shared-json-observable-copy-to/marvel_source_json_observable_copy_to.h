#ifndef MARVEL_SOURCE_JSON_OBSERVABLE_COPY_TO_H
#define MARVEL_SOURCE_JSON_OBSERVABLE_COPY_TO_H
#include "marvel_source_json_observable_collection.h"
/* Actual closed T[] reference, nullable original argument. Provider owns
 * source type and native-independent List.CopyTo semantics, not this adapter. */
typedef struct MarvelSourceObservableValueArray MarvelSourceObservableValueArray;
typedef struct MarvelSourceJsonObservableCopyOps {
    const MarvelSourceJsonObservableCollectionOps *collection;
    bool (*list_copy_to)(void *,const MarvelSourceObservableList *,const MarvelSourceObservableValueArray *,int32_t);
} MarvelSourceJsonObservableCopyOps;
bool marvel_source_json_observable_copy_to(const MarvelSourceJsonObservableCopyOps *,const MarvelSourceObservableCollection *,const MarvelSourceObservableValueArray *,int32_t);
#endif
