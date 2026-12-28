#ifndef MARVEL_ORIGINAL_CHARACTER_ATTACK_RESULT_H
#define MARVEL_ORIGINAL_CHARACTER_ATTACK_RESULT_H
#include <stdbool.h>
#include <stdint.h>
/* Opaque original retained object identities. AttackResult means qualified
 * actual AttackResultEx, upcast to base with same source reference. */
typedef struct MarvelOriginalCharacter MarvelOriginalCharacter;
typedef struct MarvelOriginalAttackResult MarvelOriginalAttackResult;
typedef struct MarvelOriginalDamageVictim MarvelOriginalDamageVictim;
typedef struct MarvelOriginalAttackExtra MarvelOriginalAttackExtra;
typedef struct {float x,y,z;} MarvelOriginalAttackPosition;
typedef enum {MARVEL_ORIGINAL_RESULT_NOT_STARTED,MARVEL_ORIGINAL_RESULT_INCOMPLETE,MARVEL_ORIGINAL_RESULT_COMPLETE} MarvelOriginalResultStatus;
typedef struct {
 void *ctx;
 bool (*qualify)(void *,MarvelOriginalCharacter *,MarvelOriginalAttackResult *);
 bool (*write_pending_result)(void *,MarvelOriginalCharacter *,MarvelOriginalAttackResult *);
 bool (*get_current_hp)(void *,MarvelOriginalCharacter *,int32_t *);
 bool (*get_reinforced_armor_hp)(void *,MarvelOriginalCharacter *,int32_t *);
 bool (*process_attack_result)(void *,MarvelOriginalCharacter *,MarvelOriginalAttackResult *,int32_t);
 bool (*get_has_authority)(void *,MarvelOriginalCharacter *,bool *);
 bool (*get_network_connected)(void *,bool *);
 bool (*get_result_kind)(void *,MarvelOriginalAttackResult *,int32_t *);
 bool (*get_victim)(void *,MarvelOriginalAttackResult *,MarvelOriginalDamageVictim **);
 /* Actual isinst: genuine NULL victim/result is not an operational failure. */
 bool (*cast_victim_character)(void *,MarvelOriginalDamageVictim *,MarvelOriginalCharacter **);
 bool (*get_is_in_state_knockdown)(void *,MarvelOriginalCharacter *,bool *);
 bool (*set_result_kind)(void *,MarvelOriginalAttackResult *,int32_t);
 bool (*get_hp)(void *,MarvelOriginalCharacter *,int32_t *);
 bool (*get_is_dead)(void *,MarvelOriginalCharacter *,bool *);
 bool (*get_position)(void *,MarvelOriginalCharacter *,MarvelOriginalAttackPosition *);
 bool (*get_horizontal_flipped)(void *,MarvelOriginalCharacter *,bool *);
 bool (*new_attack_result_extra)(void *,MarvelOriginalAttackResult *,int32_t,int32_t,bool,MarvelOriginalAttackPosition,bool,int32_t,MarvelOriginalAttackExtra **);
 /* Actual source typed message callbacks; no general transport here. */
 bool (*send_message_to)(void *,MarvelOriginalCharacter *,MarvelOriginalCharacter *,int32_t,MarvelOriginalAttackExtra *,bool,bool);
 bool (*send_message_all)(void *,MarvelOriginalCharacter *,int32_t,MarvelOriginalAttackExtra *,bool,bool);
} MarvelOriginalAttackResultOps;
/* #5486 original reached method. INCOMPLETE may have already committed
 * original effects; do not retry or silently treat as a source result. */
MarvelOriginalResultStatus marvel_original_character_internal_process_attack_result(
 const MarvelOriginalAttackResultOps *,MarvelOriginalCharacter *,MarvelOriginalAttackResult *,int32_t,int32_t);
#endif
