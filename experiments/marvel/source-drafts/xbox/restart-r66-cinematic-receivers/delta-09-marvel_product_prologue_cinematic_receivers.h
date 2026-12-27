#ifndef MARVEL_PRODUCT_PROLOGUE_CINEMATIC_RECEIVERS_H
#define MARVEL_PRODUCT_PROLOGUE_CINEMATIC_RECEIVERS_H
#include "marvel_original_product_message_system.h"
#include "marvel_product_prologue_tutorial01.h"
#include "marvel_product_prologue_camera_cinematic.h"
#include "marvel_prologue_scene_owner.h"
#include "marvel_product_prologue_stage_source.h"
#include "marvel_scene_identity.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueCinematicReceivers MarvelPrologueCinematicReceivers;
typedef struct {
 void*ctx;
 /* Actual accepted selected Prologue Stage, registered focus receiver,
    source bus visit and same native physical allocations. */
 bool(*owns_stage)(void*,const MarvelPrologueCinematicReceivers*);
 bool(*read_active_scene)(void*,const MarvelPrologueCinematicReceivers*,Scene**);
 bool(*owns_camera_link)(void*,const MarvelPrologueCinematicReceivers*,const MarvelOriginalGlobalAudioLink*,const MarvelProloguePhysicalCamera*);
 bool(*owns_player_link)(void*,const MarvelPrologueCinematicReceivers*,const MarvelOriginalGlobalAudioLink*,const MarvelStage01DetachedBody*);
 bool(*owns_camera_release_getter)(void*,const MarvelPrologueCinematicReceivers*,const MarvelProloguePhysicalCamera*,unsigned,MarvelPrologueCameraGetter);
 /* Original Player.ProcessMessage inherited Character receiver only,
    not a second Player.ProcessMessage or stock PlayerVT dispatch. */
 bool(*player_base_message)(void*,const MarvelPrologueCinematicReceivers*,MarvelStage01DetachedBody*,SceneObject*,const MarvelOriginalGlobalMessage*);
 bool(*player_authority)(void*,const MarvelPrologueCinematicReceivers*,MarvelStage01DetachedBody*,bool*);
 bool(*player_visible)(void*,const MarvelPrologueCinematicReceivers*,MarvelStage01DetachedBody*,bool*);
 bool(*player_dead)(void*,const MarvelPrologueCinematicReceivers*,MarvelStage01DetachedBody*,bool*);
 bool(*player_set_visible)(void*,const MarvelPrologueCinematicReceivers*,MarvelStage01DetachedBody*,bool);
 /* This is the process CLR type identity for ICutsceneController, not
    objectKind or a guessed list. Actual generic Scene query in owner. */
 bool(*read_cutscene_controller_type)(void*,const MarvelPrologueCinematicReceivers*,const void**);
 /* Actual ICutsceneController.GameObject virtual, then original source
    Active, IsPlaying and CanSendCutsceneLock in source list order. */
 bool(*controller_game_object)(void*,const MarvelPrologueCinematicReceivers*,const MarvelPrologueSceneObjectRef*,SceneObject**);
 bool(*controller_active)(void*,const MarvelPrologueCinematicReceivers*,const MarvelPrologueSceneObjectRef*,SceneObject*,bool*);
 bool(*controller_playing)(void*,const MarvelPrologueCinematicReceivers*,const MarvelPrologueSceneObjectRef*,bool*);
 bool(*controller_send_lock)(void*,const MarvelPrologueCinematicReceivers*,const MarvelPrologueSceneObjectRef*,bool*);
} MarvelPrologueCinematicReceiverOps;
struct MarvelPrologueCinematicReceivers {
 const MarvelPrologueCinematicReceiverOps*ops;
 MarvelOriginalProductMessageSystem*messages;
 const MarvelProductPrologueStageSource*stage;
 MarvelPrologueSceneOwner*scene_owner;
 const MarvelSceneIdentityOwner*identities;
 MarvelStage01NativeBodyOwner*bodies;
 const MarvelOriginalGlobalMessage*inflight;
 const MarvelOriginalGlobalAudioLink*listener;
 MarvelProloguePhysicalCamera*camera_releasing;
 uint64_t camera_deliveries,player_deliveries;
 bool prepared,failed;
};
bool marvel_prologue_cinematic_receivers_prepare(MarvelPrologueCinematicReceivers*,const MarvelPrologueCinematicReceiverOps*,MarvelOriginalProductMessageSystem*,const MarvelProductPrologueStageSource*,MarvelPrologueSceneOwner*,const MarvelSceneIdentityOwner*,MarvelStage01NativeBodyOwner*);
bool marvel_prologue_cinematic_camera_receive(MarvelPrologueCinematicReceivers*,MarvelProloguePhysicalCamera*,const MarvelOriginalGlobalAudioLink*,const MarvelOriginalGlobalMessage*);
bool marvel_prologue_cinematic_player_receive(MarvelPrologueCinematicReceivers*,const MarvelOriginalGlobalAudioLink*,const MarvelOriginalGlobalMessage*);
#endif
#endif
