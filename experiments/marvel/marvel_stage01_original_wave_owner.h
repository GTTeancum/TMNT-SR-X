#ifndef MARVEL_STAGE01_ORIGINAL_WAVE_OWNER_H
#define MARVEL_STAGE01_ORIGINAL_WAVE_OWNER_H
#include "marvel_stage01_source_registry.h"
#include "marvel_stage01_live_subtype.h"
typedef struct MarvelStage01OriginalWaveOwner MarvelStage01OriginalWaveOwner;
typedef struct MarvelStage01OriginalWaveSourceOps {
    void *ctx;
    /* Actual source virtuals for classes outside Mission's concrete
     * physical factory (camera, sound, basic, cinematic, other original). */
    bool (*set_other_active)(void *,SceneObject *,bool);
    bool (*qualify_other_reset)(void *,const SceneObject *,bool,bool *reached);
    bool (*verify_other_reset)(void *,const SceneObject *,bool);
    bool (*read_breakable_ko)(void *,const MarvelStage01LiveCharacter *,bool *);
    /* Original source MessageSystem, exact Marvel IDs (not TMNT enum). */
    bool (*send_original)(void *,Scene *,SceneObject *sender,SceneObject *recipient,int source_id);
    bool (*broadcast_original)(void *,Scene *,SceneObject *sender,int source_id);
    bool (*store_wander_offsets)(void *,Scene *,float,float,float);
    bool (*read_authority)(void *,Scene *,const SceneObject *,bool *);
    void (*fault)(void *);
} MarvelStage01OriginalWaveSourceOps;
struct MarvelStage01OriginalWaveOwner {
    MarvelStage01RoomOwner *room;
    MarvelStage01LiveFactoryOwner *factory;
    MarvelStage01SubtypeRuntime *subtypes;
    MarvelStage01InstancedPoolOwner *instances;
    MarvelStage01SourceRegistry *registry;
    const MarvelStage01OriginalWaveSourceOps *source;
    SceneOriginalWaveOps native;
    float top,middle,bottom;
    bool configured,failed;
};
bool marvel_stage01_original_wave_owner_prepare(MarvelStage01OriginalWaveOwner *,MarvelStage01RoomOwner *,
    MarvelStage01LiveFactoryOwner *,MarvelStage01SubtypeRuntime *,MarvelStage01InstancedPoolOwner *,
    MarvelStage01SourceRegistry *,const MarvelStage01OriginalWaveSourceOps *);
#endif
