#ifndef MARVEL_ORIGINAL_PLAYER_CONSTRUCTOR_FIELDS_TAIL_H
#define MARVEL_ORIGINAL_PLAYER_CONSTRUCTOR_FIELDS_TAIL_H
#include "marvel_original_animation_constructors.h"
#include "marvel_original_player_init_flash_definitions.h"

/* Actual original pre-base logical constructors. No flash frames, sound,
 * resources, replication traffic or live actor. */
typedef enum MarvelOriginalPlayerCtorColor {
    MARVEL_CTOR_WHITE,MARVEL_CTOR_MEDIUM_PURPLE,MARVEL_CTOR_MAGENTA,
    MARVEL_CTOR_LIME_GREEN,MARVEL_CTOR_TRANSPARENT
} MarvelOriginalPlayerCtorColor;
typedef enum MarvelOriginalPlayerCtorTailField {
    MARVEL_CTOR_SPECIAL_PRESS_FLASH,MARVEL_CTOR_SPECIAL_TEAM_READY_FLASH,
    MARVEL_CTOR_SPECIAL_SOLO_ACTIVATED_FLASH,MARVEL_CTOR_SPECIAL_TEAM_ACTIVATED_FLASH,
    MARVEL_CTOR_SPECIAL_HUD_ANIMATOR,MARVEL_CTOR_PASSIVE_START_SOUND,
    MARVEL_CTOR_PASSIVE_ATTACK_SOUND,MARVEL_CTOR_PASSIVE_EXPIRED_SOUND,
    MARVEL_CTOR_PLAYER_REPLICATION
} MarvelOriginalPlayerCtorTailField;
typedef struct MarvelOriginalPlayerReplicationCtorOps {
    void *ctx;
    /* Real PlayerReplication #9822 → nonvirtual CharacterReplication
     * #5580 ctor on same actual object. */
    bool (*owns_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*new_bool_array)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalAnimatorRef *);
    bool (*store_replicate_homing_data)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*object_ctor)(void *,const MarvelOriginalAnimatedObjectCall *);
} MarvelOriginalPlayerReplicationCtorOps;
bool marvel_original_character_replication_ctor(const MarvelOriginalPlayerReplicationCtorOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_player_replication_ctor(const MarvelOriginalPlayerReplicationCtorOps *,const MarvelOriginalAnimatedObjectCall *);

typedef struct MarvelOriginalPlayerCtorFieldsTailOps {
    void *ctx;
    const MarvelOriginalAnimatorConstructorOps *animator; /* R186 */
    const MarvelOriginalPlayerReplicationCtorOps *replication;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Exact prior R204 source receipt for same original ctor visit. */
    bool (*completed_prefix)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerCtorColor,MarvelOriginalPlayerFlashColor *);
    bool (*with_alpha)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerFlashColor,float,MarvelOriginalPlayerFlashColor *);
    /* Actual #17974/#17976 source definition providers, no physical FX. */
    bool (*create_lerp)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalPlayerFlashColor,MarvelOriginalPlayerFlashColor,float,float,float,MarvelOriginalAnimatorRef *);
    bool (*create_pulse)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalPlayerFlashColor,float,float,float,float,int32_t,MarvelOriginalAnimatorRef *);
    bool (*store_ref)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerCtorTailField,MarvelOriginalAnimatorRef);
    bool (*reserve_hud_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorCall *);
    bool (*store_can_interrupt_special_after_hit)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    /* Actual SoundID default ctor #20431, base #9166/#9156 complete.
     * Only source logical ID, no sound or playback. */
    bool (*new_sound_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerCtorTailField,MarvelOriginalAnimatorRef *);
    bool (*store_custom_flash_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerFlashColor);
    bool (*reserve_replication)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
    /* Real source allocation/constructor owner qualifies new reference,
     * distinct from all twelve earlier R204 source child refs. Not an
     * extra original gameplay operation. */
    bool (*owns_new_child)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerCtorTailField,MarvelOriginalAnimatorRef);
} MarvelOriginalPlayerCtorFieldsTailOps;
bool marvel_original_player_constructor_fields_tail(const MarvelOriginalPlayerCtorFieldsTailOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
