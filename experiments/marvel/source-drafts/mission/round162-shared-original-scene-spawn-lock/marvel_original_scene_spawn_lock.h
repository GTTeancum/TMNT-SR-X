#ifndef MARVEL_ORIGINAL_SCENE_SPAWN_LOCK_H
#define MARVEL_ORIGINAL_SCENE_SPAWN_LOCK_H
#include <stdbool.h>
#include <stdint.h>

typedef struct MarvelOriginalSpawnLockActor {
    const void *object;
    uint64_t lifetime;
} MarvelOriginalSpawnLockActor;
typedef struct MarvelOriginalSpawnLockRef {
    const void *scene;
    uint64_t scene_lifetime;
    const void *requests;
    uint64_t requests_lifetime;
    const void *delay_backing,*enabled_backing;
} MarvelOriginalSpawnLockRef;
typedef struct MarvelOriginalSpawnLockOps {
    void *ctx;
    bool (*owns)(void *,const MarvelOriginalSpawnLockRef *);
    bool (*contains)(void *,const MarvelOriginalSpawnLockRef *,MarvelOriginalSpawnLockActor,bool *);
    bool (*add)(void *,const MarvelOriginalSpawnLockRef *,MarvelOriginalSpawnLockActor);
    bool (*remove)(void *,const MarvelOriginalSpawnLockRef *,MarvelOriginalSpawnLockActor,bool *);
    bool (*count)(void *,const MarvelOriginalSpawnLockRef *,int32_t *);
    bool (*get_item)(void *,const MarvelOriginalSpawnLockRef *,int32_t,MarvelOriginalSpawnLockActor *);
    bool (*active)(void *,const MarvelOriginalSpawnLockRef *,MarvelOriginalSpawnLockActor,bool *);
    bool (*remove_at)(void *,const MarvelOriginalSpawnLockRef *,int32_t);
    bool (*get_delay)(void *,const MarvelOriginalSpawnLockRef *,float *);
    bool (*set_delay)(void *,const MarvelOriginalSpawnLockRef *,float);
    bool (*get_enabled)(void *,const MarvelOriginalSpawnLockRef *,bool *);
    bool (*set_enabled)(void *,const MarvelOriginalSpawnLockRef *,bool);
} MarvelOriginalSpawnLockOps;
typedef enum MarvelOriginalSpawnLockResult {
    MARVEL_ORIGINAL_SPAWN_LOCK_UNAVAILABLE,
    MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE,
    MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED
} MarvelOriginalSpawnLockResult;
static inline bool marvel_original_spawn_lock_ref_valid(const MarvelOriginalSpawnLockRef *r)
{return r&&r->scene&&r->scene_lifetime&&r->requests&&r->requests_lifetime&&r->delay_backing&&r->enabled_backing;}
static inline bool marvel_original_spawn_lock_owns(const MarvelOriginalSpawnLockOps *o,const MarvelOriginalSpawnLockRef *r)
{return marvel_original_spawn_lock_ref_valid(r)&&o&&o->owns&&o->owns(o->ctx,r);}
static inline bool marvel_original_spawn_lock_actor_nullable(MarvelOriginalSpawnLockActor a)
{return (!!a.object)==(!!a.lifetime);}

/* Original #13175: actual list equality, not authored GUID equality.
 * Null is a valid List.Contains/Add argument; Cleanup dereferences it. */
static inline MarvelOriginalSpawnLockResult marvel_original_scene_request_spawner_disabled(
    const MarvelOriginalSpawnLockRef *r,const MarvelOriginalSpawnLockOps *o,MarvelOriginalSpawnLockActor a)
{
    if(!marvel_original_spawn_lock_owns(o,r)||!marvel_original_spawn_lock_actor_nullable(a))
        return MARVEL_ORIGINAL_SPAWN_LOCK_UNAVAILABLE;
    bool found;
    if(!o->contains||!o->contains(o->ctx,r,a,&found)||!marvel_original_spawn_lock_owns(o,r))
        return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    if(!found&&(!o->add||!o->add(o->ctx,r,a)||!marvel_original_spawn_lock_owns(o,r)))
        return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    return MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED;
}
/* Original #13177: Remove result ignored; Count==0 sets delay even if
 * the requested object was not present. No clamp or timer addition. */
