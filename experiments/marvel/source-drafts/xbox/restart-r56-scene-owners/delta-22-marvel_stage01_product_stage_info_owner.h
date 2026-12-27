#ifndef MARVEL_STAGE01_PRODUCT_STAGE_INFO_OWNER_H
#define MARVEL_STAGE01_PRODUCT_STAGE_INFO_OWNER_H
#include "marvel_stage01_product_stage_context.h"
#include "marvel_stage01_product_global_services.h"
/* Actual logical original StageRoom and Stage first Scene entry. This
 * source owner is distinct from native durable Scene identity and from
 * class diagnostic metadata. No synthetic SceneObject for SceneInfo. */
typedef enum MarvelStage01ProductSceneInfoVisit {
 MARVEL_SOURCE_SCENE_INFO_RESET,MARVEL_SOURCE_SCENE_INFO_INIT,
 MARVEL_SOURCE_SCENE_INFO_LOSE_FOCUS,MARVEL_SOURCE_SCENE_INFO_REGAIN_FOCUS
} MarvelStage01ProductSceneInfoVisit;
typedef struct MarvelStage01ProductEntrance {
 const MarvelStage01TypedActor *source;
 SceneObject *body;
 MarvelSceneIdentity member;
 MarvelCookedBytes name;
 size_t ordinal;
 uint64_t incarnation;
} MarvelStage01ProductEntrance;
typedef struct MarvelStage01ProductStageInfoOps {
 void*ctx;
 /* Exact current real Stage/Scene source virtual occurrence, not
    asserted from a diagnostic room or from metadata alone. */
 bool(*owns_actual_attach)(void*,const MarvelStage01ProductStageContextOwner*,const MarvelStage01RoomOwner*);
 bool(*owns_actual_scene_info_visit)(void*,const MarvelStage01RoomOwner*,MarvelStage01ProductSceneInfoVisit,unsigned);
 bool(*owns_actual_register_first)(void*,const MarvelStage01ProductStageContextOwner*,const MarvelStage01RoomOwner*);
 bool(*owns_actual_open_scene)(void*,const MarvelStage01RoomOwner*);
} MarvelStage01ProductStageInfoOps;
typedef struct MarvelStage01ProductStageInfoOwner {
 const MarvelStage01ProductStageInfoOps*source;
 MarvelStage01ProductStageContextOwner*stage;
 MarvelProductGlobalServices*globals;
 MarvelStage01RoomOwner*room;
 Scene*bound_scene;
 const MarvelStageDataObject*stage_data;
 MarvelStage01ProductEntrance *entries,default_entrance,last_entrance;
 size_t capacity,count,entrance_visits,last_ordinal;
 uint64_t room_info_id,room_generation;
 MarvelStage01Id stage_context,ticket,native_scene_id;
 MarvelCookedBytes scene_path;
 uint8_t source_scene_id; /* original Scene2d.SceneID byte, not durable native identity */
 unsigned resets,inits,lose_focus,regain_focus;
 bool prepared,attached,registered_first,failed;
} MarvelStage01ProductStageInfoOwner;
bool marvel_stage01_product_stage_info_prepare(MarvelStage01ProductStageInfoOwner*,MarvelStage01ProductStageContextOwner*,MarvelProductGlobalServices*,const MarvelStage01ProductStageInfoOps*);
bool marvel_stage01_product_stage_info_attach(MarvelStage01ProductStageInfoOwner*,MarvelStage01RoomOwner*);
bool marvel_stage01_product_stage_info_register_entrance(void*,MarvelStage01RoomOwner*,size_t,SceneObject*,MarvelSceneIdentity,MarvelCookedBytes,bool);
bool marvel_stage01_product_stage_info_verify_entrance(void*,const MarvelStage01RoomOwner*,size_t,const SceneObject*,MarvelSceneIdentity,MarvelCookedBytes,bool);
bool marvel_stage01_product_stage_info_visit(MarvelStage01ProductStageInfoOwner*,MarvelStage01RoomOwner*,MarvelStage01ProductSceneInfoVisit,unsigned);
bool marvel_stage01_product_stage_info_register_first(MarvelStage01ProductStageInfoOwner*,MarvelStage01RoomOwner*);
/* Source actual Scene2d.SceneInfo property already assigned before Scene.Init. */
bool marvel_stage01_product_stage_info_owns_attached(const MarvelStage01ProductStageInfoOwner*,const MarvelStage01RoomOwner*);
bool marvel_stage01_product_stage_info_owns_registered(const MarvelStage01ProductStageInfoOwner*,const MarvelStage01RoomOwner*);
bool marvel_stage01_product_stage_info_find_scene(const MarvelStage01ProductStageInfoOwner*,MarvelCookedBytes,Scene**);
/* Original StageRoom.Entrances.TryGetValue; actual empty/missing name
 * takes real DefaultEntrance only when caller requests original fallback. */
bool marvel_stage01_product_stage_info_entrance(const MarvelStage01ProductStageInfoOwner*,MarvelCookedBytes,bool fallback,bool*,MarvelStage01ProductEntrance*);
/* Source FindOpenScene(SceneInfo) identity comparison; actual source
   StageRoom already attached to same genuine registered open Scene. */
bool marvel_stage01_product_stage_info_resolve_open(void*,const MarvelStage01RoomOwner*,Scene**);
#endif
