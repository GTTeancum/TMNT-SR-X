#ifndef MARVEL_ORIGINAL_COMBAT_RING_RESET_H
#define MARVEL_ORIGINAL_COMBAT_RING_RESET_H
#include "marvel_original_player_jump_ctor.h"
typedef struct MOCombatRing MOCombatRing;typedef struct MOCombatRingSlot MOCombatRingSlot;typedef struct MOCombatRingSlots MOCombatRingSlots;
typedef struct MOCombatTokenHolders MOCombatTokenHolders;typedef struct MOCombatTokenCooldowns MOCombatTokenCooldowns;typedef struct MOCombatGameInfo MOCombatGameInfo;
typedef struct MORingResetOccurrence MORingResetOccurrence;typedef struct MORingReallocateOccurrence MORingReallocateOccurrence;typedef struct MOSlotResetOccurrence MOSlotResetOccurrence;
typedef struct {int32_t easy,normal,hard;} MOOriginalDifficultyInt;
int32_t marvel_original_difficulty_int_get(MOOriginalDifficultyInt,int32_t);
typedef struct {
 void*ctx;
 bool (*owns_slot_reset)(void*,MOCombatRingSlot*,const MOSlotResetOccurrence*);
 bool (*clear_occupant)(void*,MOCombatRingSlot*);
 bool (*set_occupant_action)(void*,MOCombatRingSlot*,int32_t);
 bool (*vector3_zero)(void*,MOJumpVec3*);
 bool (*set_occupant_target_offset)(void*,MOCombatRingSlot*,MOJumpVec3);
} MOOriginalCombatSlotResetOps;
bool marvel_original_combat_ring_slot_reset(const MOOriginalCombatSlotResetOps*,MOCombatRingSlot*,const MOSlotResetOccurrence*);
typedef struct {
 void*ctx;
 bool (*owns_reallocate)(void*,MOCombatRing*,const MORingReallocateOccurrence*);
 bool (*token_holders_field)(void*,MOCombatRing*,MOCombatTokenHolders**);
 bool (*clear_holders)(void*,MOCombatTokenHolders*);
 bool (*token_cooldowns_field)(void*,MOCombatRing*,MOCombatTokenCooldowns**);
 bool (*clear_cooldowns)(void*,MOCombatTokenCooldowns*);
 bool (*game_settings)(void*,MOJumpSettings**);
 bool (*combat_ring_tokens)(void*,MOJumpSettings*,MOOriginalDifficultyInt*);
 bool (*game_info)(void*,MOCombatGameInfo**);
 bool (*difficulty_setting)(void*,MOCombatGameInfo*,int32_t*);
 bool (*write_tokens_field)(void*,MOCombatRing*,int32_t);
 bool (*read_tokens_field)(void*,MOCombatRing*,int32_t*);
 bool (*new_holders)(void*,MOCombatTokenHolders**);
 bool (*write_holders_field)(void*,MOCombatRing*,MOCombatTokenHolders*);
 bool (*set_holders_capacity)(void*,MOCombatTokenHolders*,int32_t);
 bool (*new_cooldowns)(void*,MOCombatTokenCooldowns**);
 bool (*write_cooldowns_field)(void*,MOCombatRing*,MOCombatTokenCooldowns*);
 bool (*set_cooldowns_capacity)(void*,MOCombatTokenCooldowns*,int32_t);
} MOOriginalCombatReallocateOps;
bool marvel_original_combat_ring_reallocate(const MOOriginalCombatReallocateOps*,MOCombatRing*,const MORingReallocateOccurrence*);
typedef struct {
 const MOOriginalCombatReallocateOps*reallocate;
 const MOOriginalCombatSlotResetOps*slot_reset;
 bool (*owns_ring_reset)(void*,MOCombatRing*,const MORingResetOccurrence*);
 bool (*claim_reallocate)(void*,MOCombatRing*,const MORingResetOccurrence*,const MORingReallocateOccurrence**);
 bool (*slots_field)(void*,MOCombatRing*,MOCombatRingSlots**);
 bool (*slots_length)(void*,MOCombatRingSlots*,int32_t*);
 bool (*slot_item)(void*,MOCombatRingSlots*,int32_t,MOCombatRingSlot**);
 bool (*claim_slot_reset)(void*,MOCombatRing*,const MORingResetOccurrence*,MOCombatRingSlots*,int32_t,MOCombatRingSlot*,const MOSlotResetOccurrence**);
} MOOriginalCombatRingResetOps;
bool marvel_original_combat_ring_reset(const MOOriginalCombatRingResetOps*,MOCombatRing*,const MORingResetOccurrence*);
#endif