static inline MarvelOriginalSpawnLockResult marvel_original_scene_stop_request_spawner_disabled(
    const MarvelOriginalSpawnLockRef *r,const MarvelOriginalSpawnLockOps *o,MarvelOriginalSpawnLockActor a)
{
    if(!marvel_original_spawn_lock_owns(o,r)||!marvel_original_spawn_lock_actor_nullable(a))
        return MARVEL_ORIGINAL_SPAWN_LOCK_UNAVAILABLE;
    bool ignored;int32_t count;
    if(!o->remove||!o->remove(o->ctx,r,a,&ignored)||!marvel_original_spawn_lock_owns(o,r)||
       !o->count||!o->count(o->ctx,r,&count)||count<0||!marvel_original_spawn_lock_owns(o,r))
        return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    if(!count&&(!o->set_delay||!o->set_delay(o->ctx,r,0.1f)||!marvel_original_spawn_lock_owns(o,r)))
        return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    return MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED;
}
/* Original #13176: positive delay read again then subtract actual delta;
 * backward exact retained list cleanup; no call to StopRequest and no
 * new delay when removal makes list empty. NaN is unordered. */
static inline MarvelOriginalSpawnLockResult marvel_original_scene_clean_up_cutscene_lock_requests(
    const MarvelOriginalSpawnLockRef *r,const MarvelOriginalSpawnLockOps *o,float delta)
{
    if(!marvel_original_spawn_lock_owns(o,r))return MARVEL_ORIGINAL_SPAWN_LOCK_UNAVAILABLE;
    float delay;
    if(!o->get_delay||!o->get_delay(o->ctx,r,&delay)||!marvel_original_spawn_lock_owns(o,r))
        return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    if(delay>0.0f){
        if(!o->get_delay(o->ctx,r,&delay)||!marvel_original_spawn_lock_owns(o,r)||
           !o->set_delay||!o->set_delay(o->ctx,r,delay-delta)||!marvel_original_spawn_lock_owns(o,r))
            return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    }
    int32_t count;
    if(!o->count||!o->count(o->ctx,r,&count)||count<0||!marvel_original_spawn_lock_owns(o,r))
        return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    for(int32_t i=count-1;i>=0;--i){
        MarvelOriginalSpawnLockActor a={0};bool active;
        if(!o->get_item||!o->get_item(o->ctx,r,i,&a)||!a.object||!a.lifetime||
           !marvel_original_spawn_lock_owns(o,r)||!o->active||!o->active(o->ctx,r,a,&active)||
           !marvel_original_spawn_lock_owns(o,r))
            return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
        if(!active&&(!o->remove_at||!o->remove_at(o->ctx,r,i)||!marvel_original_spawn_lock_owns(o,r)))
            return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED;
}
/* Original #13047: base enabled, empty disables list, ordered delay<=0.
 * Getter is distinct from the raw backing setter #13048. */
static inline MarvelOriginalSpawnLockResult marvel_original_scene_get_spawner_enabled(
    const MarvelOriginalSpawnLockRef *r,const MarvelOriginalSpawnLockOps *o,bool *out)
{
    if(!out||!marvel_original_spawn_lock_owns(o,r))return MARVEL_ORIGINAL_SPAWN_LOCK_UNAVAILABLE;
    bool enabled;int32_t count;float delay;
    if(!o->get_enabled||!o->get_enabled(o->ctx,r,&enabled)||!marvel_original_spawn_lock_owns(o,r))
        return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    if(!enabled){*out=false;return MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED;}
    if(!o->count||!o->count(o->ctx,r,&count)||count<0||!marvel_original_spawn_lock_owns(o,r))
        return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    if(count){*out=false;return MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED;}
    if(!o->get_delay||!o->get_delay(o->ctx,r,&delay)||!marvel_original_spawn_lock_owns(o,r))
        return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    *out=delay<=0.0f;return MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED;
}
static inline MarvelOriginalSpawnLockResult marvel_original_scene_set_spawner_enabled(
    const MarvelOriginalSpawnLockRef *r,const MarvelOriginalSpawnLockOps *o,bool value)
{
    if(!marvel_original_spawn_lock_owns(o,r))return MARVEL_ORIGINAL_SPAWN_LOCK_UNAVAILABLE;
    if(!o->set_enabled||!o->set_enabled(o->ctx,r,value)||!marvel_original_spawn_lock_owns(o,r))
        return MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE;
    return MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED;
}
#endif
