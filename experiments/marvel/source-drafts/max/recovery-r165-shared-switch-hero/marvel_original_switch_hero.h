#ifndef MARVEL_ORIGINAL_SWITCH_HERO_H
#define MARVEL_ORIGINAL_SWITCH_HERO_H

#include "marvel_original_hero_swap_request.h"

/* Original Player.SwitchHero #9759, get_TeamSwapTarget #9434 and
 * ValidateTeamSwapTarget #9758. Reuse genuine PlayerInfo/scene/audio
 * callbacks from the shared #9760/#9756 contract. No direct roster write,
 * new Player allocation, native packet encoding or input created here. */
typedef struct MarvelOriginalSwitchHeroOps {
    void *ctx;
    const MarvelOriginalHeroSwapOps *swap;
    bool (*grab_instigator)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    /* Actual Enemy cast of the second original GrabInstigator reference.
     * Null stays null, wrong actual type fails. */
    bool (*cast_enemy)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    bool (*retained_team_swap_target)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*target_position_z)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,float *);
    bool (*target_visible)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,bool *);
    /* Actual original PlayerInfo property setters on the same object,
     * not an independent local roster mutation. */
    bool (*set_current_hero_index)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t);
    bool (*set_just_swapped)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,bool);
    /* Qualifies exact source Scene.Players PlayerInfo/index member and
     * target fixed HeroInfo/allocation, not a substituted body. */
    bool (*owns_activation_target)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef,int32_t);
    bool (*hero_swap_exit_sound)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    bool (*menu_settings)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*player_hero_swap_sound)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    /* Real resolved source Activate on target Player, old actual Player,
     * validated nullable Enemy target, original TeamHelp integer. */
    bool (*activate)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef target,
                     MarvelOriginalEnergyRef old_player,MarvelOriginalEnergyRef enemy,int32_t team_help);
    bool (*hud_on_player_switch_hero)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef);
    bool (*remote_role)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t *);
    /* Actual original role4 source message object and Actor.SendMessage.
     * No network/packet implementation here; unavailable provider fails. */
    bool (*new_int_network_extra)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t,MarvelOriginalEnergyRef *);
    bool (*send_actor_message)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef receiver,
        MarvelOriginalEnergyRef sender,int32_t,MarvelOriginalEnergyRef,bool,bool);
} MarvelOriginalSwitchHeroOps;

/* True = actual source method completed. Nullable target result stays
 * explicitly null. False = failed/unavailable, not a source negative
 * result or authorization to retry partially applied effects. */
bool marvel_original_player_get_team_swap_target(const MarvelOriginalSwitchHeroOps *,
    const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
bool marvel_original_player_validate_team_swap_target(const MarvelOriginalSwitchHeroOps *,
    const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef target,MarvelOriginalEnergyRef *);
/* Actual originally reached new index/flags supplied by caller (#9760
 * ordinary true,0; KO/recovery false,7 distinct). After same PlayerInfo
 * setters, outgoing actor's fixed HeroInfo/CharacterInfo remain its own.
 * Every provider must preserve that lease through actual index mutation. */
bool marvel_original_player_switch_hero(const MarvelOriginalSwitchHeroOps *,
    const MarvelOriginalPlayerEnergyCall *,int32_t index,bool play_exit_sounds,int32_t team_help);

#endif
