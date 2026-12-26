#ifndef MARVEL_PRODUCT_PROLOGUE_STAGE_SOURCE_H
#define MARVEL_PRODUCT_PROLOGUE_STAGE_SOURCE_H
#include "marvel_product_prologue_stage_request.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProductPrologueStageSource MarvelProductPrologueStageSource;
typedef enum MarvelPrologueStagePhase {
 MARVEL_PROLOGUE_STAGE_CONSTRUCT=1,MARVEL_PROLOGUE_STAGE_INIT,MARVEL_PROLOGUE_STAGE_RESET,
 MARVEL_PROLOGUE_STAGE_LOSE_FOCUS,MARVEL_PROLOGUE_STAGE_FADE_IN,MARVEL_PROLOGUE_STAGE_UNINIT
} MarvelPrologueStagePhase;
typedef struct MarvelPrologueStageScene {
 uint64_t native_scene,source_scene,room;
 const void*scene_object,*room_object;
} MarvelPrologueStageScene;
typedef struct MarvelPrologueStageEntrance {
 const void*object;
 uint64_t id;
 MarvelCookedBytes name;
 bool room_entrance,player_spawn_point;
} MarvelPrologueStageEntrance;
typedef struct MarvelProductPrologueStageOps {
 void*ctx;
 /* All callbacks belong to same actual source ContextInfo, current native
    Prologue Stage and distinct physical source room. No Stage01 substitute.
    Current native root absent: entire provider remains unbound. */
 bool(*owns_actual_phase)(void*,const MarvelProductPrologueStageSource*,MarvelPrologueStagePhase);
 bool(*ctor_source_fields)(void*,float,MarvelCookedBytes);
 bool(*ctor_rooms_map)(void*,uint64_t*);
 bool(*ctor_scenes_list)(void*,uint64_t*);
 bool(*ctor_base_context)(void*,uint64_t*);
 bool(*base_init)(void*,uint64_t);
 bool(*read_current_stage)(void*,const MarvelStageDataObject**); /* actual separate GameInfo.Singleton + getter */
 bool(*clear_rooms_map)(void*,uint64_t);
 bool(*clear_scenes_list)(void*,uint64_t);
 bool(*unload_source_scene)(void*,MarvelCookedBytes); /* each actual ContextManager.Singleton */
 bool(*load_source_scene)(void*,MarvelCookedBytes,MarvelPrologueStageScene*);
 bool(*construct_stage_room)(void*,MarvelPrologueStageScene*);
 bool(*attach_scene_info)(void*,const MarvelPrologueStageScene*);
 bool(*read_source_scene_object_count)(void*,const MarvelPrologueStageScene*,size_t*);
 bool(*read_source_scene_object)(void*,const MarvelPrologueStageScene*,size_t,MarvelPrologueStageEntrance*);
 bool(*read_entrance_count)(void*,const MarvelPrologueStageScene*,size_t*);
 bool(*read_default_entrance)(void*,const MarvelPrologueStageScene*,const void**);
 bool(*set_default_entrance)(void*,const MarvelPrologueStageScene*,const MarvelPrologueStageEntrance*);
 bool(*store_entrance)(void*,const MarvelPrologueStageScene*,const MarvelPrologueStageEntrance*);
 bool(*scene_init)(void*,const MarvelPrologueStageScene*);
 bool(*set_room_path)(void*,const MarvelPrologueStageScene*,MarvelCookedBytes);
 bool(*store_room)(void*,uint64_t,MarvelCookedBytes,const MarvelPrologueStageScene*);
 bool(*read_scene_count)(void*,uint64_t,size_t*);
 bool(*set_scene_id)(void*,const MarvelPrologueStageScene*,uint8_t);
 bool(*append_scene)(void*,uint64_t,const MarvelPrologueStageScene*);
 bool(*scene_lose_focus)(void*,const MarvelPrologueStageScene*);
 bool(*base_reset)(void*,uint64_t);
 /* Actual GameInfo.OnBeforeResetStage, including original scripted
    Prologue Nova/PhylaVell source branch. No user selection fabricated. */
 bool(*before_reset_stage)(void*,const MarvelStageDataObject*);
 bool(*clear_reset_fields)(void*); /* actual nextScenePath/EntranceName null, wait false, delay0, roomExit null */
 bool(*read_scene)(void*,uint64_t,size_t,MarvelPrologueStageScene*);
 bool(*switch_scene)(void*,const MarvelPrologueStageScene*,bool);
 bool(*read_forced_spawn)(void*,float[3]);
 bool(*set_forced_spawn)(void*,const float[3]);
 bool(*scene_reset)(void*,const MarvelPrologueStageScene*);
 bool(*read_skip_generic_intro)(void*,const MarvelStageDataObject*,bool*);
 bool(*read_is_host)(void*,bool*);
 bool(*set_played_intro)(void*,bool);
 bool(*set_presence)(void*,unsigned,int32_t,float); /* actual independent GameInfo getter */
 bool(*base_lose_focus)(void*,uint64_t);
 bool(*read_active_scene)(void*,bool*,MarvelPrologueStageScene*);
 bool(*base_fade_in)(void*,uint64_t);
 bool(*read_override_music)(void*,MarvelCookedBytes*,bool*);
 bool(*play_override_music)(void*,MarvelCookedBytes,bool,bool,float);
 bool(*clear_override_music)(void*);
 bool(*scene_play_music)(void*,const MarvelPrologueStageScene*,bool);
 bool(*base_uninit)(void*,uint64_t);
 bool(*scene_uninit)(void*,const MarvelPrologueStageScene*);
 bool(*clear_open_scenes)(void*);
 bool(*stop_music)(void*,float);
 bool(*uninit_stage)(void*);
 bool(*request_stats_save)(void*); /* original reached #10669 source request only */
} MarvelProductPrologueStageOps;
struct MarvelProductPrologueStageSource {
 const MarvelProductPrologueStageOps*ops;
 const MarvelProductPrologueStageRequest*request;
 const MarvelProductPostbootRegistry*registry;
 const MarvelProductPostbootInfo*info;
 const MarvelStageDataObject*data;
 MarvelCookedBytes scene_path;
 MarvelPrologueStageScene scene;
 uint64_t map,list,context;
 size_t entrance_visits,object_visits;
 MarvelPrologueStagePhase phase;
 bool prepared,constructed,initialized,reset,uninitialized,failed;
};
bool marvel_product_prologue_stage_construct(MarvelProductPrologueStageSource*,const MarvelProductPrologueStageRequest*,const MarvelProductPostbootRegistry*,const MarvelProductPostbootInfo*,const MarvelProductPrologueStageOps*);
bool marvel_product_prologue_stage_init(MarvelProductPrologueStageSource*);
bool marvel_product_prologue_stage_reset(MarvelProductPrologueStageSource*);
bool marvel_product_prologue_stage_lose_focus(MarvelProductPrologueStageSource*);
bool marvel_product_prologue_stage_fade_in(MarvelProductPrologueStageSource*);
bool marvel_product_prologue_stage_uninit(MarvelProductPrologueStageSource*);
#endif
#endif
