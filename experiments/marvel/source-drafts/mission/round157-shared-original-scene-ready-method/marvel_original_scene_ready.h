#ifndef MARVEL_ORIGINAL_SCENE_READY_H
#define MARVEL_ORIGINAL_SCENE_READY_H
#include <stdbool.h>
#include <stdint.h>

/* One actual original Scene2d instance and its retained Ready property.
 * ready_backing identifies the real per-instance field, NOT a cached
 * frame result, Started, roster state or IsReadyForCutsceneLock. */
typedef struct MarvelOriginalSceneReadyRef {
    const void *scene;
    const void *ready_backing;
    uint64_t lifetime;
} MarvelOriginalSceneReadyRef;
typedef struct MarvelOriginalSceneReadyOps {
    void *ctx;
    bool (*owns_actual_ready)(void *,const MarvelOriginalSceneReadyRef *);
    /* Original #13074/#13075, same actual field; successful callback
     * returns the genuine value/store, never an inferred default. */
    bool (*get_ready)(void *,const MarvelOriginalSceneReadyRef *,bool *);
    bool (*set_ready)(void *,const MarvelOriginalSceneReadyRef *,bool);
} MarvelOriginalSceneReadyOps;
typedef enum MarvelOriginalSceneReadyVisit {
    MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE,
    MARVEL_ORIGINAL_SCENE_READY_INCOMPLETE,
    MARVEL_ORIGINAL_SCENE_READY_RETURNED
} MarvelOriginalSceneReadyVisit;
typedef struct MarvelOriginalSceneReadyOwner {
    MarvelOriginalSceneReadyRef actual;
    const MarvelOriginalSceneReadyOps *ops;
    bool bound,constructed,failed;
} MarvelOriginalSceneReadyOwner;
static inline bool marvel_original_scene_ready_same(const MarvelOriginalSceneReadyRef *a,
    const MarvelOriginalSceneReadyRef *b)
{
    return a&&b&&a->scene&&a->ready_backing&&a->lifetime&&
        a->scene==b->scene&&a->ready_backing==b->ready_backing&&a->lifetime==b->lifetime;
}
static inline bool marvel_original_scene_ready_current(const MarvelOriginalSceneReadyOwner *o)
{
    return o&&o->bound&&!o->failed&&o->ops&&o->ops->owns_actual_ready&&
        o->ops->get_ready&&o->ops->set_ready&&
        o->ops->owns_actual_ready(o->ops->ctx,&o->actual);
}
static inline MarvelOriginalSceneReadyVisit marvel_original_scene_ready_incomplete(MarvelOriginalSceneReadyOwner *o)
{
    o->failed=true;return MARVEL_ORIGINAL_SCENE_READY_INCOMPLETE;
}
/* Actual Scene2d constructor occurrence #13022 IL013a-013c.
 * No Reset/RegainFocus/roster path should call this again. The Ready bool
 * lives in the actual provider's retained field; this owner keeps only
 * the source instance/lifetime and the constructor occurrence proof. */
static inline MarvelOriginalSceneReadyVisit marvel_original_scene_ready_construct(
    MarvelOriginalSceneReadyOwner *o,const MarvelOriginalSceneReadyRef *ref,
    const MarvelOriginalSceneReadyOps *ops)
{
    if(!o||o->bound||o->constructed||o->failed||!marvel_original_scene_ready_same(ref,ref)||
       !ops||!ops->owns_actual_ready||!ops->get_ready||!ops->set_ready||
       !ops->owns_actual_ready(ops->ctx,ref))return MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE;
    *o=(MarvelOriginalSceneReadyOwner){.actual=*ref,.ops=ops,.bound=true};
    if(!ops->set_ready(ops->ctx,&o->actual,false)||!marvel_original_scene_ready_current(o))
        return marvel_original_scene_ready_incomplete(o);
    o->constructed=true;return MARVEL_ORIGINAL_SCENE_READY_RETURNED;
}
/* Original Scene2d.TestEveryoneReady #13202. The caller supplies the
 * actual reached frame occurrence after Context.Tick. No seats or input
 * are involved. A genuine returned false is different from failure. */
static inline MarvelOriginalSceneReadyVisit marvel_original_scene_test_everyone_ready(
    MarvelOriginalSceneReadyOwner *o,const MarvelOriginalSceneReadyRef *ref,bool *out)
{
    if(!o||!o->constructed||!out||!marvel_original_scene_ready_same(&o->actual,ref)||
       !marvel_original_scene_ready_current(o))return MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE;
    const MarvelOriginalSceneReadyOps *ops=o->ops;bool ready;
    if(!ops->get_ready(ops->ctx,&o->actual,&ready)||!marvel_original_scene_ready_current(o))
        return marvel_original_scene_ready_incomplete(o);
    if(!ready){
        if(!ops->set_ready(ops->ctx,&o->actual,true)||!marvel_original_scene_ready_current(o)||
           !ops->get_ready(ops->ctx,&o->actual,&ready)||!marvel_original_scene_ready_current(o))
            return marvel_original_scene_ready_incomplete(o);
    }
    *out=ready;return MARVEL_ORIGINAL_SCENE_READY_RETURNED;
}
/* Actual GameObjectLayer.CanTickGameObject #16424 property read at its
 * reached occurrence. Not the local result saved by #13205, and never a
 * second TestEveryoneReady/constructor invocation. */
static inline MarvelOriginalSceneReadyVisit marvel_original_scene_ready_read_current(
    MarvelOriginalSceneReadyOwner *o,const MarvelOriginalSceneReadyRef *ref,bool *out)
{
    if(!o||!o->constructed||!out||!marvel_original_scene_ready_same(&o->actual,ref)||
       !marvel_original_scene_ready_current(o))return MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE;
    bool ready;
    if(!o->ops->get_ready(o->ops->ctx,&o->actual,&ready)||!marvel_original_scene_ready_current(o))
        return marvel_original_scene_ready_incomplete(o);
    *out=ready;return MARVEL_ORIGINAL_SCENE_READY_RETURNED;
}
#endif
