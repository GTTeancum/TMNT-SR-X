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
    bool changed,init_done,reset_done,post_reset_done;
} MarvelStage01ClassCamBlock;
typedef struct {
    MarvelStage01ClassAdmissionProof*proof;
    MarvelStage01SourceRegistry*registry;MarvelStage01ProductCommonOwner*common;
    const MarvelStage01ClassCamBlockOps*ops;LevelGroups groups;
    MarvelStage01ClassCamBlock blocks[16];
    bool prepared,failed;size_t count;
} MarvelStage01ClassCamBlocks;
bool marvel_stage01_class_camblocks_prepare(MarvelStage01ClassCamBlocks*,MarvelStage01ClassLocalScope*,const MarvelStage01ClassCamBlockOps*);
bool marvel_stage01_class_camblocks_construct(void*,MarvelStage01ClassAdmissionProof*,size_t,const LvlObject*,SceneObject**);
bool marvel_stage01_class_camblocks_owns_shell(void*,const MarvelStage01ClassAdmissionProof*,const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const LvlObject*,const SceneObject*);
bool marvel_stage01_class_camblocks_owns_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_class_camblocks_init(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_class_camblocks_verify_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_class_camblocks_reset(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_class_camblocks_verify_reset(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_class_camblock_post_reset(MarvelStage01ClassCamBlocks*,SceneObject*);
#endif
