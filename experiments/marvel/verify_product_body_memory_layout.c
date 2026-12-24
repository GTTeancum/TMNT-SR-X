/* Native i386 layout census, source-only; no physical guest allocations. */
#include "marvel_stage01_body_owner.h"
#include "marvel_rocket_particle_pool_owner.h"
#include "marvel_gameinfo_hit_pool_owner.h"
#include "marvel_product_frontend_content_owner.h"
#include "marvel_newspaper_particle_owner.h"
#include <stdint.h>
const uint32_t marvel_product_body_memory_layout[]={
 sizeof(MarvelStage01BodyOwner),sizeof(MarvelStage01BodyOwnerSlot),sizeof(MarvelCookedRoleField),
 sizeof(MarvelStage01BodyOwnerDraw),sizeof(MarvelRetainedAnimAsset),sizeof(MarvelRetainedAnimSheet),
 sizeof(MarvelNativeAnimSheetExpected),sizeof(void*),sizeof(C3D_Tex),
 sizeof(MarvelRocketParticleOwner),sizeof(MarvelParticleFXNative),sizeof(MarvelGameInfoHitOwner),
 sizeof(MarvelParticleNativeProject),sizeof(Particle),sizeof(ParticleEmitter),
 sizeof(LvlEmitterInstance),sizeof(LvlEmitterPattern),sizeof(LvlParticleInstance),sizeof(LvlParticlePattern),
 sizeof(MarvelParticleNativePatternSource),sizeof(MarvelParticleProjectField),
 sizeof(MarvelProductAnimatorRecord),sizeof(MarvelParticleRuntimeOwner),sizeof(MarvelNewspaperParticleOwner)
};
