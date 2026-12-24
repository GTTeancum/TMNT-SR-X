#ifndef MARVEL_LEVEL01_NONCHARACTER_DRAW_H
#define MARVEL_LEVEL01_NONCHARACTER_DRAW_H
#include "marvel_level01_full_visibility.h"
#include "marvel_stage01_noncharacter_animated_owner.h"
#include "marvel_stage01_pickup_eager_runtime.h"
#include "marvel_stage01_spawner_eager_runtime.h"
/* Original upright Pickup/AnimatedEnemySpawner initial source render.
 * This owner is retained until the actual completed GPU frame and all
 * raw StageActor views retire. No selected gameplay/input claim. */
typedef struct {
    const MarvelStage01ClassLocalScope*scope;
    const MarvelStage01NonCharacterAnimatedOwner*animation;
    const MarvelStage01PickupEagerRuntime*pickups;
    const MarvelStage01SpawnerEagerRuntime*spawners;
    const MarvelLevel01FullVisibilityRecord*visibility;
    MarvelRetainedAnimView flash_views[9];
    bool flash_shader_disabled[9];
    size_t pickup_rows,spawner_rows,flash_rows,overlay_rows,shadow_rows;
    bool prepared,failed;
} MarvelLevel01NonCharacterDraw;
bool marvel_level01_noncharacter_draw_prepare(MarvelLevel01NonCharacterDraw*,const MarvelStage01ClassLocalScope*,
    const MarvelStage01NonCharacterAnimatedOwner*,const MarvelStage01PickupEagerRuntime*,const MarvelStage01SpawnerEagerRuntime*,
    const MarvelLevel01FullVisibilityRecord*);
bool marvel_level01_noncharacter_draw_collect(MarvelLevel01NonCharacterDraw*,const SceneObject*,StageActor*,size_t,size_t*);
bool marvel_level01_noncharacter_draw_retire(MarvelLevel01NonCharacterDraw*,void*,bool(*)(void*,const MarvelLevel01NonCharacterDraw*));
#endif
