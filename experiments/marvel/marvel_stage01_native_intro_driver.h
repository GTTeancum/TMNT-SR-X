#ifndef MARVEL_STAGE01_NATIVE_INTRO_DRIVER_H
#define MARVEL_STAGE01_NATIVE_INTRO_DRIVER_H

#include "cutscene.h"
#include "marvel_scene_identity.h"
#include "marvel_stage01_room_intro_source.h"

/* Requires stage01-native-intro-driver.opt-in.patch, not a second scene or
 * synthetic CutscenePlayer. The native actor constructor and source
 * publication are independent prerequisites; do not bind on an unresolved
 * stock surrogate. This route uses the genuine native scheduler slots. */
typedef struct MarvelStage01NativeIntroDriver {
    Scene *scene;
    CutscenePlayer *controller;
    const MarvelSceneIdentityOwner *ids;
    MarvelStage01Id scene_id,controller_id,marker_id,content_id,selected_id;
    MarvelNYRoomIntroSource *source;
    MarvelNYRoomIntroBridge *bridge;
    const MarvelNYCutOps *inner;
    const MarvelNYCutPlayerOps *outer;
    void *owner_ctx;
    /* If the actual source reaches a separate explicit Start path, the
     * owner supplies its typed implementation. NULL means unsupported,
     * not dispatch stock Start or pretend that it occurred. */
    bool (*explicit_start)(void *, struct MarvelStage01NativeIntroDriver *);
    /* Final storage retirement only, possibly after other room objects
     * are gone. The original world/cast teardown visits belong upstream,
     * while their bodies are still live. Do not run a second Stop here. */
    void (*retire_storage)(void *, struct MarvelStage01NativeIntroDriver *);
    bool bound,retired;
} MarvelStage01NativeIntroDriver;

static inline bool marvel_stage01_native_intro_matches(
    const MarvelStage01NativeIntroDriver *d,const CutscenePlayer *cp,
    const Scene *scene)
{
    SceneObject *actor=NULL,*marker=NULL;
    if (!d || !d->bound || d->retired || !cp || d->controller!=cp ||
        !scene || d->scene!=scene || cp->scene!=scene || !d->ids ||
        d->ids->scene!=scene || !d->source || !d->bridge ||
        d->source->scene!=d->scene_id ||
        d->source->controller!=d->controller_id ||
        d->source->content_owner!=d->content_id ||
        d->source->selected_cutscene!=d->selected_id ||
        d->bridge->actor!=d->controller_id ||
        d->bridge->first_cast_target!=d->marker_id ||
        !marvel_scene_identity_resolve(d->ids,d->controller_id,&actor) ||
        actor!=&cp->proxy.obj || actor->kind!=OBJ_CUTSCENE ||
        !marvel_scene_identity_resolve(d->ids,d->marker_id,&marker) ||
        !marker || marker==actor)
        return false;
    return true;
}

static inline bool marvel_stage01_native_intro_resolve(void *ctx,CutscenePlayer *cp)
{
    MarvelStage01NativeIntroDriver *d=ctx;
    return marvel_stage01_native_intro_matches(d,cp,cp->scene) &&
        marvel_ny_room_intro_source_init(d->source,d->bridge,
            d->scene_id,d->controller_id,d->content_id,d->selected_id,
            d->inner,d->outer);
}

static inline bool marvel_stage01_native_intro_reset(void *ctx,CutscenePlayer *cp,Scene *scene)
{
    MarvelStage01NativeIntroDriver *d=ctx;
    return marvel_stage01_native_intro_matches(d,cp,scene) &&
        d->source->phase==MARVEL_NY_INTRO_SOURCE_LIVE &&
        marvel_ny_room_intro_reset(d->bridge,d->scene_id,d->controller_id,d->selected_id);
}

static inline bool marvel_stage01_native_intro_tick(void *ctx,CutscenePlayer *cp,Scene *scene,float dt)
{
    MarvelStage01NativeIntroDriver *d=ctx;
    return marvel_stage01_native_intro_matches(d,cp,scene) &&
        d->source->phase==MARVEL_NY_INTRO_SOURCE_LIVE &&
        marvel_ny_room_intro_tick(d->bridge,d->scene_id,d->controller_id,d->selected_id,dt);
}

