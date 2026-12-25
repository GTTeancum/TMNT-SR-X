#ifndef MARVEL_STAGE01_PRODUCT_GROUP_INDEX_H
#define MARVEL_STAGE01_PRODUCT_GROUP_INDEX_H
#include "marvel_stage01_product_stage_context.h"
#include "marvel_stage01_class_camblocks.h"
#include "marvel_stage01_logical_overlay_registry.h"
/* Original Scene2d.RepopulateGroupInfo #13187 logical source indexes.
   Retained source layer wrappers include real logical overlays/textures,
   actual native authored bodies and appended runtime bodies. No native
   proxy body is created to represent logical source entries. */
typedef struct MarvelStage01ProductIndexedGroup {
    const MarvelStage01TypedGroup*source;
    const LvlGroup*native;
    size_t ordinal;
} MarvelStage01ProductIndexedGroup;
typedef struct MarvelStage01ProductGroupIndex {
    MarvelStage01ProductStageContextOwner*stage;
    MarvelStage01ClassCamBlocks*blocks;
    MarvelStage01LogicalOverlayRegistry*overlays;
    MarvelStage01ProductFocusRef*untagged;
    size_t untagged_capacity,untagged_count;
    MarvelStage01ProductIndexedGroup activation[185];
    size_t activation_count,source_members,layer_count;
    uint64_t registry_generation,room_generation;
    unsigned repopulates;
    bool prepared,failed;
} MarvelStage01ProductGroupIndex;
bool marvel_stage01_product_group_index_prepare(MarvelStage01ProductGroupIndex*,MarvelStage01ProductStageContextOwner*,
    MarvelStage01ClassCamBlocks*,MarvelStage01LogicalOverlayRegistry*,MarvelStage01ProductFocusRef*,size_t);
bool marvel_stage01_product_group_index_repopulate(void*,MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*,size_t,unsigned);
bool marvel_stage01_product_group_index_verify(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*,size_t,unsigned);
/* Same actual Group index across four source occurrences:
   first Scene.Reset, first Stage.Switch, second Scene.Reset, second Switch.
   Call at original RESET_GROUP_INFO_AND_HUD before genuine HUD.Reset. */
bool marvel_stage01_product_group_index_reset(MarvelStage01ProductGroupIndex*,MarvelStage01RoomOwner*);
bool marvel_stage01_product_group_index_verify_reset(MarvelStage01ProductGroupIndex*,MarvelStage01RoomOwner*);
/* Pre-current-Reset logical overlay identity only: no fake PostReset or
   source visibility/focus receipt before original Group repopulation. */
bool marvel_stage01_product_group_index_read_reset_overlays(void*,const MarvelStage01RoomOwner*,MarvelStage01ProductFocusRef[2]);
bool marvel_stage01_product_group_index_owns_reset_overlay(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*);
#endif
