#ifndef MARVEL_PRODUCT_SCENE_OPEN_OWNER_H
#define MARVEL_PRODUCT_SCENE_OPEN_OWNER_H
#include "marvel_product_process_ctor.h"
#include "marvel_stage01_product_room_phase_owner.h"
#include "marvel_stage01_product_stage_info_owner.h"
#include "marvel_scene_open_list_order.h"
/* Original Scene2d process static _openScenes/Monitor/Active/ForcedSpawnPos.
 * The existing native common owner is the sole source Active backing.
 * A list element retains source object identity AND actual native lifetime.
 * No new scene constructor, Stage, Path, PlayerInfo or selection here. */
typedef struct MarvelProductSceneOpenRef {
 MarvelSceneOpenKey key;
 Scene *scene;
 uint64_t native_lifetime;
} MarvelProductSceneOpenRef;
typedef enum MarvelProductSceneOpenVisit {
 MARVEL_SCENE_OPEN_CCTOR_LIST=1,MARVEL_SCENE_OPEN_CCTOR_FORCED,
 MARVEL_SCENE_OPEN_CTOR,MARVEL_SCENE_OPEN_INIT,MARVEL_SCENE_OPEN_UNINIT,
 MARVEL_SCENE_OPEN_FIND,MARVEL_SCENE_OPEN_CLEAR,
 MARVEL_SCENE_OPEN_FORCED_READ,MARVEL_SCENE_OPEN_FORCED_WRITE
} MarvelProductSceneOpenVisit;
typedef enum MarvelProductSceneActiveOccurrence {
 MARVEL_SCENE_ACTIVE_CTOR_STORE=1,MARVEL_SCENE_ACTIVE_CLEAR_BACKUP,
 MARVEL_SCENE_ACTIVE_CLEAR_ITEM_STORE,MARVEL_SCENE_ACTIVE_CLEAR_RESTORE,
 MARVEL_SCENE_ACTIVE_CLEAR_TEST,MARVEL_SCENE_ACTIVE_CLEAR_GET,
 MARVEL_SCENE_ACTIVE_CLEAR_NULL
} MarvelProductSceneActiveOccurrence;
typedef struct MarvelProductSceneOpenOwner MarvelProductSceneOpenOwner;
typedef struct MarvelProductSceneOpenOps {
 void *ctx;
 bool (*owns_actual_process)(void*,const MarvelProductProcessCtor*);
 /* Exact original reached .cctor or source member visit; not called
    merely because a native room pointer happens to exist. */
 bool (*owns_actual_visit)(void*,const MarvelProductSceneOpenOwner*,MarvelProductSceneOpenVisit,const MarvelProductSceneOpenRef*);
 bool (*allocate_actual_list_identity)(void*,uint64_t*);
 bool (*owns_actual_scene)(void*,const MarvelProductSceneOpenRef*);
 bool (*read_actual_loading_base_scenes)(void*,bool*);
 bool (*read_actual_serializing)(void*,bool*);
 /* Actual SAME existing Scene2d.Active static backing; never an
    additional Active field. Clear uses original volatile read/stores. */
 bool (*read_actual_active)(void*,const MarvelProductSceneOpenOwner*,MarvelProductSceneActiveOccurrence,MarvelProductSceneOpenRef*);
 bool (*store_actual_active)(void*,const MarvelProductSceneOpenOwner*,MarvelProductSceneActiveOccurrence,const MarvelProductSceneOpenRef*);
 /* Exact actual source SceneInfo property, not a stage name/path.
    Original FindOpenScene itself does not acquire Monitor. Source
    visit authority must guarantee serialized access to the real list. */
 bool (*owns_actual_find)(void*,const MarvelProductSceneOpenOwner*,const void *actual_scene_info);
 bool (*read_actual_scene_info)(void*,const MarvelProductSceneOpenRef*,const void**);
 /* Actual source virtual Scene.Uninit including the reentrant original
    list tail (owner_uninit). Caller must not skip duplicate source visit. */
 bool (*visit_actual_uninit)(void*,const MarvelProductSceneOpenRef*);
} MarvelProductSceneOpenOps;
typedef struct MarvelProductSceneOpenOwner {
 const MarvelProductSceneOpenOps *ops;
 MarvelProductProcessCtor *process;
 MarvelStage01ProductCommonOwner *common;
 SDL_mutex *monitor;
 MarvelProductSceneOpenRef *rows,*constructed;
 size_t count,capacity,constructed_count,constructed_capacity;
 uint64_t list_identity,generation;
 Vec3 forced_spawn_position;
 unsigned ctor_visits,init_visits,uninit_visits,clear_visits,find_visits,active_writes;
 MarvelProductSceneOpenRef active_store_ref;
 MarvelProductSceneActiveOccurrence active_store_occurrence;
 SDL_threadID active_store_thread;
 bool prepared,list_ready,forced_ready,clearing,active_store_live,failed;
} MarvelProductSceneOpenOwner;
/* Source storage registration only. List and ForcedSpawnPos initialize
   separately at their actual original .cctor IL occurrences. */
