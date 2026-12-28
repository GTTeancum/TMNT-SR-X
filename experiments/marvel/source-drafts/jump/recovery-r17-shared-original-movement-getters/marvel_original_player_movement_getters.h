#ifndef MARVEL_ORIGINAL_PLAYER_MOVEMENT_GETTERS_H
#define MARVEL_ORIGINAL_PLAYER_MOVEMENT_GETTERS_H
#include "marvel_original_player_jump_ctor.h"
typedef struct MOMovementGetterOccurrence MOMovementGetterOccurrence;
typedef struct MOJumpHeroInfo MOJumpHeroInfo;
typedef enum { MO_GET_WALK_SPEED=9551,MO_GET_WALK_ACCELERATION=9552,MO_GET_RUN_SPEED=9553,MO_GET_RUN_ACCELERATION=9554,MO_GET_SPRINT_MINIMUM=9555,MO_GET_SPRINT_MAXIMUM=9556 } MOMovementGetter;
typedef struct {
 const MOOriginalJumpOps*shared;
 bool (*owns_getter)(void*,MOJumpActor*,const MOMovementGetterOccurrence*,MOMovementGetter);
 bool (*current_hero_info)(void*,MOJumpActor*,MOJumpHeroInfo**);
 bool (*hero_character_info)(void*,MOJumpHeroInfo*,MOJumpCharacterInfo**);
 bool (*walk_speed)(void*,MOJumpCharacterInfo*,float*);
 bool (*walk_acceleration)(void*,MOJumpCharacterInfo*,float*);
 bool (*run_speed)(void*,MOJumpCharacterInfo*,float*);
 bool (*run_acceleration)(void*,MOJumpCharacterInfo*,float*);
 bool (*movement_speed_factor_virtual)(void*,MOJumpActor*,float*);
 bool (*sprint_minimum_duration)(void*,MOJumpSettings*,float*);
} MOOriginalMovementGetterOps;
bool marvel_original_player_movement_getter(const MOOriginalMovementGetterOps*,MOJumpActor*,const MOMovementGetterOccurrence*,MOMovementGetter,float*);
bool marvel_original_player_movement_getter_with_factor(const MOOriginalMovementGetterOps*,MOJumpActor*,const MOMovementGetterOccurrence*,MOMovementGetter,void*,bool (*)(void*,MOJumpActor*,float*),float*);
#endif
