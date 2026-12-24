#ifndef MARVEL_STAGE01_PRODUCT_ROOM_RESOURCES_H
#define MARVEL_STAGE01_PRODUCT_ROOM_RESOURCES_H
#include "marvel_stage01_product_collision_session.h"
#include "marvel_stage01_product_runtime_authority.h"
#include "marvel_stage01_product_remaining_services.h"
#include "marvel_stage01_product_room_visuals.h"
#include "marvel_stage01_instanced_pool_runtime.h"
#include "marvel_stage01_actor_particle_sources.h"
#include "marvel_stage01_newspaper_product_owner.h"
#include "marvel_stage01_product_stage_context.h"
/* All pointers are stable lifetime-owned production source providers.
 * Resource services are actually installed before native source shells.
 * This does NOT initialize a second CLASS_PROOF Scene or select players. */
typedef struct MarvelStage01ProductRoomResources {
    MarvelStage01ProductRoomSession *session;
    MarvelStage01ProductStageContextOwner *stage_context;
    MarvelStage01ProductRuntimeAuthority *authority;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01SourceRegistryRow *registry_rows;size_t registry_capacity;
    MarvelStage01EagerSession *eager;
    MarvelStage01ProductRemainingServices *remaining;
    MarvelStage01ProductCameraRuntime *camera;
    MarvelStage01ProductCinematicOwner *cinematics;
    MarvelStage01CinematicBus *cinematic_bus;
    MarvelStage01ProductRoomVisuals *visuals;
    MarvelLevel01LiveDrawBridge *draw;
    MarvelLevel01ProductTextureOwner *textures;
    MarvelLevel01ProductTextureOps texture_ops;
    MarvelStage01ActorParticleSources *actor_particles;
    MarvelStage01DumpsterSceneOwner *dumpster,*cube;
    MarvelStage01NewspaperProductOwner *newspaper;
    MarvelSourceNewGuidOwner *guid;
    MarvelStage01InstancePoolRuntime *instances;
    MarvelStage01InstancePoolBinding *instance_rows;
    MarvelStage01FrameActorRef *frame_rows;size_t frame_capacity;
    const MarvelStage01ProductRemainingHooks *remaining_hooks;
    const MarvelStage01EnemyResetOps *enemy_reset;
    const MarvelSourceClassContextOps *class_context;
    const MarvelStage01InstancePoolRuntimeHooks *instance_hooks;
    const MarvelStage01ProductCameraBaseSource *camera_base;
    const MarvelStage01ProductCameraRuntimeHooks *camera_hooks;
    const MarvelStage01ProductCollisionSourceOps *collision_source;
    const MarvelStage01CollisionDomainHooks *collision_hooks;
    const MarvelStage01OriginalWaveSourceOps *wave_source;
    const MarvelStage01OriginalFrameOps *frame_source;
    MarvelCookedBytes newspaper_actor,newspaper_project,dumpster_actor,dumpster_project,cube_actor,cube_project;
    void *asset_ctx;bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    void *overlay_ctx;bool(*owns_overlay)(void*,const SceneObject*,uint64_t);
    void *context_ctx;bool(*read_scene_identity)(void*,MarvelStage01RoomOwner*,MarvelStage01Id*);
    /* Associate actual process ParisMath RNG with the native scene; not
       a newly seeded class-only diagnostic stream. */
    bool(*attach_actual_source_rng)(void*,MarvelStage01RoomOwner*);
    bool(*prepare_cinematic_backing)(void*,MarvelStage01ProductCinematicOwner*,MarvelStage01RoomOwner*);
    bool(*publish_context)(void*,MarvelStage01RoomOwner*);
    void(*revoke_context)(void*,MarvelStage01RoomOwner*);
    uint64_t *serial;
    MarvelStage01ProductRoomSessionServices services;
    bool configured,prepared,failed;
} MarvelStage01ProductRoomResources;
/* This registers direct resource/visual callbacks; caller invokes actual
 * room_session_configure with &resources.services, binds collision, then
 * actual selected Story launch. No original source class is created here. */
bool marvel_stage01_product_room_resources_configure(MarvelStage01ProductRoomResources*);
bool marvel_stage01_product_room_resources_dynamic_particle(void*,const SceneObject*,const MarvelParticleFXNative**);
bool marvel_stage01_product_room_resources_dynamic_allocation(void*,const SceneObject*,uint64_t*);

#endif
