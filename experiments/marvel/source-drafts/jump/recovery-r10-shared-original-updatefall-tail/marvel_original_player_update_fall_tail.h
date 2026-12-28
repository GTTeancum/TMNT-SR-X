#ifndef MARVEL_ORIGINAL_PLAYER_UPDATE_FALL_TAIL_H
#define MARVEL_ORIGINAL_PLAYER_UPDATE_FALL_TAIL_H
#include "marvel_original_player_update_fall.h"
typedef struct MOFallScene MOFallScene;typedef struct MOFallCamera MOFallCamera;
typedef struct {int32_t x,y,width,height;} MOFallCollisionRect;
typedef struct {
 const MOOriginalUpdateFallOps *shared;
 bool (*owns_tail_boundary)(void*,MOJumpActor*,const MOUpdateFallOccurrence*,float,bool);
 bool (*sprint_start)(void*,MOJumpSprint*,MOJumpController*);
 bool (*sprint_update)(void*,MOJumpSprint*,float,bool);
 bool (*do_sprint_check)(void*,MOJumpActor*,bool,bool*);
 bool (*is_visible_on_screen_virtual)(void*,MOJumpActor*,bool*);
 bool (*scene)(void*,MOJumpActor*,MOFallScene**);
 bool (*current_camera)(void*,MOFallScene*,MOFallCamera**);
 bool (*camera_position_virtual)(void*,MOFallCamera*,MOJumpVec3*);
 bool (*camera_size_virtual)(void*,MOFallCamera*,MOJumpVec2*);
 bool (*collision_rect)(void*,MOJumpBody*,MOFallCollisionRect*);
} MOOriginalUpdateFallTailOps;
bool marvel_original_player_update_fall_tail(const MOOriginalUpdateFallTailOps*,MOJumpActor*,const MOUpdateFallOccurrence*,float,bool);
#endif
