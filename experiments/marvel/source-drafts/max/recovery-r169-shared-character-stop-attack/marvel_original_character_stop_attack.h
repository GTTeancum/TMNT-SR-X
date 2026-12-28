#ifndef MARVEL_ORIGINAL_CHARACTER_STOP_ATTACK_H
#define MARVEL_ORIGINAL_CHARACTER_STOP_ATTACK_H

/* Requires R168 correction to the R167 common nullable timer interface. */
#include "marvel_original_character_start_attack.h"

/* Original generic Character.StopAttack #5464, ClearAttackHoming #5465,
 * OnAttackRecoveryStart #5463 and Player.StopAttack #9720. Reuse original
 * Character property/replication setter contracts from shared StartAttack.
 * No packets, attack effects, source actor or state generated. */
typedef struct MarvelOriginalCharacterStopAttackOps {
    void *ctx;
    const MarvelOriginalCharacterStartAttackOps *shared;
    bool (*owns_character_stop_body)(void *,const MarvelOriginalCharacterStartCall *);
    bool (*owns_player_stop_body)(void *,const MarvelOriginalCharacterStartCall *);
    bool (*owns_clear_homing_body)(void *,const MarvelOriginalCharacterStartCall *);
    bool (*owns_recovery_start_body)(void *,const MarvelOriginalCharacterStartCall *);
    /* Actual retained source guard. Not a network-packet implementation. */
    bool (*keep_attack_data_on_packet_read)(void *,const MarvelOriginalCharacterStartCall *,bool *);
    bool (*current_attack_damage_info)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef *);
    bool (*reset_damage_info)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef);
    /* Same actual source arrays and slot, checked by receiver owner. */
    bool (*set_homing_timer)(void *,const MarvelOriginalCharacterStartCall *,int32_t,MarvelOriginalAttackNullableFloat);
    bool (*set_homing_target)(void *,const MarvelOriginalCharacterStartCall *,int32_t,MarvelOriginalCharacterStartRef);
    bool (*set_homing_speed_y)(void *,const MarvelOriginalCharacterStartCall *,int32_t,float);
    /* Player inherited tail before original Character base call. */
    bool (*set_current_team_swap_settings)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef);
    bool (*use_passive_on_first_melee_attack)(void *,const MarvelOriginalCharacterStartCall *,bool *);
    bool (*is_passive_ability_ready)(void *,const MarvelOriginalCharacterStartCall *,bool *);
    bool (*is_passive_unlocked)(void *,const MarvelOriginalCharacterStartCall *,bool *);
    bool (*is_in_special_attack)(void *,const MarvelOriginalCharacterStartCall *,bool *);
    bool (*current_attack)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef *);
    bool (*projectile_attack_steps)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartRef *);
    bool (*projectile_attack_step_count)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,int32_t *);
    bool (*consume_passive_ability)(void *,const MarvelOriginalCharacterStartCall *,bool);
} MarvelOriginalCharacterStopAttackOps;

/* Actual reached nonvirtual/shared source body qualification required.
 * False means unavailable/failed callback, not a source no-op or retry. */
bool marvel_original_character_clear_attack_homing(const MarvelOriginalCharacterStopAttackOps *,const MarvelOriginalCharacterStartCall *);
bool marvel_original_character_on_attack_recovery_start(const MarvelOriginalCharacterStopAttackOps *,const MarvelOriginalCharacterStartCall *);
bool marvel_original_character_stop_attack(const MarvelOriginalCharacterStopAttackOps *,const MarvelOriginalCharacterStartCall *,bool is_continuing_attack);
bool marvel_original_player_stop_attack(const MarvelOriginalCharacterStopAttackOps *,const MarvelOriginalCharacterStartCall *,bool is_continuing_attack);

#endif
