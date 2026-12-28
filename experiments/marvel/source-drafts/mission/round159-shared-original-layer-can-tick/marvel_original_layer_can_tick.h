#ifndef MARVEL_ORIGINAL_LAYER_CAN_TICK_H
#define MARVEL_ORIGINAL_LAYER_CAN_TICK_H
#include <stdbool.h>
#include <stdint.h>

/* Original GameObjectLayer.CanTickGameObject receives the Scene2d argument
 * captured by its caller, not a new Scene2d.Active lookup per actor. */
typedef struct MarvelOriginalLayerTickRef {
    const void *layer;
    uint64_t layer_lifetime;
    const void *scene;
    uint64_t scene_lifetime;
    const void *ready_backing;
    const void *actor;
    uint64_t actor_lifetime;
} MarvelOriginalLayerTickRef;

typedef bool (*MarvelOriginalLayerTickRead)(void *,const MarvelOriginalLayerTickRef *,bool *);
typedef struct MarvelOriginalLayerTickOps {
    void *ctx;
    /* Authority validation only; must not read source properties, select
     * another actor/Scene, or infer the result. */
    bool (*owns_actual_occurrence)(void *,const MarvelOriginalLayerTickRef *);
    MarvelOriginalLayerTickRead actor_active;
    MarvelOriginalLayerTickRead scene_ready;
    MarvelOriginalLayerTickRead actor_ticked_when_not_ready;
    MarvelOriginalLayerTickRead actor_should_tick;
    /* Virtual Scene2d.ShouldProcessGameObject(scene,actor); do not
     * substitute the base method's true return for a derived override. */
    MarvelOriginalLayerTickRead scene_should_process_actor;
} MarvelOriginalLayerTickOps;

typedef enum MarvelOriginalLayerTickVisit {
    MARVEL_ORIGINAL_LAYER_TICK_UNAVAILABLE,
    MARVEL_ORIGINAL_LAYER_TICK_INCOMPLETE,
    MARVEL_ORIGINAL_LAYER_TICK_RETURNED
} MarvelOriginalLayerTickVisit;

static inline bool marvel_original_layer_tick_ref_valid(const MarvelOriginalLayerTickRef *r)
{
    return r&&r->layer&&r->layer_lifetime&&r->scene&&r->scene_lifetime&&r->ready_backing&&
        r->actor&&r->actor_lifetime;
}
static inline bool marvel_original_layer_tick_read(const MarvelOriginalLayerTickOps *ops,
    const MarvelOriginalLayerTickRef *r,MarvelOriginalLayerTickRead read,bool *value)
{
    return read&&ops->owns_actual_occurrence(ops->ctx,r)&&read(ops->ctx,r,value)&&
        ops->owns_actual_occurrence(ops->ctx,r);
}

/* #16424. Invoke on the actual caller's selected Scene and current actor
 * occurrence, once. A false original return is RETURNED, not INCOMPLETE.
 * Failed/incomplete callback occurrences must not be replayed by the
 * caller as though no source call had happened. */
static inline MarvelOriginalLayerTickVisit marvel_original_layer_can_tick(
    const MarvelOriginalLayerTickRef *ref,const MarvelOriginalLayerTickOps *ops,bool *out)
{
    if(!marvel_original_layer_tick_ref_valid(ref)||!ops||!ops->owns_actual_occurrence||
       !out||!ops->owns_actual_occurrence(ops->ctx,ref))
        return MARVEL_ORIGINAL_LAYER_TICK_UNAVAILABLE;
    const MarvelOriginalLayerTickRef r=*ref;
    bool value;
    if(!marvel_original_layer_tick_read(ops,&r,ops->actor_active,&value))
        return MARVEL_ORIGINAL_LAYER_TICK_INCOMPLETE;
    if(!value){*out=false;return MARVEL_ORIGINAL_LAYER_TICK_RETURNED;}
    if(!marvel_original_layer_tick_read(ops,&r,ops->scene_ready,&value))
        return MARVEL_ORIGINAL_LAYER_TICK_INCOMPLETE;
    if(!value){
        if(!marvel_original_layer_tick_read(ops,&r,ops->actor_ticked_when_not_ready,&value))
            return MARVEL_ORIGINAL_LAYER_TICK_INCOMPLETE;
        if(!value){*out=false;return MARVEL_ORIGINAL_LAYER_TICK_RETURNED;}
    }
    if(!marvel_original_layer_tick_read(ops,&r,ops->actor_should_tick,&value))
        return MARVEL_ORIGINAL_LAYER_TICK_INCOMPLETE;
    if(!value){*out=false;return MARVEL_ORIGINAL_LAYER_TICK_RETURNED;}
    if(!marvel_original_layer_tick_read(ops,&r,ops->scene_should_process_actor,&value))
        return MARVEL_ORIGINAL_LAYER_TICK_INCOMPLETE;
    *out=value;return MARVEL_ORIGINAL_LAYER_TICK_RETURNED;
}
#endif
