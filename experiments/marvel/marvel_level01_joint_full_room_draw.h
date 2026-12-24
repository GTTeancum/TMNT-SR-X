#ifndef MARVEL_LEVEL01_JOINT_FULL_ROOM_DRAW_H
#define MARVEL_LEVEL01_JOINT_FULL_ROOM_DRAW_H
#include "marvel_stage01_joint_room_scope.h"
#include "marvel_level01_noncharacter_draw.h"
/* Independently retained actual draw owner borrowing the complete source
 * room. Keep both alive while CBF retains its physical source Scene. */
typedef struct {
    MarvelStage01JointRoomScope *room;
    const MarvelStage01ClassLocalScope *scope;
    const MarvelLevel01FullVisibilityRecord *visibility;
    MarvelLevel01NonCharacterDraw noncharacters;
    size_t character_visits,camera_control_visits;
    bool enabled,prepared,failed;
} MarvelLevel01JointFullRoomDraw;
bool marvel_level01_joint_full_room_draw_enable(MarvelLevel01JointFullRoomDraw*,MarvelStage01JointRoomScope*,bool present_raw);
#endif
