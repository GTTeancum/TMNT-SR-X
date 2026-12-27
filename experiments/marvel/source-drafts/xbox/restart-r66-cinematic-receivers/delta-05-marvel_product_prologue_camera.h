#ifndef MARVEL_PRODUCT_PROLOGUE_CAMERA_H
#define MARVEL_PRODUCT_PROLOGUE_CAMERA_H
#include "marvel_product_prologue_waypoint_spawn.h"
#include "camblock.h"
#include "marvel_original_gamecamera_movement.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProloguePhysicalCamera MarvelProloguePhysicalCamera;
typedef struct MarvelPrologueCameraList {void **items;size_t count,capacity;} MarvelPrologueCameraList;
typedef struct MarvelPrologueCameraFader {uint8_t color[4],state;float timer,duration;bool changed,override_present;} MarvelPrologueCameraFader;
typedef enum MarvelPrologueCameraVisit {
 MARVEL_PROLOGUE_CAMERA_CTOR=1,MARVEL_PROLOGUE_CAMERA_APPEND,MARVEL_PROLOGUE_CAMERA_INIT,MARVEL_PROLOGUE_CAMERA_RESET,MARVEL_PROLOGUE_CAMERA_POST_RESET,MARVEL_PROLOGUE_CAMERA_TICK,MARVEL_PROLOGUE_CAMERA_POST_TICK,MARVEL_PROLOGUE_CAMERA_LINKS,MARVEL_PROLOGUE_CAMERA_MESSAGE,MARVEL_PROLOGUE_CAMERA_RENDER,MARVEL_PROLOGUE_CAMERA_LOSE,MARVEL_PROLOGUE_CAMERA_REGAIN,MARVEL_PROLOGUE_CAMERA_POST_REGAIN,MARVEL_PROLOGUE_CAMERA_UNINIT,MARVEL_PROLOGUE_CAMERA_ACTIVE,MARVEL_PROLOGUE_CAMERA_ADD_TARGET,MARVEL_PROLOGUE_CAMERA_REMOVE_TARGET
} MarvelPrologueCameraVisit;
typedef enum MarvelPrologueCameraQuery {MARVEL_PROLOGUE_QUERY_WAYPOINT=1,MARVEL_PROLOGUE_QUERY_SEQUENCER,MARVEL_PROLOGUE_QUERY_BLOCK,MARVEL_PROLOGUE_QUERY_SPAWN} MarvelPrologueCameraQuery;
typedef enum MarvelPrologueCameraCtorPart {
 MPCC_DEBUG=1,MPCC_DEBUG_WEIGHTED,MPCC_GROUP_POSITIONS,MPCC_GROUP_FAR,MPCC_GROUP_NEAR,MPCC_TARGETS,MPCC_FADER
} MarvelPrologueCameraCtorPart;
typedef struct MarvelPrologueCameraOps {
 void*ctx;
 bool(*owns_source)(void*,const MarvelProloguePhysicalCamera*,MarvelPrologueCameraVisit,unsigned);
 bool(*base_visit)(void*,MarvelProloguePhysicalCamera*,MarvelPrologueCameraVisit,float,SceneObject*,int,const void*);
 /* Original #1961 base reader after constructor; apply actual Id/Name/
    virtual Position/RenderPriority/StartActive, no fabricated source Id. */
 bool(*read_base_source)(void*,MarvelProloguePhysicalCamera*);
 bool(*read_editor)(void*,const MarvelProloguePhysicalCamera*,bool*);
 bool(*read_render_size)(void*,const MarvelProloguePhysicalCamera*,float*,float*);
 bool(*read_game_resolution)(void*,const MarvelProloguePhysicalCamera*,float*,float*);
 bool(*read_cheat7)(void*,const MarvelProloguePhysicalCamera*,int*);
 bool(*read_speed_ratio)(void*,const MarvelProloguePhysicalCamera*,float*);
 /* Actual source #13226 same typed cache/Scene lifetime; returned list may
    include uninitialized source members, never authored-only guesses. */
 bool(*query_count)(void*,const MarvelProloguePhysicalCamera*,MarvelPrologueCameraQuery,size_t*);
 bool(*query_item)(void*,const MarvelProloguePhysicalCamera*,MarvelPrologueCameraQuery,size_t,SceneObject**);
 bool(*path_actor)(void*,const MarvelProloguePhysicalCamera*,SceneObject*,MarvelProloguePathActor**);
 bool(*read_cutscene_start_active)(void*,const MarvelProloguePhysicalCamera*,SceneObject*,bool*);
 bool(*read_cutscene_takeover)(void*,const MarvelProloguePhysicalCamera*,SceneObject*,bool*);
 bool(*read_cutscene_moves_on_start)(void*,const MarvelProloguePhysicalCamera*,SceneObject*,bool*);
 bool(*read_block_trigger)(void*,const MarvelProloguePhysicalCamera*,CamBlock*,int*);
 bool(*read_block_wave_count)(void*,const MarvelProloguePhysicalCamera*,CamBlock*,size_t*);
 bool(*read_block_wave0_active)(void*,const MarvelProloguePhysicalCamera*,CamBlock*,bool*);
 bool(*setup_starting_cutscene)(void*,MarvelProloguePhysicalCamera*,CamBlock*);
 bool(*read_block_ratio)(void*,const MarvelProloguePhysicalCamera*,CamBlock*,float*);
 /* Actual source setter uses current original Position/ForceReset,
    virtual Clamp, actual Playfield/CameraBlock and Dirty write. */
 bool(*position_boundaries)(void*,const MarvelProloguePhysicalCamera*,MarvelOriginalGameCameraBoundaries*);
 bool(*store_position_dirty)(void*,MarvelProloguePhysicalCamera*,Vec3,bool);
 bool(*read_scene_offset)(void*,const MarvelProloguePhysicalCamera*,float*,float*);
 bool(*read_forced_spawn)(void*,const MarvelProloguePhysicalCamera*,Vec3*);
 bool(*read_scene_id)(void*,const MarvelProloguePhysicalCamera*,unsigned*);
 bool(*forced_spawn_tail)(void*,MarvelProloguePhysicalCamera*,Vec3,unsigned);
 bool(*sequencer_first_block)(void*,MarvelProloguePhysicalCamera*,SceneObject*,CamBlock**);
 /* Publish the same per-camera actual source Fader backing after direct
    #16090/#16085 write; do not replay a second source setter. */
 bool(*fader_write)(void*,MarvelProloguePhysicalCamera*,bool start);
 bool(*clear_target_refs)(void*,MarvelProloguePhysicalCamera*,MarvelPrologueCameraList*);
 bool(*release_private_list)(void*,MarvelProloguePhysicalCamera*,MarvelPrologueCameraList*);
 bool(*invalidate)(void*,MarvelProloguePhysicalCamera*);
 bool(*camera_list_contains)(void*,const MarvelProloguePhysicalCamera*,bool*);
 bool(*camera_list_add)(void*,MarvelProloguePhysicalCamera*);
 bool(*camera_list_remove)(void*,MarvelProloguePhysicalCamera*);
 bool(*read_actual_active_scene)(void*,const MarvelProloguePhysicalCamera*,bool*);
 bool(*link_message)(void*,MarvelProloguePhysicalCamera*,int);
 bool(*virtual_tail)(void*,MarvelProloguePhysicalCamera*,MarvelPrologueCameraVisit,float,SceneObject*,int,const void*);
 /* For later reached real target update, not used to synthesize no-target
    first reset. Returns same actual retained native camera state. */
 bool(*update_position_follow)(void*,MarvelProloguePhysicalCamera*,float);
 bool(*owns_target)(void*,const MarvelProloguePhysicalCamera*,SceneObject*);
 bool(*read_force_reset_single_target)(void*,const MarvelProloguePhysicalCamera*,bool*);
 void(*fault)(void*,MarvelProloguePhysicalCamera*);
 /* Diagnostic only original #4089/#12857 #839 concrete ctor/read.
    Each source allocation independently retained in actual order. */
 bool(*diagnostic_ctor_part)(void*,MarvelProloguePhysicalCamera*,MarvelPrologueCameraCtorPart,const void*);
 bool(*diagnostic_construct_base)(void*,MarvelProloguePhysicalCamera*);
 bool(*diagnostic_renderer_present)(void*,const MarvelProloguePhysicalCamera*,bool*);

} MarvelPrologueCameraOps;
struct MarvelProloguePhysicalCamera {
 CameraObject native;
 StageCamera motion_native; /* same actual camera backing; selected by source Scene.UpdateCameras only */
 MarvelOriginalGameCameraMotion motion;
 MarvelProductPrologueLayer *layer;
 MarvelProloguePhysicalData *data;
 const MarvelStage01TypedActor *typed;
 const MarvelPrologueCameraOps *ops;
 char*name;
 MarvelProloguePathActor *waypoint;
 SceneObject *sequencer;
 MarvelPrologueCameraList targets,*group_positions,*group_far,*group_near,debug,*debug_weighted,*blocks;
 MarvelPrologueCameraFader fader; /* actual per-GameCamera2d source backing, not Scene global alias */
 float shake[2],shake_per_tick[2],shake_offset[2],shake_timer,group[2],previous_on_path[2],path_pos[2],path_flat[2],path90[2],line_projection[2],line_search[2];
 float screen_bottom,line_drag_ratio;
 int line_drag_segment,group_direction,cheat_value,camera_type;
 float render_projection[16];
 unsigned resets,post_resets;
 bool permit_bound_collisions,start_faded_out,use_last_vertical_delta,disable_auto_force_reset,follow_pause,custom_deadzone_present;
 bool constructed,appended,initialized,failed;
};
bool marvel_product_prologue_camera_construct(MarvelProloguePhysicalCamera**,MarvelProductPrologueLayer*,MarvelProloguePhysicalData*,const MarvelPrologueCameraOps*,MarvelPrologueLayerItem*);
bool marvel_product_prologue_camera_set_game_object(MarvelProloguePhysicalCamera*);
bool marvel_product_prologue_camera_set_empty_template(MarvelProloguePhysicalCamera*);
bool marvel_product_prologue_camera_append(MarvelProloguePhysicalCamera*);
bool marvel_product_prologue_camera_owns(const MarvelProloguePhysicalCamera*,const MarvelPrologueLayerItem*);
bool marvel_product_prologue_camera_init(MarvelProloguePhysicalCamera*);
bool marvel_product_prologue_camera_reset(MarvelProloguePhysicalCamera*,unsigned);
bool marvel_product_prologue_camera_post_reset(MarvelProloguePhysicalCamera*,unsigned);
bool marvel_product_prologue_camera_set_active(MarvelProloguePhysicalCamera*,bool,unsigned);
bool marvel_product_prologue_camera_set_position(MarvelProloguePhysicalCamera*,Vec3);
bool marvel_product_prologue_camera_add_target(MarvelProloguePhysicalCamera*,SceneObject*);
bool marvel_product_prologue_camera_remove_target(MarvelProloguePhysicalCamera*,SceneObject*);
bool marvel_product_prologue_camera_flat_point(const MarvelProloguePathActor*,float,float,float*,float*,float*,int*);
#endif
#endif
