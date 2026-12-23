#ifndef MARVEL_STAGE01_CLASS_ADMISSION_PROOF_H
#define MARVEL_STAGE01_CLASS_ADMISSION_PROOF_H
#include "marvel_stage01_live_actor_dispatch.h"
#include "marvel_stage01_product_level_format.h"
#include "marvel_native_attack_owner.h"
/* Deliberately separate class-only diagnostic owner. Genuine original
 * Scene/Stage/TLVL/AttackList/resources, no selected Story context
 * claimed. Cannot enter normal RoomOwner READY/PUBLISHED or active
 * placement/registry/scene frame APIs. */
typedef struct MarvelStage01ClassAdmissionProof {
    MarvelStage01RoomOwner room;
    MarvelStage01RoomPlan plan;
    MarvelStage01ActorJoin joins[412];
    MarvelStage01ActorReceipt receipts[412];
    MarvelSceneIdentitySlot slots[412];
    MarvelProductLevelView profile;
    const MarvelNativeAttackOwner *attacks;
    const Stage *stage;
    size_t stage_extent,constructed,initialized;
    uint64_t *generation_serial;
    bool prepared,failed;
} MarvelStage01ClassAdmissionProof;
bool marvel_stage01_class_proof_prepare(MarvelStage01ClassAdmissionProof *,
    const MarvelStage01TypedCatalog *,const MarvelStage01NativeContent *,
    const void *actual_level,size_t actual_level_bytes,const Stage *,size_t actual_stage_bytes,
    size_t independent_static_sheets,Scene *,const MarvelNativeAttackOwner *,
    uint64_t *generation_serial,uint64_t *native_incarnation_serial,uint64_t *member_id_serial);
bool marvel_stage01_class_proof_construct(MarvelStage01ClassAdmissionProof *,MarvelStage01LiveFactoryOwner *,
    size_t emitted,SceneObject **,MarvelSceneIdentity *);
/* Actual separately owned native Basic/camera/cinematic/static role
 * constructor already performed native SceneAdd. Exact typed source and
 * real class/material owner required before minting lifetime identity. */
bool marvel_stage01_class_proof_admit_existing(MarvelStage01ClassAdmissionProof *,size_t,const LvlObject *,SceneObject *,
    void *,bool(*owns_physical_source_class)(void *,const MarvelStage01ClassAdmissionProof *,
      const MarvelStage01ActorJoin *,const MarvelStage01TypedActor *,const LvlObject *,const SceneObject *),MarvelSceneIdentity *);
bool marvel_stage01_class_proof_init_existing(MarvelStage01ClassAdmissionProof *,size_t,void *,
    bool(*owns_local_source_init_context)(void *,const MarvelStage01ClassAdmissionProof *,const SceneObject *),
    bool(*complete_original_init)(void *,const MarvelStage01ClassAdmissionProof *,SceneObject *),
    bool(*verify_original_init)(void *,const MarvelStage01ClassAdmissionProof *,const SceneObject *));
/* Invoke only if actual source class Init services live in this diagnostic
 * context. No claim of original selected Stage context or real room Init. */
bool marvel_stage01_class_proof_init(MarvelStage01ClassAdmissionProof *,MarvelStage01LiveFactoryOwner *,size_t emitted,
    void *ctx,bool(*owns_local_source_init_context)(void *,const MarvelStage01ClassAdmissionProof *,const SceneObject *));
bool marvel_stage01_class_proof_revoke(MarvelStage01ClassAdmissionProof *);
#endif
