#ifndef MARVEL_ORIGINAL_ANIMATOR_QUERY_H
#define MARVEL_ORIGINAL_ANIMATOR_QUERY_H
#include <stdbool.h>
#include <stdint.h>

/* Actual Animator2d receiver; generic Engine owner, not a selected actor. */
typedef uint64_t MarvelOriginalAnimatorRef;
typedef struct MarvelOriginalAnimatorCall {
    MarvelOriginalAnimatorRef animator;
    uint64_t source_visit;
} MarvelOriginalAnimatorCall;
typedef struct MarvelOriginalAnimatorQueryOps {
    void *ctx;
    bool (*owns_body)(void *,const MarvelOriginalAnimatorCall *,unsigned);
    bool (*animation_data)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
    bool (*animations)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*animation_count)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,int32_t *);
    bool (*current_animation_id)(void *,const MarvelOriginalAnimatorCall *,int32_t *);
    bool (*animation_at)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimatorRef *);
    bool (*animation_name)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    /* Genuine source empty string object distinct from null. */
    bool (*interned_empty_string)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
    bool (*finished_field)(void *,const MarvelOriginalAnimatorCall *,bool *);
    bool (*animation_indexes_by_name)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*try_get_index)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,int32_t *,bool *);
    bool (*frames)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*frame_count)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,int32_t *);
    bool (*frame_at)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimatorRef *);
    bool (*frame_duration)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,float *);
} MarvelOriginalAnimatorQueryOps;

/* C true means original query completed, not source found/finished. */
bool marvel_original_animator_get_animation_count(const MarvelOriginalAnimatorQueryOps *,const MarvelOriginalAnimatorCall *,int32_t *);
bool marvel_original_animator_get_current_animation(const MarvelOriginalAnimatorQueryOps *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_animator_get_current_animation_name(const MarvelOriginalAnimatorQueryOps *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_animator_get_finished(const MarvelOriginalAnimatorQueryOps *,const MarvelOriginalAnimatorCall *,bool *);
bool marvel_original_animator_try_get_animation_by_name(const MarvelOriginalAnimatorQueryOps *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,int32_t *,bool *);
bool marvel_original_animator_get_animation_duration(const MarvelOriginalAnimatorQueryOps *,const MarvelOriginalAnimatorCall *,int32_t,float *);
bool marvel_original_animator_get_animation_duration_prefix(const MarvelOriginalAnimatorQueryOps *,const MarvelOriginalAnimatorCall *,int32_t,int32_t,float *);
#endif
