#ifndef MARVEL_STAGE01_CLASS_ENEMY_RENDER_H
#define MARVEL_STAGE01_CLASS_ENEMY_RENDER_H
#include "marvel_stage01_class_local_scope.h"
#include "marvel_stage01_eager_enemy_runtime.h"
#include "marvel_level01_class_hero_draw.h"
/* Actual base Enemy class (EGR56), no stock actor, no source PostReset
 * or full room implication. Native renderer resolves source clip/palette
 * only after this actual source class state read. */
bool marvel_stage01_class_enemy_render_state(void*,const MarvelStage01LiveCharacter*,
    const MarvelStage01CommonRuntimeActor*,const Stage*,MarvelLevel01ClassHeroRenderState*);
/* Actual retained source EnemyMovementComponent owner provides exact
 * component identity/backing; original class inherits empty Render. */
bool marvel_stage01_class_enemy_render_state_owned(void*,const MarvelStage01EagerEnemyRuntime*,
    const MarvelStage01LiveCharacter*,const MarvelStage01CommonRuntimeActor*,const Stage*,MarvelLevel01ClassHeroRenderState*);
#endif
