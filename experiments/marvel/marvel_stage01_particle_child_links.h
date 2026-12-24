#ifndef MARVEL_STAGE01_PARTICLE_CHILD_LINKS_H
#define MARVEL_STAGE01_PARTICLE_CHILD_LINKS_H
#include "marvel_stage01_common_runtime.h"
#include "marvel_stage01_source_registry.h"
#include "marvel_particle_fx_native.h"
/* Original GameObject2d.Children ordered reference list, independent of
 * RigidBody.LinkedBodies. This scoped implementation supports the actual
 * source Character-parent / ParticleFX-child relation. Other kinds fail. */
typedef struct MarvelParticleChildLink {
    MarvelStage01CommonRuntimeActor *parent;
    MarvelParticleFXNative *child;
    MarvelSceneIdentity parent_member,child_member;
    uint64_t parent_allocation,child_allocation;
    MarvelCookedGuid parent_guid,child_guid;
} MarvelParticleChildLink;
typedef struct MarvelParticleChildLinks {
    MarvelStage01CommonRuntime *common;
    MarvelStage01SourceRegistry *registry;
    MarvelParticleChildLink *rows;
    size_t capacity,count;
    uint64_t room_generation;
    void *child_ctx;
    bool (*owns_child)(void*,const MarvelParticleFXNative*,MarvelSceneIdentity,uint64_t);
    bool prepared,failed;
} MarvelParticleChildLinks;
bool marvel_particle_child_links_prepare(MarvelParticleChildLinks*,MarvelStage01CommonRuntime*,
    MarvelStage01SourceRegistry*,MarvelParticleChildLink*,size_t,void*,
    bool(*owns_child)(void*,const MarvelParticleFXNative*,MarvelSceneIdentity,uint64_t));
/* Actual original set_LinkType and set_LinkAttachmentOffset stores precede
 * original set_Link; append parent.Children then ResetLinkPosition.
 * Child must already be genuine current native Scene membership. */
bool marvel_particle_child_link_set(MarvelParticleChildLinks*,MarvelStage01CommonRuntimeActor*,
    MarvelParticleFXNative*,MarvelSceneIdentity,uint64_t,int32_t,Vec3,Vec3*);
bool marvel_particle_child_link_clear(MarvelParticleChildLinks*,MarvelParticleFXNative*,MarvelSceneIdentity,uint64_t);
bool marvel_particle_child_link_position(const MarvelParticleChildLinks*,const MarvelParticleFXNative*,
    MarvelSceneIdentity,uint64_t,Vec3*);
bool marvel_particle_child_links_count(const MarvelParticleChildLinks*,const MarvelStage01CommonRuntimeActor*,size_t*);
bool marvel_particle_child_link_at(const MarvelParticleChildLinks*,const MarvelStage01CommonRuntimeActor*,
    size_t,const MarvelParticleChildLink**);
#endif
