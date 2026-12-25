#ifndef MARVEL_STAGE01_JOINT_FULL_REPEAT_H
#define MARVEL_STAGE01_JOINT_FULL_REPEAT_H
#include "marvel_stage01_class_repeat_reset.h"
#include "marvel_stage01_class_collision_session.h"
#include "marvel_level01_full_visibility.h"
/* This composite owns the exact second local original class Reset.
 * Wave owns the genuine retained Basic/Texture/ColorOverlay virtual leaves.
 * No outer Stage/Story roster or production selection is inferred. */
typedef struct MarvelStage01JointRepeatVisualOps {
    void*ctx;
    bool(*owns_first_visuals)(void*,const MarvelStage01ClassLocalScope*,const MarvelLevel01FullVisibilityRecord*);
    bool(*clear_overlay_registry)(void*,const MarvelStage01SourceRegistry*,uint64_t);
    bool(*set_overlay_scene)(void*,const MarvelStage01SourceRegistry*,size_t,uint64_t);
    bool(*begin_visual_repeat)(void*,MarvelStage01ClassLocalScope*,MarvelStage01ClassRepeatReset*);
    bool(*texture_reset)(void*,MarvelStage01ClassLocalScope*,size_t);
    bool(*overlay_reset)(void*,MarvelStage01ClassLocalScope*,size_t);
    bool(*finish_visual_repeat)(void*,MarvelStage01ClassLocalScope*);
    bool(*record_inherited_postreset)(void*,MarvelStage01ClassLocalScope*,size_t,const SceneObject*);
    bool(*overlay_postreset)(void*,MarvelStage01ClassLocalScope*,size_t);
    bool(*run_visibility)(void*,MarvelStage01ClassLocalScope*,size_t*);
} MarvelStage01JointRepeatVisualOps;
typedef struct MarvelStage01JointFullRepeat {
    MarvelStage01ClassRepeatReset actual;
    MarvelStage01ClassRepeatOps ops;
    MarvelStage01JointRoomScope*joint;
    MarvelStage01ClassCollisionSession*collision;
    const MarvelLevel01FullVisibilityRecord*first_visibility;
    MarvelLevel01FullVisibilityRecord first_visibility_receipt;
    const MarvelStage01JointRepeatVisualOps*visual;
    MarvelStage01ClassCinematicCompleteReceipt first_casts,second_casts;
    const MarvelParticleFXNative *persistent_bodies[10];
    uint64_t persistent_allocations[10];
    size_t first_particle_uninits,first_particle_recreates,first_particle_resets;
    size_t repeated_particle_uninits,repeated_particle_recreates,repeated_particle_resets;
    size_t repeated_dynamic_members,repeated_dynamic_links;
    bool prepared,actual_owners_begun,actual_owners_finished,completed,failed;
} MarvelStage01JointFullRepeat;
bool marvel_stage01_joint_full_repeat_run(MarvelStage01JointFullRepeat*,MarvelStage01ClassLocalScope*,
 MarvelStage01NativeClassBatch*,MarvelStage01JointRoomScope*,MarvelStage01FullPostResetOwner*,MarvelStage01NewspaperProductOwner*,
 MarvelStage01ClassCollisionSession*,const MarvelLevel01FullVisibilityRecord*,const MarvelStage01JointRepeatVisualOps*,
 MarvelStage01SourceRegistryRow*,size_t);
#endif
