#ifndef MARVEL_PRODUCT_PROLOGUE_CAMBLOCK_H
#define MARVEL_PRODUCT_PROLOGUE_CAMBLOCK_H
#include "marvel_product_prologue_camera.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProloguePhysicalCamBlock MarvelProloguePhysicalCamBlock;
typedef struct MarvelPrologueGroupId {
 MarvelCookedBytes id;const void*actual_group;const MarvelStage01TypedGroup*typed_group;
} MarvelPrologueGroupId;
typedef struct MarvelPrologueWave {
 MarvelPrologueGroupId group;int difficulty,threshold;float delay;bool start_active,disabled;
} MarvelPrologueWave;
typedef struct MarvelPrologueEndBlock {MarvelPrologueGroupId group;bool start_active;} MarvelPrologueEndBlock;
typedef struct MarvelPrologueBlockMember {
 const void*data;SceneObject*body;MarvelCookedGuid guid;uint64_t member,incarnation;
} MarvelPrologueBlockMember;
typedef enum MarvelPrologueCamBlockVisit {
 MARVEL_PROLOGUE_BLOCK_CTOR=1,MARVEL_PROLOGUE_BLOCK_APPEND,MARVEL_PROLOGUE_BLOCK_INIT,MARVEL_PROLOGUE_BLOCK_RESET,MARVEL_PROLOGUE_BLOCK_POST_RESET,MARVEL_PROLOGUE_BLOCK_PATH_RATIO,MARVEL_PROLOGUE_BLOCK_LINKS,MARVEL_PROLOGUE_BLOCK_TICK,MARVEL_PROLOGUE_BLOCK_PRE_TICK,MARVEL_PROLOGUE_BLOCK_POST_TICK,MARVEL_PROLOGUE_BLOCK_MESSAGE,MARVEL_PROLOGUE_BLOCK_RENDER,MARVEL_PROLOGUE_BLOCK_LOSE,MARVEL_PROLOGUE_BLOCK_REGAIN,MARVEL_PROLOGUE_BLOCK_POST_REGAIN,MARVEL_PROLOGUE_BLOCK_UNINIT,MARVEL_PROLOGUE_BLOCK_ADD_TO_WAVE,MARVEL_PROLOGUE_BLOCK_TRIGGER,MARVEL_PROLOGUE_BLOCK_TOGGLE_END
} MarvelPrologueCamBlockVisit;
typedef struct MarvelPrologueCamBlockOps {
 void*ctx;
 bool(*owns_source)(void*,const MarvelProloguePhysicalCamBlock*,MarvelPrologueCamBlockVisit,unsigned);
 bool(*base_visit)(void*,MarvelProloguePhysicalCamBlock*,MarvelPrologueCamBlockVisit,float,SceneObject*,int,const void*);
 bool(*read_base_source)(void*,MarvelProloguePhysicalCamBlock*);
 bool(*read_serializing)(void*,const MarvelProloguePhysicalCamBlock*,bool*);
 bool(*read_active_scene)(void*,const MarvelProloguePhysicalCamBlock*,bool*);
 bool(*first_waypoint)(void*,const MarvelProloguePhysicalCamBlock*,MarvelProloguePathActor**);
 bool(*read_resolution)(void*,const MarvelProloguePhysicalCamBlock*,float*,float*);
 bool(*read_editor)(void*,const MarvelProloguePhysicalCamBlock*,bool*);
 bool(*read_autoscroll_exists)(void*,const MarvelProloguePhysicalCamBlock*,bool*);
 bool(*add_state)(void*,MarvelProloguePhysicalCamBlock*,unsigned);
 bool(*set_state)(void*,MarvelProloguePhysicalCamBlock*,unsigned);
 bool(*owns_state)(void*,const MarvelProloguePhysicalCamBlock*,unsigned,bool*);
 bool(*read_authority)(void*,const MarvelProloguePhysicalCamBlock*,bool*);
 bool(*read_remote_role)(void*,const MarvelProloguePhysicalCamBlock*,int*);
 bool(*read_player_count)(void*,const MarvelProloguePhysicalCamBlock*,size_t*);
 bool(*read_cheat10_active)(void*,const MarvelProloguePhysicalCamBlock*,bool*);
 bool(*read_cheat10_value)(void*,const MarvelProloguePhysicalCamBlock*,int*);
 bool(*read_max_players)(void*,const MarvelProloguePhysicalCamBlock*,int*);
 /* #12840 actual source GroupID lazily caches same actual Group from
    source Scene.GetGroupByName. No source group ordinal as native index. */
 bool(*lookup_group)(void*,const MarvelProloguePhysicalCamBlock*,MarvelCookedBytes,const void**,const MarvelStage01TypedGroup**);
 bool(*owns_group)(void*,const MarvelProloguePhysicalCamBlock*,const void*,const MarvelStage01TypedGroup*);
 bool(*owns_missing_group)(void*,const MarvelProloguePhysicalCamBlock*,MarvelCookedBytes);
 bool(*group_count)(void*,const MarvelProloguePhysicalCamBlock*,const void*,size_t*);
 bool(*group_member)(void*,const MarvelProloguePhysicalCamBlock*,const void*,size_t,MarvelCookedGuid*);
 /* #13224 actual source locked GameObject2dList lookup by Id; null result
    only when actual same complete source list lacks that Guid. */
 bool(*lookup_data)(void*,const MarvelProloguePhysicalCamBlock*,MarvelCookedGuid,MarvelPrologueBlockMember*);
 bool(*owns_member)(void*,const MarvelProloguePhysicalCamBlock*,const MarvelPrologueBlockMember*);
 bool(*owns_missing_data)(void*,const MarvelProloguePhysicalCamBlock*,MarvelCookedGuid);
 bool(*is_breakable)(void*,const MarvelProloguePhysicalCamBlock*,const MarvelPrologueBlockMember*,bool*);
 bool(*read_member_start_active)(void*,const MarvelProloguePhysicalCamBlock*,const MarvelPrologueBlockMember*,bool*);
 bool(*read_member_active)(void*,const MarvelProloguePhysicalCamBlock*,const MarvelPrologueBlockMember*,bool*);
 bool(*set_member_active)(void*,MarvelProloguePhysicalCamBlock*,const MarvelPrologueBlockMember*,bool);
 bool(*set_member_start_active)(void*,MarvelProloguePhysicalCamBlock*,const MarvelPrologueBlockMember*,bool);
 bool(*send_member_message)(void*,MarvelProloguePhysicalCamBlock*,const MarvelPrologueBlockMember*,int);
 bool(*add_instanced_group_pool)(void*,MarvelProloguePhysicalCamBlock*,MarvelPrologueGroupId*,size_t);
 bool(*clear_refs)(void*,MarvelProloguePhysicalCamBlock*,MarvelPrologueCameraList*);
 bool(*link_message)(void*,MarvelProloguePhysicalCamBlock*,int);
 bool(*owns_wave_object)(void*,const MarvelProloguePhysicalCamBlock*,SceneObject*);
 bool(*send_wave_added)(void*,MarvelProloguePhysicalCamBlock*,SceneObject*);
 bool(*read_current_camera)(void*,const MarvelProloguePhysicalCamBlock*,MarvelProloguePhysicalCamera**);
 bool(*trigger_camera_block)(void*,MarvelProloguePhysicalCamBlock*,MarvelProloguePhysicalCamera*,bool*);
 bool(*change_state)(void*,MarvelProloguePhysicalCamBlock*,unsigned);
 bool(*tick_fsm)(void*,MarvelProloguePhysicalCamBlock*,float);
 bool(*virtual_tail)(void*,MarvelProloguePhysicalCamBlock*,MarvelPrologueCamBlockVisit,float,SceneObject*,int,const void*);
 void(*fault)(void*,MarvelProloguePhysicalCamBlock*);
} MarvelPrologueCamBlockOps;
struct MarvelProloguePhysicalCamBlock {
 CamBlock native;
 MarvelProductPrologueLayer*layer;MarvelProloguePhysicalData*data;
 const MarvelStage01TypedActor*typed;const MarvelPrologueCamBlockOps*ops;
 char*name;
 MarvelPrologueWave*waves;size_t wave_count,wave_capacity;
 MarvelPrologueWave*single_player_waves;size_t single_count;
 MarvelPrologueEndBlock*ends;size_t end_count;
 MarvelCookedGuid cameo;
 MarvelPrologueCameraList wave_content,post_reset_queue,enemies_in_flight;
 size_t*duplicate_indexes,duplicate_count,duplicate_capacity;
 MarvelProloguePathActor*waypoint;
 Rect instance_zone;
 float delay_start,max_flight_delay,min_flight_delay,wander_bottom,wander_middle,wander_top,allowed_to_fly_timer;
 float midpoint_ratio,path_ratio,path_min,path_max;
 Vec3 path_position;
 int max_in_flight,trigger_point;
 unsigned state_count,resets,post_resets,single_clear_visits;
 const MarvelPrologueBlockMember*current_member;
 int current_message;
 MarvelPrologueCamBlockVisit phase;
 bool has_survival_boss,never_unlock,is_managed_manually,is_autoscroll,constructed,appended,initialized,failed;
};
bool marvel_product_prologue_camblock_construct(MarvelProloguePhysicalCamBlock**,MarvelProductPrologueLayer*,MarvelProloguePhysicalData*,const MarvelPrologueCamBlockOps*,MarvelPrologueLayerItem*);
bool marvel_product_prologue_camblock_set_game_object(MarvelProloguePhysicalCamBlock*);
bool marvel_product_prologue_camblock_set_empty_template(MarvelProloguePhysicalCamBlock*);
bool marvel_product_prologue_camblock_append(MarvelProloguePhysicalCamBlock*);
bool marvel_product_prologue_camblock_owns(const MarvelProloguePhysicalCamBlock*,const MarvelPrologueLayerItem*);
bool marvel_product_prologue_camblock_init(MarvelProloguePhysicalCamBlock*);
bool marvel_product_prologue_camblock_reset(MarvelProloguePhysicalCamBlock*,unsigned);
bool marvel_product_prologue_camblock_post_reset(MarvelProloguePhysicalCamBlock*,unsigned);
bool marvel_product_prologue_camblock_read_ratio(MarvelProloguePhysicalCamBlock*,float*);
bool marvel_product_prologue_camblock_zone(MarvelProloguePhysicalCamBlock*,Rect*);
bool marvel_product_prologue_camblock_compare(MarvelProloguePhysicalCamBlock*,MarvelProloguePhysicalCamBlock*,int*);
bool marvel_product_prologue_camblock_owns_message(const MarvelProloguePhysicalCamBlock*,const MarvelPrologueBlockMember*,int);
bool marvel_product_prologue_camblock_add_to_wave(MarvelProloguePhysicalCamBlock*,SceneObject*);
bool marvel_product_prologue_camblock_trigger(MarvelProloguePhysicalCamBlock*);
bool marvel_product_prologue_camblock_uninit(MarvelProloguePhysicalCamBlock*);
bool marvel_product_prologue_camblock_toggle_end(MarvelProloguePhysicalCamBlock*,bool);
#endif
#endif
