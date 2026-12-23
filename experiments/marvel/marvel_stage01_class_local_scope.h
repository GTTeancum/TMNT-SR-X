#ifndef MARVEL_STAGE01_CLASS_LOCAL_SCOPE_H
#define MARVEL_STAGE01_CLASS_LOCAL_SCOPE_H
#include "marvel_stage01_source_registry.h"
#include "marvel_stage01_product_common_owner.h"
/* Authenticated native local Scene2d.Active during exact scoped diagnostic
 * class Init/Reset only. Not original Story selection, no published
 * product room or playable stage. */
typedef struct MarvelStage01ClassLocalScope {
    MarvelStage01ClassAdmissionProof *proof;
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01SourceRegistry registry;
    StageCamera *camera;
    const MarvelStage01TypedActor *camera_source;
    uint64_t token;
    size_t expected_class_count;
    bool old_loading,entered_loading,init_active,reset_active,prepared,failed;
} MarvelStage01ClassLocalScope;
bool marvel_stage01_class_local_scope_prepare(MarvelStage01ClassLocalScope*,MarvelStage01ClassAdmissionProof*,
    MarvelStage01ProductCommonOwner*,MarvelStage01SourceRegistryRow*,size_t,size_t expected_class_count,uint64_t*,
    void*,bool(*owns_texture)(void*,const MarvelStage01RoomOwner*,size_t,const MarvelStage01TypedActor*));
/* Exact class-local draw bridge verification of actual native row and
 * original source occurrence, never production publication. */
bool marvel_stage01_class_local_scope_verify_actor_join(void*,const Scene*,size_t,const LvlObject*,const SceneObject*);
bool marvel_stage01_class_local_scope_begin_init(void*,MarvelStage01ClassAdmissionProof*);
bool marvel_stage01_class_local_scope_begin_reset(void*,MarvelStage01ClassAdmissionProof*);
/* Current source camera is actual native StageCamera state originating from
 * the accepted authored camera row and verified Stage path, prior to that
 * camera's source Reset. Source actor ordinal15, Newspaper332 Reset first.
 * Only the pre-reset ForceReset=true visibility branch is supported here. */
bool marvel_stage01_class_local_scope_visible_rect(void*,const Scene*,Rect,bool*);
bool marvel_stage01_class_local_scope_verify_dynamic(void*,const MarvelStage01ClassAdmissionProof*,size_t*);
bool marvel_stage01_class_local_scope_restore_loading(MarvelStage01ClassLocalScope*);
#endif
