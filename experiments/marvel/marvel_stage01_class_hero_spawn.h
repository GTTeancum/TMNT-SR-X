#ifndef MARVEL_STAGE01_CLASS_HERO_SPAWN_H
#define MARVEL_STAGE01_CLASS_HERO_SPAWN_H
#include "marvel_stage01_source_hero_pool.h"
#include "marvel_stage01_native_cutscene_node.h"
typedef struct MarvelStage01ClassHeroSpawn {
    MarvelSourceHeroPoolOwner *pool;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01DetachedBody *body;
    MarvelSceneIdentity member;
    uint64_t room_generation,incarnation;
    unsigned stage;
    volatile uint32_t *diagnostic_progress; /* optional two actual source mailbox words, no semantics */
    bool started,complete,failed;
} MarvelStage01ClassHeroSpawn;
/* Original class-local SpawnObject, never Scene.SpawnPlayer or selected hero. */
bool marvel_stage01_class_hero_spawn(MarvelStage01ClassHeroSpawn *,MarvelSourceHeroPoolOwner *,
    MarvelStage01SourceRegistry *,uint64_t actual_template,const MarvelStage01NativeCutsceneNode *,MarvelSceneIdentity actual_marker);
#endif
