#ifndef MARVEL_STAGE01_SOURCE_PLAYERS_H
#define MARVEL_STAGE01_SOURCE_PLAYERS_H
#include "marvel_stage01_character_info.h"
#include "marvel_stage01_selected_template_provider.h"
#include <stdint.h>

enum { MARVEL_SOURCE_MAX_CHARACTERS=64, MARVEL_SOURCE_MAX_PLAYERS=4, MARVEL_SOURCE_HERO_LIMIT=2 };
typedef struct MarvelSourceCharacterCatalog {
    uint64_t manager,content_owner;
    const MarvelStage01CharacterInfo *rows[MARVEL_SOURCE_MAX_CHARACTERS];
    size_t count;
    bool sealed,failed;
} MarvelSourceCharacterCatalog;
/* Original CharacterManager ctor #1099 / recursive AddCharactersInFolder
 * #1106: only nonnull loaded, !Disabled entries; ascending ListPriority
 * (#11067). Original Game.exe.config targets .NET4.7; 15 rows fall
 * within the runtime ArraySortHelper insertion-sort partition (<=16),
 * so equal keys retain actual DirectoryInfo enumeration order.
 * Product must provide COMPLETE actual ordered folder inventory, not a
 * subset, alphabetical guess, or recommendation order. */
bool marvel_source_character_catalog_load(MarvelSourceCharacterCatalog *,uint64_t manager,uint64_t content,
    const MarvelStage01CharacterInfo *const *,size_t,
    bool (*owns_complete_folder)(void *,uint64_t,uint64_t,const MarvelStage01CharacterInfo *const *,size_t),
    void *);
typedef struct MarvelSourceHero {
    uint64_t id,owner;
    int32_t character_index,palette_index,hp,hp_to_recover,max_hp,energy,max_energy,ammo,max_ammo;
    float energy_cost,energy_regen_timer,ammo_refill_cooldown;
    bool disabled;
} MarvelSourceHero;
typedef struct MarvelSourcePlayer {
    uint64_t id,controller,save,join_visit;
    unsigned player_id,current_hero,hero_limit;
    bool local,started,live,just_swapped;
    int32_t score,combo_points,longest_streak,enemies_defeated,jumps,dodges,blocks,parries;
    float time_sprinting,combo_points_expiration_timer;
    int32_t damage_taken,pickups,swaps,power_attacks;
    MarvelSourceHero heroes[MARVEL_SOURCE_HERO_LIMIT];
} MarvelSourcePlayer;
typedef struct MarvelSourcePlayerOps {
    void *ctx;
    bool (*owns_catalog)(void *,const MarvelSourceCharacterCatalog *);
    /* Actual source PlayerManager.AddPlayer local normal-device visit,
     * with actual available PlayerID, reset controller, loaded/marked save,
     * and actual reached source context. The provider must not reserve IDs
     * in an unrelated frontend/stock player array. */
    bool (*owns_join)(void *,uint64_t visit,unsigned player_id,uint64_t controller,uint64_t save);
    bool (*player_added_message)(void *,const MarvelSourcePlayer *);
    bool (*read_settings)(void *,unsigned *max_players,unsigned *hero_limit,int32_t *starting_hp,int32_t *energy_per_bar);
    bool (*read_game_mode)(void *,unsigned *);
    /* Actual Game Save HeroInfo.GetRankRewardCount (type1/2); true zero
     * includes genuinely absent/non-GameSave case according to original. */
    bool (*read_rank_rewards)(void *,uint64_t save,int32_t character_index,int32_t *hp,int32_t *energy);
    bool (*energy_bar_filled)(void *,const MarvelSourcePlayer *);
    bool (*write_player_packet10)(void *,const MarvelSourcePlayer *);
    bool (*read_earlier_spawn_view)(void *,uint64_t scene,uint64_t participant,MarvelStage01EarlierSpawnView *);
    bool (*read_default_template)(void *,MarvelCookedBytes *);
    bool (*resolve_template_identity)(void *,uint64_t character,MarvelCookedBytes key,bool beyond,uint64_t *);
} MarvelSourcePlayerOps;
typedef struct MarvelSourcePlayerManager {
    uint64_t id,*serial,last_join;
    const MarvelSourceCharacterCatalog *catalog;
    const MarvelSourcePlayerOps *ops;
    MarvelSourcePlayer rows[MARVEL_SOURCE_MAX_PLAYERS];
    size_t count;
    MarvelStage01SelectedTemplateOwner selected;
    MarvelStage01CharacterInfoOwner characters;
    bool failed;
} MarvelSourcePlayerManager;
bool marvel_source_players_init(MarvelSourcePlayerManager *,uint64_t manager,uint64_t *durable_serial,
    const MarvelSourceCharacterCatalog *,const MarvelSourcePlayerOps *);
bool marvel_source_players_add_local(MarvelSourcePlayerManager *,uint64_t join_visit,unsigned player_id,
    uint64_t controller,uint64_t save,MarvelSourcePlayer **);
/* Actual source AddPlayer #10310: SetReady then MarkSaveUsed before
 * virtual Reset, insertion, message3. Older scoped fixture API can
 * retain its existing checked precondition instead of this live route. */
bool marvel_source_players_add_local_ordered(MarvelSourcePlayerManager *,uint64_t join_visit,unsigned player_id,
    uint64_t controller,uint64_t save,bool (*before_reset)(void *,MarvelSourcePlayer *),void *,MarvelSourcePlayer **);
MarvelSourcePlayer *marvel_source_player(MarvelSourcePlayerManager *,uint64_t participant);
const MarvelStage01CharacterInfo *marvel_source_player_character(const MarvelSourcePlayerManager *,const MarvelSourcePlayer *,unsigned slot);
/* Source property, invoked ONLY from reached Panel.SelectCharacter (normal
 * input), not user auto-selection. Invalid indexes preserve original null
 * getter behavior but are never admitted by live panel confirm. */
bool marvel_source_hero_set_character(MarvelSourcePlayerManager *,MarvelSourcePlayer *,unsigned slot,int32_t index);
bool marvel_source_player_start_game(MarvelSourcePlayerManager *,MarvelSourcePlayer *);
bool marvel_source_player_start_level(MarvelSourcePlayerManager *,MarvelSourcePlayer *);
bool marvel_source_hero_health(MarvelSourcePlayerManager *,uint64_t participant,uint64_t hero,int32_t *hp,int32_t *recover,int32_t *max);
bool marvel_source_hero_set_health(MarvelSourcePlayerManager *,uint64_t participant,uint64_t hero,int32_t hp,int32_t recover);
#endif
