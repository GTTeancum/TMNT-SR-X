#ifndef MARVEL_STAGE01_COMPLETE_CUTSCENE_QUERY_H
#define MARVEL_STAGE01_COMPLETE_CUTSCENE_QUERY_H
#include "marvel_stage01_room_owner.h"
#include "marvel_stage01_native_body_materializer.h"
/* Actual complete source Level01 type query. No absence from omitted rows. */
typedef struct MarvelStage01CompleteCutsceneQuery {
 const MarvelStage01RoomOwner *room;
 MarvelStage01NativeBodyOwner *bodies;
 void *ctx;
 bool (*owns_actual_active_scene)(void *,const MarvelStage01RoomOwner *);
 bool (*owns_actual_controller)(void *,const MarvelStage01RoomOwner *,size_t,const CutscenePlayer *);
} MarvelStage01CompleteCutsceneQuery;
bool marvel_stage01_complete_cutscene_query(void *,MarvelStage01DetachedBody *);
bool marvel_stage01_complete_cutscene_query_members(const MarvelStage01CompleteCutsceneQuery *);
#endif
