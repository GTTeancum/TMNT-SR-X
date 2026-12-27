#ifndef MARVEL_PRODUCT_MISSION_ARCADE_CTOR_H
#define MARVEL_PRODUCT_MISSION_ARCADE_CTOR_H
#include "marvel_product_mission_init_owner.h"
/* Original #1661 ArcadeVotePanel constructor occurs twice even in Story.
 * Story Reset does not enter its FSM. No arcade vote/user selection here. */
typedef struct MarvelProductMissionArcadePanel {
 uint64_t identity,fsm,delegate[4],last_tick;
 unsigned index,selecting_count,selection_count,state_count;
 uint8_t current_state,next_state,previous_state;
 float initial_position[2];
 MarvelNativeMenuControl *base,*stage_name,*location,*location_icon,*player_panels,*flash,*selecting[4],*selection[4];
 bool constructed;
} MarvelProductMissionArcadePanel;
typedef struct MarvelProductMissionArcadeCtorO MarvelProductMissionArcadeCtorO;
typedef struct MarvelProductMissionArcadeCtorOps {
 void*ctx;
 bool(*owns_actual_owner)(void*,const MarvelProductMissionArcadeCtorO*);
 bool(*construct_actual_fsm)(void*,const MarvelProductMissionArcadePanel*,uint64_t*);
 bool(*owns_actual_fsm)(void*,const MarvelProductMissionArcadePanel*);
 bool(*append_actual_state)(void*,const MarvelProductMissionArcadePanel*,unsigned,const char*,unsigned methoddef,uint64_t*);
 bool(*owns_actual_state)(void*,const MarvelProductMissionArcadePanel*,unsigned,const char*,unsigned methoddef,uint64_t);
 bool(*owns_actual_story_tick)(void*,const MarvelProductMissionArcadeCtorO*,unsigned,uint64_t,float);
} MarvelProductMissionArcadeCtorOps;
struct MarvelProductMissionArcadeCtorO {
 const MarvelProductMissionArcadeCtorOps*ops;
 MarvelProductMissionInitOwner*init;
 MarvelProductMissionArcadePanel panels[2];
 unsigned count;
 bool prepared,failed;
};
bool marvel_product_mission_arcade_ctor_prepare(MarvelProductMissionArcadeCtorO*,MarvelProductMissionInitOwner*,const MarvelProductMissionArcadeCtorOps*);
bool marvel_product_mission_arcade_construct(void*,const MarvelProductMissionInitOwner*,unsigned,const MarvelNativeMenuControl*,uint64_t*);
bool marvel_product_mission_arcade_owns_panel(void*,const MarvelProductMissionInitOwner*,unsigned,const MarvelNativeMenuControl*,uint64_t);
bool marvel_product_mission_arcade_tick_unentered_story(MarvelProductMissionArcadeCtorO*,unsigned,uint64_t,float);
#endif
