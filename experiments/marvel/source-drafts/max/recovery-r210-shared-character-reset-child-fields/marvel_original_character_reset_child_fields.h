#ifndef MARVEL_ORIGINAL_CHARACTER_RESET_CHILD_FIELDS_H
#define MARVEL_ORIGINAL_CHARACTER_RESET_CHILD_FIELDS_H
#include "marvel_original_animator_play_request.h"
#include "marvel_original_character_start_attack.h" /* R167/R168 */

typedef enum MarvelOriginalCharacterResetChild {
    MARVEL_RESET_FREEZABLE,MARVEL_RESET_PUSHBACK,MARVEL_RESET_SHAKABLE
} MarvelOriginalCharacterResetChild;
typedef enum MarvelOriginalPushbackZeroField {
    MARVEL_PUSHBACK_DIR,MARVEL_PUSHBACK_INITIAL_SPEED,MARVEL_PUSHBACK_LAST_POSITION
} MarvelOriginalPushbackZeroField;
typedef enum MarvelOriginalPushbackBoolField {
    MARVEL_PUSHBACK_IS_MIRRORED,MARVEL_PUSHBACK_CHECK_FOR_MIRROR,MARVEL_PUSHBACK_WAIT_FRAME_FOR_MIRROR
} MarvelOriginalPushbackBoolField;
/* Original retained child logical source methods. No actual displacement,
 * camera, physics or actor execution. */
typedef struct MarvelOriginalCharacterResetChildOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Actual complete #20161 StopFreeze (owner pause/displacement and
     * replication flag source dependencies external). No fake no-op. */
    bool (*stop_freeze_complete)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*store_freeze_ignore_timer)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*store_just_started_freeze)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    /* Original Vector3.Zero and typed Impulse initobj field writes;
     * no invented physics structure, movement or force. */
    bool (*store_pushback_vector3_zero)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPushbackZeroField);
    bool (*clear_pushback_impulse)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*store_pushback_instigator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*store_pushback_bool)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPushbackBoolField,bool);
    bool (*store_pushback_decel_override_timer)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*store_shake_timer)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*shake_owner)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*owner_animation_offset_zero)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*store_shake_direction)(void *,const MarvelOriginalAnimatedObjectCall *,float);
} MarvelOriginalCharacterResetChildOps;
bool marvel_original_freezable_reset(const MarvelOriginalCharacterResetChildOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_pushback_reset(const MarvelOriginalCharacterResetChildOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_shakable_stop_shake(const MarvelOriginalCharacterResetChildOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_shakable_reset(const MarvelOriginalCharacterResetChildOps *,const MarvelOriginalAnimatedObjectCall *);

typedef struct MarvelOriginalCharacterResetChildPhaseOps {
    void *ctx;
    const MarvelOriginalCharacterResetChildOps *child;
    const MarvelOriginalCharacterStartAttackOps *attack; /* existing retained pushback getter */
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*completed_damage_continuation)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*freezable_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*attack_call)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCharacterStartCall *);
    bool (*shakable_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*child_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCharacterResetChild,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatedObjectCall *);
} MarvelOriginalCharacterResetChildPhaseOps;
/* Exact original Character.Reset [014d,016e), no complete Reset. */
bool marvel_original_character_reset_child_fields(const MarvelOriginalCharacterResetChildPhaseOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
