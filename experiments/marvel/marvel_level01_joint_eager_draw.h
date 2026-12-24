#ifndef MARVEL_LEVEL01_JOINT_EAGER_DRAW_H
#define MARVEL_LEVEL01_JOINT_EAGER_DRAW_H
#include "marvel_stage01_joint_eager_scope.h"
#include "marvel_stage01_boss_eager_runtime.h"
#ifdef MARVEL_JOINT_FULL_CHARACTER_DRAW_BUILD
#include "marvel_stage01_breakable_eager_runtime.h"
#include "marvel_level01_full_visibility.h"
#endif
/* Opt-in actual 193 scoped class world draw after original Init/Reset.
 * No CamBlock.PostReset, no actor gameplay ticks, not source camera,
 * no published room. Call after the Mission scope prepare, before CBF. */
bool marvel_level01_class_character_draw_row(const MarvelStage01ClassLocalScope*,const MarvelStage01EagerSession*,
    const MarvelStage01BossEagerRuntime*,const SceneObject*,StageActor*,size_t,size_t*,volatile uint32_t*);
#ifdef MARVEL_JOINT_FULL_CHARACTER_DRAW_BUILD
/* Exact subtype source render state must be owned by actual Eager/Boss/
 * Breakable runtimes. source_current_camera requires actual original
 * final visibility and current camera scope, not a diagnostic route. */
bool marvel_level01_class_all_character_draw_row(const MarvelStage01ClassLocalScope*,const MarvelStage01EagerSession*,
    const MarvelStage01BossEagerRuntime*,const MarvelStage01BreakableEagerRuntime*,const MarvelLevel01FullVisibilityRecord*source_visibility,
    const SceneObject*,StageActor*,size_t,size_t*,volatile uint32_t*);
#endif
bool marvel_level01_joint_eager_draw_enable(MarvelStage01JointEagerScope*);
#endif
