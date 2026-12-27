#ifndef MARVEL_PRODUCT_MISSION_CONTROLLER_SCOPE_H
#define MARVEL_PRODUCT_MISSION_CONTROLLER_SCOPE_H
#include "marvel_product_mission_idle_owner.h"
#include "marvel_product_native_title_input.h"
#include "marvel_product_paris_runtime_owner.h"
typedef struct MarvelProductMissionControllerScope MarvelProductMissionControllerScope;
typedef struct MarvelProductMissionControllerOps {
 void*ctx;
 bool(*owns_actual_persisted_player)(void*,const MarvelProductMissionControllerScope*);
 bool(*owns_actual_context_phase)(void*,const MarvelProductMissionControllerScope*);
 bool(*owns_actual_completed_launch)(void*,const MarvelProductMissionControllerScope*);
 bool(*owns_actual_tail_complete)(void*,const MarvelProductMissionControllerScope*);
} MarvelProductMissionControllerOps;
struct MarvelProductMissionControllerScope {
 const MarvelProductMissionControllerOps*ops;
 MarvelProductNativeTitleInput*title;
 MarvelProductMissionIdleOwner*idle;
 const MarvelProductParisRuntimeOwner*runtime;
 const MarvelProductPostbootRootBinding*binding;
 MarvelSourcePlayerManager*manager;
 const MarvelSourcePlayer*player;
 TmnxOriginalPadSample raw;
 MarvelSourceMenuButtonSample sample;
 uint64_t context,ticket,outer,visit,scan,last_visit,last_scan;
 float dt;
 bool prepared,opening,frame_live,rows_live,rows_done,pending_launch,sample_bound,failed;
};
bool marvel_product_mission_controller_prepare(MarvelProductMissionControllerScope*,MarvelProductNativeTitleInput*,MarvelProductMissionIdleOwner*,const MarvelProductParisRuntimeOwner*,const MarvelProductMissionControllerOps*);
bool marvel_product_mission_controller_begin(MarvelProductMissionControllerScope*,uint64_t,float);
bool marvel_product_mission_controller_owns_frame(const MarvelProductMissionControllerScope*,uint64_t,uint64_t);
bool marvel_product_mission_controller_begin_rows(MarvelProductMissionControllerScope*,uint64_t,uint64_t,float);
bool marvel_product_mission_controller_finish_rows(MarvelProductMissionControllerScope*);
bool marvel_product_mission_controller_owns_tail(const MarvelProductMissionControllerScope*,uint64_t,uint64_t,float);
bool marvel_product_mission_controller_set_ready(const MarvelProductMissionControllerScope*,const MarvelProductBootContextTailOwner*,MarvelSourcePlayer*,uint64_t,MarvelCookedBytes);
bool marvel_product_mission_controller_consume_tail(MarvelProductMissionControllerScope*,const MarvelProductBootContextTailOwner*);
#endif
