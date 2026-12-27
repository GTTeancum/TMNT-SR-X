#ifndef MARVEL_PRODUCT_PROLOGUE_TUTORIAL01_H
#define MARVEL_PRODUCT_PROLOGUE_TUTORIAL01_H
#include "marvel_product_prologue_room_cutscene.h"
#include "cooked_cutscene_actions_live.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueTutorial01 MarvelPrologueTutorial01;
typedef enum { MPT_CONSTRUCT=1,MPT_CONTENT_READ,MPT_SET_PLAYER,MPT_INIT,MPT_RESET,MPT_LEVEL_START_LOCK,MPT_STATE,MPT_START,MPT_LOCK15,MPT_ACTION_START,MPT_UNLOCK16,MPT_UNINIT,MPT_ACTION_UNINIT,MPT_RENDER,MPT_QUERY,MPT_CAMERA_GROUP_SET } MarvelTutorialVisit;
typedef struct MarvelTutorialFSM {unsigned previous,next;bool changed,constructed,initialized;size_t state_count;} MarvelTutorialFSM;
typedef struct {
 void *ctx;
 bool(*owns_visit)(void*,const MarvelPrologueTutorial01*,MarvelTutorialVisit);
 /* Actual ContentManager #20058 Load<Cutscene>(false,true) selected
    immutable decoded source and one distinct native source object. */
 bool(*owns_content)(void*,const MarvelPrologueTutorial01*,const void*,uint64_t,MarvelCookedBytes);
 bool(*read_actual_active)(void*,const MarvelPrologueTutorial01*,Scene**);
 bool(*owns_registered_actor)(void*,const MarvelPrologueTutorial01*,Scene*,const SceneObject*,uint64_t);
 bool(*read_authority)(void*,const MarvelPrologueTutorial01*,bool*);
 bool(*read_editor)(void*,const MarvelPrologueTutorial01*,bool*);
 bool(*read_audio_initialized)(void*,const MarvelPrologueTutorial01*,bool*);
 bool(*read_source_start_log)(void*,const MarvelPrologueTutorial01*);
 bool(*write_force_network_sync)(void*,MarvelPrologueTutorial01*,bool);
 /* Actual original ContextManager/MessageSystem scope, no stock sceneSend
    or local guessed receivers. 15 actual sender & Int extra, 16 null/null. */
 bool(*send_actual_message)(void*,const MarvelPrologueTutorial01*,unsigned,SceneObject*,bool,int32_t);
 /* Actual source AudioManager singleton accesses under synchronous
    exact Action.Start / Uninit scope; not audio receipt simulation. */
 bool(*owns_audio_action)(void*,const MarvelPrologueTutorial01*,const MarvelNYCutAction*,MarvelTutorialVisit);
 bool(*sound_is_looped)(void*,const MarvelPrologueTutorial01*,MarvelCookedBytes,bool*);
 bool(*sound_index)(void*,const MarvelPrologueTutorial01*,MarvelCookedBytes,int32_t*);
 bool(*sound_play)(void*,const MarvelPrologueTutorial01*,MarvelCookedBytes,int);
 bool(*sound_playing)(void*,const MarvelPrologueTutorial01*,MarvelCookedBytes,bool*);
 bool(*sound_stop)(void*,const MarvelPrologueTutorial01*,MarvelCookedBytes,bool);
 /* Actual base Render/FadeFX render/tail source providers remain root-owned. */
 bool(*base_render)(void*,MarvelPrologueTutorial01*);
 bool(*render_fade)(void*,MarvelPrologueTutorial01*,const MarvelNYCutFadeFX*,float,float);
 bool(*base_uninit)(void*,MarvelPrologueTutorial01*);
} MarvelPrologueTutorial01Ops;
struct MarvelPrologueTutorial01 {
 const MarvelPrologueTutorial01Ops *ops;
 MarvelProductPrologueLayer *layer;
 const MarvelStage01TypedActor *typed;
 MarvelPrologueRoomCutscene *actor;
 const void *content;uint64_t content_identity;
 MarvelNYCutProgram program;
 /* No source casts. This sole unused capacity-zero C slot is never
    published or traversed as a cast; strict reader requires nonnull array. */
 MarvelNYCutCast empty_cast_storage;
 MarvelNYCutChapter chapter;
 MarvelNYCutAction action;
 MarvelTutorialFSM fsm;
 MarvelNYCutFadeFX fade;
 Scene *lock_scene;
 SceneObject *lock_owner;
 const void *action_cutscene;
 MarvelTutorialVisit phase;
 uint64_t action_occurrence,message_occurrence;
 unsigned message_id;
 float fade_priority,render_offset[2];
 uint32_t background;
 bool prepared,read,linked,initialized,retired,failed,step_playing,force_paused;
 bool can_unlock,can_lock,fade_music,force_network_sync,action_live;
 bool wait_override_present,wait_override;
};
bool marvel_prologue_tutorial01_prepare(MarvelPrologueTutorial01*,MarvelProductPrologueLayer*,const MarvelStage01TypedActor*,const MarvelPrologueTutorial01Ops*);
bool marvel_prologue_tutorial01_construct_fsm(MarvelPrologueTutorial01*,MarvelPrologueRoomCutscene*,const void**);
bool marvel_prologue_tutorial01_construct_fade(MarvelPrologueTutorial01*,MarvelPrologueRoomCutscene*,float,uint32_t,const void**);
bool marvel_prologue_tutorial01_read(MarvelPrologueTutorial01*,MarvelPrologueRoomCutscene*,const void*,uint64_t,MarvelCookedBytes,const void**);
bool marvel_prologue_tutorial01_set_player(MarvelPrologueTutorial01*,MarvelPrologueRoomCutscene*,const void*);
bool marvel_prologue_tutorial01_bind_native_driver(MarvelPrologueTutorial01*);
bool marvel_prologue_tutorial01_fsm_init(MarvelPrologueTutorial01*);
bool marvel_prologue_tutorial01_add_state(MarvelPrologueTutorial01*,unsigned,const char*);
bool marvel_prologue_tutorial01_init(MarvelPrologueTutorial01*);
bool marvel_prologue_tutorial01_lock_flag(MarvelPrologueTutorial01*,bool);
bool marvel_prologue_tutorial01_reset(MarvelPrologueTutorial01*);
bool marvel_prologue_tutorial01_level_start_lock(MarvelPrologueTutorial01*,Scene*);
bool marvel_prologue_tutorial01_fade_reset(MarvelPrologueTutorial01*);
bool marvel_prologue_tutorial01_set_state(MarvelPrologueTutorial01*,unsigned);
bool marvel_prologue_tutorial01_start(MarvelPrologueTutorial01*);
bool marvel_prologue_tutorial01_tick(MarvelPrologueTutorial01*,float);
bool marvel_prologue_tutorial01_fade_tick(MarvelPrologueTutorial01*,float);
bool marvel_prologue_tutorial01_render(MarvelPrologueTutorial01*);
bool marvel_prologue_tutorial01_uninit(MarvelPrologueTutorial01*);
bool marvel_prologue_tutorial01_can_start_without_authority(MarvelPrologueTutorial01*,Scene*);
bool marvel_prologue_tutorial01_is_playing(const MarvelPrologueTutorial01*,bool*);
bool marvel_prologue_tutorial01_is_done(const MarvelPrologueTutorial01*,bool*);
bool marvel_prologue_tutorial01_owns_message(const MarvelPrologueTutorial01*,unsigned,SceneObject*,bool,int32_t,uint64_t);
bool marvel_prologue_tutorial01_owns_action(const MarvelPrologueTutorial01*,const MarvelNYCutAction*,MarvelTutorialVisit,uint64_t);
#endif
#endif
