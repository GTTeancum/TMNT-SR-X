#ifndef MARVEL_ORIGINAL_PLAYER_INIT_TAIL_H
#define MARVEL_ORIGINAL_PLAYER_INIT_TAIL_H
#include "marvel_original_animator_play_request.h"
#include "marvel_original_combat_ring_constructor.h"
#include "marvel_original_attack_list_lookup.h"
typedef enum MarvelOriginalPlayerInitTailLiteral {
    MARVEL_PLAYER_GRAB_REACTION_MENU, MARVEL_PLAYER_GRAB_REACTION_BUTTON,
    MARVEL_PLAYER_THROWN_ON_OTHERS_ATTACK
} MarvelOriginalPlayerInitTailLiteral;
typedef struct MarvelOriginalPlayerInitTailOps {
    void *ctx;
    const MOOriginalCombatRingConstructorOps *ring;
    const MarvelOriginalAnimatorQueryOps *animator_query;
    const MOOriginalAttackLookupOps *attack_lookup;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Exact completed R200 logical source occurrence; requires preceding
     * prefix/Animator chain, not independent isolated source marker. */
    bool (*completed_flash_definitions)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*same_player)(void *,const MarvelOriginalAnimatedObjectCall *,MOJumpActor **);
    bool (*new_combat_ring)(void *,const MarvelOriginalAnimatedObjectCall *,MOCombatRing **);
    bool (*claim_ring_constructor)(void *,const MarvelOriginalAnimatedObjectCall *,MOCombatRing *,MOJumpActor *,const MOOriginalCombatRingConstructorOps *,const MORingConstructorOccurrence **);
    bool (*store_combat_ring)(void *,const MarvelOriginalAnimatedObjectCall *,MOCombatRing *);
    bool (*context_manager)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*editor_mode)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*hero_swap_trail)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*animator_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorCall *);
    bool (*has_indexed_shader)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
    /* Complete actual #2349 Trail.Init uses original shader/filter
     * owner; not implemented as a synthetic no-op. */
    bool (*trail_init)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool);
    bool (*literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerInitTailLiteral,MarvelOriginalAnimatorRef *);
    /* Actual ContextManager #20055 LoadContent<GameMenu>(path,true,false)
     * source owner; may return null. No load implementation here. */
    bool (*load_game_menu)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,bool,bool,MarvelOriginalAnimatorRef *);
    bool (*store_grab_hud)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*grab_hud)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*get_menu_object_by_name)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*cast_menu_text_control)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*store_grab_button)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*menu_init_complete)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*menu_reset_complete)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*attack_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*attack_lookup_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MOAttackLookupCall *);
    bool (*cast_player_attack_stats)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*store_thrown_attack)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
} MarvelOriginalPlayerInitTailOps;
bool marvel_original_player_init_tail(const MarvelOriginalPlayerInitTailOps *,const MarvelOriginalAnimatedObjectCall *);
/* Exact literal-return Game.exe AttackList.AddReloadableAssetUser #893. */
bool marvel_original_attack_list_add_reloadable_asset_user(const MarvelOriginalPlayerInitTailOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
