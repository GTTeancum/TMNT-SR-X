#ifndef MARVEL_STAGE01_NATIVE_INTRO_CASTS_H
#define MARVEL_STAGE01_NATIVE_INTRO_CASTS_H

#include "marvel_stage01_native_intro_driver.h"
#include "marvel_stage01_native_cutscene_node.h"
#include "marvel_stage01_native_room_cinematic.h"
#include "marvel_stage01_native_curve.h"

/* Source-derived native cast metadata for the actual in-room Intro's
 * GameObjectCast and PlayerCast only. The program is the full accepted
 * typed bytes and actual retained typed records; never fabricate a
 * standalone animation cast or cast coordinates from these descriptors.
 * Separate native actor/cast backing and renderer/resource closure are
 * still prerequisites. This does not project native action iteration. */
bool marvel_stage01_project_intro_native_casts(
    const MarvelNYCutProgram *,LvlCutsceneCast *,size_t capacity);

typedef struct MarvelStage01IntroNativeCastRecord {
    MarvelStage01Id id,actor,participant;
    size_t ordinal;
    CutsceneCast *native;
    const MarvelCookedCutsceneCast *authored;
    Vec3 start_position; /* actual BasicGameObjectCutsceneCast start field */
    bool start_flipped,has_body,animated_gameobject;
    Animator *animator; /* originally captured SetGameObject operand */
    MarvelCookedBytes animation_set,texture_path,start_animation;
    MarvelStage01Id follow; /* actual source Follow, initially null */
} MarvelStage01IntroNativeCastRecord;

typedef struct MarvelStage01IntroAnimatorView {
    MarvelStage01Id animator_id; /* actual live native Animator identity */
    uint8_t rgba[4];             /* original Animator.AnimColor view */
    bool animated_actor_class;  /* actual source virtual/class predicate */
} MarvelStage01IntroAnimatorView;

typedef struct MarvelStage01IntroNativeBindingView {
    Vec3 position; /* actual virtual GameObject2d.Position at SetGameObject */
    bool flipped,has_body,animated_gameobject;
    Animator *animator; /* actual original IAnimatedGameObject.Animator */
    MarvelCookedBytes animation_set,texture_path,current_animation;
} MarvelStage01IntroNativeBindingView;

typedef struct MarvelStage01IntroCastOwner {
    void *product_ctx;
    void *effects_ctx; /* configured by the one native cinematic effects owner */
    /* Either original dedicated Intro route or generic source-owned
     * native room cinematic route (Crowd and optionally Intro). */
    MarvelStage01NativeIntroDriver *driver;
    MarvelStage01NativeRoomCinematic *room_driver;
    /* Captured by arm from the actual selected driver, not configured by
     * the caller independently. The current visit rechecks that owner. */
    Scene *scene;
    CutscenePlayer *controller;
    const MarvelSceneIdentityOwner *ids;
    MarvelStage01Id scene_id,controller_id,marker_id;
    const MarvelNYCutProgram *runtime_program;
    const MarvelSceneParticipants *participants;
    const MarvelStage01NativeCutsceneNode *player0_marker;
    MarvelStage01IntroNativeCastRecord *records;
    size_t capacity,count;
    uint64_t *cast_serial; /* actual cast-instance registration counter, never source ordinal */
    bool armed,failed;

    /* Product's actual current room and real PlayerManager/PlayerInfo. */
    bool (*active_scene)(void *,MarvelStage01Id *);
    bool (*find_player_info)(void *,uint8_t player_id,MarvelStage01Id *);
    MarvelSceneReadPlayerFlag read_player_flag;
    bool (*player_can_do)(void *,MarvelStage01Id actor,bool *);
    /* Check original GameObjectCast Find's reached native actor against
     * the actual same-room source occurrence + emitted receipt; name or
     * an ordinal by itself is not proof of source identity. */
    bool (*authenticate_gameobject)(void *,const MarvelCookedCutsceneCast *,
        const Scene *,const SceneObject *,MarvelSceneIdentity);
    /* Bind the actual animator associated with this actor instance. The
     * owner derives color/class from true original typed backing. */
    bool (*animator_view)(void *,MarvelStage01Id,Animator *,MarvelStage01IntroAnimatorView *);
    /* Actual SetGameObject capture for a non-CutsceneNode native actor.
     * Source captures Position into both current/start; actual animator,
     * texture/animation keys and body interface are retained as well.
     * This must not substitute a physical StageCamera for the real typed
     * camera actor or approximate a Character position setter. */
    bool (*capture_actor_binding)(void *,MarvelStage01Id,SceneObject *,
        MarvelStage01IntroNativeBindingView *);
    bool (*set_actor_position)(void *,MarvelStage01Id,SceneObject *,Vec3);
    bool (*set_actor_initial_position)(void *,MarvelStage01Id,SceneObject *,Vec3);
    bool (*set_actor_horizontal_flip)(void *,MarvelStage01Id,SceneObject *,bool);
    /* Source BasicGameObjectCast visibility/alpha calls the current actual
     * IAnimatedGameObject.Animator property (not the cached Cast.Animator)
     * after updating its Cast field. Alpha must preserve source RGB/color
     * semantics; the stock BasicAnim-only setter is not adequate. */
    bool (*set_actor_visible)(void *,MarvelStage01Id,SceneObject *,bool);
    bool (*set_actor_alpha)(void *,MarvelStage01Id,SceneObject *,float);
    /* Source BasicGameObjectCutsceneCast.set_Position resets the actual
     * body network-prediction/blend displacement after a reached setter.
     * The provider owns the real body visit even on local play. */
    bool (*reset_body_displacement)(void *,MarvelStage01Id,SceneObject *);
    /* Actual source Scene.SpawnPlayer, including genuine normal refusal.
     * High placement owner supplies this visit. */
    MarvelNYCutSpawnVisit (*visit_original_scene_spawn_player)(
        void *,MarvelStage01Id scene,MarvelStage01Id participant,
        MarvelNYPosition,bool at_spawn,bool force);
} MarvelStage01IntroCastOwner;

/* Before actual reached inner Init, bind source-selected cast descriptors
 * to the true retained native actor's actual cast storage. The storage
 * must come from the genuine source projection, not TMNT's cutscene
 * library. All callbacks retain the same actual room/owners during their
 * synchronous original effects. No fallback, second stock iterator or
 * actor creation on failure. */
bool marvel_stage01_intro_casts_arm(MarvelStage01IntroCastOwner *);

/* Fill the concrete cast/scene-spawn subset of MarvelNYCutOps for the
 * same owner; the remaining actual source services must already be
 * implemented by product providers with ops->ctx == owner. */
bool marvel_stage01_intro_cast_ops(MarvelStage01IntroCastOwner *,MarvelNYCutOps *);

#endif
