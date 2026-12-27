#ifndef MARVEL_STAGE01_PRODUCT_ROOM_PHASE_OWNER_H
#define MARVEL_STAGE01_PRODUCT_ROOM_PHASE_OWNER_H
#include "marvel_stage01_product_common_owner.h"
#include "marvel_stage01_source_registry.h"
#include "marvel_stage01_original_room_lifecycle.h"
#include "marvel_stage01_repeat_reset_registry.h"
#include "marvel_stage01_product_scene_info.h"
/* Distinct genuine selected Story room source phase owner. The actual
 * original class proof diagnostic cannot be passed to this owner. */
typedef struct MarvelStage01ProductCollisionSession MarvelStage01ProductCollisionSession;
typedef struct MarvelStage01ProductRoomPhaseHooks {
    void *ctx;
    /* Original Scene2d._openScenes.Contains/Add under actual source
     * process list/lock, then current exact room membership. */
    bool (*open_original_scene)(void*,MarvelStage01RoomOwner*);
    bool (*owns_original_open_scene)(void*,const MarvelStage01RoomOwner*);
    /* Original ResetCache enumerates actual getGameObjectCache values
     * and calls each actual GameObjectCache.Reset. No assumed empty. */
    bool (*reset_original_object_cache)(void*,MarvelStage01RoomOwner*);
    bool (*read_level_start_cutscene_disabled)(void*,const MarvelStage01RoomOwner*,bool*);
    /* Exact source after second Active store: sustain sounds, joining
     * network, AlphaMaskTexture=null/Invert=false. No stock scene reset. */
    bool (*reset_source_active_fields)(void*,MarvelStage01RoomOwner*);
    /* Original DamageDisplay.Reset directly before CollisionManager.Reset. */
    bool (*reset_original_damage_display)(void*,MarvelStage01RoomOwner*);
    /* Source Init callvirt Context.Reset reached; qualify this call, do
       not separately invoke base Reset (whole source Reset follows). */
    bool (*owns_original_first_virtual_reset)(void*,const MarvelStage01RoomOwner*);
    bool (*verify_original_damage_display)(void*,const MarvelStage01RoomOwner*);
    /* All remaining real source phase operations are separately owned
     * (Context, HUD, collision, renderer, pool, actual PlayerManager,
     * source selected participants, SpawnPlayers, camera). For
     * INIT_CAMERAS_AND_SCENE_INFO execute only actual Init prefix
     * (_initialized=true + UpdateCameras). For RESET_SCENE_INFO_AND_GAME_INFO
     * execute only actual GameInfo.SceneReset tail; direct SceneInfo owner
     * performs the actual attached StageRoom virtual source operation. 
     * Never authorizes a source no-op merely from absent stock method. */
    bool (*visit_actual_remaining)(void*,MarvelStage01RoomOwner*,MarvelStage01RoomSourcePhase);
    bool (*verify_actual_remaining)(void*,const MarvelStage01RoomOwner*,MarvelStage01RoomSourcePhase);
    bool (*repeat_original_layer_base_reset)(void*,MarvelStage01RoomOwner*);
    bool (*verify_repeat_original_layer_base_reset)(void*,const MarvelStage01RoomOwner*);
} MarvelStage01ProductRoomPhaseHooks;
typedef struct MarvelStage01ProductRoomPhaseOwner {
    MarvelStage01RoomOwner *room;
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01SourceRegistry *registry;
    const MarvelStage01ProductRoomPhaseHooks *hooks;
    MarvelStage01ProductCollisionSession *collision;
    MarvelStage01ProductSceneInfoOwner *scene_info;
    MarvelStage01SelectionVisit selection;
    uint64_t room_generation,init_registry_generation,reset_registry_generation;
    size_t phase_count,first_phase_count,reset_visits;
    uint64_t prior_reset_registry_generation;
    MarvelStage01RepeatRegistry repeat_registry;
    MarvelStage01SourceRegistryRow*repeat_scratch;size_t repeat_capacity;
    const MarvelStage01RepeatRegistryOps*repeat_ops;
    void *repeat_ctx;
    bool(*owns_repeat)(void*,const MarvelStage01RoomOwner*,unsigned);
    bool damage_reset_current;
    bool request_spawner_enabled_check,prepared,failed;
} MarvelStage01ProductRoomPhaseOwner;
bool marvel_stage01_product_room_phase_prepare(MarvelStage01ProductRoomPhaseOwner*,
    MarvelStage01RoomOwner*,MarvelStage01ProductCommonOwner*,MarvelStage01SourceRegistry*,const MarvelStage01ProductRoomPhaseHooks*);
bool marvel_stage01_product_room_phase_begin_repeat(MarvelStage01ProductRoomPhaseOwner*,const MarvelStage01RepeatRegistryOps*,MarvelStage01SourceRegistryRow*,size_t,void*,bool(*)(void*,const MarvelStage01RoomOwner*,unsigned));
bool marvel_stage01_product_room_phase_owns_context(void*,const MarvelStage01RoomOwner*);
bool marvel_stage01_product_room_phase_visit(void*,MarvelStage01RoomOwner*,MarvelStage01RoomSourcePhase);
#endif
