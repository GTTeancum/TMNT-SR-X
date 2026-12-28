#ifndef MARVEL_ORIGINAL_ANIMATION_ID_H
#define MARVEL_ORIGINAL_ANIMATION_ID_H
#include <stdbool.h>
#include <stdint.h>

/* Generic original Engine collection ID object; not restricted to a
 * Character, Animator/hero, or room. Actual identity and visit required. */
typedef uint64_t MarvelOriginalAnimationIDRef;
typedef struct MarvelOriginalAnimationIDCall {
    MarvelOriginalAnimationIDRef id;
    uint64_t source_visit;
} MarvelOriginalAnimationIDCall;
typedef enum MarvelOriginalAnimationIDProperty {
    MARVEL_ANIMATION_ID_SOURCE, MARVEL_ANIMATION_ID_SOURCE_DATA, MARVEL_ANIMATION_ID_ID
} MarvelOriginalAnimationIDProperty;
typedef struct MarvelOriginalAnimationIDOps {
    void *ctx;
    /* Exact original Engine MethodDef row / actual body occurrence. */
    bool (*owns_body)(void *,const MarvelOriginalAnimationIDCall *,unsigned);
    bool (*source)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef *);
    bool (*source_data)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef *);
    bool (*store_source)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef);
    bool (*store_source_data)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef);
    /* Actual EventHandler bound to same ID and #16781 method on actual
     * Animator. Remove/add means original event accessor, not a flag. */
    bool (*remove_data_changed)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef);
    bool (*add_data_changed)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef);
    bool (*raise_property_changed)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDProperty);
    bool (*animation_data)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef,MarvelOriginalAnimationIDRef *);
    bool (*resolve_invalidate_cache)(void *,const MarvelOriginalAnimationIDCall *,unsigned *);
    bool (*trigger_update_list_event)(void *,const MarvelOriginalAnimationIDCall *);
    bool (*anim_index)(void *,const MarvelOriginalAnimationIDCall *,int32_t *);
    bool (*store_anim_index)(void *,const MarvelOriginalAnimationIDCall *,int32_t);
    bool (*store_texture_id)(void *,const MarvelOriginalAnimationIDCall *,int32_t);
    bool (*base_set_id)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef);
    bool (*get_id)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef *);
    bool (*is_empty)(void *,const MarvelOriginalAnimationIDCall *,bool *);
    bool (*indexes_by_name)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef,MarvelOriginalAnimationIDRef *);
    /* Actual dictionary.TryGetValue(string,out same ID._animIndex):
     * callback writes genuine byref cache slot even on dictionary miss.
     * Boolean output is source lookup result, distinct from transport. */
    bool (*try_get_index_into_cache)(void *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef,MarvelOriginalAnimationIDRef,bool *);
} MarvelOriginalAnimationIDOps;

bool marvel_original_animation_id_invalidate_cache(const MarvelOriginalAnimationIDOps *,const MarvelOriginalAnimationIDCall *);
bool marvel_original_animation_id_source_data_changed(const MarvelOriginalAnimationIDOps *,const MarvelOriginalAnimationIDCall *);
bool marvel_original_animation_id_set_source(const MarvelOriginalAnimationIDOps *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef);
bool marvel_original_animation_id_set_source_data(const MarvelOriginalAnimationIDOps *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef);
bool marvel_original_animation_id_set_id(const MarvelOriginalAnimationIDOps *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef);
bool marvel_original_animation_id_get_root_animation_data(const MarvelOriginalAnimationIDOps *,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimationIDRef *);
bool marvel_original_animation_id_try_get_anim_id(const MarvelOriginalAnimationIDOps *,const MarvelOriginalAnimationIDCall *,int32_t *,bool *found);
bool marvel_original_animation_id_get_anim_id(const MarvelOriginalAnimationIDOps *,const MarvelOriginalAnimationIDCall *,int32_t *);
bool marvel_original_animation_id_is_valid(const MarvelOriginalAnimationIDOps *,const MarvelOriginalAnimationIDCall *,bool *);
#endif