bool marvel_product_scene_open_prepare(MarvelProductSceneOpenOwner*,MarvelProductProcessCtor*,MarvelStage01ProductCommonOwner*,const MarvelProductSceneOpenOps*);
bool marvel_product_scene_open_cctor_list(MarvelProductSceneOpenOwner*);
bool marvel_product_scene_open_cctor_forced(MarvelProductSceneOpenOwner*);
bool marvel_product_scene_open_ctor(MarvelProductSceneOpenOwner*,const MarvelProductSceneOpenRef*);
/* Direct same physical selected-room source Active store while the real
   constructor's old source List Monitor and exact callback are reached.
   Root ops.store_actual_active delegates the CTOR_STORE case here. */
bool marvel_product_scene_open_store_constructor_active(MarvelProductSceneOpenOwner*,MarvelStage01RoomOwner*,const MarvelProductSceneOpenRef*);
/* Init Contains/Add only; existing original common-phase Active store
   immediately follows this separate operation. */
bool marvel_product_scene_open_init_list(MarvelProductSceneOpenOwner*,const MarvelProductSceneOpenRef*);
bool marvel_product_scene_open_uninit(MarvelProductSceneOpenOwner*,const MarvelProductSceneOpenRef*);
bool marvel_product_scene_open_clear(MarvelProductSceneOpenOwner*);
bool marvel_product_scene_open_find(MarvelProductSceneOpenOwner*,const void *actual_scene_info,MarvelProductSceneOpenRef*);
bool marvel_product_scene_open_contains(const MarvelProductSceneOpenOwner*,const MarvelProductSceneOpenRef*);
bool marvel_product_scene_open_can_retire(const MarvelProductSceneOpenOwner*,const MarvelProductSceneOpenRef*);
bool marvel_product_scene_open_read_forced(MarvelProductSceneOpenOwner*,Vec3*);
bool marvel_product_scene_open_write_forced(MarvelProductSceneOpenOwner*,Vec3);
/* Actual selected StageRoom direct hooks. No dynamic constructor, path
   matching, source Actives or SceneInfo replacement. */
typedef struct MarvelProductStageOpenSceneBinding {
 MarvelProductSceneOpenOwner *source;
 MarvelStage01ProductRoomPhaseOwner *phase;
 MarvelStage01ProductStageInfoOwner *info;
 MarvelProductSceneOpenRef ref;
 uint64_t room_generation,native_scene_id;
 bool prepared,constructor_opened,opened;
} MarvelProductStageOpenSceneBinding;
bool marvel_product_stage_open_scene_bind(MarvelProductStageOpenSceneBinding*,MarvelProductSceneOpenOwner*,MarvelStage01ProductRoomPhaseOwner*,MarvelStage01ProductStageInfoOwner*,const MarvelProductSceneOpenRef*);
bool marvel_product_stage_open_scene_init(void*,MarvelStage01RoomOwner*);
bool marvel_product_stage_open_scene_owns(void*,const MarvelStage01RoomOwner*);
bool marvel_product_stage_open_scene_resolve(void*,const MarvelStage01RoomOwner*,Scene**);
#endif