static inline bool marvel_stage01_native_intro_start(void *ctx,CutscenePlayer *cp)
{
    MarvelStage01NativeIntroDriver *d=ctx;
    return marvel_stage01_native_intro_matches(d,cp,cp->scene) &&
        d->source->phase==MARVEL_NY_INTRO_SOURCE_LIVE &&
        d->explicit_start && d->explicit_start(d->owner_ctx,d);
}

/* These are the actual native outer FSM fields written by the required
 * MarvelNYCutPlayerOps.publish_state provider; the inner iterator is
 * the selected typed program, not cp->running from the stock iterator.
 * The provider must also publish the native WaveProxy.blocking on its
 * state transition. A failed driver stays failed; callers must stop boot
 * or play at that failure, not infer an ordinary unlocked actor. */
static inline bool marvel_stage01_native_intro_playing(void *ctx,const CutscenePlayer *cp)
{
    const MarvelStage01NativeIntroDriver *d=ctx;
    return marvel_stage01_native_intro_matches(d,cp,cp->scene) &&
        d->source->phase==MARVEL_NY_INTRO_SOURCE_LIVE &&
        d->bridge->phase==MARVEL_NY_ROOM_INTRO_LIVE &&
        cp->state==MARVEL_NY_CUT_PLAYER_PLAYING &&
        d->bridge->program.begun && !d->bridge->program.exhausted;
}

static inline bool marvel_stage01_native_intro_done(void *ctx,const CutscenePlayer *cp)
{
    const MarvelStage01NativeIntroDriver *d=ctx;
    return marvel_stage01_native_intro_matches(d,cp,cp->scene) &&
        d->source->phase==MARVEL_NY_INTRO_SOURCE_LIVE &&
        d->bridge->phase==MARVEL_NY_ROOM_INTRO_LIVE &&
        cp->state==MARVEL_NY_CUT_PLAYER_FINISHED;
}

static inline void marvel_stage01_native_intro_retire(void *ctx,CutscenePlayer *cp)
{
    MarvelStage01NativeIntroDriver *d=ctx;
    /* Native Free may be late. Do not dereference room actor/marker tables. */
    if (!d || d->retired || d->controller!=cp) return;
    d->retired=true;
    d->bound=false;
    d->retire_storage(d->owner_ctx,d);
}

/* The retained owner, callback tables and resource must outlive the bound
 * native object's uses. Initialize d with all fields except bound/retired
 * from the one actual source occurrence after selection and role bind.
 * ids is the room's real native identity owner; stage role IDs must be in
 * its namespace, with no conversion from ordinal or pointer. The caller
 * retains both native incarnations through the current visit. */
static inline bool marvel_stage01_native_intro_bind(MarvelStage01NativeIntroDriver *d)
{
    static const CutscenePlayerDriver driver={
        .resolve=marvel_stage01_native_intro_resolve,
        .reset=marvel_stage01_native_intro_reset,
        .tick=marvel_stage01_native_intro_tick,
        .start=marvel_stage01_native_intro_start,
        .isPlaying=marvel_stage01_native_intro_playing,
        .isDone=marvel_stage01_native_intro_done,
        .retire=marvel_stage01_native_intro_retire
    };
    if (!d || d->bound || d->retired || !d->controller || !d->scene ||
        !d->scene_id || !d->controller_id || !d->marker_id || !d->content_id ||
        !d->selected_id || !d->source || !d->bridge || !d->inner || !d->outer ||
        !d->retire_storage || d->source->phase!=MARVEL_NY_INTRO_SOURCE_SELECTED ||
        d->bridge->phase!=MARVEL_NY_ROOM_INTRO_BOUND)
        return false;
    d->bound=true;
    if (!marvel_stage01_native_intro_matches(d,d->controller,d->scene) ||
        !cutscenePlayerBindAuthoredDriver(d->controller,&driver,d)) {
        d->bound=false;
        return false;
    }
    return true;
}

#endif
