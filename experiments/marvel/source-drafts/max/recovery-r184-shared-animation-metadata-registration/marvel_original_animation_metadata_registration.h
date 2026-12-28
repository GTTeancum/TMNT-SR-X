#ifndef MARVEL_ORIGINAL_ANIMATION_METADATA_REGISTRATION_H
#define MARVEL_ORIGINAL_ANIMATION_METADATA_REGISTRATION_H
#include "marvel_original_animation_metadata_init.h"

/* Original logical HitBox.Setup #17004. Literal IDs designate actual
 * original managed ldstr operands, not authored hero or stage names. */
typedef enum MarvelOriginalHitBoxNameLiteral {
    MARVEL_HITBOX_SHIELD, MARVEL_HITBOX_BODY_SHIELD, MARVEL_HITBOX_DODGE,
    MARVEL_HITBOX_INSTANT_KO, MARVEL_HITBOX_BODY_ATTACK, MARVEL_HITBOX_GRAB
} MarvelOriginalHitBoxNameLiteral;
typedef struct MarvelOriginalHitBoxSetupOps {
    void *ctx;
    bool (*owns_body)(void *,const MarvelOriginalAnimationMetadataCall *,unsigned);
    bool (*name)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef *);
    bool (*source_string_literal)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalHitBoxNameLiteral,MarvelOriginalAnimatorRef *);
    bool (*string_equality)(void *,const MarvelOriginalAnimationMetadataCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,bool *);
    bool (*set_box_type)(void *,const MarvelOriginalAnimationMetadataCall *,int32_t);
} MarvelOriginalHitBoxSetupOps;
bool marvel_original_hitbox_setup(const MarvelOriginalHitBoxSetupOps *,const MarvelOriginalAnimationMetadataCall *);

/* Original Animator2d animation set path registration. Existing actual
 * typed loader must supply data; no texture/format/renderer here. */
typedef struct MarvelOriginalAnimatorPathOps {
    void *ctx;
    const MarvelOriginalAnimatorDataLifecycleOps *lifecycle; /* R181 */
    bool (*owns_body)(void *,const MarvelOriginalAnimatorCall *,unsigned);
    bool (*audio_message_enabled)(void *,const MarvelOriginalAnimatorCall *,bool *);
    bool (*set_audio_message_enabled)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*store_animation_set_path)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
    bool (*animation_set_path)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
    bool (*string_is_null_or_empty)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,bool *);
    /* Original #16991 Animator2dData.Load(owner=actual Animator as
     * IReloadableAssetUser,path,isReload), source-typed nullable result.
     * Genuine external provider, no guessed metadata or loaded asset. */
    bool (*load_typed_animation_data)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,bool,MarvelOriginalAnimatorRef *);
} MarvelOriginalAnimatorPathOps;
bool marvel_original_animator_load_animation_data(const MarvelOriginalAnimatorPathOps *,const MarvelOriginalAnimatorCall *,bool,MarvelOriginalAnimatorRef *);
bool marvel_original_animator_set_animation_set_path(const MarvelOriginalAnimatorPathOps *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
#endif
