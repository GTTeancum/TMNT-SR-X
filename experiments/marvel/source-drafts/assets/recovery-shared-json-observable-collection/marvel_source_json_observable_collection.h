#ifndef MARVEL_SOURCE_JSON_OBSERVABLE_COLLECTION_H
#define MARVEL_SOURCE_JSON_OBSERVABLE_COLLECTION_H
#include <stdbool.h>
#include <stdint.h>
/* Actual closed generic type and source objects. Value token is qualified
 * actual T value/identity (nullable only where original T permits), not a
 * guessed pointer cast or fabricated list. This is logical collection
 * ownership, not JSON, serialization or actual asset access. */
typedef struct MarvelSourceObservableCollectionType MarvelSourceObservableCollectionType;
typedef struct MarvelSourceObservableCollection MarvelSourceObservableCollection;
typedef struct MarvelSourceObservableList MarvelSourceObservableList;
typedef struct MarvelSourceObservableView MarvelSourceObservableView;
typedef struct MarvelSourceObservableValue MarvelSourceObservableValue;
typedef struct MarvelSourceObservableListEnumerator MarvelSourceObservableListEnumerator;
typedef struct MarvelSourceObservableViewEnumerator MarvelSourceObservableViewEnumerator;
typedef struct MarvelSourceObservableListInterfaceEnumerator MarvelSourceObservableListInterfaceEnumerator;
typedef struct MarvelSourceObservableChangedDelegate MarvelSourceObservableChangedDelegate;
typedef struct MarvelSourceJsonObservableCollectionOps {
    void *ctx;
    const MarvelSourceObservableCollectionType *type;
    bool (*new_list)(void *,const MarvelSourceObservableCollectionType *,const MarvelSourceObservableList **);
    bool (*write_list)(void *,const MarvelSourceObservableCollection *,const MarvelSourceObservableList *);
    bool (*read_list)(void *,const MarvelSourceObservableCollection *,const MarvelSourceObservableList **);
    bool (*new_collection)(void *,const MarvelSourceObservableCollectionType *,const MarvelSourceObservableView **);
    bool (*write_collection)(void *,const MarvelSourceObservableCollection *,const MarvelSourceObservableView *);
    bool (*read_collection)(void *,const MarvelSourceObservableCollection *,const MarvelSourceObservableView **);
    bool (*read_should_sync)(void *,const MarvelSourceObservableCollection *,bool *);
    bool (*write_should_sync)(void *,const MarvelSourceObservableCollection *,bool);
    bool (*object_ctor)(void *,const MarvelSourceObservableCollection *);
    /* Actual NotifyCollectionChangedEventHandler target #17417. No
     * subscription/event implementation supplied by this module. */
    bool (*construct_changed_delegate)(void *,const MarvelSourceObservableCollection *,const MarvelSourceObservableChangedDelegate **);
    bool (*subscribe_changed)(void *,const MarvelSourceObservableView *,const MarvelSourceObservableChangedDelegate *);
    bool (*list_clear)(void *,const MarvelSourceObservableList *);
    bool (*collection_clear)(void *,const MarvelSourceObservableView *);
    bool (*list_add)(void *,const MarvelSourceObservableList *,const MarvelSourceObservableValue *);
    bool (*collection_add)(void *,const MarvelSourceObservableView *,const MarvelSourceObservableValue *);
    bool (*list_remove)(void *,const MarvelSourceObservableList *,const MarvelSourceObservableValue *,bool *);
    bool (*collection_remove)(void *,const MarvelSourceObservableView *,const MarvelSourceObservableValue *,bool *);
    bool (*list_count)(void *,const MarvelSourceObservableList *,int32_t *);
    bool (*list_is_read_only)(void *,const MarvelSourceObservableList *,bool *);
    bool (*list_get_item)(void *,const MarvelSourceObservableList *,int32_t,const MarvelSourceObservableValue **);
    bool (*list_index_of)(void *,const MarvelSourceObservableList *,const MarvelSourceObservableValue *,int32_t *);
    bool (*list_contains)(void *,const MarvelSourceObservableList *,const MarvelSourceObservableValue *,bool *);
    /* #17401 actual List<T>.Enumerator value token, distinct from
     * #17402 actual collection IEnumerator<T> interface ref. */
    bool (*begin_list_value)(void *,const MarvelSourceObservableList *,MarvelSourceObservableListEnumerator **);
    bool (*move_list)(void *,MarvelSourceObservableListEnumerator *,bool *);
    bool (*current_list)(void *,MarvelSourceObservableListEnumerator *,const MarvelSourceObservableValue **);
    bool (*dispose_list)(void *,MarvelSourceObservableListEnumerator *);
    bool (*begin_collection)(void *,const MarvelSourceObservableView *,MarvelSourceObservableViewEnumerator **);
    bool (*move_collection)(void *,MarvelSourceObservableViewEnumerator *,bool *);
    bool (*current_collection)(void *,MarvelSourceObservableViewEnumerator *,const MarvelSourceObservableValue **);
    bool (*dispose_collection)(void *,MarvelSourceObservableViewEnumerator *);
    bool (*get_list_interface_enumerator)(void *,const MarvelSourceObservableList *,const MarvelSourceObservableListInterfaceEnumerator **);
} MarvelSourceJsonObservableCollectionOps;
bool marvel_source_json_observable_collection_ctor(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *);
bool marvel_source_json_observable_get_list(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *,const MarvelSourceObservableList **);
bool marvel_source_json_observable_get_collection(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *,const MarvelSourceObservableView **);
bool marvel_source_json_observable_sync_collection_to_list(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *);
bool marvel_source_json_observable_sync_list_to_collection(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *);
bool marvel_source_json_observable_on_collection_changed(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *);
bool marvel_source_json_observable_add(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *,const MarvelSourceObservableValue *);
bool marvel_source_json_observable_clear(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *);
bool marvel_source_json_observable_remove(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *,const MarvelSourceObservableValue *,bool *);
bool marvel_source_json_observable_count(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *,int32_t *);
bool marvel_source_json_observable_is_read_only(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *,bool *);
bool marvel_source_json_observable_get_item(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *,int32_t,const MarvelSourceObservableValue **);
bool marvel_source_json_observable_index_of(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *,const MarvelSourceObservableValue *,int32_t *);
bool marvel_source_json_observable_contains(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *,const MarvelSourceObservableValue *,bool *);
/* #17415/#17416 return the same actual generic List interface enumerator
 * (nongeneric view is representational), not value enumerator used by sync. */
bool marvel_source_json_observable_get_enumerator(const MarvelSourceJsonObservableCollectionOps *,const MarvelSourceObservableCollection *,const MarvelSourceObservableListInterfaceEnumerator **);
#endif
