#ifndef MARVEL_ORIGINAL_HERO_SWAP_REQUEST_H
#define MARVEL_ORIGINAL_HERO_SWAP_REQUEST_H

#include "marvel_original_player_energy.h"
#include "marvel_source_input_release.h"

/* Original Game.exe Player.CheckHeroSwap #9760 and
 * HeroReadyForTeamSwapOrHelp #9756. Source callbacks must prove the actual
 * same actor/source visit/fixed HeroInfo and PlayerInfo, with genuine
 * current original object identities, not a selected-index substitute. */
typedef struct MarvelOriginalHeroSwapOps {
    void *ctx;
    const MarvelOriginalPlayerEnergyOps *energy; /* original shared #9722 */
    const MarvelSourceInputReleaseOps *release; /* original shared #19890 */
    bool (*owns_call)(void *,const MarvelOriginalPlayerEnergyCall *);
    bool (*current_player_info)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*hero_limit)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    bool (*current_hero_index)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    /* Actual retained source buffer field; no release simulation. */
    bool (*read_back_buffer)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t,float *);
    bool (*clear_back_buffer)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t);
    bool (*current_controller)(void *,const MarvelOriginalPlayerEnergyCall *,const MarvelSourceReleaseController **);
    bool (*team_swap_action)(void *,const MarvelOriginalPlayerEnergyCall *,const MarvelSourceReleaseController *,const MarvelSourceReleaseActionId **);
    bool (*current_scene)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    /* Actual Scene.HUD read and source MainHUD isinst; zero if not MainHUD. */
    bool (*scene_main_hud)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    bool (*hud_paused)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,bool *);
    bool (*current_cutscene)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*just_swapped)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,bool *);
    bool (*heroes)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    bool (*heroes_count)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    /* Actual source list GetItem, typed actual HeroInfo of this PlayerInfo
     * and index. Check bounds/identity before accessing any native array. */
    bool (*hero_at)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t,MarvelOriginalEnergyRef *);
    bool (*hero_disabled)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,bool *);
    bool (*hero_hp)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    /* Original #94 SlotUsed: CharacterIndex, second CharacterIndex, actual
     * CharacterManager.Characters.Count. Need not assume catalog size. */
    bool (*hero_character_index)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    bool (*character_manager)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*characters)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    bool (*characters_count)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    bool (*active_scene)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*scene_players)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    bool (*scene_player_list)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    /* Actual Scene.Players[PlayerInfo][index] and Player cast: zero may
     * genuinely represent null; wrong type/missing dictionary key fails. */
    bool (*scene_player_at)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t,MarvelOriginalEnergyRef *);
    bool (*owns_target_body)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef target,MarvelOriginalEnergyRef hero,int32_t index);
    bool (*body_active)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,bool *);
    bool (*hero_swap_energy_cost)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    bool (*hero_swap_partner_ko_sound)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    /* Actual #9759 SwitchHero source occurrence on same actor/PlayerInfo.
     * Own exact newly computed index, source typed target allocation and
     * source activation/HUD/audio lifecycle. No direct roster mutation. */
    bool (*switch_hero)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t,bool,int32_t);
} MarvelOriginalHeroSwapOps;

typedef enum MarvelOriginalHeroSwapStatus {
    MARVEL_ORIGINAL_SWAP_UNAVAILABLE=0,
    MARVEL_ORIGINAL_SWAP_NOT_REQUESTED,
    MARVEL_ORIGINAL_SWAP_NOT_READY,
    MARVEL_ORIGINAL_SWAP_ENERGY_REFUSED,
    MARVEL_ORIGINAL_SWAP_SWITCHED
} MarvelOriginalHeroSwapStatus;
typedef struct MarvelOriginalHeroSwapResult {
    MarvelOriginalHeroSwapStatus status;
    MarvelOriginalPlayerEnergyResult energy;
} MarvelOriginalHeroSwapResult;

/* C true means method completed; bool ready is original source result.
 * Invalid list/scene access returns false, never a fabricated source false. */
bool marvel_original_player_hero_ready_for_team_swap_or_help(const MarvelOriginalHeroSwapOps *,
    const MarvelOriginalPlayerEnergyCall *,int32_t index,bool *ready);
/* C true means original #9760 completed; only SWITCHED is source true.
 * C false leaves UNAVAILABLE, not source refusal; partial clear/feedback/
 * energy effects are not rolled back or automatically retried. */
bool marvel_original_player_check_hero_swap(const MarvelOriginalHeroSwapOps *,
    const MarvelOriginalPlayerEnergyCall *,MarvelOriginalHeroSwapResult *);

#endif
