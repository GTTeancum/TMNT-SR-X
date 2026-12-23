#ifndef MARVEL_STAGE01_PRODUCT_CAST_OWNER_H
#define MARVEL_STAGE01_PRODUCT_CAST_OWNER_H
#include "marvel_stage01_room_owner.h"
#include "marvel_stage01_native_intro_casts.h"
#include "marvel_stage01_native_basic_writer.h"
#include "marvel_stage01_native_common_actor.h"
#include "marvel_stage01_native_body_materializer.h"
#include "marvel_stage01_native_placement_owner.h"
#include "marvel_stage01_intro_roster.h"
#include "fx.h"

typedef struct MarvelStage01LiveAnimatorIdentity {
    MarvelStage01Id id,actor;
    Animator *animator;
} MarvelStage01LiveAnimatorIdentity;
typedef struct MarvelStage01ProductCastClassOps {
    void *ctx;
    /* Actual Wave Basic runtime visual/typed message owner, not a pose-only
     * native stock BasicAnim. Exact source raw AnimationSet/Texture keys are
     * separately read from the admitted original catalog. */
    bool (*basic_ready)(void *,MarvelStage01Id,BasicAnim *,const MarvelStage01BasicReceipt *);
    bool (*basic_rgba)(void *,BasicAnim *,uint8_t[4]);
    bool (*basic_set_rgba)(void *,BasicAnim *,const uint8_t[4]);
    bool (*basic_position)(void *,BasicAnim *,Vec3); /* virtual setter also updates animator offset position */
    bool (*basic_flip)(void *,BasicAnim *,bool); /* base then actual animator flip */
    bool (*basic_prepare_clip)(void *,BasicAnim *,unsigned clip); /* exact Wave variant sheets + message readiness */
    /* Actual concrete common Actor2d owner of real Player or actual
     * authored Beetle; check exact Character pointer and real input lease.
     * The caller supplies only its true retained class binding. */
    bool (*common_actor)(void *,MarvelStage01Id,SceneObject *,MarvelStage01NativeCommonActor **);
    /* Publish actual source Character animator RGBA to real renderer owner.
     * No stock inverse-shade/alpha-only surrogate. */
    bool (*common_rgba_publish)(void *,MarvelStage01NativeCommonActor *,const uint8_t[4]);
    /* Exact later-op ParticleFX owner (three actual authored casts). */
    bool (*particle_capture)(void *,MarvelStage01Id,SceneObject *,MarvelStage01IntroNativeBindingView *);
    bool (*particle_position)(void *,MarvelStage01Id,SceneObject *,Vec3);
    bool (*particle_active)(void *,MarvelStage01Id,SceneObject *,bool);
    bool (*particle_flip)(void *,MarvelStage01Id,SceneObject *,bool);
    /* Actual current camera settings/geometry. Scope ordinary product
     * 480x270, zoom1, scene Offset zero, EditorLockCamera true; source
     * map dimensions independently verified from typed collision layer. */
    bool (*camera_geometry)(void *,MarvelStage01Id,float *zoom,bool *editor_lock,bool *editor);
    bool (*active_collision_manager)(void *,bool *);
    /* Actual source PlayerManager state and source per-body KO/jump
     * predicates (separate from native enum or stock player slots). */
    size_t (*player_count)(void *);
    bool (*player_at)(void *,size_t,MarvelStage01Id *);
    bool (*player_id)(void *,MarvelStage01Id,int32_t *);
    bool (*current_hero_index)(void *,MarvelStage01Id,unsigned *);
    bool (*player_is_ko)(void *,MarvelStage01DetachedBody *,bool *);
    bool (*player_is_jumping)(void *,MarvelStage01DetachedBody *,bool *);
    bool (*player_authority)(void *,MarvelStage01DetachedBody *,bool *);
} MarvelStage01ProductCastClassOps;
typedef struct MarvelStage01ProductCastOwner {
    MarvelStage01RoomOwner *room;
    MarvelStage01NativeBodyOwner *body_owner;
    MarvelStage01NativePlacementOwner *placement;
    const MarvelStage01BasicWriter *basics;
    const MarvelStage01ProductCastClassOps *ops;
    const MarvelStage01SelectedTemplateOwner *selected;
    MarvelStage01IntroRoster roster;
    MarvelStage01LiveAnimatorIdentity *animators;
    size_t animator_capacity,animator_count;
    uint64_t *animator_serial;
    bool bound,failed;
} MarvelStage01ProductCastOwner;
bool marvel_stage01_product_cast_owner_arm(MarvelStage01ProductCastOwner *);
bool marvel_stage01_product_cast_owner_configure_casts(MarvelStage01ProductCastOwner *,MarvelStage01IntroCastOwner *);
bool marvel_stage01_product_cast_actor_active(void *,MarvelStage01Id,SceneObject *,bool);
bool marvel_stage01_product_cast_actor_despawn(void *,MarvelStage01Id,SceneObject *);
bool marvel_stage01_product_cast_animator_resolve(void *,MarvelStage01Id,MarvelStage01Id *,Animator **);
bool marvel_stage01_product_cast_animator_ready(void *,MarvelStage01Id,Animator *);
bool marvel_stage01_product_cast_prepare_clip(void *,MarvelStage01Id,Animator *,int32_t);
bool marvel_stage01_product_cast_bind_animation_id(void *,MarvelStage01Id,Animator *,MarvelCookedBytes,bool,int32_t *);
bool marvel_stage01_product_cast_actor_play(void *,MarvelStage01Id,SceneObject *,MarvelCookedBytes,bool,float);
bool marvel_stage01_product_cast_animator_rgba(void *,MarvelStage01Id,Animator *,const uint8_t[4]);
bool marvel_stage01_product_cast_scene_ready(void *,MarvelStage01Id,bool *);
bool marvel_stage01_product_player_authority(void *,MarvelStage01DetachedBody *,bool *);
bool marvel_stage01_product_player_dead(void *,MarvelStage01DetachedBody *,bool *);
bool marvel_stage01_product_player_visible(void *,MarvelStage01DetachedBody *,bool *);
bool marvel_stage01_product_set_player_visible(void *,MarvelStage01DetachedBody *,bool);
#endif
