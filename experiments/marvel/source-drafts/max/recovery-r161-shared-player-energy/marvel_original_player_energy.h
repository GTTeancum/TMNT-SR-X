#ifndef MARVEL_ORIGINAL_PLAYER_ENERGY_H
#define MARVEL_ORIGINAL_PLAYER_ENERGY_H

#include <stdbool.h>
#include <stdint.h>

/* Source Player.HasEnergyRequired #9721 / TryConsumeEnergy #9722.
 * The caller supplies one genuinely reached, retained actor occurrence.
 * IDs are opaque source-owner references, not new allocations or indices.
 * CharacterInfo may genuinely be null. No Stage01, seat, character, or
 * action identity is embedded here. */
typedef uint64_t MarvelOriginalEnergyRef;
typedef struct MarvelOriginalPlayerEnergyCall {
    MarvelOriginalEnergyRef actor, fixed_hero, player_info, character_info;
    uint64_t source_visit;
} MarvelOriginalPlayerEnergyCall;

typedef struct MarvelOriginalPlayerEnergyOps {
    void *ctx;
    /* Qualification, not an original getter: same actual actor, retained
     * HeroInfo/PlayerInfo/CharacterInfo and current occurrence. Every
     * subsequent callback must preserve/check that lease and exact receiver;
     * false means unavailable/failed, never source boolean false. */
    bool (*owns_call)(void *,const MarvelOriginalPlayerEnergyCall *);
    bool (*authority)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*spawn_dropping_in)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*current_hero)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*hero_energy)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    bool (*hero_energy_factor)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,float *);
    /* Invoke the actual source property setters (not a copied field write).
     * Energy setter #110 owns MaxEnergy clamp, bar count and conditional
     * message39. HP setter #102 owns its MaxHP clamp. */
    bool (*set_hero_energy)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t);
    bool (*hero_hp)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    bool (*set_hero_hp)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t);
    bool (*game_settings)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*old_school_super_cost)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    bool (*custom_game_config)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*custom_is_active)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int,bool *);
    bool (*status_effect_list)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*has_status_effect)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int,bool *);
    bool (*cheat_manager)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*cheat_is_active)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int,bool *);
    bool (*current_character)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*audio_manager)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    /* Return exact authored source sound value, including original null or
     * empty value if present. Its opaque representation is caller-owned. */
    bool (*depleted_sound)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    bool (*sound_is_playing)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef,bool *);
    bool (*play_sound)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef,int);
    bool (*current_player_info)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    /* Null Controller is a genuine source result, distinct from callback failure. */
    bool (*player_controller)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    bool (*rumble)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int,float);
    bool (*message_system)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*new_player_message_extra_info)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*set_message_player_info)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef);
    bool (*send_message)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef,int,MarvelOriginalEnergyRef,bool,bool);
} MarvelOriginalPlayerEnergyOps;

typedef enum MarvelOriginalPlayerEnergyResult {
    MARVEL_ORIGINAL_ENERGY_UNAVAILABLE=0,
    MARVEL_ORIGINAL_ENERGY_NO_AUTHORITY,
    MARVEL_ORIGINAL_ENERGY_DROPPING_IN,
    MARVEL_ORIGINAL_ENERGY_INSUFFICIENT,
    MARVEL_ORIGINAL_ENERGY_INFINITE,
    MARVEL_ORIGINAL_ENERGY_CONSUMED,
    MARVEL_ORIGINAL_ENERGY_HP_CONSUMED
} MarvelOriginalPlayerEnergyResult;

/* Return true means the reached original method completed. For HasEnergyRequired
 * the source result is *required. For TryConsumeEnergy, only INFINITE,
 * CONSUMED and HP_CONSUMED represent source true; three rejection outcomes
 * represent source false. A false C return is an unavailable/failed source
 * occurrence (*result UNAVAILABLE), not permission to proceed, substitute
 * another branch, retry already-observed feedback or mutate state elsewhere.
 * The real old-school HP branch is explicit: a missing reached callback fails
 * closed, never falls through to ordinary energy. */
bool marvel_original_player_has_energy_required(const MarvelOriginalPlayerEnergyOps *,
    const MarvelOriginalPlayerEnergyCall *,int32_t cost,bool old_school_allowed,bool *required);
bool marvel_original_player_try_consume_energy(const MarvelOriginalPlayerEnergyOps *,
    const MarvelOriginalPlayerEnergyCall *,int32_t cost,bool old_school_allowed,MarvelOriginalPlayerEnergyResult *);

#endif
