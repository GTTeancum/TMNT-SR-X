#ifndef MARVEL_ORIGINAL_ATTACK_SOUNDS_H
#define MARVEL_ORIGINAL_ATTACK_SOUNDS_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelAttackSoundReceiver MarvelAttackSoundReceiver;
typedef struct MarvelAttackSoundResult MarvelAttackSoundResult;
typedef struct MarvelAttackSoundDamageInfo MarvelAttackSoundDamageInfo;
typedef struct MarvelAttackSoundDamageInfoEx MarvelAttackSoundDamageInfoEx;
typedef struct MarvelAttackSoundDamageType MarvelAttackSoundDamageType;
typedef struct MarvelAttackSoundAudioManager MarvelAttackSoundAudioManager;
typedef struct MarvelAttackSoundID MarvelAttackSoundID;
typedef enum MarvelAttackSoundOwner {
    MARVEL_ATTACK_SOUND_CHARACTER=5494,
    MARVEL_ATTACK_SOUND_DESTROYABLE_HAZARD=4519
} MarvelAttackSoundOwner;
typedef enum MarvelAttackSoundKind {
    MARVEL_ATTACK_SOUND_HURT, MARVEL_ATTACK_SOUND_KNOCKDOWN, MARVEL_ATTACK_SOUND_DEATH
} MarvelAttackSoundKind;
typedef enum MarvelAttackSoundStatus {
    MARVEL_ATTACK_SOUND_NOT_STARTED,
    MARVEL_ATTACK_SOUND_INCOMPLETE,
    MARVEL_ATTACK_SOUND_COMPLETE
} MarvelAttackSoundStatus;
typedef struct MarvelAttackSoundOps {
    bool (*qualify)(void *, MarvelAttackSoundOwner, MarvelAttackSoundReceiver *, const MarvelAttackSoundResult *);
    bool (*victim_just_died)(void *, const MarvelAttackSoundResult *, bool *);
    bool (*virtual_can_die)(void *, MarvelAttackSoundOwner, MarvelAttackSoundReceiver *, bool *);
    bool (*is_dead)(void *, MarvelAttackSoundOwner, MarvelAttackSoundReceiver *, bool *);
    bool (*character_is_ko)(void *, MarvelAttackSoundReceiver *, bool *);
    bool (*did_damage)(void *, const MarvelAttackSoundResult *, bool *);
    bool (*result_kind)(void *, const MarvelAttackSoundResult *, int32_t *);
    bool (*damage_done)(void *, const MarvelAttackSoundResult *, int32_t *);
    bool (*damage_info)(void *, const MarvelAttackSoundResult *, const MarvelAttackSoundDamageInfo **);
    bool (*as_damage_info_ex)(void *, const MarvelAttackSoundDamageInfo *, const MarvelAttackSoundDamageInfoEx **);
    bool (*damage_type)(void *, const MarvelAttackSoundDamageInfoEx *, const MarvelAttackSoundDamageType **);
    bool (*can_ko)(void *, const MarvelAttackSoundDamageType *, bool *);
    bool (*audio_singleton)(void *, MarvelAttackSoundAudioManager **);
    bool (*sound_id)(void *, MarvelAttackSoundOwner, MarvelAttackSoundReceiver *, MarvelAttackSoundKind, const MarvelAttackSoundID **);
    bool (*play_sound)(void *, MarvelAttackSoundAudioManager *, const MarvelAttackSoundID *, int32_t);
} MarvelAttackSoundOps;
MarvelAttackSoundStatus marvel_original_character_play_processed_attack_sounds(const MarvelAttackSoundOps *, void *, MarvelAttackSoundReceiver *, const MarvelAttackSoundResult *, int32_t);
MarvelAttackSoundStatus marvel_original_destroyable_hazard_play_processed_attack_sounds(const MarvelAttackSoundOps *, void *, MarvelAttackSoundReceiver *, const MarvelAttackSoundResult *, int32_t);
/* INCOMPLETE may follow a real PlaySound occurrence; never blind retry. */
#endif
