#ifndef MARVEL_STAGE01_NATIVE_BODY_SPAWN_SERVICES_H
#define MARVEL_STAGE01_NATIVE_BODY_SPAWN_SERVICES_H

#include "marvel_stage01_native_body_materializer.h"
#include "marvel_stage01_native_placement_owner.h"

/* Actual bridge between High's source AddPlayer/SpawnIn sequence and
 * the genuine native body owner. No stock PlayerInfo, fake body or
 * inferred current actor. Configure once in stable product owner; then
 * provide spawn_in and post_body to native placement lifecycle table. */
typedef struct MarvelStage01NativeBodySpawnServices {
    MarvelStage01NativeBodyOwner *materializer;
    MarvelStage01NativePlacementOwner *placement;
    MarvelSpawnInOps spawn_in;
    MarvelSpawnPostBodyOps post_body;
} MarvelStage01NativeBodySpawnServices;

bool marvel_stage01_native_body_spawn_services_configure(
    MarvelStage01NativeBodySpawnServices *, MarvelStage01NativeBodyOwner *,
    MarvelStage01NativePlacementOwner *);
#endif
