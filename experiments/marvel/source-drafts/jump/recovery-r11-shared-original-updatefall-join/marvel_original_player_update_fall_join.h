#ifndef MARVEL_ORIGINAL_PLAYER_UPDATE_FALL_JOIN_H
#define MARVEL_ORIGINAL_PLAYER_UPDATE_FALL_JOIN_H
#include "marvel_original_player_update_fall_tail.h"
typedef enum {MO_FALL_RETURN_PREFIX,MO_FALL_RETURN_TAIL} MOUpdateFallReturn;
typedef struct {
 const MOOriginalUpdateFallTailOps *tail;
 bool (*claim_update_fall)(void*,MOJumpActor*,const MOUpdateFallOccurrence*,const char*,const char*,float);
 bool (*advance_tail)(void*,MOJumpActor*,const MOUpdateFallOccurrence*,float,bool);
 bool (*finish_return)(void*,MOJumpActor*,const MOUpdateFallOccurrence*,MOUpdateFallReturn);
} MOOriginalUpdateFallJoinOps;
bool marvel_original_player_update_fall(const MOOriginalUpdateFallJoinOps*,MOJumpActor*,const MOUpdateFallOccurrence*,const char*,const char*,float);
#endif
