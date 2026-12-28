#ifndef MARVEL_ORIGINAL_CHARACTER_ATTACK_ANTIC_END_H
#define MARVEL_ORIGINAL_CHARACTER_ATTACK_ANTIC_END_H
#include "marvel_original_character_update_attack.h"

/* Original Paris.Engine.Data.Impulse value: two Single fields, not a
 * sampled displacement or a substitute rigid body. */
typedef struct MarvelOriginalAttackImpulse { float speed,deceleration; } MarvelOriginalAttackImpulse;

typedef struct MarvelOriginalAttackAnticEndOps {
    void *ctx;
    const MarvelOriginalCharacterUpdateAttackOps *update;
    bool (*owns_antic_end_body)(void *,const MarvelOriginalCharacterStartCall *);
    bool (*is_on_ground)(void *,const MarvelOriginalCharacterStartCall *,bool *);
    bool (*bypass_ground_check)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,bool *);
    bool (*horizontal_displacement)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalAttackImpulse *);
    bool (*is_stationary)(void *,const MarvelOriginalCharacterStartCall *,bool *);
    bool (*displacement_when_stationary)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,bool *);
    /* Actual virtual GameObject2d.HorizontalFlipped getter used by #9437. */
    bool (*horizontal_flipped)(void *,const MarvelOriginalCharacterStartCall *,bool *);
    /* Actual resolved Character.InitializePushback(Impulse,Vector3)
     * and ApplyPushback(nullable source actor target). Not physics. */
    bool (*initialize_pushback)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalAttackImpulse,MarvelOriginalCharacterStartVec3);
    bool (*apply_pushback)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef);
    bool (*vertical_movement_delivery)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,bool *);
} MarvelOriginalAttackAnticEndOps;

/* #18373 Impulse.IsEmpty, both source fields compare equal to zero. */
bool marvel_original_impulse_is_empty(MarvelOriginalAttackImpulse);
/* #5462 actual shared Character body. C false = unavailable/failed
 * provider, including partial effects, never genuine source no-op. */
bool marvel_original_character_attack_antic_end(const MarvelOriginalAttackAnticEndOps *,
    const MarvelOriginalCharacterStartCall *);
#endif
