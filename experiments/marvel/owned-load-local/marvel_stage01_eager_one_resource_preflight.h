#ifndef MARVEL_STAGE01_EAGER_ONE_RESOURCE_PREFLIGHT_H
#define MARVEL_STAGE01_EAGER_ONE_RESOURCE_PREFLIGHT_H
#include "marvel_owned_files.h"
#include "marvel_retained_anim_owner.h"
typedef struct {
 MarvelRetainedAnimOwner owner;
 MarvelCookedBytes actual[2];
 uint64_t generation;
 uint8_t window[4096];char path[512];
 uint32_t step;
 bool accepted;
} MarvelStage01EagerOneResourcePreflight;
/* Actual original ordinal30 source-native resource group only, two
 * independently verified source/native assets; actor/Init separate. */
bool marvel_stage01_eager_one_resource_preflight(MarvelStage01EagerOneResourcePreflight*,uint64_t actual_source_generation);
#endif
