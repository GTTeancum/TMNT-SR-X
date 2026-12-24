#ifndef MARVEL_STAGE01_JOINT_ROOM_SCOPE_H
#define MARVEL_STAGE01_JOINT_ROOM_SCOPE_H
#include "marvel_stage01_joint_camera_cinematic_scope.h"
#include "marvel_stage01_joint_remaining_scope.h"
#include "marvel_stage01_actor_particle_sources.h"
#include "marvel_stage01_ordinary_fx_scene_owner.h"
#include "marvel_stage01_loose_fx_animated_owner.h"
/* Real 411/412 authored first room source classes, one actual Eager
 * factory/typed registry/PlayerManager/Camera/CP/Boss/common pool owner.
 * The sole omitted occurrence is CubeBreakable ordinal357 pending the
 * actual linked CosmicCubeSparks source owner. Not a published room. */
typedef struct MarvelStage01FullPostResetOwner MarvelStage01FullPostResetOwner;
typedef struct {
    MarvelStage01JointCameraCinematicScope camera; /* same actual callbacks as Camera175 */
    MarvelStage01JointRemainingScope remaining; /* borrowed services, no second Eager allocation */
    MarvelStage01JointBossAdditional extension;
    MarvelStage01DumpsterSceneOwner dumpsters,cube_sparks;
    MarvelStage01ActorParticleSources particle_sources;
    MarvelStage01OrdinaryFXSceneOwner ordinary_fx;
    MarvelLooseFXAnimatedOwner ordinary_animated;
    MarvelLooseFXAnimatedHooks ordinary_hooks;
    MarvelCookedBytes ordinary_actor;
    bool ordinary_enabled;
    MarvelRetainedAnimOwner*extra_animations;
    MarvelCookedBytes actor,project,cube_actor,cube_project;
    void *asset_ctx;
    bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    volatile uint32_t *progress;
    size_t dynamic_members,dynamic_links;
    bool complete_authored,prepared;
    MarvelStage01FullPostResetOwner *post_reset_owner;
} MarvelStage01JointRoomScope;
bool marvel_stage01_joint_room_scope_prepare(MarvelStage01JointRoomScope*,const MarvelLevel01VisualPackage*,
    const MarvelStage01SpawnSequencePreflight*,const MarvelSourceCharacterCatalog*,const MarvelSourcePlayerOps*,
    const MarvelStage01JointBossAudio*,const MarvelCookedFileOps*,const MarvelStage01JointCameraRenderer*,uint64_t*,
    MarvelCookedBytes actor,MarvelCookedBytes project,void*asset_ctx,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
/* Exact 412 authored source class Init/Reset scope; genuine future Cube
 * linked Spark dependency retained, no premature Spark birth or gameplay. */
bool marvel_stage01_joint_room_complete_prepare(MarvelStage01JointRoomScope*,const MarvelLevel01VisualPackage*,
    const MarvelStage01SpawnSequencePreflight*,const MarvelSourceCharacterCatalog*,const MarvelSourcePlayerOps*,
    const MarvelStage01JointBossAudio*,const MarvelCookedFileOps*,const MarvelStage01JointCameraRenderer*,uint64_t*,
    MarvelCookedBytes actor,MarvelCookedBytes project,MarvelCookedBytes cube_actor,MarvelCookedBytes cube_project,MarvelRetainedAnimOwner*,
    void*asset_ctx,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
/* Retain exact future source CubePickupSparks ordinary FX material and handler; no early pool allocation. */
bool marvel_stage01_joint_room_enable_ordinary_fx(MarvelStage01JointRoomScope*,MarvelCookedBytes actual_actor);
#endif
