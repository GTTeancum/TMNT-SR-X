#ifndef MARVEL_ORIGINAL_ANIMATION_ID_COPY_NOTIFY_H
#define MARVEL_ORIGINAL_ANIMATION_ID_COPY_NOTIFY_H
#include "marvel_original_animation_id.h"

/* Actual original generic CollectionIDString and BaseAnimationCollectionID
 * source lifecycle. Uses R175 retained field/event/cache contract; generic
 * CollectionIDString property-change normalization remains external and
 * is not duplicated. */
typedef struct MarvelOriginalAnimationIDCopyNotifyOps {
    void *ctx;
    const MarvelOriginalAnimationIDOps *id;
    bool (*owns_body)(void *,const MarvelOriginalAnimationIDCall *,unsigned);
    bool (*updated_list)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef *);
    bool (*invoke_updated_list)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef,MarvelOriginalAnimationIDRef,MarvelOriginalAnimationIDRef);
    /* Actual MemberwiseClone produces retained source-typed distinct
     * receiver/visit; external allocation, no synthesized source ID. */
    bool (*memberwise_clone)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDCall *);
    bool (*as_base_animation_id)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef,MarvelOriginalAnimationIDCall *);
    /* Original comparison enum3 and original separate hash comparer. */
    bool (*string_equals_comparison)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef,MarvelOriginalAnimationIDRef,int32_t,bool *);
    bool (*ordinal_ignore_case_comparer)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef *);
    bool (*comparer_hash_code)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef,MarvelOriginalAnimationIDRef,int32_t *);
} MarvelOriginalAnimationIDCopyNotifyOps;
bool marvel_original_collection_id_string_trigger_update_list_event(const MarvelOriginalAnimationIDCopyNotifyOps *,const MarvelOriginalAnimationIDCall *);
bool marvel_original_animation_collection_id_copy_sources(const MarvelOriginalAnimationIDCopyNotifyOps *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef,MarvelOriginalAnimationIDRef);
bool marvel_original_animation_collection_id_clone(const MarvelOriginalAnimationIDCopyNotifyOps *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef *);
bool marvel_original_animation_collection_id_equals(const MarvelOriginalAnimationIDCopyNotifyOps *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef,bool *);
bool marvel_original_animation_collection_id_hash_code(const MarvelOriginalAnimationIDCopyNotifyOps *,const MarvelOriginalAnimationIDCall *,int32_t *);
#endif
