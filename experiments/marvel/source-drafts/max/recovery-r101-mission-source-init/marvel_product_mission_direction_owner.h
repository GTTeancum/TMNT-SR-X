#ifndef MARVEL_PRODUCT_MISSION_DIRECTION_OWNER_H
#define MARVEL_PRODUCT_MISSION_DIRECTION_OWNER_H
#include "marvel_product_mission_init_owner.h"
/* Original #1906 host/input-enabled Story directional span. The real
 * Reset owner supplies the same actual dictionary/PreviousStages/
 * NextStages, not reconstructed StageData strings or selected indices. */
typedef enum MarvelMissionDirectionList {MARVEL_MISSION_PREVIOUS=1,MARVEL_MISSION_NEXT,MARVEL_MISSION_DICTIONARY_VALUES} MarvelMissionDirectionList;
typedef struct MarvelProductMissionDirectionOps {
 void*ctx;
 bool(*owns_actual_direction_visit)(void*,const MarvelProductMissionInitOwner*,uint64_t,float);
 bool(*owns_actual_node)(void*,const void*actual_dictionary,const void*actual_node);
 bool(*read_actual_controller)(void*,uint64_t*);
 bool(*read_actual_direction)(void*,uint64_t controller,uint64_t action_controller,bool just,bool repeat,float xy[2]);
 bool(*read_actual_list_count)(void*,const void*actual_dictionary,const void*from,MarvelMissionDirectionList,size_t*);
 bool(*read_actual_list_node)(void*,const void*actual_dictionary,const void*from,MarvelMissionDirectionList,size_t,const void**);
 bool(*read_actual_locked)(void*,const void*,bool*);
 bool(*read_actual_position)(void*,const void*,float xyz[3]);
} MarvelProductMissionDirectionOps;
/* Executes the source search only after the real IsHost/DisableInput
 * branches qualify. True + NULL is genuine no candidate. The exact
 * source transition/update/Packet14/sound continuation remains the
 * caller's actual subtype owner; no selection/acceptance here. */
bool marvel_product_mission_direction_choose(const MarvelProductMissionInitOwner*,const MarvelProductMissionDirectionOps*,uint64_t visit,float dt,const void*current,const void**winner);
#endif
