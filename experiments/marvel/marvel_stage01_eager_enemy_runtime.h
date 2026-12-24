#ifndef MARVEL_STAGE01_EAGER_ENEMY_RUNTIME_H
#define MARVEL_STAGE01_EAGER_ENEMY_RUNTIME_H
#include "marvel_stage01_enemy_eager_reach.h"
#include "marvel_stage01_source_class_owner.h"
/* Actual separate mutable instance per original eager/instanced Enemy.
 * Source immutable catalog/AnimSet/AttackList remain shared. This covers
 * reached independent EnemyMovementComponent and local attack Setup only,
 * not the rest of Enemy/Boss-specific state execution. */
typedef struct {
    MarvelStage01LiveCharacter *actor;
    Enemy *owner;
    const char *name;
    Vec3 seek_destination,last_movement_direction;
    float seek_angle_timer,override_x,override_y;
    bool seek_destination_has,last_movement_direction_has,override_x_has,override_y_has,
         has_reached_close_position,seeking_close_position,seeking_close_attack_position,
         constructed,initialized,reset,postreset;
} MarvelStage01NativeEnemyMovement;
typedef struct {
    MarvelStage01LiveCharacter *actor;
    uint64_t allocation_generation;
    MarvelStage01NativeEnemyMovement movement;
    MarvelStage01EnemyLocalAttacks attacks;
    const char *main_states[36],*spawn_states[6],*boss_death_states[4];
    unsigned main_count,spawn_count,boss_death_count;
    uint8_t spawn_current,spawn_previous,spawn_next,boss_death_current,boss_death_previous;
    bool boss_death_initialized,boss_death_changed,spawn_changed,spawn_initialized,found_grudge,found_post_grudge,found_block_counter;
} MarvelStage01EagerEnemyEntry;
typedef struct {
    MarvelStage01CommonRuntime *common;
    const MarvelNativeAttackOwner *global;
    MarvelStage01EnemyReachOwner reach;
    MarvelStage01EnemyAttackOps attack_ops;
    MarvelStage01EagerEnemyEntry *entries;
    size_t capacity;
    bool prepared,failed;
} MarvelStage01EagerEnemyRuntime;
bool marvel_stage01_eager_enemy_prepare(MarvelStage01EagerEnemyRuntime*,MarvelStage01CommonRuntime*,
    const MarvelNativeAttackOwner*,MarvelStage01EagerEnemyEntry*,size_t);
bool marvel_stage01_eager_enemy_register_main_state(void*,MarvelStage01SubtypeActor*,unsigned,const char*);
bool marvel_stage01_eager_enemy_component_visit(void*,MarvelStage01SubtypeActor*,const void*,MarvelStage01CommonComponentPhase,float);
/* handled distinguishes reached operations owned here from actual class
 * services still required. A false result is a real failed operation. */
bool marvel_stage01_eager_enemy_visit(MarvelStage01EagerEnemyRuntime*,MarvelStage01SubtypeActor*,MarvelStage01SubtypeVisit,bool*handled);
#endif
