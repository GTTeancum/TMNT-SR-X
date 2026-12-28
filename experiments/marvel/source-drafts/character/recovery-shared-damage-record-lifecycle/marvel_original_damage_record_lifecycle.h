#ifndef MARVEL_ORIGINAL_DAMAGE_RECORD_LIFECYCLE_H
#define MARVEL_ORIGINAL_DAMAGE_RECORD_LIFECYCLE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelDamageRecord MarvelDamageRecord;
typedef struct MarvelDamageRecordActor MarvelDamageRecordActor;
typedef struct MarvelDamageRecordHistory MarvelDamageRecordHistory;
typedef struct MarvelDamageRecordAttack MarvelDamageRecordAttack;
typedef struct MarvelDamageRecordString MarvelDamageRecordString;
typedef enum MarvelDamageRecordMethod {
    MARVEL_DAMAGE_RECORD_EX_CTOR=3729, MARVEL_DAMAGE_RECORD_EX_CLONE=3730,
    MARVEL_DAMAGE_RECORD_EX_RESET=3733, MARVEL_DAMAGE_RECORD_EX_CAN_FORCE=3734,
    MARVEL_DAMAGE_RECORD_EX_ATTACK_NAME=3739, MARVEL_DAMAGE_RECORD_TYPE_CLONE=1439,
    MARVEL_DAMAGE_RECORD_BASE_RESET=18748, MARVEL_DAMAGE_RECORD_BASE_CLONE=18753
} MarvelDamageRecordMethod;
typedef enum MarvelDamageRecordStatus { MARVEL_DAMAGE_RECORD_NOT_STARTED, MARVEL_DAMAGE_RECORD_INCOMPLETE, MARVEL_DAMAGE_RECORD_COMPLETE } MarvelDamageRecordStatus;
typedef enum MarvelDamageRecordHistoryField { MARVEL_DAMAGE_HISTORY_BLOCKED, MARVEL_DAMAGE_HISTORY_PARRIED, MARVEL_DAMAGE_HISTORY_DODGED } MarvelDamageRecordHistoryField;
typedef enum MarvelDamageRecordActorType { MARVEL_DAMAGE_ACTOR_PLAYER, MARVEL_DAMAGE_ACTOR_ENEMY, MARVEL_DAMAGE_ACTOR_PROJECTILE } MarvelDamageRecordActorType;
typedef struct MarvelDamageRecordOps {
    bool (*qualify)(void *,MarvelDamageRecord *,MarvelDamageRecordMethod);
    bool (*set_face_instigator)(void *,MarvelDamageRecord *,bool);
    bool (*base_damage_info3d_ctor)(void *,MarvelDamageRecord *,MarvelDamageRecordActor *);
    bool (*new_history_list)(void *,MarvelDamageRecordHistory **);
    bool (*set_history_list)(void *,MarvelDamageRecord *,MarvelDamageRecordHistoryField,MarvelDamageRecordHistory *);
    bool (*get_owner)(void *,MarvelDamageRecord *,MarvelDamageRecordActor **);
    bool (*isinst_actor)(void *,MarvelDamageRecordActor *,MarvelDamageRecordActorType,MarvelDamageRecordActor **);
    bool (*projectile_owner)(void *,MarvelDamageRecordActor *,MarvelDamageRecordActor **);
    bool (*set_owner_type)(void *,MarvelDamageRecord *,int32_t);
    bool (*set_has_hit)(void *,MarvelDamageRecord *,bool);
    bool (*get_history_list)(void *,MarvelDamageRecord *,MarvelDamageRecordHistoryField,MarvelDamageRecordHistory **);
    bool (*clear_history_list)(void *,MarvelDamageRecordHistory *);
    bool (*memberwise_clone)(void *,MarvelDamageRecord *,MarvelDamageRecord **);
    bool (*cast_clone)(void *,MarvelDamageRecord *,MarvelDamageRecordMethod,MarvelDamageRecord **);
    bool (*get_attack)(void *,MarvelDamageRecord *,const MarvelDamageRecordAttack **);
    bool (*attack_name)(void *,const MarvelDamageRecordAttack *,const MarvelDamageRecordString **);
    bool (*source_empty_string)(void *,const MarvelDamageRecordString **);
} MarvelDamageRecordOps;
MarvelDamageRecordStatus marvel_original_damage_record_construct_ex(const MarvelDamageRecordOps *,void *,MarvelDamageRecord *,MarvelDamageRecordActor *);
MarvelDamageRecordStatus marvel_original_damage_record_reset(const MarvelDamageRecordOps *,void *,MarvelDamageRecord *,MarvelDamageRecordMethod);
MarvelDamageRecordStatus marvel_original_damage_record_clone(const MarvelDamageRecordOps *,void *,MarvelDamageRecord *,MarvelDamageRecordMethod,MarvelDamageRecord **);
MarvelDamageRecordStatus marvel_original_damage_record_attack_name(const MarvelDamageRecordOps *,void *,MarvelDamageRecord *,const MarvelDamageRecordString **);
MarvelDamageRecordStatus marvel_original_damage_record_can_force_immediate(const MarvelDamageRecordOps *,void *,MarvelDamageRecord *,bool *);
#endif
