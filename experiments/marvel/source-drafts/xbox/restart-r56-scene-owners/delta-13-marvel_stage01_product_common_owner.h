#ifndef MARVEL_STAGE01_PRODUCT_COMMON_OWNER_H
#define MARVEL_STAGE01_PRODUCT_COMMON_OWNER_H
#include "marvel_stage01_common_runtime.h"
#include "marvel_stage_data_catalog_owner.h"
#include "marvel_ny_native_context_owner.h"
#include "marvel_stage01_cinematic_message_bus.h"
#include "marvel_stage01_original_room_lifecycle.h"

typedef struct MarvelProductEngineFlags {
    uint64_t context;
    bool editor,network_connected,loading,use_global_content;
} MarvelProductEngineFlags;
typedef struct MarvelProductCommonHooks {
    void *ctx;
    /* Actual current native product ContextManager flags from the same
     * registry which provides NativeContextOps.read_active. */
    bool (*read_engine_flags)(void *,MarvelProductEngineFlags *);
    bool (*set_use_global_content)(void *,bool);
    /* Genuine original global content worker pre-context scope, independent source identity.
     * No class diagnostic, current Context/Scene null authentically. */
    bool (*owns_precontext_globals)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    bool (*owns_precontext_worker)(void*);
    /* Original global CharacterManager worker can overlap an actual
     * Logo/Opening/MainMenu frontend Context. ActiveScene must be null;
     * independent real current frontend registry must own this nonzero
     * context. Never translate an active frontend Context to null. */
    bool (*owns_precontext_frontend)(void*,uint64_t actual_context);
    /* Exact source custom/string handler already associated with actual
     * source class and animation event registry. No generic stock message.
     * Source character classes share the common registration below; only
     * reached class handler behavior remains class-owned. */
    bool (*animation_can)(void *,const MarvelStage01CommonRuntimeActor*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
    bool (*animation_deliver)(void *,MarvelStage01CommonRuntimeActor*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
    /* Actual accepted source SoundID catalog lookup in Loading, no
     * playback or fake sound handler. */
    bool (*animation_sound_qualify)(void *,const MarvelStage01CommonRuntimeActor *,const Animator *,const AnimSet *,const char *);
    bool (*clear_source_parent_child)(void *,MarvelStage01CommonRuntimeActor *,SceneObject*);
    bool (*sender_scene)(void *,const SceneObject *,const Scene **);
    bool (*class_message)(void *,MarvelStage01CommonRuntimeActor *,SceneObject *,int32_t,const void *);
    /* Authenticate complete actual channel (including external class owners).
     * Common-only receiver list cannot stand for unseen other classes. */
    bool (*owns_complete_common_channel)(void *,int32_t);
    /* Actual original MessageSystem.SendMessage final global visits. */
    bool (*message_context)(void *,SceneObject *,int32_t,const void *);
    bool (*message_game_info)(void *,SceneObject *,int32_t,const void *);
    bool (*message_achievement)(void *,SceneObject *,int32_t,const void *);
    void (*fault)(void *,const SceneObject *,const char *);
    /* Normal original worker may overlap the actual frontend loader.
     * One real source synchronized CurrentContext/Loading snapshot avoids
     * rejecting a genuine Context switch between separate native reads. */
    bool (*read_precontext_engine_flags)(void*,MarvelProductEngineFlags*);
    /* Actual process static CollisionManager.DisableInvalidate, shared
     * by global Attack/FX/pool and CharacterManager workers BEFORE common
     * actor construction. Class diagnostics retain isolated local field. */
    bool (*read_collision_invalidation)(void*,bool*);
    bool (*set_collision_invalidation)(void*,bool);
} MarvelProductCommonHooks;
/* Physical native non-Character receiver. Actual typed source class
 * owner must authenticate the object and current allocation/member and
 * report original HasFocus, not the stock native active flag. The
 * independent room identity is re-resolved on every link/dispatch. */
typedef struct MarvelProductExternalReceiver {
    void *ctx;
    SceneObject *body;
    MarvelSceneIdentity member;
    uint64_t allocation,room_generation;
    bool (*owns)(void *,const SceneObject *,MarvelSceneIdentity,uint64_t);
    bool (*has_focus)(void *,const SceneObject *,bool *);
    bool (*process)(void *,SceneObject *,SceneObject *,int32_t,const void *);
} MarvelProductExternalReceiver;
typedef struct MarvelProductCommonLink {
    MarvelStage01CommonRuntimeActor *actor;
    uint64_t allocation,source_generation,serial;
    int32_t message;
    MarvelProductExternalReceiver external;
} MarvelProductCommonLink;
typedef struct MarvelStage01ProductCommonOwner {
    const MarvelStageDataCatalogOwner *catalog;
    const MarvelNYNativeContextOwner *contexts;
    MarvelStage01RoomOwner *room;
    const MarvelProductCommonHooks *hooks;
    MarvelStage01CinematicBus *cinematics;
    MarvelStage01CommonRuntime common;
    MarvelCommonRuntimeOps common_ops;
    MarvelProductCommonLink *links;
    size_t link_capacity,link_count;
    uint64_t source_generation,catalog_generation,link_serial,active_scene_stores;
    /* Exact source Scene2d.ctor store before the reader's actor objects.
       active_scene_stores retains the later Init/Reset/Stage switch visit
       count; total actual source stores include this independent receipt.
       Never synthesize null Active or hide this real constructor write. */
    uint64_t constructor_active_room_generation;
    unsigned constructor_active_stores;
    Scene *active;
    bool messages_disabled,collision_invalidation_disabled,prepared,failed;
    /* Explicit non-Story detached class diagnostic. Never enters a
     * source context or activates a scene, publishes no PlayerInfo. */
    bool class_only,class_global_content,class_local_scene,class_loading,pre_context;
    MarvelCookedBytes pre_engine,pre_game;
    uint64_t class_scene_token;
    const void *class_scene_scope;
    bool (*owns_class_scene)(const void *,const MarvelStage01RoomOwner *,uint64_t,bool entering_active);
    MarvelCookedBytes class_engine,class_game;
    const void *class_scope;
    bool (*owns_class_scope)(const void *,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
} MarvelStage01ProductCommonOwner;

/* Actual entered product retains original source byte spans from Story
 * and same live AttackList/FX native owner. No diagnostic owner or
 * substitute ContextManager registry. */
bool marvel_stage01_product_common_prepare(MarvelStage01ProductCommonOwner *,const MarvelStageDataCatalogOwner *,
    const MarvelNYNativeContextOwner *,const MarvelProductCommonHooks *,MarvelAttackFXRuntime *,
    MarvelParticleRuntimeOwner *,MarvelRetainedAnimOwner *,MarvelStage01CommonRuntimeActor *,size_t,uint64_t *,
    MarvelProductCommonLink *,size_t);
bool marvel_stage01_product_common_prepare_precontext(MarvelStage01ProductCommonOwner*,MarvelCookedBytes,MarvelCookedBytes,
    const MarvelProductCommonHooks*,MarvelAttackFXRuntime*,MarvelParticleRuntimeOwner*,MarvelRetainedAnimOwner*,
    MarvelStage01CommonRuntimeActor*,size_t,uint64_t*,MarvelProductCommonLink*,size_t);
bool marvel_stage01_product_common_prepare_precontext_published(MarvelStage01ProductCommonOwner*,MarvelCookedBytes,MarvelCookedBytes,
    const MarvelProductCommonHooks*,MarvelAttackFXRuntime*,MarvelParticleRuntimeOwner*,MarvelRetainedAnimOwner*,
    MarvelStage01CommonRuntimeActor*,size_t,uint64_t*,MarvelProductCommonLink*,size_t);
/* Same source globals and actual native Context owner; no class proof promotion. */
bool marvel_stage01_product_common_enter_context_owner(MarvelStage01ProductCommonOwner*,const MarvelStageDataCatalogOwner*,const MarvelNYNativeContextOwner*);
bool marvel_stage01_product_common_prepare_class_only(MarvelStage01ProductCommonOwner *,MarvelCookedBytes actual_engine,
    MarvelCookedBytes actual_game,const void *class_scope,
    bool (*owns_class_scope)(const void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),
    const MarvelProductCommonHooks *,MarvelAttackFXRuntime *,MarvelParticleRuntimeOwner *,MarvelRetainedAnimOwner *,
    MarvelStage01CommonRuntimeActor *,size_t,uint64_t *,MarvelProductCommonLink *,size_t);
bool marvel_stage01_product_common_class_only_live(const MarvelStage01ProductCommonOwner *);
/* Explicit separate CLASS_PROOF native local Scene diagnostic, never
 * normal room publication. Bind before physical shell allocation, set
 * active only when independent scoped owner confirms real shell batch.
 * Token is source diagnostic scope identity, NOT RoomOwner.scene_id. */
bool marvel_stage01_product_common_bind_class_scene(MarvelStage01ProductCommonOwner *,MarvelStage01RoomOwner *,
    uint64_t actual_class_scene_token,const void *scope,
    bool (*owns_class_scene)(const void *,const MarvelStage01RoomOwner *,uint64_t,bool entering_active));
bool marvel_stage01_product_common_class_scene_active(MarvelStage01ProductCommonOwner *,bool reset_visit);
/* Outer scoped diagnostic owner executes real local original Loading
 * entry/exit and sets actual native animation loading state. Record and
 * cross-check the actual value; detached hero proof still requires false. */
bool marvel_stage01_product_common_class_scene_loading(MarvelStage01ProductCommonOwner *,bool actual_loading);
bool marvel_stage01_product_common_class_scene_live(const MarvelStage01ProductCommonOwner *);
bool marvel_stage01_product_common_attach_room(MarvelStage01ProductCommonOwner *,MarvelStage01RoomOwner *,
    MarvelStage01CinematicBus *);
/* Only actual source Scene2d.ctor volatile Active store, after actual
   native room attachment and before any reader-created actor shells. */
bool marvel_stage01_product_common_constructor_active(MarvelStage01ProductCommonOwner*,MarvelStage01RoomOwner*,void*,
    bool(*owns_actual_constructor_store)(void*,const MarvelStage01RoomOwner*));
bool marvel_stage01_product_common_constructor_active_owns(const MarvelStage01ProductCommonOwner*,const MarvelStage01RoomOwner*);
bool marvel_stage01_product_common_phase(MarvelStage01ProductCommonOwner *,MarvelStage01RoomOwner *,MarvelStage01RoomSourcePhase);
/* Actual original source Scene2d.AnimationMessagesDisabled setter, not
 * inferred from a native camera/cutscene flag. */
/* Real original AddPoolInternal saves and sets CollisionManager.DisableInvalidate
 * and ContextManager.UseGlobalContentManager; restore exact previous values. */
typedef struct MarvelProductPoolScope {bool old_invalid,old_global,entered,global_restored;} MarvelProductPoolScope;
bool marvel_stage01_product_common_pool_begin(MarvelStage01ProductCommonOwner *,bool global,MarvelProductPoolScope *);
bool marvel_stage01_product_common_pool_restore_global(MarvelStage01ProductCommonOwner*,MarvelProductPoolScope*);
bool marvel_stage01_product_common_pool_end(MarvelStage01ProductCommonOwner *,MarvelProductPoolScope *);
bool marvel_stage01_product_common_disable_anim_messages(MarvelStage01ProductCommonOwner *,Scene *,bool);
bool marvel_stage01_product_common_read_active(void *,MarvelStage01Id *);
bool marvel_stage01_product_common_read_context(void *,MarvelCommonContext *);
bool marvel_stage01_product_common_read_precontext_hook_flags(const MarvelProductCommonHooks*,MarvelProductEngineFlags*);
bool marvel_stage01_product_common_read_disable_invalidation(const MarvelStage01ProductCommonOwner*,bool*);
bool marvel_stage01_product_common_precontext_engine_flags(const MarvelStage01ProductCommonOwner*,MarvelProductEngineFlags*);
bool marvel_stage01_product_common_owns_globals(void *,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
/* Original Link/UnlinkAll from a concrete non-Character object's
 * source lifecycle with real current scene membership. Repeated source
 * links append (no dedup); unlink removes every exact receiver incarnation.
 * Cinematic IDs remain owned by their dedicated typed actual bus. */
bool marvel_stage01_product_common_link_external(MarvelStage01ProductCommonOwner *,const MarvelProductExternalReceiver *,int32_t);
bool marvel_stage01_product_common_unlink_external(MarvelStage01ProductCommonOwner *,const MarvelProductExternalReceiver *);
/* Source GameObject2d inherited visibility/audibility getters return
 * Rectangle.Empty / nullable empty respectively (ParticleFX). Execute
 * actual scene camera owner query; the result is not assumed false. */
bool marvel_stage01_product_common_default_visibility(MarvelStage01ProductCommonOwner *,
    const MarvelProductExternalReceiver *,void *camera_owner,
    bool (*actual_scene_visible_rect)(void *,const Scene *,Rect,bool *),bool *source_audible);
bool marvel_stage01_product_common_unlink_actor(MarvelStage01ProductCommonOwner *,MarvelStage01CommonRuntimeActor *);
/* Source global MessageSystem only; source ID direct, never native scene
 * stock enum. Cinematic channels use Max dedicated same-source bus, all
 * other common class channels dispatch reverse actual link order. */
bool marvel_stage01_product_common_send(MarvelStage01ProductCommonOwner *,SceneObject *,int32_t,const void *);
#endif

