#ifndef MARVEL_ORIGINAL_PLAYER_RETIRE_RELOAD_HOOK_H
#define MARVEL_ORIGINAL_PLAYER_RETIRE_RELOAD_HOOK_H
#include "marvel_original_animation_metadata_init.h"
#include "marvel_original_animator_play_request.h"

/* Original generic Player/WebUsingPlayer source uninit and typed asset
 * notification hook. Existing Character source parent must be complete;
 * no actual reload, I/O, live actor, renderer/audio or activation. */
typedef enum MarvelOriginalPlayerAnimatorField {
    MARVEL_PLAYER_SPECIAL_HUD_ANIMATOR, MARVEL_PLAYER_SPAWN_ID_ANIMATOR,
    MARVEL_PLAYER_SWAP_OUT_FX, MARVEL_PLAYER_SWAP_IN_FX,
    MARVEL_WEB_PULL_TIP_ANIMATOR
} MarvelOriginalPlayerAnimatorField;
typedef struct MarvelOriginalPlayerRetireOps {
    void *ctx;
    const MarvelOriginalAnimatorInitOps *animator; /* R183 exact #16899 */
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Exact complete original Character.Uninit #5364 on same Player
     * receiver. A partial Character source-scope receipt is insufficient. */
    bool (*character_uninit)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*damage_taker)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*set_damage_taker_health_stat)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
    bool (*player_animator_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerAnimatorField,MarvelOriginalAnimatorRef *);
    bool (*animator_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatorCall *);
    bool (*grab_reaction_hud)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*menu_uninit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*store_grab_reaction_hud)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*active_scene)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*current_camera)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*remove_camera_target)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
    bool (*web_pull_rope_component)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Actual original Character.RemoveComponent #5367, nullable input
     * preserved, external Character owner. */
    bool (*remove_character_component)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    /* Source Type.GetTypeFromHandle(AttackList type token), not name
     * comparison or inferred asset type. */
    bool (*attack_list_type)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*type_equality)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,bool *);
    bool (*setup_attacks_virtual)(void *,const MarvelOriginalAnimatedObjectCall *);
} MarvelOriginalPlayerRetireOps;
bool marvel_original_player_uninit(const MarvelOriginalPlayerRetireOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_web_player_uninit(const MarvelOriginalPlayerRetireOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_player_on_asset_reloaded(const MarvelOriginalPlayerRetireOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
bool marvel_original_attack_list_remove_reloadable_asset_user(const MarvelOriginalPlayerRetireOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
