#ifndef MARVEL_LEVEL01_SOURCE_CLASS_RNG_H
#define MARVEL_LEVEL01_SOURCE_CLASS_RNG_H
#include "scene.h"
#include "marvel_source_identity_time.h"
/* Source diagnostic's fresh ParisMath._random equivalent: actual original
 * RandomSeed.Robust IL (.NET Framework v4.7 MasterRng.NextBytes(4) XOR real
 * Environment.TickCount XOR deterministic hash of actual new Guid string).
 * Not a hardcoded seed, and not the unrelated audio-system SmartRandom. */
typedef struct {
    Scene *scene;
    Random source_random;
    MarvelSourceNewGuidOwner *guid;
    void*ctx;
    bool (*owns_actual_class_scene)(void*,const Scene*);
    uint32_t master_tick,robust_tick,master_bytes,guid_hash,seed;
    uint64_t draws,basic_reset_draws;
    bool attached,failed;
} MarvelLevel01SourceClassRng;
bool marvel_level01_source_class_rng_prepare(MarvelLevel01SourceClassRng*,Scene*,MarvelSourceNewGuidOwner*,void*,bool(*)(void*,const Scene*));
bool marvel_level01_source_class_rng_owns(void*,const Scene*);
bool marvel_level01_source_class_rng_retire(MarvelLevel01SourceClassRng*);
#endif
