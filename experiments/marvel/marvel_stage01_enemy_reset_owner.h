#ifndef MARVEL_STAGE01_ENEMY_RESET_OWNER_H
#define MARVEL_STAGE01_ENEMY_RESET_OWNER_H
#include "marvel_stage01_eager_enemy_runtime.h"
typedef struct {
    void*ctx;
    bool (*owns_actual_source_rng)(void*,const Scene*);
    bool (*read_original_authority)(void*,const MarvelStage01LiveCharacter*,bool*);
    bool (*set_can_treat_pit_like_floor)(void*,MarvelStage01NativeCommonActor*,bool);
} MarvelStage01EnemyResetOps;
typedef struct {
    MarvelStage01LiveCharacter *actor;
    uint64_t allocation_generation;
    bool is_flying,is_flying_type,roam_timer_has;
    float roam_timer;
    /* Original Enemy.Reset nullable attack overrides and private source
     * flags distinct from stock TMNT fields, retained per physical body. */
    bool cooldown_override_has,initial_cooldown_override_has,spawn_ignore_replicated_position,
       acquire_slot_without_claim,previous_attack_projectile,started_next_attack_delay,started_next_attack_hop,
       in_spawn_sequence_attack,last_grudge_available,grudge_armor,grudge_available_network,block_counter_network,death_explosion_armed;
    int current_attack_step,combat_ring_layer,move_to_start_action_next_state,grudge_hits;
    float attack_quick_ranged_timer,grudge_remember_timer,block_remember_timer,reaction_cooldown;
} MarvelStage01EnemyResetEntry;
typedef struct {
    MarvelStage01EagerEnemyRuntime *enemies;
    const MarvelStage01EnemyResetOps *ops;
    MarvelStage01EnemyResetEntry *entries;
    size_t capacity;
    float flight_floor_offset;
    bool prepared,failed;
} MarvelStage01EnemyResetOwner;
bool marvel_stage01_enemy_reset_owner_prepare(MarvelStage01EnemyResetOwner*,MarvelStage01EagerEnemyRuntime*,
    const MarvelStage01EnemyResetOps*,MarvelStage01EnemyResetEntry*,size_t);
/* Exact source reset head after Character+NPC reset and actual SetupSpawner,
 * additional mutable state after source SetupAttacks; helpers preserve order. */
bool marvel_stage01_enemy_reset_current_attack_step(MarvelStage01EnemyResetOwner*,MarvelStage01SubtypeActor*);
bool marvel_stage01_enemy_reset_attack_state(MarvelStage01EnemyResetOwner*,MarvelStage01SubtypeActor*);
bool marvel_stage01_enemy_reset_movement_flying(MarvelStage01EnemyResetOwner*,MarvelStage01SubtypeActor*);
bool marvel_stage01_enemy_reset_roam_timer(MarvelStage01EnemyResetOwner*,MarvelStage01SubtypeActor*);
bool marvel_stage01_enemy_reset_is_flying(MarvelStage01EnemyResetOwner*,MarvelStage01LiveCharacter*,bool requested);
#endif
