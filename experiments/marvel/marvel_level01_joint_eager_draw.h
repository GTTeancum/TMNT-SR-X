#ifndef MARVEL_LEVEL01_JOINT_EAGER_DRAW_H
#define MARVEL_LEVEL01_JOINT_EAGER_DRAW_H
#include "marvel_stage01_joint_eager_scope.h"
typedef struct MarvelStage01BossEagerRuntime MarvelStage01BossEagerRuntime;
/* Opt-in actual 193 scoped class world draw after original Init/Reset.
 * No CamBlock.PostReset, no actor gameplay ticks, not source camera,
 * no published room. Call after the Mission scope prepare, before CBF. */
bool marvel_level01_class_character_draw_row(const MarvelStage01ClassLocalScope*,const MarvelStage01EagerSession*,
    const MarvelStage01BossEagerRuntime*,const SceneObject*,StageActor*,size_t,size_t*,volatile uint32_t*);
bool marvel_level01_joint_eager_draw_enable(MarvelStage01JointEagerScope*);
#endif
