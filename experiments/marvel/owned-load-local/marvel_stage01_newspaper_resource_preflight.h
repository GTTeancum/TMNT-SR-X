#ifndef MARVEL_STAGE01_NEWSPAPER_RESOURCE_PREFLIGHT_H
#define MARVEL_STAGE01_NEWSPAPER_RESOURCE_PREFLIGHT_H
#include "marvel_owned_files.h"
#include "marvel_retained_anim_owner.h"
typedef struct {
 MarvelRetainedAnimOwner animations;
 MarvelCookedBytes actor,project,animator,eager_animators[7],shared_source[33];
 uint64_t generation;
 uint8_t window[4096];
 char path[512];
 uint32_t step;
 bool accepted,joint;
} MarvelStage01NewspaperResourcePreflight;
bool marvel_stage01_newspaper_resource_preflight(MarvelStage01NewspaperResourcePreflight*,uint64_t actual_original_generation);
bool marvel_stage01_newspaper_resource_owns(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
bool marvel_stage01_joint_enemy_newspaper_resource_preflight(MarvelStage01NewspaperResourcePreflight*,uint64_t actual_original_generation);
bool marvel_stage01_expanded_enemy_newspaper_resource_preflight(MarvelStage01NewspaperResourcePreflight*,uint64_t,bool all_classes);
bool marvel_stage01_wave17_enemy_newspaper_resource_preflight(MarvelStage01NewspaperResourcePreflight*,uint64_t);
bool marvel_stage01_shared_master_resource_preflight(MarvelStage01NewspaperResourcePreflight*,uint64_t,const char*,size_t);
#endif
