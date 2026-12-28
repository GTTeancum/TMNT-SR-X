#ifndef MARVEL_ORIGINAL_COMBAT_RING_CONSTRUCTOR_H
#define MARVEL_ORIGINAL_COMBAT_RING_CONSTRUCTOR_H
#include "marvel_original_combat_ring_reset.h"
typedef struct MORingConstructorOccurrence MORingConstructorOccurrence;
typedef struct MORingAddSlotOccurrence MORingAddSlotOccurrence;
typedef enum MORingSlotKind { MO_RING_ATTACK_SLOT, MO_RING_WAIT_SLOT } MORingSlotKind;
typedef enum MORingAttackOffset { MO_RING_CLOSE_OFFSET, MO_RING_MEDIUM_OFFSET, MO_RING_FAR_OFFSET } MORingAttackOffset;
typedef enum MORingSlotField {
    MO_RING_CLOSE_LEFT, MO_RING_CLOSE_RIGHT, MO_RING_MEDIUM_LEFT, MO_RING_MEDIUM_RIGHT,
    MO_RING_FAR_LEFT, MO_RING_FAR_RIGHT, MO_RING_WAIT_TL, MO_RING_WAIT_TR, MO_RING_WAIT_BL, MO_RING_WAIT_BR
} MORingSlotField;
/* Original generic AddSlot<T> #3850. MethodSpec40 AttackSlot, 41 WaitSlot;
 * exact actual typed reference and source array owner, no actor target. */
typedef struct MOOriginalCombatAddSlotOps {
    void *ctx;
    bool (*owns_add_slot)(void *,MOCombatRing *,const MORingAddSlotOccurrence *,MORingSlotKind,MOCombatRingSlot *);
    bool (*slots_field)(void *,MOCombatRing *,MOCombatRingSlots **);
    bool (*slot_id)(void *,MOCombatRingSlot *,int32_t *);
    bool (*write_slot)(void *,MOCombatRingSlots *,int32_t,MOCombatRingSlot *);
} MOOriginalCombatAddSlotOps;
bool marvel_original_combat_ring_add_slot(const MOOriginalCombatAddSlotOps *,MOCombatRing *,const MORingAddSlotOccurrence *,MORingSlotKind,MOCombatRingSlot *,MOCombatRingSlot **);
typedef struct MOOriginalCombatRingConstructorOps {
    void *ctx;
    const MOOriginalCombatAddSlotOps *add;
    const MOOriginalCombatReallocateOps *reallocate;
    bool (*owns_constructor)(void *,MOCombatRing *,const MORingConstructorOccurrence *,MOJumpActor *);
    bool (*new_slots)(void *,MOCombatRing *,int32_t,MOCombatRingSlots **);
    bool (*store_slots)(void *,MOCombatRing *,MOCombatRingSlots *);
    bool (*object_ctor)(void *,MOCombatRing *);
    bool (*store_owner)(void *,MOCombatRing *,MOJumpActor *);
    bool (*game_settings)(void *,MOJumpSettings **);
    bool (*attack_offset)(void *,MOJumpSettings *,MORingAttackOffset,float *);
    bool (*wait_offset)(void *,MOJumpSettings *,MOJumpVec2 *);
    /* Source Vector2 constructor and componentwise operator multiply.
     * No actual target/position/physics. */
    bool (*vector2_ctor)(void *,float,float,MOJumpVec2 *);
    bool (*vector2_multiply)(void *,MOJumpVec2,MOJumpVec2,MOJumpVec2 *);
    /* Exact original typed child ctor #3816 / #3822 external actual
     * owners, each returns genuine newly constructed source slot. */
    bool (*new_attack_slot)(void *,MOCombatRing *,int32_t,float,int32_t,float,int32_t,MOCombatRingSlot **);
    bool (*new_wait_slot)(void *,MOCombatRing *,int32_t,MOJumpVec2,int32_t,int32_t,MOCombatRingSlot **);
    bool (*claim_add_slot)(void *,MOCombatRing *,const MORingConstructorOccurrence *,MORingSlotKind,MOCombatRingSlot *,const MORingAddSlotOccurrence **);
    bool (*store_slot_field)(void *,MOCombatRing *,MORingSlotField,MOCombatRingSlot *);
    bool (*attack_slots)(void *,MOJumpSettings *,MOOriginalDifficultyInt *);
    bool (*game_info)(void *,MOCombatGameInfo **);
    bool (*difficulty_setting)(void *,MOCombatGameInfo *,int32_t *);
    bool (*store_max_attack_occupants)(void *,MOCombatRing *,int32_t);
    bool (*claim_reallocate)(void *,MOCombatRing *,const MORingConstructorOccurrence *,const MOOriginalCombatReallocateOps *,const MORingReallocateOccurrence **);
} MOOriginalCombatRingConstructorOps;
bool marvel_original_combat_ring_constructor(const MOOriginalCombatRingConstructorOps *,MOCombatRing *,const MORingConstructorOccurrence *,MOJumpActor *);
#endif
