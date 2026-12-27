#ifndef MARVEL_PRODUCT_MISSION_LATE_TAIL_H
#define MARVEL_PRODUCT_MISSION_LATE_TAIL_H
#include "marvel_product_mission_controller_scope.h"
/* Actual #13929 tail AFTER original Accept returned and #1903
 * subclass tail, on same still-current Mission source object. */
typedef struct MarvelProductMissionLateTail MarvelProductMissionLateTail;
typedef struct MarvelProductMissionLateTailOps {
 void*ctx;
 bool(*owns_actual_after_accept)(void*,const MarvelProductMissionLateTail*);
 bool(*read_actual_clicked_button)(void*,const MarvelProductMenuContext*,unsigned*);
} MarvelProductMissionLateTailOps;
struct MarvelProductMissionLateTail {
 const MarvelProductMissionLateTailOps*ops;
 MarvelProductMissionControllerScope*controller;
 uint64_t visit,last_complete;
 unsigned phase,action_reads,button_reads,literal_visits;
 bool prepared,base_done,ui_live,failed;
};
bool marvel_product_mission_late_tail_prepare(MarvelProductMissionLateTail*,MarvelProductMissionControllerScope*,const MarvelProductMissionLateTailOps*);
bool marvel_product_mission_late_tail_run(MarvelProductMissionLateTail*);
bool marvel_product_mission_late_tail_owns_ui(const MarvelProductMissionLateTail*,const MarvelProductMissionUIOwner*,uint64_t,float);
bool marvel_product_mission_late_tail_owns_completed(const MarvelProductMissionLateTail*,uint64_t);
#endif
