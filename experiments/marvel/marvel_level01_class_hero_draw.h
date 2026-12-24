#ifndef MARVEL_LEVEL01_CLASS_HERO_DRAW_H
#define MARVEL_LEVEL01_CLASS_HERO_DRAW_H
#include "marvel_stage01_class_hero_spawn.h"
#include "marvel_level01_original_draw_owner.h"
typedef struct {
    bool layer_eligible;
    int32_t cheat8_value;
    bool animator_visible_rendered;
    bool other_passes_empty;
    bool shadow_draw,shadow_posttick,shadow_ctor_pose; /* separate true untouched source ShadowRenderer ctor backing */
    MarvelCookedBytes effective_priority;
} MarvelLevel01ClassHeroRenderState;
typedef struct {
    void *ctx;
    bool (*read_actual_source_render_state)(void*,const MarvelStage01ClassHeroSpawn*,const MarvelStage01CommonRuntimeActor*,const Stage*,MarvelLevel01ClassHeroRenderState*);
} MarvelLevel01ClassHeroDrawOps;
typedef struct {
    uint64_t allocation,member;
    int32_t palette_row,variant,source_priority,cheat8;
    uint32_t frame;
    Vec3 source_actor_position,source_animator_position;
    bool actual_live_hero,primary,shadow,source_wait_player_info;
} MarvelLevel01ClassHeroDrawRecord;
bool marvel_level01_class_hero_draw_row(const MarvelStage01ClassHeroSpawn*,const Stage*,const Scene*,const SceneObject*,
    const MarvelLevel01ClassHeroDrawOps*,StageActor*,bool*drawn,MarvelLevel01ClassHeroDrawRecord*);
#endif
