#ifndef MARVEL_PRODUCT_ATTACK_ALLOCATION_FLAGS_H
#define MARVEL_PRODUCT_ATTACK_ALLOCATION_FLAGS_H
#include "marvel_product_collision_flags.h"
#include "marvel_product_context_state.h"
typedef struct MarvelProductAttackAllocationOps {
 void *ctx;
 /* Independently authenticate the actual source AttackStats.Init/
  * GetAttack/Setup call on main or real source worker. */
 bool (*owns_reached_attack_pool_alloc)(void*,const MarvelAttackFXRuntime*,MarvelCookedBytes,int32_t,bool);
} MarvelProductAttackAllocationOps;
typedef struct MarvelProductAttackAllocationFrame {
 uint64_t receipt;
 bool old_invalid,old_global,requested_global,restored_global;
} MarvelProductAttackAllocationFrame;
typedef struct MarvelProductAttackAllocationFlags {
 const MarvelProductAttackAllocationOps *source;
 MarvelOriginalGlobalPoolRuntime *global;
 MarvelAttackFXRuntime *ordinary;
 MarvelProductCollisionFlagOwner *collision;
 MarvelProductContextState *context;
 MarvelAttackFXRuntimeAllocationOps runtime_ops;
 MarvelProductAttackAllocationFrame stack[16];
 uint64_t next_receipt,generation;
 size_t depth;
 bool prepared,failed;
} MarvelProductAttackAllocationFlags;
bool marvel_product_attack_allocation_flags_prepare(MarvelProductAttackAllocationFlags*,
 const MarvelProductAttackAllocationOps*,MarvelOriginalGlobalPoolRuntime*,MarvelAttackFXRuntime*,
 MarvelProductCollisionFlagOwner*,MarvelProductContextState*);
#endif
