#ifndef MARVEL_STAGE01_INSTANCED_POOL_RUNTIME_H
#define MARVEL_STAGE01_INSTANCED_POOL_RUNTIME_H
#include "marvel_stage01_instanced_pool_registry_bridge.h"
#include "marvel_original_global_pool_runtime.h"
#include "marvel_stage01_product_common_owner.h"
/* Product session's actual GameObjectPoolManager source lifetime and
 * SceneInstance (scene-lifetime, non-global content) extension. No fake
 * pool/member, no production Story publication from CLASS_PROOF. */
typedef struct MarvelStage01InstancePoolRuntimeHooks {
    void *ctx;
    /* Actual remaining owner GUIDs (e.g. detached hero owner) including
     * explicit complete-empty owner proof when genuinely absent. */
    bool (*external_guid_exists)(void*,MarvelCookedGuid,bool*);
    /* Only the explicit complete authenticated CLASS_PROOF local scope
     * that uses class_no_extra_guids as its remaining GUID owner. Performs
     * the same direct proof and actual global member scan in one call;
     * never a product or class scope with independent unknown owners. */
    bool scoped_class_guid_domain;
    void *camera_owner;
    bool (*visible_rect)(void*,const Scene*,Rect,bool*);
    /* Original Enemy.JustSpawned after base visibility:
     * nullable actual SpawnSequencePlayer.Reset then source FSM.ChangeState(3).
     * Callback owns concrete actual subtype state. No fake success. */
    bool (*enemy_just_spawned_after_base)(void*,MarvelStage01InstancedBody*);
    /* Original native Enemy.Uninit/actual inherited cleanup including
     * reload users, attack/state references, movement and all messages.
     * Invoked before CommonRuntimeActor storage is retired. */
    bool (*retire_original_enemy)(void*,MarvelStage01InstancedBody*);
    /* Explicit class-only diagnostic cleanup after source pool proof;
     * does not represent original virtual Enemy.Uninit. */
    bool (*retire_class_enemy)(void*,MarvelStage01InstancedBody*);
    void (*fault)(void*);
} MarvelStage01InstancePoolRuntimeHooks;
typedef struct MarvelStage01InstancePoolBinding {
    const MarvelStage01InstancedPoolEntry *entry;
    const ScenePool *native;
    uint64_t generation;
    size_t committed_count;
    bool registered;
} MarvelStage01InstancePoolBinding;
typedef struct MarvelStage01InstancePoolRuntime {
    MarvelStage01InstancedPoolServices services;
    MarvelStage01InstancedPoolRegistryBridge bridge;
    MarvelOriginalGlobalPoolRuntime *global;
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01InstancedPoolOwner *pools;
    const MarvelStage01InstancePoolRuntimeHooks *hooks;
    MarvelStage01InstancePoolBinding *bindings;
    size_t count,capacity;
    uint64_t *serial;
    const MarvelStage01InstancedPoolEntry *pending;
    MarvelProductPoolScope content_scope;
    bool prepared,bound,failed,unregistered,original_uninit_done;
} MarvelStage01InstancePoolRuntime;
/* EagerSession owns its actual instance registry bridge and group owner.
 * Prepare stable services first, pass &runtime.services to EagerSession,
 * then bind the same actual prepared bridge before the first original Init. */
bool marvel_stage01_instance_pool_runtime_prepare_services(MarvelStage01InstancePoolRuntime*,
    MarvelOriginalGlobalPoolRuntime*,MarvelStage01ProductCommonOwner*,MarvelStage01SourceRegistry*,
    MarvelStage01InstancedPoolOwner*,MarvelStage01InstancePoolBinding*,size_t,const MarvelStage01InstancePoolRuntimeHooks*,uint64_t*);
bool marvel_stage01_instance_pool_runtime_bind_prepared(MarvelStage01InstancePoolRuntime*,MarvelStage01InstancedPoolRegistryBridge*);
/* Prebind before room's actual forward Init; registry generation and
 * class source context become live only when original Scene.Init entered. */
bool marvel_stage01_instance_pool_runtime_prepare(MarvelStage01InstancePoolRuntime*,
    MarvelOriginalGlobalPoolRuntime*,MarvelStage01ProductCommonOwner*,MarvelStage01SourceRegistry*,
    MarvelStage01InstancedPoolOwner*,MarvelStage01LiveFactoryOwner*,MarvelStage01InstancedPoolEntry*,size_t,
    MarvelStage01InstancePoolBinding*,size_t,const MarvelStage01InstancePoolRuntimeHooks*,
    uint64_t *durable_pool_serial,uint64_t *allocation_serial,uint64_t *guid_serial);
/* Explicit no-extra-GUID proof only in the actual authenticated isolated
 * class diagnostic with no allocated hero records and complete dictionary
 * consisting exclusively of recognized actual ordinary/particle/newspaper/
 * instance owners. A genuine attached/detached Hero owner must instead
 * provide its own source GUID query. Not a product shortcut. */
bool marvel_stage01_instance_pool_runtime_class_no_extra_guids(void*,MarvelCookedGuid,bool*);
/* Nonrecursive peer GUID domain for actual class-local HeroPoolOwner
 * allocating after the Boss original SceneInstance groups. Includes
 * all actual SceneInstance detached GUIDs and known real global pools,
 * not the caller's own HeroRuntime GUID table. */
bool marvel_stage01_instance_pool_runtime_peer_guid_exists(void*,MarvelCookedGuid,bool*);
/* Actual global manager's native class proof (no recursive dictionary ownership). */
bool marvel_stage01_instance_pool_runtime_owns_class(void*,const ScenePool*,uint64_t);
/* Explicit class-only diagnostic withdrawal, never original Uninit.
 * Must run while physical Scene and pool list pointers are still live. */
bool marvel_stage01_instance_pool_runtime_unregister(MarvelStage01InstancePoolRuntime*);
/* Product original GameObjectPoolManager.Uninit enumerates SceneInstance
 * keys and dispatches every source virtual Uninit before removing each
 * pool/max. Native storage release remains a separate later operation. */
bool marvel_stage01_instance_pool_runtime_uninit_original(MarvelStage01InstancePoolRuntime*);
#endif
