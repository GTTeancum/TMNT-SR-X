#ifndef MARVEL_ORIGINAL_CHARACTER_RESET_DAMAGE_TAKER_H
#define MARVEL_ORIGINAL_CHARACTER_RESET_DAMAGE_TAKER_H
#include "marvel_original_player_constructor_postbase.h"
#include "marvel_original_character_ctor_dependencies.h"
#include "marvel_original_character_start_attack.h" /* R167 with R168 correction */

/* Shared actual source DamageTaker.Reset #20147. Existing R206 genuine
 * actor/taker/HealthStat getter and base field contracts retained. No
 * live damage or actor; source HP virtual owners remain required. */
typedef struct MarvelOriginalDamageTakerResetOps {
    const MarvelOriginalCharacterCtorSetterOps *shared;
    /* Direct shared original #20132 MinHP source owner. Same actual
     * R206 retained provider; no duplicate or inferred field. */
    const MarvelCharacterMinHPOps *min_hp;
    bool (*resolve_health_max_hp_getter)(void *,const MarvelDamageStateHealthStat *,unsigned *);
    bool (*resolve_health_hp_setter)(void *,const MarvelDamageStateHealthStat *,unsigned *);
    bool (*player_health_get_max_hp)(void *,const MarvelDamageStateHealthStat *,int32_t *);
    bool (*player_health_set_hp_complete)(void *,const MarvelDamageStateHealthStat *,int32_t);
    bool (*set_can_be_hurt)(void *,MarvelDamageStateTaker *,bool);
    bool (*store_is_invulnerable)(void *,MarvelDamageStateTaker *,bool);
    bool (*store_blink_accumulated_time)(void *,MarvelDamageStateTaker *,float);
} MarvelOriginalDamageTakerResetOps;
bool marvel_original_damage_taker_get_max_hp(const MarvelOriginalDamageTakerResetOps *,MarvelDamageStateTaker *,int32_t *);
bool marvel_original_damage_taker_set_hp(const MarvelOriginalDamageTakerResetOps *,MarvelDamageStateTaker *,int32_t);
bool marvel_original_damage_taker_reset(const MarvelOriginalDamageTakerResetOps *,MarvelDamageStateTaker *,bool);

typedef struct MarvelOriginalCharacterResetDamageOps {
    void *ctx;
    const MarvelOriginalCharacterStartAttackOps *attack; /* R167/R168 */
    const MarvelOriginalDamageTakerResetOps *damage;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Exact same #5379 active initialized continuation through shadow
     * IL0119. Original early return before shadow cannot qualify. */
    bool (*completed_shadow_reset)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*attack_call)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCharacterStartCall *);
    bool (*set_current_body_attack)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*set_current_body_attack_damage_info)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*set_current_grab_detection_damage_info)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*same_damage_actor)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelDamageStateActor **);
    /* Exact source virtual ResetHPOnReset class method (5007 true,
     * 9408 Player false). Never infer by hero or active state. */
    bool (*resolve_reset_hp_on_reset)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned *);
    bool (*owns_reset_hp_on_reset)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
} MarvelOriginalCharacterResetDamageOps;
/* Only #5379 [0119,014d), no complete Character.Reset. */
bool marvel_original_character_reset_damage_continuation(const MarvelOriginalCharacterResetDamageOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
