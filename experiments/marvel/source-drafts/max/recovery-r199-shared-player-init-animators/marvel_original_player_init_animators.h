#ifndef MARVEL_ORIGINAL_PLAYER_INIT_ANIMATORS_H
#define MARVEL_ORIGINAL_PLAYER_INIT_ANIMATORS_H
#include "marvel_original_player_retire_reload_hook.h"
#include "marvel_original_animation_metadata_registration.h"
#include "marvel_original_animator_timeline.h"

/* Original Player.Init [0088,0119) only. R198 exact prior completion
 * required; no entire Init claim, loading, playback or actor activation. */
typedef enum MarvelOriginalPlayerInitLiteral {
    MARVEL_PLAYER_SPAWN_ANIMATION_SET, MARVEL_PLAYER_SWAP_ANIMATION_SET,
    MARVEL_PLAYER_SWAP_OUT_ANIMATION, MARVEL_PLAYER_SWAP_IN_ANIMATION
} MarvelOriginalPlayerInitLiteral;
typedef struct MarvelOriginalPlayerInitAnimatorsOps {
    void *ctx;
    const MarvelOriginalAnimatorPathOps *path; /* R184 */
    const MarvelOriginalAnimatorInitOps *init; /* R183 */
    const MarvelOriginalAnimatorSetterOps *setter; /* R179 name */
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Genuine prior R198 [0000,0088) on this exact original visit, not
     * new Character.Init or a partial parent receipt. */
    bool (*completed_prefix)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*animator_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerAnimatorField,MarvelOriginalAnimatorRef *);
    bool (*game_settings)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*special_hud_animation_set)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerInitLiteral,MarvelOriginalAnimatorRef *);
    bool (*animator_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,unsigned,MarvelOriginalAnimatorCall *);
} MarvelOriginalPlayerInitAnimatorsOps;
bool marvel_original_player_init_animators(const MarvelOriginalPlayerInitAnimatorsOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
