#ifndef MARVEL_STAGE01_SOUND_TRIGGER_BODY_OWNER_H
#define MARVEL_STAGE01_SOUND_TRIGGER_BODY_OWNER_H
#include "marvel_stage01_native_sound_trigger.h"
#include "marvel_stage01_collision_domain.h"
typedef struct MarvelStage01SoundTriggerBodyOwner {
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01CollisionDomain *domain;
    MarvelStage01NativeSoundTrigger *rows[3];
    size_t count;
    uint64_t *serial;
    void *message_ctx;
    bool (*send_original_to)(void*,Scene*,SceneObject*,SceneObject*,int32_t);
    MarvelStage01SoundBodyLifecycleOps lifecycle;
    MarvelStage01TriggerBodyOps source;
    bool prepared,failed;
} MarvelStage01SoundTriggerBodyOwner;
/* Actual source rigid-body owner and domain attached before first class
 * Init. Put &owner.lifecycle in actual shared SoundOps.body_lifecycle.
 * Source ordered CollisionManager.Reset/Tick consumes owner.source,
 * never the legacy separate sound contact loop. */
bool marvel_stage01_sound_trigger_body_prepare(MarvelStage01SoundTriggerBodyOwner*,MarvelStage01ProductCommonOwner*,
    MarvelStage01SourceRegistry*,MarvelStage01CollisionDomain*,uint64_t*,void*,
    bool(*send_original_to)(void*,Scene*,SceneObject*,SceneObject*,int32_t));
#endif
