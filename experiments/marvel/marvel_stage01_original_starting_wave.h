#ifndef MARVEL_STAGE01_ORIGINAL_STARTING_WAVE_H
#define MARVEL_STAGE01_ORIGINAL_STARTING_WAVE_H
#include "marvel_stage01_original_frame_owner.h"
/* Genuine product starting Camera/CamBlock owner. Never promotes the
 * independently verified class-only native room to selected Story. */
typedef struct MarvelStage01OriginalStartingWaveOps {
    void *ctx;
    bool (*owns_actual_reset)(void*,const MarvelStage01RoomOwner*,const CameraObject*,const CamBlock*);
    bool (*tick_original_gameobject_base)(void*,Scene*,SceneObject*,float);
    bool (*read_current_camera)(void*,const Scene*,CameraObject**);
    bool (*read_network)(void*,bool *connected,bool *host);
    bool (*read_cheat40)(void*,bool*);
    bool (*read_current_cutscene_takeover)(void*,const CameraObject*,bool*);
    bool (*read_difficulty_inputs)(void*,size_t*,int*,bool*,int32_t*);
    bool (*read_camera_wave_debug)(void*,bool*);
    bool (*read_actual_cp_blocking)(void*,Scene*,SceneObject*,bool*);
} MarvelStage01OriginalStartingWaveOps;
typedef struct MarvelStage01OriginalStartingWave {
    MarvelStage01OriginalFrameOwner *frame;
    MarvelStage01OriginalWaveOwner *wave;
    MarvelStage01RoomOwner *room;
    const MarvelStage01OriginalStartingWaveOps *ops;
    CameraObject *camera;
    CamBlock *block;
    CutscenePlayer *intro;
    uint64_t room_generation,last_camera,last_block;
    size_t source_wave_starts,source_self71_visits,source_self67_visits,source_message36_visits;
    int32_t last_self_wave_index;
    float allowed_to_fly_timer; /* actual original ctor default, future source flight handlers must write this */
    uint8_t current,previous;
    bool changed,triggered,prepared,failed;
} MarvelStage01OriginalStartingWave;
bool marvel_stage01_original_starting_wave_prepare(MarvelStage01OriginalStartingWave*,
    MarvelStage01OriginalFrameOwner*,MarvelStage01OriginalWaveOwner*,const MarvelStage01OriginalStartingWaveOps*);
/* Actual GameObjectLayer.Tick occurrence for the first block and camera.
 * Never invokes source CutscenePlayer.Start; the actual subsequent CP
 * actor Tick owns its original StateIdle/audio/authority entry. */
bool marvel_stage01_original_starting_wave_actor_tick(MarvelStage01OriginalStartingWave*,Scene*,SceneObject*,float);
#endif
