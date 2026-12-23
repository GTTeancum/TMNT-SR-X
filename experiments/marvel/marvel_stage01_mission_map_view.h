#ifndef MARVEL_STAGE01_MISSION_MAP_VIEW_H
#define MARVEL_STAGE01_MISSION_MAP_VIEW_H
#include "marvel_stage01_source_frontend_flow.h"
typedef struct MarvelSourceMissionMapOps {
    void *ctx;
    /* Actual source MissionSelectItem cached SelectionZone and Position
     * from same retained source map item; no guessed dimensions. */
    bool (*read_item_geometry)(void *,const MarvelFrontendMissionItem *,int32_t zone[4],float position[3]);
    /* Actual BG Animator.GetCurrentFrameRect(true).Width and native
     * owning source Stages group/Cursor controls. */
    bool (*read_bg_frame_width)(void *,const MarvelNativeMenuControl *,int32_t *);
    bool (*write_control_position)(void *,MarvelNativeMenuControl *,float x,float y,float z);
    bool (*owns_source_map)(void *,const MarvelNativeMenuTree *);
} MarvelSourceMissionMapOps;
typedef struct MarvelSourceMissionMapView {
    const MarvelSourceMissionMapOps *ops;
    MarvelNativeMenuTree *tree;
    MarvelNativeMenuControl *bg,*group,*cursor;
    float resolution_x,previous_center_x,previous_center_y;
    bool ready,failed;
} MarvelSourceMissionMapView;
bool marvel_source_mission_map_prepare(MarvelSourceMissionMapView *,MarvelNativeMenuTree *,const MarvelSourceMissionMapOps *,
    float actual_resolution_x);
/* Same type as existing SourceFrontendFlowOps.begin_mission_move and
 * tick_mission_view; exact original #1906 source cursor/motion. */
bool marvel_source_mission_map_begin(void *,const MarvelFrontendMissionItem *,float duration);
bool marvel_source_mission_map_tick(void *,const MarvelFrontendMissionItem *,float time_remaining);
/* Exact original Easing.EaseInOut(old,new,t,Linear,Sine), Clamp source
 * operand order. Pure source geometry helper for diagnostics as well. */
bool marvel_source_mission_map_offset(float previous_center,float current_center,float time_remaining,
    float resolution_x,int32_t actual_bg_frame_width,float *group_x);
#endif
