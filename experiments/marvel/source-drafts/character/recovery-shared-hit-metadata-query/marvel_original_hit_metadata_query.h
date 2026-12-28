#ifndef MARVEL_ORIGINAL_HIT_METADATA_QUERY_H
#define MARVEL_ORIGINAL_HIT_METADATA_QUERY_H
#include "marvel_original_attack_record_metadata.h"
#include "marvel_original_freeze_readiness.h"
typedef struct MarvelOriginalHitEvent MarvelOriginalHitEvent;
typedef struct MarvelOriginalHitHistory MarvelOriginalHitHistory;
typedef enum MarvelHitIgnoreMethod { MARVEL_HIT_EVENT_IGNORE=20172,MARVEL_MULTI_HIT_EVENT_IGNORE=20182 } MarvelHitIgnoreMethod;
#define MARVEL_GAME_OBJECT_CAN_HIT_NEW_VICTIM 9433
#define MARVEL_GAME_OBJECT_SHOULD_IGNORE_ATTACK 9527
typedef struct MarvelHitMetadataQueryOps {
    bool (*qualify_should_ignore)(void *,MarvelDamageRecordActor *,MarvelDamageRecord *);
    bool (*qualify_hit_event)(void *,MarvelOriginalHitEvent *,MarvelHitIgnoreMethod);
    bool (*hits_processed_field)(void *,MarvelDamageRecordActor *,MarvelOriginalHitHistory **);
    bool (*try_get_hit_event)(void *,MarvelOriginalHitHistory *,int32_t,bool *,MarvelOriginalHitEvent **);
    bool (*resolve_hit_ignore)(void *,MarvelOriginalHitEvent *,MarvelHitIgnoreMethod *);
    bool (*multi_hit_timer)(void *,MarvelOriginalHitEvent *,float *);
    bool (*multi_hit_infinite)(void *,MarvelOriginalHitEvent *,bool *);
    bool (*multi_hit_quantity)(void *,MarvelOriginalHitEvent *,int32_t *);
    bool (*resolve_can_hit_new_victim)(void *,MarvelDamageRecordActor *,int32_t *,MarvelArmorCharacter **);
} MarvelHitMetadataQueryOps;
MarvelDamageRecordStatus marvel_original_hit_event_ignore(const MarvelHitMetadataQueryOps *,void *,MarvelOriginalHitEvent *,MarvelHitIgnoreMethod,bool *);
MarvelDamageRecordStatus marvel_original_game_object_should_ignore_attack(const MarvelHitMetadataQueryOps *,const MarvelAttackRecordMetadataOps *,const MarvelFreezeReadinessOps *,void *,MarvelDamageRecordActor *,MarvelDamageRecord *,bool *);
#endif
