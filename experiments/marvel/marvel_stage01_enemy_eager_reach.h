#ifndef MARVEL_STAGE01_ENEMY_EAGER_REACH_H
#define MARVEL_STAGE01_ENEMY_EAGER_REACH_H
#include "marvel_stage01_enemy_local_attacks.h"
/* Exact Character.GetAttackReach/Enemy.GetAnimationAttackReach source geometry.
 * Read accepted native TANM attack boxes; not the stock combat evaluator.
 * Caller must supply actual current original attack flags + equipment mapping
 * and actual source derived projectile getter (which can re-run source Init). */
typedef struct {
    void *ctx;
    bool (*read_equipment_clip)(void*,MarvelCookedBytes,MarvelCookedBytes *);
    bool (*read_projectile)(void*,const MarvelCookedProjectileStep*,const MarvelCookedAttackRow **);
} MarvelStage01EnemyReachOps;
bool marvel_stage01_enemy_attack_reach(const MarvelCookedAttackRow *,const AnimSet *primary,
    const AnimSet *equipment,unsigned actual_flags,const MarvelStage01EnemyReachOps*,Rect*,Range*);
bool marvel_stage01_enemy_available_layers(bool ranged,bool limited_projectile,Rect,
    float close_offset,float medium_offset,float far_offset,unsigned*);
typedef struct {
    void *ctx;
    const MarvelNativeAttackOwner *attacks;
    bool (*owns_actor_and_animators)(void*,const MarvelStage01LiveCharacter*);
    bool (*read_current_attack_flags)(void*,const MarvelStage01LiveCharacter*,unsigned *);
    bool (*read_equipment_clip)(void*,const MarvelStage01LiveCharacter*,MarvelCookedBytes,MarvelCookedBytes*);
} MarvelStage01EnemyReachOwner;
bool marvel_stage01_enemy_live_attack_reach(void*,MarvelStage01LiveCharacter*,const AttackStats*,Rect*,Range*);
#endif
