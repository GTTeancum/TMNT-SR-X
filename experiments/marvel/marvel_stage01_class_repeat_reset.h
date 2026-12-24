#ifndef MARVEL_STAGE01_CLASS_REPEAT_RESET_H
#define MARVEL_STAGE01_CLASS_REPEAT_RESET_H
#include "marvel_stage01_full_post_reset.h"
#include "marvel_stage01_repeat_reset_registry.h"
#include "marvel_stage01_native_class_batch.h"
#include "marvel_stage01_newspaper_product_owner.h"
/* Retains real same class-local source native Scene after first complete
 * Init/Reset/PostReset; no selected Story. Repeats source Scene reset layer
 * order and actual class virtuals only, not unowned outer Scene leaves.
 * Source provider must own actual Scene active/reset prefix, logical overlay
 * source identities, Basic/Texture reset and exact current visibility. */
typedef enum {
    MARVEL_REPEAT_ENTERED=1,MARVEL_REPEAT_REGISTRY,MARVEL_REPEAT_TRANSIENTS,
    MARVEL_REPEAT_REVERSE_RESET,MARVEL_REPEAT_REVERSE_POSTRESET,MARVEL_REPEAT_VISIBILITY,
    MARVEL_REPEAT_COLLISION,MARVEL_REPEAT_COMPLETE
} MarvelStage01ClassRepeatPhase;
typedef struct MarvelStage01ClassRepeatOps {
    void*ctx;
    bool(*owns_first_complete)(void*,const MarvelStage01ClassLocalScope*);
    bool(*source_reset_prefix)(void*,MarvelStage01ClassLocalScope*);
    bool(*clear_overlay_registry)(void*,const MarvelStage01SourceRegistry*,uint64_t);
    bool(*set_overlay_scene)(void*,const MarvelStage01SourceRegistry*,size_t,uint64_t);
    bool(*set_same_authored_scene)(void*,MarvelStage01SourceRegistry*,const MarvelStage01SourceRegistryRow*);
    bool(*owns_current_registry_set)(void*,const MarvelStage01SourceRegistry*,const MarvelStage01SourceRegistryRow*);
    bool(*begin_actual_repeated_class_owners)(void*,MarvelStage01ClassLocalScope*,uint64_t);
    bool(*texture_reset)(void*,MarvelStage01ClassLocalScope*,size_t);
    bool(*overlay_reset)(void*,MarvelStage01ClassLocalScope*,size_t source_order);
    bool(*finish_actual_repeated_class_owners)(void*,MarvelStage01ClassLocalScope*,uint64_t);
    bool(*record_inherited_postreset)(void*,MarvelStage01ClassLocalScope*,size_t,const SceneObject*);
    bool(*overlay_postreset)(void*,MarvelStage01ClassLocalScope*,size_t source_order);
    bool(*run_actual_visibility)(void*,MarvelStage01ClassLocalScope*,size_t*visits);
    bool(*run_actual_collision_reset)(void*,MarvelStage01ClassLocalScope*,uint64_t*visits);
} MarvelStage01ClassRepeatOps;
typedef struct MarvelStage01ClassRepeatReset {
    MarvelStage01ClassLocalScope*scope;
    MarvelStage01NativeClassBatch*batch;
    MarvelStage01JointRoomScope*joint;
    MarvelStage01FullPostResetOwner*post;
    MarvelStage01NewspaperProductOwner*newspaper;
    const MarvelStage01ClassRepeatOps*ops;
    MarvelStage01RepeatRegistry registry;
    MarvelStage01RepeatRegistryOps registry_ops;
    MarvelStage01SourceRegistryRow *registry_scratch;size_t scratch_capacity;
    uint64_t old_generation,generation;
    size_t plain_and_class_resets,texture_resets,overlay_resets,transient_unspawns,visibility_visits,current_ordinal;
    uint64_t collision_reset_visits;
    MarvelStage01ClassRepeatPhase phase;
    bool prepared,complete,failed;
    volatile uint32_t *progress;
} MarvelStage01ClassRepeatReset;
bool marvel_stage01_class_repeat_run(MarvelStage01ClassRepeatReset*,MarvelStage01ClassLocalScope*,MarvelStage01NativeClassBatch*,
    MarvelStage01JointRoomScope*,MarvelStage01FullPostResetOwner*,MarvelStage01NewspaperProductOwner*,
    const MarvelStage01ClassRepeatOps*,MarvelStage01SourceRegistryRow*,size_t);
/* Strict callback for actual Max/High/Wave second class Reset owner. */
bool marvel_stage01_class_repeat_owns_reset(void*,const MarvelStage01ClassLocalScope*,uint64_t);
#endif
