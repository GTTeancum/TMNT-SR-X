#ifndef MARVEL_ORIGINAL_GEOMETRY_H
#define MARVEL_ORIGINAL_GEOMETRY_H
#include <stdbool.h>
#include "marvel_original_camblock_end.h"
#include <stdint.h>
typedef struct MarvelOriginalRectangle {int32_t x,y,width,height;} MarvelOriginalRectangle;
typedef struct MarvelOriginalVector2 {float x,y;} MarvelOriginalVector2;
typedef struct MarvelOriginalVector3 {float x,y,z;} MarvelOriginalVector3;
typedef struct MarvelOriginalGeometryOps {
    bool (*source_conv_i4)(void *,float,int32_t *);
    bool (*source_rectangle_ctor)(void *,int32_t,int32_t,int32_t,int32_t,MarvelOriginalRectangle *);
} MarvelOriginalGeometryOps;
bool marvel_original_to_origin_rectangle(const MarvelOriginalGeometryOps *,void *,MarvelOriginalVector2,MarvelOriginalRectangle *);
bool marvel_original_offset_rectangle_vector3(const MarvelOriginalGeometryOps *,void *,MarvelOriginalRectangle,MarvelOriginalVector3,MarvelOriginalRectangle *);
typedef struct MarvelOriginalCamBlock MarvelOriginalCamBlock;
typedef struct MarvelOriginalEngineSettings MarvelOriginalEngineSettings;
typedef struct MarvelOriginalCamBlockZoneOps {
    MarvelOriginalGeometryOps geometry;
    bool (*get_instance_zone)(void *,const MarvelOriginalCamBlock *,MarvelOriginalRectangle *);
    bool (*source_rectangle_is_empty)(void *,MarvelOriginalRectangle,bool *);
    bool (*get_engine_settings)(void *,const MarvelOriginalEngineSettings **);
    bool (*get_game_resolution)(void *,const MarvelOriginalEngineSettings *,MarvelOriginalVector2 *);
    bool (*get_position)(void *,const MarvelOriginalCamBlock *,MarvelOriginalVector3 *);
} MarvelOriginalCamBlockZoneOps;
bool marvel_original_camblock_get_zone(const MarvelOriginalCamBlockZoneOps *,void *,const MarvelOriginalCamBlock *,MarvelOriginalRectangle *);
bool marvel_original_camblock_get_zone_at_world_pos(const MarvelOriginalCamBlockZoneOps *,void *,const MarvelOriginalCamBlock *,MarvelOriginalRectangle *);
typedef struct MarvelOriginalWaypointContainer MarvelOriginalWaypointContainer;
typedef enum MarvelOriginalRectangleEdge {MARVEL_ORIGINAL_EDGE_LEFT,MARVEL_ORIGINAL_EDGE_RIGHT,MARVEL_ORIGINAL_EDGE_TOP,MARVEL_ORIGINAL_EDGE_BOTTOM} MarvelOriginalRectangleEdge;
typedef struct MarvelOriginalCamBlockLimitsOps {
    MarvelOriginalCamBlockZoneOps zone;
    bool (*set_path_min)(void *,const MarvelOriginalCamBlock *,float);
    bool (*set_path_max)(void *,const MarvelOriginalCamBlock *,float);
    bool (*get_path_min)(void *,const MarvelOriginalCamBlock *,float *);
    bool (*get_path_max)(void *,const MarvelOriginalCamBlock *,float *);
    bool (*source_vector2_multiply)(void *,MarvelOriginalVector2,float,MarvelOriginalVector2 *);
    bool (*source_rectangle_edge)(void *,MarvelOriginalRectangle,MarvelOriginalRectangleEdge,int32_t *);
    bool (*source_inset_component)(void *,int32_t,float,bool,float *);
    bool (*source_vector2_ctor)(void *,float,float,MarvelOriginalVector2 *);
    bool (*get_waypoint_container)(void *,const MarvelOriginalCamBlock *,const MarvelOriginalWaypointContainer **);
    bool (*get_closest_pos)(void *,const MarvelOriginalWaypointContainer *,MarvelOriginalVector2,bool,float *,MarvelOriginalVector2 *);
    bool (*source_math_min)(void *,float,float,float *);
    bool (*source_math_max)(void *,float,float,float *);
} MarvelOriginalCamBlockLimitsOps;
bool marvel_original_camblock_find_zone_limits(const MarvelOriginalCamBlockLimitsOps *,void *,const MarvelOriginalCamBlock *);
typedef struct MarvelOriginalPoint {int32_t x,y;} MarvelOriginalPoint;
typedef struct MarvelOriginalGeometryPointOps {
    bool (*source_rectangle_center)(void *,MarvelOriginalRectangle,MarvelOriginalPoint *);
    bool (*source_rectangle_edge)(void *,MarvelOriginalRectangle,MarvelOriginalRectangleEdge,int32_t *);
    bool (*source_conv_r4_i4)(void *,int32_t,float *);
    bool (*source_vector2_ctor)(void *,float,float,MarvelOriginalVector2 *);
} MarvelOriginalGeometryPointOps;
bool marvel_original_point_to_vector2(const MarvelOriginalGeometryPointOps *,void *,MarvelOriginalPoint,MarvelOriginalVector2 *);
bool marvel_original_rectangle_corner(const MarvelOriginalGeometryPointOps *,void *,MarvelOriginalRectangle,MarvelOriginalRectangleEdge,MarvelOriginalRectangleEdge,MarvelOriginalVector2 *);
typedef struct MarvelOriginalContextManager MarvelOriginalContextManager;
typedef struct MarvelOriginalScene2d MarvelOriginalScene2d;
typedef struct MarvelOriginalWaypointSequence MarvelOriginalWaypointSequence;
typedef struct MarvelOriginalGameObject2d MarvelOriginalGameObject2d;
typedef struct MarvelOriginalCamBlockPathOps {
    MarvelOriginalCamBlockLimitsOps limits;
    bool (*source_rectangle_center)(void *,MarvelOriginalRectangle,MarvelOriginalPoint *);
    bool (*source_conv_r4_i4)(void *,int32_t,float *);
    bool (*get_context_manager)(void *,const MarvelOriginalContextManager **);
    bool (*get_serializing)(void *,const MarvelOriginalContextManager *,bool *);
    bool (*get_active_scene)(void *,const MarvelOriginalScene2d **);
    bool (*get_waypoint_objects)(void *,const MarvelOriginalScene2d *,const MarvelOriginalWaypointSequence **);
    bool (*first_or_default)(void *,const MarvelOriginalWaypointSequence *,const MarvelOriginalGameObject2d **);
    bool (*cast_waypoint)(void *,const MarvelOriginalGameObject2d *,const MarvelOriginalWaypointContainer **);
    bool (*set_waypoint_container)(void *,const MarvelOriginalCamBlock *,const MarvelOriginalWaypointContainer *);
    bool (*write_midpoint_ratio)(void *,const MarvelOriginalCamBlock *,float);
    bool (*read_midpoint_ratio)(void *,const MarvelOriginalCamBlock *,float *);
    bool (*midpoint_ratio_ref)(void *,const MarvelOriginalCamBlock *,float **);
    bool (*path_ratio_ref)(void *,const MarvelOriginalCamBlock *,float **);
    bool (*write_path_ratio)(void *,const MarvelOriginalCamBlock *,float);
    bool (*write_path_pos)(void *,const MarvelOriginalCamBlock *,MarvelOriginalVector2);
    bool (*get_trigger_point)(void *,const MarvelOriginalCamBlock *,int32_t *);
    bool (*source_vector2_subtract)(void *,MarvelOriginalVector2,MarvelOriginalVector2,MarvelOriginalVector2 *);
    bool (*source_vector2_add)(void *,MarvelOriginalVector2,MarvelOriginalVector2,MarvelOriginalVector2 *);
} MarvelOriginalCamBlockPathOps;
bool marvel_original_camblock_update_path_trigger_pos(const MarvelOriginalCamBlockPathOps *,void *,const MarvelOriginalCamBlock *);
typedef struct MarvelOriginalWaveContent MarvelOriginalWaveContent;
typedef struct MarvelOriginalSourceFSM MarvelOriginalSourceFSM;
typedef MarvelOriginalWaypointSequence MarvelOriginalGameObjectSequence;
typedef struct MarvelOriginalCamBlockResetOps {
    MarvelOriginalCamBlockPathOps path;
    bool (*base_game_object_reset)(void *,MarvelOriginalCamBlock *);
    bool (*get_editor_mode)(void *,const MarvelOriginalContextManager *,bool *);
    bool (*get_auto_scroll_objects)(void *,const MarvelOriginalScene2d *,const MarvelOriginalGameObjectSequence **);
    bool (*write_is_auto_scroll_level)(void *,MarvelOriginalCamBlock *,bool);
    bool (*write_intro_played)(void *,MarvelOriginalCamBlock *,bool);
    bool (*get_post_reset_list)(void *,MarvelOriginalCamBlock *,MarvelOriginalWaveContent **);
    bool (*clear_object_list)(void *,MarvelOriginalWaveContent *);
    bool (*handle_multiple_instance_of_groups)(void *,MarvelOriginalCamBlock *);
    bool (*get_fsm)(void *,MarvelOriginalCamBlock *,MarvelOriginalSourceFSM **);
    bool (*fsm_set_state)(void *,MarvelOriginalSourceFSM *,int32_t);
} MarvelOriginalCamBlockResetOps;
bool marvel_original_camblock_reset(const MarvelOriginalCamBlockResetOps *,void *,MarvelOriginalCamBlock *);
typedef struct MarvelOriginalWaveDuplicateGroupOps MarvelOriginalWaveDuplicateGroupOps;
/* Composes #742 with concrete shared #736 under same retained source receiver/context/services. */
bool marvel_original_camblock_reset_composed(const MarvelOriginalCamBlockResetOps *,const MarvelOriginalWaveDuplicateGroupOps *,void *,MarvelOriginalCamBlock *);
typedef struct MarvelOriginalCamBlockStateDelegate MarvelOriginalCamBlockStateDelegate;
typedef enum MarvelOriginalCamBlockStateMethod {
    MARVEL_ORIGINAL_STATE_IDLE_METHOD=770,
    MARVEL_ORIGINAL_STATE_ACTIVATING_METHOD=771,
    MARVEL_ORIGINAL_STATE_ACTIVE_METHOD=772,
    MARVEL_ORIGINAL_STATE_DONE_METHOD=774
} MarvelOriginalCamBlockStateMethod;
typedef struct MarvelOriginalCamBlockAddStatesOps {
    bool (*get_fsm)(void *,MarvelOriginalCamBlock *,MarvelOriginalSourceFSM **);
    bool (*new_source_state_delegate)(void *,MarvelOriginalCamBlock *,MarvelOriginalCamBlockStateMethod,const MarvelOriginalCamBlockStateDelegate **);
    bool (*add_source_state)(void *,MarvelOriginalSourceFSM *,const MarvelOriginalCamBlockStateDelegate *);
} MarvelOriginalCamBlockAddStatesOps;
bool marvel_original_camblock_add_states(const MarvelOriginalCamBlockAddStatesOps *,void *,MarvelOriginalCamBlock *);
typedef struct MarvelOriginalCamBlockInitOps {
    MarvelOriginalCamBlockPathOps path;
    MarvelOriginalCamBlockEndOps wave_iter;
    MarvelOriginalCamBlockAddStatesOps states;
    bool (*base_game_object_init)(void *,MarvelOriginalCamBlock *);
    bool (*get_waves_for_one_player)(void *,const MarvelOriginalCamBlock *,const MarvelOriginalWaveList **);
    bool (*waves_add)(void *,const MarvelOriginalWaveList *,const MarvelOriginalWaveInfo *);
    bool (*waves_clear)(void *,const MarvelOriginalWaveList *);
} MarvelOriginalCamBlockInitOps;
bool marvel_original_camblock_init(const MarvelOriginalCamBlockInitOps *,void *,MarvelOriginalCamBlock *);
typedef struct MarvelOriginalCamBlockDoneOps {
    bool (*get_fsm)(void *,MarvelOriginalCamBlock *,MarvelOriginalSourceFSM **);
    bool (*fsm_is_in_state)(void *,MarvelOriginalSourceFSM *,int32_t,bool *);
    bool (*get_never_unlock_camera)(void *,const MarvelOriginalCamBlock *,bool *);
} MarvelOriginalCamBlockDoneOps;
bool marvel_original_camblock_get_done(const MarvelOriginalCamBlockDoneOps *,void *,MarvelOriginalCamBlock *,bool *);
typedef struct MarvelOriginalCamBlockPathRatioOps {
    MarvelOriginalCamBlockPathOps path;
    bool (*read_path_ratio)(void *,const MarvelOriginalCamBlock *,float *);
} MarvelOriginalCamBlockPathRatioOps;
bool marvel_original_camblock_get_path_pos_ratio(const MarvelOriginalCamBlockPathRatioOps *,void *,const MarvelOriginalCamBlock *,float *);
typedef struct MarvelOriginalCamBlockUninitOps {
    bool (*base_game_object_uninit)(void *,MarvelOriginalCamBlock *);
    bool (*set_waypoint_container)(void *,const MarvelOriginalCamBlock *,const MarvelOriginalWaypointContainer *);
    bool (*get_wave_content)(void *,const MarvelOriginalCamBlock *,MarvelOriginalWaveContent **);
    bool (*get_post_reset_list)(void *,MarvelOriginalCamBlock *,MarvelOriginalWaveContent **);
    bool (*clear_object_list)(void *,MarvelOriginalWaveContent *);
} MarvelOriginalCamBlockUninitOps;
bool marvel_original_camblock_uninit(const MarvelOriginalCamBlockUninitOps *,void *,MarvelOriginalCamBlock *);
bool marvel_original_camblock_should_log_crash_info(const MarvelOriginalCamBlockDoneOps *,void *,MarvelOriginalCamBlock *,bool *);
#endif
