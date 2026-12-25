#ifndef MARVEL_STAGE01_NATIVE_HERO_ROCKET_BRIDGE_H
#define MARVEL_STAGE01_NATIVE_HERO_ROCKET_BRIDGE_H
#include "marvel_stage01_source_hero_runtime.h"
#include "marvel_rocket_particle_pool_owner.h"
typedef struct MarvelNativeHeroRocketBridge {
 MarvelSourceHeroRuntime*runtime;MarvelRocketParticleOwner*particles;MarvelOriginalGlobalPoolRuntime*global;
 /* Synchronous actual nested normal AddPoolInternal; no scope retained
  * across an original Rocket body or caller. */
 MarvelProductPoolScope *active_source_scope;
 MarvelStage01DetachedBody *active_source_body;
 MarvelCookedBytes active_source_key;
} MarvelNativeHeroRocketBridge;
/* Exact actual current original Rocket.Init source visit, no fake request or BodyInput-only assertion. */
bool marvel_native_hero_rocket_bridge_reached(void*,const MarvelStage01BodyInput*,MarvelCookedBytes);
bool marvel_native_hero_rocket_bridge_add(void*,MarvelStage01DetachedBody*,MarvelCookedBytes,int32_t,bool);
bool marvel_native_hero_rocket_bridge_owns(void*,MarvelStage01DetachedBody*,MarvelCookedBytes,int32_t,bool);
bool marvel_native_hero_rocket_bridge_restore_before_max(MarvelNativeHeroRocketBridge*,const ScenePool*,uint64_t);
#endif
