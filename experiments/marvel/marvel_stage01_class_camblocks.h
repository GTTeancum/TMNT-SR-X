#ifndef MARVEL_STAGE01_CLASS_CAMBLOCKS_H
#define MARVEL_STAGE01_CLASS_CAMBLOCKS_H
#include "marvel_stage01_class_local_scope.h"
#include "marvel_stage01_native_scene_roles.h"
typedef struct {
    void*ctx;
    bool (*read_engine_geometry)(void*,int*,int*);
    bool (*read_original_difficulty_inputs)(void*,size_t*,int*,bool*,int32_t*);
    bool (*read_original_authority)(void*,const SceneObject*,bool*);
    bool (*set_original_active)(void*,SceneObject*,bool);
    bool (*send_original_message)(void*,SceneObject*,SceneObject*,int32_t);
} MarvelStage01ClassCamBlockOps;
typedef struct {
    CamBlock body;MarvelStage01PlainRoleBase base;
    const MarvelStage01TypedActor*source;const LvlObject*row;
    size_t emitted;MarvelSceneIdentity member;uint64_t allocation_generation;
    MarvelProductExternalReceiver receiver;
    const MarvelStage01NativeSceneRole*waypoints;
    unsigned state_count;uint8_t current,previous;
    /* Source UpdatePathTriggerPos also runs before Waypoint.Init.
     * Actual source ratios then use its constructor Length==0. Retain
     * this distinct transient source state, not the final TLVL ratios. */
    float source_mid_ratio,source_path_ratio,source_path_min,source_path_max;
    Vec3 source_path_position;
    bool initial_path_before_waypoint_init;
    uint64_t reset_generation,post_reset_generation,reset_visits;
    bool changed,init_done,reset_done,post_reset_done;
} MarvelStage01ClassCamBlock;
typedef struct {
    MarvelStage01ClassAdmissionProof*proof;
    MarvelStage01RoomOwner*room;const LvlHeader*header;uint64_t*allocation_serial;
    MarvelStage01SourceRegistry*registry;MarvelStage01ProductCommonOwner*common;
    const MarvelStage01ClassCamBlockOps*ops;LevelGroups groups;
    MarvelStage01ClassCamBlock blocks[16];
    bool prepared,failed;size_t count;volatile uint32_t *progress;
} MarvelStage01ClassCamBlocks;
bool marvel_stage01_class_camblocks_prepare(MarvelStage01ClassCamBlocks*,MarvelStage01ClassLocalScope*,const MarvelStage01ClassCamBlockOps*);
bool marvel_stage01_class_camblocks_construct(void*,MarvelStage01ClassAdmissionProof*,size_t,const LvlObject*,SceneObject**);
bool marvel_stage01_class_camblocks_owns_shell(void*,const MarvelStage01ClassAdmissionProof*,const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const LvlObject*,const SceneObject*);
bool marvel_stage01_class_camblocks_owns_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_class_camblocks_init(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_class_camblocks_verify_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_class_camblocks_reset(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_class_camblocks_verify_reset(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
typedef struct {
    size_t waves,end_blocks,member_occurrences,unique_members,live_members,missing_members;
    size_t first_missing_source;
    bool complete;
} MarvelStage01ClassCamBlockClosure;
/* Before mutating a real source wave, prove every authored group member
 * reached by the original ResetWave and ToggleEndOfBlock is a known actual
 * physical source actor (not omitted scope). Reports incomplete safely. */
bool marvel_stage01_class_camblock_post_reset_closure(const MarvelStage01ClassCamBlocks*,const SceneObject*,MarvelStage01ClassCamBlockClosure*);
bool marvel_stage01_class_camblock_post_reset(MarvelStage01ClassCamBlocks*,SceneObject*);
/* Production uses the exact actual RoomOwner/paired native Level lease and
 * real source registry. No class diagnostic or selection can be substituted. */
bool marvel_stage01_product_camblocks_prepare(MarvelStage01ClassCamBlocks*,MarvelStage01RoomOwner*,
    MarvelStage01SourceRegistry*,MarvelStage01ProductCommonOwner*,const MarvelStage01ClassCamBlockOps*,uint64_t*);
bool marvel_stage01_product_camblocks_construct(void*,MarvelStage01RoomOwner*,
    const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const LvlObject*,SceneObject**);
bool marvel_stage01_product_camblocks_qualify(void*,const MarvelStage01RoomOwner*,
    const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const SceneObject*);
bool marvel_stage01_product_camblocks_init(MarvelStage01ClassCamBlocks*,SceneObject*);
bool marvel_stage01_product_camblocks_reset(MarvelStage01ClassCamBlocks*,SceneObject*);
bool marvel_stage01_product_camblocks_verify(const MarvelStage01ClassCamBlocks*,bool post_reset);
#endif
