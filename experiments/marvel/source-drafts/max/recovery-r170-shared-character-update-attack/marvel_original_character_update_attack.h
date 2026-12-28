#ifndef MARVEL_ORIGINAL_CHARACTER_UPDATE_ATTACK_H
#define MARVEL_ORIGINAL_CHARACTER_UPDATE_ATTACK_H

#include "marvel_original_character_stop_attack.h"

/* Original Character.UpdateAttack #5461, including actual original
 * GetCurrentAttackAnimationFlags #5459. Generic shared Character source
 * receiver, not selected Player or one authored attack. Requires the
 * corrected R168 nullable timer/animation-info type. */
typedef struct MarvelOriginalCharacterUpdateAttackOps {
    void *ctx;
    const MarvelOriginalCharacterStartAttackOps *shared;
    const MarvelOriginalCharacterStopAttackOps *homing;
    bool (*owns_update_attack_body)(void *,const MarvelOriginalCharacterStartCall *,float,int32_t);
    bool (*owns_current_animation_flags_body)(void *,const MarvelOriginalCharacterStartCall *);
    bool (*current_attack)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef *);
    bool (*homing_timer)(void *,const MarvelOriginalCharacterStartCall *,int32_t,MarvelOriginalAttackNullableFloat *);
    bool (*animator_finished)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,bool *);
    bool (*current_animation_name)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartRef *);
    /* Actual source String.Equals(left,right,comparison); code3 in
     * original is InvariantCultureIgnoreCase, not pointer or ASCII test. */
    bool (*string_equals)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartRef,int32_t,bool *);
    bool (*current_attack_phase)(void *,const MarvelOriginalCharacterStartCall *,int32_t *);
    /* Genuinely resolved actual virtual source bodies, no forced state.
     * #5463 shared recovery body can be bound where real virtual qualifies. */
    bool (*on_attack_antic_end)(void *,const MarvelOriginalCharacterStartCall *);
    bool (*on_attack_recovery_start)(void *,const MarvelOriginalCharacterStartCall *);
    bool (*attack_loop_timer)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalAttackNullableFloat *);
    bool (*is_frozen)(void *,const MarvelOriginalCharacterStartCall *,bool *);
} MarvelOriginalCharacterUpdateAttackOps;

/* true = successful source method occurrence; *finished is its genuine
 * bool result (false means still active). C false = owner/callback failure,
 * never a valid finished/in-progress result or permission to retry. */
bool marvel_original_character_get_current_attack_animation_flags(const MarvelOriginalCharacterUpdateAttackOps *,
    const MarvelOriginalCharacterStartCall *,int32_t *);
bool marvel_original_character_update_attack(const MarvelOriginalCharacterUpdateAttackOps *,
    const MarvelOriginalCharacterStartCall *,float dt,int32_t data_type,bool *finished);

#endif
