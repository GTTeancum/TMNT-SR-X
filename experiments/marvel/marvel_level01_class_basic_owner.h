#ifndef MARVEL_LEVEL01_CLASS_BASIC_OWNER_H
#define MARVEL_LEVEL01_CLASS_BASIC_OWNER_H
#include "marvel_level01_visual_package.h"
#include "marvel_level01_basic_spawn_receiver.h"
#include "marvel_stage01_class_admission_proof.h"
#include "marvel_stage01_source_registry.h"
#include "marvel_stage01_product_common_owner.h"
/* Explicit actual scoped CLASS_PROOF only. Source scene owner still owns
 * Loading/Active, native source registry/identity, RNG, real resource leases
 * and all non-Basic classes. Never enables normal product publication. */
struct MarvelStage01ClassLocalScope;
typedef struct MarvelLevel01ClassBasicOwner MarvelLevel01ClassBasicOwner;
typedef struct {
    MarvelLevel01ClassBasicOwner*owner;
    BasicAnim body;
    const AnimSet *native_set;
    AnimSet *body_view,*blob_view;
    const MarvelStage01BasicReceipt*receipt;
    const LvlObject*row;
    MarvelLevel01BasicMessageOwner messages;
    uint32_t event_stage,reset_stage; /* diagnostic actual reached boundaries only */
    uint64_t reset_registry_generation;size_t reset_visits;
    bool constructed,init,reset,post_tick,reset_inflight;
} MarvelLevel01ClassBasicEntry;
typedef struct {
    void *ctx;
    bool (*actual_views)(void*,const MarvelLevel01VisualPackage*,const MarvelStage01BasicReceipt*,const AnimSet**native_set,AnimSet**body_view,AnimSet**blob_view);
    bool (*owns_actual_views)(void*,const MarvelLevel01VisualPackage*,const MarvelStage01BasicReceipt*,const AnimSet*,const AnimSet*,const AnimSet*);
    bool (*owns_actual_source_rng)(void*,const Scene*);
    bool (*qualify_actual_sound)(void*,const BasicAnim*,const AnimSet*,const char*);
    bool (*qualify_other_custom)(void*,const BasicAnim*,const AnimSet*,const MarvelTypedAnimationValue*);
    bool (*deliver_other_custom)(void*,BasicAnim*,const AnimSet*,const MarvelTypedAnimationValue*);
    bool (*owns_source_shadow_posttick)(void*,const Scene*,const BasicAnim*);
} MarvelLevel01ClassBasicOps;
struct MarvelLevel01ClassBasicOwner {
    MarvelStage01ClassAdmissionProof*proof;
    const MarvelLevel01VisualPackage*package;
    MarvelStage01SourceRegistry*registry;
    MarvelStage01ProductCommonOwner*common;
    MarvelLevel01OriginalDrawOwner*draw;
    const MarvelLevel01ClassBasicOps*ops;
    const MarvelLevel01BasicSpawnOps*spawn;
    MarvelLevel01ClassBasicEntry entries[60];
    size_t constructed,inits,resets,repeat_resets;
    uint64_t repeat_registry_generation;
    const struct MarvelStage01ClassLocalScope *repeat_scope;
    void *repeat_ctx;
    bool (*owns_actual_repeat)(void*,const struct MarvelStage01ClassLocalScope*,uint64_t);
    bool prepared,failed;
};
bool marvel_level01_class_basic_prepare(MarvelLevel01ClassBasicOwner*,MarvelStage01ClassAdmissionProof*,const MarvelLevel01VisualPackage*,
    MarvelStage01SourceRegistry*,MarvelStage01ProductCommonOwner*,MarvelLevel01OriginalDrawOwner*,const MarvelLevel01ClassBasicOps*);
/* Actual dynamic source pool prepares after class source registry, before
 *Reset. This only binds exact genuine pool receiver; no detached dummy. */
bool marvel_level01_class_basic_bind_spawn(MarvelLevel01ClassBasicOwner*,const MarvelLevel01BasicSpawnOps*);
bool marvel_level01_class_basic_construct(void*,MarvelStage01ClassAdmissionProof*,size_t,const LvlObject*,SceneObject**);
bool marvel_level01_class_basic_owns_shell(void*,const MarvelStage01ClassAdmissionProof*,const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const LvlObject*,const SceneObject*);
bool marvel_level01_class_basic_owns_init_context(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_level01_class_basic_init(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_level01_class_basic_verify_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_level01_class_basic_begin_repeat(MarvelLevel01ClassBasicOwner*,const struct MarvelStage01ClassLocalScope*,void*,bool(*)(void*,const struct MarvelStage01ClassLocalScope*,uint64_t));
bool marvel_level01_class_basic_finish_repeat(MarvelLevel01ClassBasicOwner*);
bool marvel_level01_class_basic_reset(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_level01_class_basic_verify_reset(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_level01_class_basic_owns_visibility(MarvelLevel01ClassBasicOwner*,const BasicAnim*);
bool marvel_level01_class_basic_shadow_posttick(MarvelLevel01ClassBasicOwner*,const BasicAnim*);
bool marvel_level01_class_basic_owns_draw(void*,const Scene*,const BasicAnim*,const MarvelStage01BasicReceipt*);
#endif
