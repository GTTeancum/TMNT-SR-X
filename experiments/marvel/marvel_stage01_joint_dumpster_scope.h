#ifndef MARVEL_STAGE01_JOINT_DUMPSTER_SCOPE_H
#define MARVEL_STAGE01_JOINT_DUMPSTER_SCOPE_H
#include "marvel_stage01_joint_remaining_scope.h"
#include "marvel_stage01_actor_particle_sources.h"
/* Exact scoped 178 authored Init/Reset (57 actual extra), 4 actual
 * SpawnDumpster dynamic bodies and existing source Newspaper1.
 * CubeBreakable omitted only until actual linked Spark source owner. */
typedef struct {
    MarvelStage01JointRemainingScope remaining; /* first field, stable class callback context */
    MarvelStage01DumpsterSceneOwner dumpsters,cube_sparks;
    MarvelStage01ActorParticleSources particle_sources;
    MarvelRetainedAnimOwner*extra_animations;
    MarvelCookedBytes actor,project,cube_actor,cube_project;
    void *asset_ctx;
    bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    volatile uint32_t *progress;
    size_t dynamic_members,dynamic_links;
    bool complete_authored,prepared;
} MarvelStage01JointDumpsterScope;
bool marvel_stage01_joint_dumpster_scope_prepare(MarvelStage01JointDumpsterScope*,const MarvelLevel01VisualPackage*,
    const MarvelStage01SpawnSequencePreflight*,const MarvelSourceCharacterCatalog*,const MarvelSourcePlayerOps*,uint64_t*,
    MarvelCookedBytes actor,MarvelCookedBytes project,void*asset_ctx,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
/* 179 exact source authored class scope, actual 4 Dumpster Reset births
 * and true retained later CubeSpark source link owner. */
bool marvel_stage01_joint_remaining_complete_prepare(MarvelStage01JointDumpsterScope*,const MarvelLevel01VisualPackage*,
    const MarvelStage01SpawnSequencePreflight*,const MarvelSourceCharacterCatalog*,const MarvelSourcePlayerOps*,uint64_t*,
    MarvelCookedBytes actor,MarvelCookedBytes project,MarvelCookedBytes cube_actor,MarvelCookedBytes cube_project,MarvelRetainedAnimOwner*,
    void*asset_ctx,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
#endif
