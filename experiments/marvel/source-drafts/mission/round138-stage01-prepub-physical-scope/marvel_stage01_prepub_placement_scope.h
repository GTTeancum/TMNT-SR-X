#ifndef MARVEL_STAGE01_PREPUB_PLACEMENT_SCOPE_H
#define MARVEL_STAGE01_PREPUB_PLACEMENT_SCOPE_H
#ifdef TMNX_MARVEL_SCENE_PREPUB_PHYSICAL_SOURCE
#if !defined(TMNX_MARVEL_SCENE_ORDINARY_PHYSICAL_SOURCE) || !defined(TMNX_MARVEL_SCENE_ORDINARY_SPAWN_SOURCE)
#error R138 requires R135 and R136
#endif
#include "marvel_stage01_product_stage_context.h"
#include "marvel_stage01_product_hero_placement.h"
#include "marvel_stage01_ordinary_spawn_source.h"
/* Synchronous stack capability, not a second published scene provider.
 * Root supplies actual retained Stage/Room/Player owners at source phase. */
typedef struct MarvelStage01PrepubPlacementScope {
 MarvelStage01ProductStageContextOwner*stage;
 MarvelStage01ProductHeroPlacement*hero;
 MarvelStage01OrdinarySpawnOwner*ordinary;
 MarvelSourcePlayer*player;
 Vec3 pos;
 uint64_t generation,registry_generation,camera_generation;
 bool at,force;
} MarvelStage01PrepubPlacementScope;
bool marvel_stage01_prepub_placement_read(const MarvelStage01PrepubPlacementScope*,MarvelStage01PlacementRoom*);
bool marvel_stage01_product_hero_placement_prepub(MarvelStage01ProductHeroPlacement*,MarvelStage01ProductStageContextOwner*,MarvelStage01OrdinarySpawnOwner*,MarvelSourcePlayer*,Vec3,bool,bool);
#endif
#endif
