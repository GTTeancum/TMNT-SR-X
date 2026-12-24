#ifndef MARVEL_STAGE01_PRODUCT_STAGE_FRAME_H
#define MARVEL_STAGE01_PRODUCT_STAGE_FRAME_H
#include "marvel_stage01_product_stage_context.h"
/* Original Stage.Tick, outside Scene2d.Tick. This owner is not a raw
 * frame or class diagnostic and never explicitly starts Intro. */
typedef struct MarvelStage01ProductStageFrameOps {
    void*ctx;
    bool(*owns_actual_stage_constructor)(void*,const MarvelStage01ProductStageContextOwner*);
    bool(*owns_actual_stage_reset_tail)(void*,const MarvelStage01ProductStageContextOwner*);
    bool(*owns_fixed_context_tick)(void*,const MarvelStage01ProductStageContextOwner*,uint64_t,float);
    bool(*read_original_host)(void*,bool*);
    bool(*read_actual_room_exit)(void*,bool*); /* later exit source not yet admitted */
    bool(*read_actual_scene_switch)(void*,bool*);
    bool(*read_actual_scene_should_reset)(void*,bool*);
    bool(*read_actual_paused)(void*,const Scene*,bool*);
    bool(*read_time_in_stage)(void*,float*);
    bool(*set_time_in_stage)(void*,float);
    bool(*set_presence)(void*,int,int,float);
    bool(*read_level_progression)(void*,float*);
    bool(*owns_actual_source_rng)(void*,const Scene*);
    bool(*read_actual_players)(void*,const Scene*,SceneObject**,size_t,size_t*);
    bool(*owns_player_and_info)(void*,const Scene*,const SceneObject*,bool*has_info);
    bool(*send_original_intro_vo28)(void*,Scene*,SceneObject*);
} MarvelStage01ProductStageFrameOps;
typedef struct MarvelStage01ProductStageFrame {
    MarvelStage01ProductStageContextOwner*stage;
    const MarvelStage01ProductStageFrameOps*ops;
    SceneObject **targets;size_t capacity;
    float intro_vo_delay,presence_timer;
    uint64_t last_fixed,scene_ticks,vo_requests,presence_updates;
    bool prepared,reset_done,played_intro_vo,failed;
} MarvelStage01ProductStageFrame;
bool marvel_stage01_product_stage_frame_prepare(MarvelStage01ProductStageFrame*,MarvelStage01ProductStageContextOwner*,
    const MarvelStage01ProductStageFrameOps*,SceneObject**,size_t);
bool marvel_stage01_product_stage_frame_reset_tail(MarvelStage01ProductStageFrame*);
bool marvel_stage01_product_stage_frame_tick(MarvelStage01ProductStageFrame*,uint64_t,float);
#endif
