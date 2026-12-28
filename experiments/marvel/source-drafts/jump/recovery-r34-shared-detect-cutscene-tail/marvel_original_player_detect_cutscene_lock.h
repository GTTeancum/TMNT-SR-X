#ifndef MARVEL_ORIGINAL_PLAYER_DETECT_CUTSCENE_LOCK_H
#define MARVEL_ORIGINAL_PLAYER_DETECT_CUTSCENE_LOCK_H
#include "marvel_original_player_start_state.h"
#include "marvel_original_scene_type_cache.h"
typedef struct MOPlayerDetectCutsceneOccurrence MOPlayerDetectCutsceneOccurrence;
typedef struct MOPlayerCutsceneEnumerator MOPlayerCutsceneEnumerator;
typedef struct {
 void *ctx;
 const MarvelOriginalSceneTypeCacheOps *cache;
 bool (*owns_detect)(void*,MOJumpActor*,const MOPlayerDetectCutsceneOccurrence*);
 bool (*active_scene)(void*,MarvelOriginalRepresentativeRef*);
 bool (*claim_type_cache)(void*,MOJumpActor*,const MOPlayerDetectCutsceneOccurrence*,MarvelOriginalRepresentativeRef,unsigned,MarvelOriginalSceneCacheRef*,MarvelOriginalRepresentativeRef*);
 bool (*get_enumerator)(void*,MarvelOriginalRepresentativeRef,MOPlayerCutsceneEnumerator**);
 bool (*move_next)(void*,MOPlayerCutsceneEnumerator*,bool*);
 bool (*get_current)(void*,MOPlayerCutsceneEnumerator*,MarvelOriginalRepresentativeRef*);
 bool (*cast_cutscene_controller)(void*,MarvelOriginalRepresentativeRef,MOJumpCutscene**);
 bool (*get_game_object)(void*,MOJumpCutscene*,MarvelOriginalRepresentativeRef*);
 bool (*game_object_active)(void*,MarvelOriginalRepresentativeRef,bool*);
 bool (*is_playing)(void*,MOJumpCutscene*,bool*);
 bool (*can_send_cutscene_lock)(void*,MOJumpCutscene*,bool*);
 bool (*write_current_cutscene)(void*,MOJumpActor*,MOJumpCutscene*);
 bool (*dispose)(void*,MOPlayerCutsceneEnumerator*);
} MOOriginalPlayerDetectCutsceneOps;
bool marvel_original_player_detect_cutscene_lock(const MOOriginalPlayerDetectCutsceneOps*,MOJumpActor*,const MOPlayerDetectCutsceneOccurrence*);
#endif
