#ifndef MARVEL_STAGE01_PRODUCT_ATTACH_PARTICLE_H
#define MARVEL_STAGE01_PRODUCT_ATTACH_PARTICLE_H
#include "marvel_stage01_product_common_owner.h"
#include "marvel_original_global_pool_runtime.h"
/* Original all15 CharacterManager hero source Death/PreDeathFXPath empty.
 * Bind actual later authored enemy SpawnBin source before first genuine
 * Character.Init AddPool, not as an artificial global hero preload. */
bool marvel_stage01_product_common_attach_particle(MarvelStage01ProductCommonOwner*,MarvelOriginalGlobalPoolRuntime*,MarvelParticleRuntimeOwner*,
 void*,bool(*owns_reached_source)(void*,const MarvelOriginalGlobalPoolRuntime*,const MarvelParticleRuntimeOwner*));
#endif
