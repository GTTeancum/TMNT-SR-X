#ifndef MARVEL_ORIGINAL_CHARACTER_RESET_RETAINED_REACTION_H
#define MARVEL_ORIGINAL_CHARACTER_RESET_RETAINED_REACTION_H
#include "marvel_original_animator_play_request.h"
#include "marvel_original_character_start_attack.h" /* R167/R168 */

typedef enum MarvelOriginalCharacterResetHitField {
    MARVEL_RESET_PENDING_HIT_RESULT,MARVEL_RESET_CURRENT_HIT_RESULT,MARVEL_RESET_INSTANTANEOUS_HIT_RESULT
} MarvelOriginalCharacterResetHitField;
typedef enum MarvelOriginalCharacterKnockdownImpulseField {
    MARVEL_RESET_CUSTOM_KNOCKDOWN_HORIZONTAL,MARVEL_RESET_CUSTOM_KNOCKDOWN_VERTICAL
} MarvelOriginalCharacterKnockdownImpulseField;
typedef struct MarvelOriginalCharacterReactionSetterOps {
    void *ctx;
    const MarvelOriginalCharacterStartAttackOps *shared;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*reinforced_armor_max_hp)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
    bool (*store_reinforced_armor_hp)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*virtual_reinforced_armor_hp)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
    bool (*set_send_update_boss_hp_message)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*resolve_reinforced_armor_setter)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned *);
    bool (*store_last_attacker)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*attack_call)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCharacterStartCall *);
    /* Actual virtual GameObject2d.Role, source CanReplicate #9376
     * evaluates Role==1. Logical flag only, no network delivery. */
    bool (*virtual_role)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
    bool (*store_replicate_last_attacker)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool);
} MarvelOriginalCharacterReactionSetterOps;
bool marvel_original_character_set_reinforced_armor_hp(const MarvelOriginalCharacterReactionSetterOps *,const MarvelOriginalAnimatedObjectCall *,int32_t);
bool marvel_original_boss_set_reinforced_armor_hp(const MarvelOriginalCharacterReactionSetterOps *,const MarvelOriginalAnimatedObjectCall *,int32_t);
bool marvel_original_character_virtual_set_reinforced_armor_hp(const MarvelOriginalCharacterReactionSetterOps *,const MarvelOriginalAnimatedObjectCall *,int32_t);
bool marvel_original_character_set_last_attacker(const MarvelOriginalCharacterReactionSetterOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
bool marvel_original_game_object_can_replicate(const MarvelOriginalCharacterReactionSetterOps *,const MarvelOriginalAnimatedObjectCall *,bool *);

typedef struct MarvelOriginalCharacterResetReactionOps {
    void *ctx;
    const MarvelOriginalCharacterReactionSetterOps *setters;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Actual same #5379 source continuation through R210 child resets,
     * no earlier uninitialized return or incomplete phase. */
    bool (*completed_child_resets)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*store_hit_result)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCharacterResetHitField,MarvelOriginalAnimatorRef);
    bool (*set_has_started_hit_reaction)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*store_is_knockdown_hit_paused)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    /* Actual initobj Nullable<Impulse> absent, NOT concrete zero force. */
    bool (*clear_nullable_knockdown_impulse)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCharacterKnockdownImpulseField);
    bool (*store_knockdown_post_recovery_ignore_timer)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*store_has_bounced)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*set_can_do_damage)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*set_has_armor)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*set_reinforced_armor_max_hp)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*set_reinforced_armor_repair_threshold)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*set_reinforced_armor_repair_counter)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*set_reinforced_armor_repair_time_limit)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*set_reinforced_armor_repair_timer)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*set_is_turning_around)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
} MarvelOriginalCharacterResetReactionOps;
/* Original #5379 [016e,0220) only. No actual damage/force/network. */
bool marvel_original_character_reset_retained_reaction(const MarvelOriginalCharacterResetReactionOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
