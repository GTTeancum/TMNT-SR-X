#ifndef MARVEL_ORIGINAL_ATTACK_RECORD_METADATA_H
#define MARVEL_ORIGINAL_ATTACK_RECORD_METADATA_H
#include "marvel_original_damage_record_lifecycle.h"
typedef struct MarvelAttackRecordMetadata MarvelAttackRecordMetadata;
typedef enum MarvelAttackRecordMethod {
    MARVEL_ATTACK_RECORD_BASE_CTOR_DEFAULT=18697, MARVEL_ATTACK_RECORD_BASE_CTOR_EXPLICIT=18698,
    MARVEL_ATTACK_RECORD_EX_CTOR=3782, MARVEL_ATTACK_RECORD_BASE_DID_DAMAGE=18694,
    MARVEL_ATTACK_RECORD_EX_DID_DAMAGE=3787, MARVEL_ATTACK_RECORD_EX_DAMAGE_INFO=3784,
    MARVEL_ATTACK_RECORD_BASE_INSTIGATOR=18693, MARVEL_ATTACK_RECORD_BASE_GET_NAME=18703,
    MARVEL_ATTACK_RECORD_EX_GET_NAME=3789, MARVEL_ATTACK_RECORD_DAMAGE_VALID=18741,
    MARVEL_ATTACK_RECORD_DAMAGE_MULTI_INFINITE=18734
} MarvelAttackRecordMethod;
typedef struct MarvelAttackRecordMetadataOps {
    bool (*qualify_result)(void *,MarvelAttackRecordMetadata *,MarvelAttackRecordMethod);
    bool (*qualify_damage)(void *,MarvelDamageRecord *,MarvelAttackRecordMethod);
    bool (*object_ctor)(void *,MarvelAttackRecordMetadata *);
    bool (*set_victim)(void *,MarvelAttackRecordMetadata *,MarvelDamageRecordActor *);
    bool (*set_result)(void *,MarvelAttackRecordMetadata *,int32_t);
    bool (*set_damage_info)(void *,MarvelAttackRecordMetadata *,MarvelDamageRecord *);
    bool (*get_result)(void *,MarvelAttackRecordMetadata *,int32_t *);
    bool (*get_damage_info)(void *,MarvelAttackRecordMetadata *,MarvelDamageRecord **);
    bool (*as_damage_info_ex)(void *,MarvelDamageRecord *,MarvelDamageRecord **);
    bool (*damage_owner)(void *,MarvelDamageRecord *,MarvelDamageRecordActor **);
    bool (*enum_result_name)(void *,bool,int32_t,const MarvelDamageRecordString **);
    bool (*source_undefined_string)(void *,const MarvelDamageRecordString **);
    bool (*attack_id)(void *,MarvelDamageRecord *,int32_t *);
} MarvelAttackRecordMetadataOps;
MarvelDamageRecordStatus marvel_original_attack_record_construct(const MarvelAttackRecordMetadataOps *,void *,MarvelAttackRecordMetadata *,MarvelAttackRecordMethod,MarvelDamageRecordActor *,MarvelDamageRecord *,int32_t);
MarvelDamageRecordStatus marvel_original_attack_record_did_damage(const MarvelAttackRecordMetadataOps *,void *,MarvelAttackRecordMetadata *,MarvelAttackRecordMethod,bool *);
MarvelDamageRecordStatus marvel_original_attack_record_damage_info_ex(const MarvelAttackRecordMetadataOps *,void *,MarvelAttackRecordMetadata *,MarvelDamageRecord **);
MarvelDamageRecordStatus marvel_original_attack_record_instigator(const MarvelAttackRecordMetadataOps *,void *,MarvelAttackRecordMetadata *,MarvelDamageRecordActor **);
MarvelDamageRecordStatus marvel_original_attack_record_result_name(const MarvelAttackRecordMetadataOps *,void *,MarvelAttackRecordMetadata *,MarvelAttackRecordMethod,int32_t,const MarvelDamageRecordString **);
MarvelDamageRecordStatus marvel_original_damage_record_readiness(const MarvelAttackRecordMetadataOps *,void *,MarvelDamageRecord *,MarvelAttackRecordMethod,bool *);
#endif
