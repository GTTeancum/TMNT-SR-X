#ifndef MARVEL_STAGE01_EAGER_CLASS_EFFECTIVITY_H
#define MARVEL_STAGE01_EAGER_CLASS_EFFECTIVITY_H
#include "marvel_stage01_eager_enemy_runtime.h"
#include "marvel_stage01_source_hero_plan.h"
typedef struct {
    const MarvelStage01SubtypeActor *subtype;
    MarvelStage01LiveCharacter *actor;
    const MarvelStage01TypedActor *source;
    uint64_t identity;
    MarvelStage01NativeCharClassInputs input;
    const char *states[36];
    unsigned state_count;
} MarvelStage01EagerClassEffectivityEntry;
typedef struct {
    MarvelStage01CommonRuntime *common;
    MarvelStage01EagerEnemyRuntime *enemy;
    const MarvelStage01RoomOwner *room;
    MarvelStage01EagerClassEffectivityEntry *entries;
    size_t capacity;
    uint64_t *serial;
    bool prepared,failed;
} MarvelStage01EagerClassEffectivity;
bool marvel_stage01_eager_class_effectivity_prepare(MarvelStage01EagerClassEffectivity*,MarvelStage01CommonRuntime*,
    MarvelStage01EagerEnemyRuntime*,const MarvelStage01RoomOwner*,MarvelStage01EagerClassEffectivityEntry*,size_t,uint64_t*);
bool marvel_stage01_eager_class_initial_inputs(void*,MarvelStage01SubtypeActor*,MarvelStage01NativeCharClassInputs*);
bool marvel_stage01_eager_class_owns_effectivity(void*,const MarvelStage01SubtypeActor*);
bool marvel_stage01_eager_class_register_state(void*,MarvelStage01SubtypeActor*,unsigned,const char*);
#endif
