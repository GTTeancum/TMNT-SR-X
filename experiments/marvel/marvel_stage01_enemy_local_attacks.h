#ifndef MARVEL_STAGE01_ENEMY_LOCAL_ATTACKS_H
#define MARVEL_STAGE01_ENEMY_LOCAL_ATTACKS_H
#include "marvel_stage01_live_subtype.h"
typedef struct MarvelStage01EnemyAttackInstance {
    float cooldown,priority_timer; /* exact original EnemyAttackInstance fields */
} MarvelStage01EnemyAttackInstance;
typedef struct MarvelStage01EnemyAttackSetting {
    const MarvelCookedRoleField *id;
    const MarvelCookedRoleField *state;
    const AttackStats *first_attack;
    MarvelStage01EnemyAttackInstance instance;
    size_t index,attack_count;
    unsigned range_category,direction,reaction;
    float min_dist_square;
    Rect reach;
    Range depth;
    int state_index;
    bool ranged,configured;
} MarvelStage01EnemyAttackSetting;
typedef struct MarvelStage01EnemyAttackOps {
    void *ctx;
    /* Actual source Character.GetAttackReach and independently retained
     * typed native attack geometry. Original reaches this only for
     * first attack castable as MeleeAttackStats. */
    bool (*read_attack_reach)(void *,MarvelStage01LiveCharacter *,const AttackStats *,Rect *,Range *);
    bool (*finish_original_settings_setup)(void *,MarvelStage01LiveCharacter *,MarvelStage01EnemyAttackSetting *);
    bool (*finish_enemy_setup_attacks)(void *,MarvelStage01LiveCharacter *);
} MarvelStage01EnemyAttackOps;
typedef struct MarvelStage01EnemyLocalAttacks {
    MarvelStage01LiveCharacter *actor;
    const MarvelNativeAttackOwner *global;
    const MarvelStage01EnemyAttackOps *ops;
    MarvelStage01EnemyAttackSetting *melee,*ranged;
    size_t melee_count,ranged_count;
    bool configured,can_grab,failed;
} MarvelStage01EnemyLocalAttacks;
/* Original enum metadata EnemyAttackState and derived Boss/Beetle names.
 * Unresolved original ID is -1, not default AttackMelee. */
int marvel_stage01_source_attack_state_index(MarvelCookedStageType,MarvelCookedBytes);
bool marvel_stage01_enemy_local_load(MarvelStage01EnemyLocalAttacks *,MarvelStage01LiveCharacter *,
    const MarvelNativeAttackOwner *,const MarvelStage01EnemyAttackOps *);
bool marvel_stage01_enemy_local_reset(MarvelStage01EnemyLocalAttacks *);
bool marvel_stage01_enemy_local_release(MarvelStage01EnemyLocalAttacks *);
#endif
