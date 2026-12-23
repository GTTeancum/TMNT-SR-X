#ifndef MARVEL_STAGE01_SOURCE_CLASS_OWNER_H
#define MARVEL_STAGE01_SOURCE_CLASS_OWNER_H
#include "marvel_stage01_live_subtype.h"
typedef struct MarvelStage01SourceClassOwner MarvelStage01SourceClassOwner;
typedef struct MarvelStage01SourceClassServices {
    void *ctx;
    bool (*owns_source_effectivity)(void *,const MarvelStage01SubtypeActor *);
    bool (*register_fsm_state)(void *,MarvelStage01SubtypeActor *,unsigned,const char *);
    bool (*state_visit)(void *,MarvelStage01SubtypeActor *,unsigned,const char *,int,float);
    bool (*read_class_bool)(void *,const MarvelStage01SubtypeActor *,MarvelStage01CommonBool,bool *);
    bool (*component_visit)(void *,MarvelStage01SubtypeActor *,const void *,MarvelStage01CommonComponentPhase,float);
    bool (*special_visit)(void *,MarvelStage01SubtypeActor *,MarvelStage01CommonVisit,float,bool);
    const char* (*idle_anim)(void *,const MarvelStage01SubtypeActor *);
    void (*fault)(void *,MarvelStage01SubtypeActor *);
} MarvelStage01SourceClassServices;
struct MarvelStage01SourceClassOwner {
    MarvelStage01SubtypeRuntime *subtypes;
    const MarvelStage01SourceClassServices *services;
    MarvelCommonRuntimeClassOps common_class;
    bool configured,failed;
};
unsigned marvel_stage01_source_class_state_count(MarvelCookedStageType);
const char *marvel_stage01_source_class_state_name(MarvelCookedStageType,unsigned);
bool marvel_stage01_source_class_owner_prepare(MarvelStage01SourceClassOwner *,MarvelStage01SubtypeRuntime *,
    const MarvelStage01SourceClassServices *);
#endif
