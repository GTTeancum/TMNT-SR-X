#ifndef MARVEL_STAGE01_JOINT_EAGER_SCOPE_H
#define MARVEL_STAGE01_JOINT_EAGER_SCOPE_H
#include "marvel_level01_joint_hero_class_input.h"
#include "marvel_level01_visual_package.h"
#include "marvel_stage01_spawn_sequence_preflight.h"
#include "marvel_stage01_eager_batch_adapter.h"
#include "marvel_stage01_class_camblocks.h"
/* CBF121 + actual 56 source Enemy +16 actual CamBlock in same local
 * native Scene. No camera actor or controller lifecycle yet. */
typedef struct {
    const MarvelLevel01VisualPackage*visual;
    const MarvelStage01SpawnSequencePreflight*sequence;
    uint64_t*serial;
    MarvelStage01ClassLocalScope*scope;
    MarvelStage01EagerSession eager;
    MarvelStage01ClassCamBlocks blocks;
    MarvelStage01EnemyResetOps reset_ops;
    MarvelStage01ClassCamBlockOps block_ops;
    MarvelStage01ClassBatchExtra extra;
    MarvelLevel01JointHeroClassInput joint;
    bool mask[412];
    size_t expected_enemies,enemies_verified,blocks_verified,additional_classes,enemy_post_reset_visits;
    size_t enemy_type_count[5];
    /* Explicit source profile, not arbitrary subset fallback. */
    unsigned source_profile;
    bool request_enemy_post_reset,post_reset_done,prepared,finished,failed;
} MarvelStage01JointEagerScope;
bool marvel_stage01_joint_eager_scope_prepare(MarvelStage01JointEagerScope*,const MarvelLevel01VisualPackage*,const MarvelStage01SpawnSequencePreflight*,uint64_t*);
enum {MARVEL_EAGER_PROFILE_GROUNDED56=0,MARVEL_EAGER_PROFILE_PLAIN102=1,MARVEL_EAGER_PROFILE_ALL187=2};
bool marvel_stage01_joint_eager_expanded_scope_prepare(MarvelStage01JointEagerScope*,const MarvelLevel01VisualPackage*,const MarvelStage01SpawnSequencePreflight*,uint64_t*,unsigned);
#endif
