#ifndef MARVEL_PRODUCT_MISSION_MAP_ITEMS_H
#define MARVEL_PRODUCT_MISSION_MAP_ITEMS_H
#include "marvel_product_mission_launch.h"
typedef struct MarvelProductMissionMapItems MarvelProductMissionMapItems;
typedef struct MarvelProductMissionMapItem {
 const MarvelStageDataObject *stage;
 MarvelNativeMenuControl *control;
 uint64_t identity,next_list,previous_list;
 int32_t selection_zone[4];
 struct MarvelProductMissionMapItem *next[16],*previous[16];
 size_t next_count,previous_count;
 bool locked,completed,selected,constructed;
 unsigned setup_visits,animation_visits;
} MarvelProductMissionMapItem;
typedef struct MarvelProductMissionMapItemOps {
 void *ctx;
 bool (*owns_actual_constructor)(void*,const MarvelProductMissionMapItems*);
 /* Actual #1882 source mode getters / visibility and initial Clear. */
 bool (*reset_prefix)(void*,MarvelProductMissionMapItems*);
 bool (*owns_actual_stage_catalog_read)(void*,const MarvelStageDataCatalogOwner*);
 /* Exact original #1909 native material GetSelectionZone and #1882
    current Animator frame rectangle (separate real occurrences). */
 bool (*read_selection_zone)(void*,const MarvelNativeMenuControl*,int32_t[4]);
 bool (*read_current_frame_rect)(void*,const MarvelNativeMenuControl*,int32_t[4]);
 bool (*read_actual_position)(void*,const MarvelNativeMenuControl*,float[3]);
 bool (*owns_actual_direction_visit)(void*,const MarvelProductMissionMapItems*,float,float);
 bool (*hide_actual_challenges_panel)(void*);
 bool (*set_actual_timer)(void*,float);
 /* Actual #1898 obtains local source host / Save, genuine profile ID;
    no synthetic unlock/last-stage. */
 bool (*read_actual_host_save)(void*,uint64_t*);
 bool (*read_actual_stage_unlocked)(void*,uint64_t,const MarvelStageDataObject*,bool*);
 bool (*read_actual_stage_completed)(void*,uint64_t,const MarvelStageDataObject*,bool*);
 bool (*read_actual_last_stage)(void*,uint64_t,MarvelCookedBytes*);
 /* #1925 real StartAnim.ID and Animator.CurrentAnimationName writes. */
 bool (*write_actual_node_animation)(void*,MarvelNativeMenuControl*,const char*);
 bool (*set_actual_bg)(void*,bool animated);
 /* Remaining source #1882 timer geometry, actual mode getter, FSM
    SetState(Idle) and original MultiDash/online-presence tail. */
 bool (*finish_actual_reset_tail)(void*,MarvelProductMissionMapItems*);
} MarvelProductMissionMapItemOps;
struct MarvelProductMissionMapItems {
 MarvelProductPostbootFrontend *frontend;
 MarvelFrontendFlow *flow;
 MarvelProductStageDataRuntime *stage_data;
 const MarvelProductMissionMapItemOps *ops;
 MarvelProductMissionMapItem rows[16];
 size_t count,edges,setups;
 uint64_t dictionary,host_save;
 float leftmost,rightmost,timer;
 unsigned phase;
 bool prepared,constructed,reset,failed;
};
bool marvel_product_mission_map_items_prepare(MarvelProductMissionMapItems*,MarvelProductPostbootFrontend*,MarvelFrontendFlow*,MarvelProductStageDataRuntime*,const MarvelProductMissionMapItemOps*);
/* Actual subtype ctor prefix (before original base MenuContext constructor). */
bool marvel_product_mission_map_items_construct(MarvelProductMissionMapItems*);
bool marvel_product_mission_map_items_set_selected(void*,const MarvelFrontendMissionItem*,bool);
bool marvel_product_mission_map_items_read_selected(void*,const MarvelFrontendMissionItem**,bool*);
bool marvel_product_mission_map_items_read_geometry(void*,const MarvelFrontendMissionItem*,int32_t[4],float[3]);
#endif
