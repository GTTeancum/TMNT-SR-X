#ifndef MARVEL_STAGE01_PRODUCT_REPEAT_BINDING_H
#define MARVEL_STAGE01_PRODUCT_REPEAT_BINDING_H
#include "marvel_stage01_product_stage_context.h"
#include "marvel_stage01_newspaper_product_owner.h"
#include "marvel_stage01_dumpster_scene_owner.h"
#include "marvel_stage01_source_hero_runtime.h"
#include "marvel_level01_product_overlay_owner.h"
/* Genuine actual production second Reset source adapter. No class proof
 * may bind this owner, and no unowned dynamic member is assumed absent. */
typedef struct MarvelStage01ProductRepeatDynamicOps {
    void*ctx;
    bool(*read_actual_saveable)(void*,const MarvelStage01RoomOwner*,const MarvelStage01SourceRegistryRow*,bool*);
    bool(*rebind_other)(void*,const MarvelStage01SourceRegistryRow*);
    bool(*unspawn_other)(void*,const MarvelStage01SourceRegistryRow*);
    bool(*uninit_other)(void*,const MarvelStage01SourceRegistryRow*);
    bool(*finish_removed)(void*,const MarvelStage01RoomOwner*);
    bool(*retire_actual_participant_member)(void*,MarvelStage01RoomOwner*,const MarvelSceneBinding*);
} MarvelStage01ProductRepeatDynamicOps;
typedef struct MarvelStage01ProductRepeatBinding {
    MarvelStage01ProductStageContextOwner*stage;
    MarvelStage01ProductRoomSession*session;
    MarvelLevel01ProductOverlayOwner*overlays;
    MarvelStage01NewspaperProductOwner*newspaper;
    MarvelStage01DumpsterSceneOwner*dumpsters;
    MarvelStage01DumpsterSceneOwner*cube_sparks;
    MarvelSourceHeroRuntime*heroes;
    const MarvelStage01ProductRepeatDynamicOps*other;
    MarvelStage01RepeatRegistryOps registry_ops;
    MarvelStage01ProductRoomRepeatSource source;
    bool prepared,failed;
} MarvelStage01ProductRepeatBinding;
bool marvel_stage01_product_repeat_binding_prepare(MarvelStage01ProductRepeatBinding*,MarvelStage01ProductStageContextOwner*,
 MarvelStage01ProductRoomSession*,MarvelLevel01ProductOverlayOwner*,MarvelStage01NewspaperProductOwner*,MarvelStage01DumpsterSceneOwner*,
 MarvelStage01DumpsterSceneOwner*,MarvelSourceHeroRuntime*,const MarvelStage01ProductRepeatDynamicOps*,MarvelStage01SourceRegistryRow*,size_t);
#endif
