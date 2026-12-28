#ifndef MARVEL_ORIGINAL_CHARACTER_ATTACK_VERTICAL_MOVEMENT_H
#define MARVEL_ORIGINAL_CHARACTER_ATTACK_VERTICAL_MOVEMENT_H
#include "marvel_original_character_update_attack.h"

/* Actual Character.ApplyAttackVerticalMovement #5453. The current row is
 * retained once by the original method, not supplied by its caller (even
 * when called before CurrentAttack assignment by StartAttack). */
typedef struct MarvelOriginalAttackVerticalMovementOps {
    void *ctx;
    const MarvelOriginalCharacterUpdateAttackOps *update;
    bool (*owns_vertical_movement_body)(void *,const MarvelOriginalCharacterStartCall *);
    bool (*vertical_speed_z)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,float *);
    bool (*acceleration)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartVec3 *);
    bool (*set_acceleration)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartVec3);
    bool (*game_settings)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef *);
    bool (*gravity_acceleration)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,float *);
    bool (*gravity_max_speed)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,float *);
    bool (*vertical_gravity_factor)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,float *);
} MarvelOriginalAttackVerticalMovementOps;

/* True means source completed; false is unavailable or callback failure
 * (including partially completed effects). No motion simulation here. */
bool marvel_original_character_apply_attack_vertical_movement(const MarvelOriginalAttackVerticalMovementOps *,
    const MarvelOriginalCharacterStartCall *);
#endif
