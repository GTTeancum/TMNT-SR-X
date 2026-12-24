#ifndef MARVEL_STAGE01_CLASS_ENEMY_RENDER_H
#define MARVEL_STAGE01_CLASS_ENEMY_RENDER_H
#include "marvel_stage01_class_local_scope.h"
#include "marvel_stage01_eager_enemy_runtime.h"
#include "marvel_stage01_boss_eager_runtime.h"
#include "marvel_stage01_breakable_eager_runtime.h"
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
/* Original actual Beetle Boss source row28: inherits Character.Render,
 * no Beam overlay method, Boss virtual ShouldRenderArmoredHP=false.
 * Exact Boss runtime and its independently retained native Beam owner
 * required; ordinary enemy source remains on the strict existing path. */
bool marvel_stage01_class_boss_render_state_owned(void*,const MarvelStage01BossEagerRuntime*,const MarvelStage01LiveCharacter*,
    const MarvelStage01CommonRuntimeActor*,const Stage*,MarvelLevel01ClassHeroRenderState*);
/* Actual upright placed Character world state, including real source
 * EnemyRusher/TrooperShield, Breakable/CosmicCubeBreakable. Current
 * source camera mode uses real retained IsVisibleOnScreen for the
 * original secondary and shadow gates; original primary Animator
 * is not explicitly gated by that property (renderer culls geometry).
 * Raw alternate route diagnostic retains its separate explicit mode. */
bool marvel_stage01_class_character_render_state_owned(void*,const MarvelStage01EagerEnemyRuntime*,
    const MarvelStage01BossEagerRuntime*,const MarvelStage01BreakableEagerRuntime*,bool source_current_camera,
    const MarvelStage01LiveCharacter*,const MarvelStage01CommonRuntimeActor*,const Stage*,MarvelLevel01ClassHeroRenderState*);
#endif
