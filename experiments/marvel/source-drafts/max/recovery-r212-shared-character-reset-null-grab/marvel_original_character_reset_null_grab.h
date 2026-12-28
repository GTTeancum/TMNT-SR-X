#ifndef MARVEL_ORIGINAL_CHARACTER_RESET_NULL_GRAB_H
#define MARVEL_ORIGINAL_CHARACTER_RESET_NULL_GRAB_H
#include "marvel_original_animator_play_request.h"

/* Exact shared #5384 only supplied null branch. Real retained source
 * references/diagnostic ownership; never creates a grab or network send. */
typedef struct MarvelOriginalCharacterNullGrabOps {
    void *ctx;
    bool (*owns_null_set_grab_target)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*grab_target)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Original Assert.Throw(true,"Already has a grab target.") reached
     * even with null argument. No invented diagnostic/no-op. */
    bool (*assert_existing_target)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*grab_instigator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*isinst_player)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*player_info)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*is_local_player)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
    /* Exact #9348 retained backing field setter only, no transmission. */
    bool (*set_force_network_sync)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    /* Actual virtual Character.set_GrabInstigator null on existing target. */
    bool (*set_grab_instigator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
    bool (*set_grab_target_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
} MarvelOriginalCharacterNullGrabOps;
bool marvel_original_character_set_grab_target_null(const MarvelOriginalCharacterNullGrabOps *,const MarvelOriginalAnimatedObjectCall *);

typedef enum MarvelOriginalThrownNullableField {
    MARVEL_RESET_THROWN_HORIZONTAL_IMPULSE,MARVEL_RESET_THROWN_VERTICAL_IMPULSE,MARVEL_RESET_THROWN_DEPTH_IMPULSE
} MarvelOriginalThrownNullableField;
typedef enum MarvelOriginalCharacterResetGrabRefField {
    MARVEL_RESET_GRAB_INSTIGATOR,MARVEL_RESET_LAST_GRAB_INSTIGATOR,
    MARVEL_RESET_STAGGER_INSTIGATOR,MARVEL_RESET_SYNCED_THROWN_REACTION_INSTIGATOR,
    MARVEL_RESET_SYNCED_REACTION_TARGET,MARVEL_RESET_REACTION_DAMAGE,MARVEL_RESET_SLOWED_FX,
    MARVEL_RESET_COSMIC_HOLD_FX,MARVEL_RESET_BURNING_FX
} MarvelOriginalCharacterResetGrabRefField;
typedef enum MarvelOriginalCharacterResetGrabBoolField {
    MARVEL_RESET_IS_THROWN_BY_OPPONENT,MARVEL_RESET_CAN_FRIENDLY_FIRE,
    MARVEL_RESET_CAN_BE_MOVED_BY_CLIENT_ATTACK,MARVEL_RESET_WAS_STATE_INTERRUPTED
} MarvelOriginalCharacterResetGrabBoolField;
typedef struct MarvelOriginalCharacterResetNullGrabOps {
    void *ctx;
    const MarvelOriginalCharacterNullGrabOps *grab;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Actual R211 completed same initialized source occurrence. */
    bool (*completed_reaction_reset)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*clear_nullable_thrown_impulse)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalThrownNullableField);
    bool (*clear_nullable_bounce_factor)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*store_ref)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCharacterResetGrabRefField,MarvelOriginalAnimatorRef);
    bool (*store_bool)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCharacterResetGrabBoolField,bool);
} MarvelOriginalCharacterResetNullGrabOps;
/* Exact #5379 [0220,02b2) only. No actual grab, physics or collision. */
bool marvel_original_character_reset_null_grab(const MarvelOriginalCharacterResetNullGrabOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
