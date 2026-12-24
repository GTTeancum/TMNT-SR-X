#ifndef MARVEL_STAGE01_CLASS_WAVE17_OWNER_H
#define MARVEL_STAGE01_CLASS_WAVE17_OWNER_H
#include "marvel_stage01_class_camblocks.h"
#include "marvel_stage01_eager_batch_adapter.h"
#include "marvel_stage01_class_cinematic_batch.h"
#include "marvel_stage01_hero_class_inputs.h"
/* Exact bounded original CamBlock_02 PostReset. Requires real active
 * authored group recipients (12 Enemy + three CutscenePlayer), actual
 * PlayerManager constructor owner, exact Engine and source GameInfo.
 * It does not claim other CamBlock, complete layer, Story or gameplay. */
typedef struct {
    MarvelStage01ClassLocalScope*scope;
    MarvelStage01ClassCamBlocks*blocks;
    MarvelStage01EagerSession*eager;
    MarvelStage01ClassCinematicBatch*cinematics;
    MarvelHeroClassInputs*hero_inputs;
    MarvelStage01ClassCamBlockOps ops;
    SceneObject*block;
    MarvelSceneIdentity member;
    size_t active_writes,message_visits,enemy_messages,cinematic_messages;
    bool prepared,done,failed;
} MarvelStage01ClassWave17Owner;
bool marvel_stage01_class_wave17_prepare(MarvelStage01ClassWave17Owner*,MarvelStage01ClassLocalScope*,MarvelStage01ClassCamBlocks*,MarvelStage01EagerSession*,MarvelStage01ClassCinematicBatch*,MarvelHeroClassInputs*);
bool marvel_stage01_class_wave17_post_reset(MarvelStage01ClassWave17Owner*);
#endif
