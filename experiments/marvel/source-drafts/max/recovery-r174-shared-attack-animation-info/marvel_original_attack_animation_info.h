#ifndef MARVEL_ORIGINAL_ATTACK_ANIMATION_INFO_H
#define MARVEL_ORIGINAL_ATTACK_ANIMATION_INFO_H
#include "marvel_original_character_start_attack.h"

/* Source property selects an actual typed AttackAnimationGroup, not a
 * guessed name. Enum labels map the actual six original property getters. */
typedef enum MarvelOriginalAttackAnimationGroupProperty {
    MARVEL_ANIM_NORMAL, MARVEL_ANIM_NORMAL2, MARVEL_ANIM_MOVING,
    MARVEL_ANIM_MOVING2, MARVEL_ANIM_AERIAL, MARVEL_ANIM_AERIAL2
} MarvelOriginalAttackAnimationGroupProperty;
typedef enum MarvelOriginalAttackAnimationIDProperty {
    MARVEL_ANIM_START, MARVEL_ANIM_LOOP, MARVEL_ANIM_RECOVERY
} MarvelOriginalAttackAnimationIDProperty;

typedef struct MarvelOriginalAttackAnimationInfoOps {
    void *ctx;
    const MarvelOriginalCharacterStartAttackOps *shared;
    bool (*owns_animation_info_body)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartRef,int32_t);
    bool (*owns_loop_duration_body)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartRef);
    bool (*group)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalAttackAnimationGroupProperty,MarvelOriginalCharacterStartRef *);
    bool (*animation_id)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalAttackAnimationIDProperty,MarvelOriginalCharacterStartRef *);
    bool (*id_string)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartRef *);
    bool (*loop_setting)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,int32_t *);
    bool (*id_source)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartRef *);
    bool (*id_source_data)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartRef *);
    bool (*set_id_source)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartRef);
    bool (*set_id_source_data)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,MarvelOriginalCharacterStartRef);
    bool (*get_anim_id)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,int32_t *);
    bool (*animation_duration)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,int32_t,float *);
    bool (*loop_repeat_count)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,int32_t *);
    bool (*loop_duration)(void *,const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef,float *);
} MarvelOriginalAttackAnimationInfoOps;

/* #861 actual shared group method, Nullable<Single> result. A genuine
 * absent value differs from C false (callback unavailable/failed). */
bool marvel_original_attack_animation_group_get_loop_duration(const MarvelOriginalAttackAnimationInfoOps *,
    const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef group,MarvelOriginalCharacterStartRef animator,MarvelOriginalAttackNullableFloat *);
bool marvel_original_character_get_attack_animation_info(const MarvelOriginalAttackAnimationInfoOps *,
    const MarvelOriginalCharacterStartCall *,MarvelOriginalCharacterStartRef animator,MarvelOriginalCharacterStartRef attack,int32_t flags,MarvelOriginalAttackAnimationInfo *);
#endif
