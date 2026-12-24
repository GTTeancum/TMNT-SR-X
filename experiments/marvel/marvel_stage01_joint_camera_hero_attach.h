#ifndef MARVEL_STAGE01_JOINT_CAMERA_HERO_ATTACH_H
#define MARVEL_STAGE01_JOINT_CAMERA_HERO_ATTACH_H
#include "marvel_stage01_joint_camera_cinematic_scope.h"
#include "marvel_stage01_hero_class_inputs.h"
/* Actual Camera175/CP30/Boss100 scope plus one authentic local source
 * SpawnObject from a five-body class pool. No selected HeroInfo/Controller.
 * Allocate this whole wrapper before preparing .scope. Existing no-hero
 * Mission scope is unchanged; do NOT cast smaller storage to this type. */
typedef struct {
    MarvelStage01JointCameraCinematicScope *actual_camera_scope;
    MarvelHeroClassInputs *hero_inputs;
    const MarvelStage01BodyOwner*prerequisite_owner;
    MarvelSourcePlayerManager*old_manager;
    MarvelClassHeroPeerGuidOps peers;
    MarvelOriginalDamageCounter*damage;
    uint64_t process_generation,*allocation_serial,*guid_serial;
    const void*prerequisite_ctx;
    bool (*owns_unused_prerequisites)(const void*,const MarvelHeroClassInputs*);
    bool enabled,rebound,resolved,failed;
} MarvelStage01JointHeroResolver;
typedef struct {
    MarvelStage01JointCameraCinematicScope scope;
    MarvelStage01JointHeroResolver resolver;
} MarvelStage01JointCameraHeroAttach;
bool marvel_stage01_joint_camera_hero_attach_enable(MarvelStage01JointCameraHeroAttach*,MarvelHeroClassInputs*,
    const void*,bool(*owns_unused_prerequisites)(const void*,const MarvelHeroClassInputs*),
    MarvelOriginalDamageCounter*,uint64_t,uint64_t*,uint64_t*);
/* External actual full room camera owner, no second source scene. The
 * legacy embedded .scope is unused in this path. */
bool marvel_stage01_joint_camera_hero_attach_external(MarvelStage01JointHeroResolver*,MarvelStage01JointCameraCinematicScope*,
    MarvelHeroClassInputs*,const void*,bool(*)(const void*,const MarvelHeroClassInputs*),
    MarvelOriginalDamageCounter*,uint64_t,uint64_t*,uint64_t*);
#endif
