#ifndef MARVEL_ORIGINAL_CHARACTER_RESET_BODY_FIELDS_H
#define MARVEL_ORIGINAL_CHARACTER_RESET_BODY_FIELDS_H
#include "marvel_original_animator_play_request.h"
#include "marvel_original_character_attack_vertical_movement.h" /* R173 -> R167/R168 */

/* Exact original Character.Reset [02b2,0319). Existing source retained
 * BodyComponent and Displacement getters and actual setters from R173/
 * R167, no actual physical body, force, solve or collision. */
typedef struct MarvelOriginalCharacterResetBodyOps {
    void *ctx;
    const MarvelOriginalAttackVerticalMovementOps *vertical; /* shares actual common callbacks; no attack invocation */
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Genuine preceding same initialized source R212 retained clear. */
    bool (*completed_null_grab_reset)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*character_call)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCharacterStartCall *);
    bool (*vector3_zero)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartVec3 *);
    bool (*vector3_ctor)(void *,const MarvelOriginalCharacterStartCall *,float,float,float,MarvelOriginalCharacterStartVec3 *);
    /* Complete actual resolved original virtual getters #5230/#9564,
     * #5231/#9565, not R173 direct GameSettings shortcut. If Player
     * source retained CharacterInfo/state unavailable, fail closed. */
    bool (*gravity_acceleration_virtual)(void *,const MarvelOriginalCharacterStartCall *,float *);
    bool (*gravity_max_speed_virtual)(void *,const MarvelOriginalCharacterStartCall *,float *);
} MarvelOriginalCharacterResetBodyOps;
bool marvel_original_character_reset_body_fields(const MarvelOriginalCharacterResetBodyOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
