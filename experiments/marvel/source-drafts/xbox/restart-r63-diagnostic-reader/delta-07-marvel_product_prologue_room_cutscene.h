#ifndef MARVEL_PRODUCT_PROLOGUE_ROOM_CUTSCENE_H
#define MARVEL_PRODUCT_PROLOGUE_ROOM_CUTSCENE_H
#include "marvel_product_prologue_layer.h"
#include "cutscene.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueRoomCutscene MarvelPrologueRoomCutscene;
typedef struct {
 MarvelCookedBytes path;
 bool block,lock,fade_music,hide_bodies,host_end,boss_intro,pause_ko,overlay,takeover;
} MarvelPrologueCutsceneFields;
typedef enum { PRCP_READ=1,PRCP_APPEND,PRCP_INIT,PRCP_RESET,PRCP_POSTRESET,PRCP_TICK,PRCP_MESSAGE,PRCP_RENDER,PRCP_UNINIT } MarvelPrologueCutsceneVisit;
typedef struct {
 void*ctx;
 bool(*owns)(void*,const MarvelPrologueRoomCutscene*,MarvelPrologueCutsceneVisit);
 bool(*read_base)(void*,MarvelPrologueRoomCutscene*,const MarvelCookedObjectPrefix*);
 bool(*base_ctor)(void*,MarvelPrologueRoomCutscene*);
 bool(*construct_fsm)(void*,MarvelPrologueRoomCutscene*,const void**);
 bool(*construct_fade)(void*,MarvelPrologueRoomCutscene*,float,uint32_t,const void**);
 bool(*construct_error_delegate)(void*,MarvelPrologueRoomCutscene*);
 bool(*load_cutscene)(void*,MarvelPrologueRoomCutscene*,MarvelCookedBytes,bool,bool,const void**);
 bool(*set_cutscene_player)(void*,MarvelPrologueRoomCutscene*,const void*);
 bool(*base_visit)(void*,MarvelPrologueRoomCutscene*,MarvelPrologueCutsceneVisit,float,SceneObject*,int,const void*);
 bool(*fsm_init)(void*,MarvelPrologueRoomCutscene*);
 bool(*add_state)(void*,MarvelPrologueRoomCutscene*,unsigned,const char*);
 bool(*cutscene_init)(void*,MarvelPrologueRoomCutscene*);
 bool(*cutscene_lock)(void*,MarvelPrologueRoomCutscene*,bool);
 bool(*cutscene_reset)(void*,MarvelPrologueRoomCutscene*);
 bool(*fade_reset)(void*,MarvelPrologueRoomCutscene*);
 bool(*editor)(void*,MarvelPrologueRoomCutscene*,bool*);
 bool(*active_scene)(void*,MarvelPrologueRoomCutscene*,Scene**);
 bool(*forced_position)(void*,MarvelPrologueRoomCutscene*,Vec3*);
 bool(*request_spawner_disabled)(void*,MarvelPrologueRoomCutscene*,Scene*);
 bool(*debug_disable_start)(void*,MarvelPrologueRoomCutscene*,bool*);
 bool(*set_active)(void*,MarvelPrologueRoomCutscene*,bool);
 bool(*authority)(void*,MarvelPrologueRoomCutscene*,bool*);
 bool(*start)(void*,MarvelPrologueRoomCutscene*);
 bool(*set_state)(void*,MarvelPrologueRoomCutscene*,unsigned);
 bool(*fsm_tick)(void*,MarvelPrologueRoomCutscene*,float);
 bool(*fade_tick)(void*,MarvelPrologueRoomCutscene*,float);
 bool(*render)(void*,MarvelPrologueRoomCutscene*);
 bool(*uninit)(void*,MarvelPrologueRoomCutscene*);
} MarvelPrologueRoomCutsceneOps;
struct MarvelPrologueRoomCutscene {
 CutscenePlayer native;
 LvlCutscenePlayer native_properties;
 const MarvelPrologueRoomCutsceneOps *ops;
 MarvelProductPrologueLayer *layer;
 const MarvelStage01TypedActor *typed;
 const void *data,*source_fsm,*source_fade,*source_cutscene;
 MarvelPrologueCutsceneFields authored;
 char *name;
 uint64_t member,incarnation;
 float client_timer;
 bool host_end,block,network_sync,ignore_scene_camera,forced_skip,constructed,appended,initialized,failed;
 unsigned reset_count;
};
bool marvel_prologue_room_cutscene_fields(const MarvelStage01TypedCatalog*,const MarvelStage01TypedActor*,MarvelPrologueCutsceneFields*);
bool marvel_prologue_room_cutscene_read(MarvelProductPrologueLayer*,const MarvelStage01TypedActor*,const void*,uint64_t,uint64_t,const MarvelPrologueRoomCutsceneOps*,MarvelPrologueLayerItem*);
/* Actual distinct placed source driver, not stock cutscenePlayerVT.
   Only public source Start/query/retire interop; original source lifecycle
   remains this wrapper's direct virtual dispatch. */
bool marvel_prologue_room_cutscene_install_driver(MarvelPrologueRoomCutscene*,const CutscenePlayerDriver*,void*);
bool marvel_prologue_room_cutscene_append(MarvelPrologueRoomCutscene*);
bool marvel_prologue_room_cutscene_init(MarvelPrologueRoomCutscene*);
bool marvel_prologue_room_cutscene_reset(MarvelPrologueRoomCutscene*);
bool marvel_prologue_room_cutscene_render(MarvelPrologueRoomCutscene*);
bool marvel_prologue_room_cutscene_uninit(MarvelPrologueRoomCutscene*);
#endif
#endif
