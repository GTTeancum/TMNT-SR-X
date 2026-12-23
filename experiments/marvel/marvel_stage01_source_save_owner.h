#ifndef MARVEL_STAGE01_SOURCE_SAVE_OWNER_H
#define MARVEL_STAGE01_SOURCE_SAVE_OWNER_H
#include "marvel_stage01_source_players.h"
#include "marvel_stage_data_catalog_owner.h"
#include "cooked_game_settings.h"
typedef struct MarvelSourceHeroRank {
    int32_t reward,xp_requirement;
    unsigned fields;
} MarvelSourceHeroRank;
typedef struct MarvelSourceSaveSettings {
    MarvelCookedBytes source;
    MarvelSourceHeroRank ranks[128];
    size_t count;
    bool ready;
} MarvelSourceSaveSettings;
bool marvel_source_save_settings_read(MarvelCookedBytes,MarvelSourceSaveSettings *);
typedef struct MarvelSourceSaveHero {
    uint64_t id,character;
    int32_t total_xp,score;
    bool complete;
    unsigned lock_state;
} MarvelSourceSaveHero;
typedef struct MarvelSourceSaveStage {
    const MarvelStageDataObject *stage;
    bool completed;
} MarvelSourceSaveStage;
typedef struct MarvelSourceSaveGame {
    uint64_t id,generation,storage,owner;
    unsigned player_index,save_slot;
    const MarvelSourceCharacterCatalog *catalog;
    const MarvelSourceSaveSettings *settings;
    const MarvelStageDataCatalogOwner *stages;
    MarvelSourceSaveHero heroes[MARVEL_SOURCE_MAX_CHARACTERS];
    MarvelSourceSaveStage stage[64];
    size_t hero_count,stage_count;
    MarvelCookedBytes last_story_stage,last_stage,player_name;
    bool vibration,is_local,save_disabled,used,request_load,request_save,request_merge,request_delete,loaded,ready,accepted_eula;
} MarvelSourceSaveGame;
typedef struct MarvelSourceSaveOps {
    void *ctx;
    /* Genuine current native storage slot/source save absence observation.
     * Never treat read error, unsupported existing source or corrupt save
     * as fresh default. No original encrypted save/protection inspection. */
    bool (*owns_missing_native_slot)(void *,uint64_t storage,uint64_t generation,unsigned player_index,unsigned save_slot);
    bool (*owns_catalog)(void *,const MarvelSourceCharacterCatalog *,const MarvelStageDataCatalogOwner *,const MarvelSourceSaveSettings *);
    bool (*send_original_done_loading9)(void *,uint64_t actual_save);
    bool (*read_cheat_active)(void *,unsigned source_cheat,bool *);
    bool (*read_original_dlc_unlocked)(void *,MarvelCookedBytes dlc_id,bool *);
} MarvelSourceSaveOps;
typedef struct MarvelSourceSaveOwner {
    const MarvelSourceSaveOps *ops;
    MarvelSourceSaveGame save;
    bool live,failed;
} MarvelSourceSaveOwner;
/* Native absent slot only, actual source constructor/reset/default
 * progression. Does NOT write legal acceptance or a file. Existing
 * source saved data must be independently owned/decoded by future owner. */
bool marvel_source_save_create_new(MarvelSourceSaveOwner *,const MarvelSourceSaveOps *,uint64_t *serial,uint64_t storage,
    uint64_t generation,unsigned player_index,unsigned save_slot,
    const MarvelSourceCharacterCatalog *,const MarvelStageDataCatalogOwner *,const MarvelSourceSaveSettings *);
bool marvel_source_save_mark_used(MarvelSourceSaveOwner *,uint64_t actual_save,uint64_t participant);
bool marvel_source_save_read_ready(MarvelSourceSaveOwner *,uint64_t actual_save,bool *ready,bool *accepted_eula);
bool marvel_source_save_read_story(MarvelSourceSaveOwner *,uint64_t actual_save,bool *progress,MarvelCookedBytes *last);
bool marvel_source_save_hero_locked(MarvelSourceSaveOwner *,uint64_t actual_save,const MarvelStage01CharacterInfo *,bool *);
bool marvel_source_save_stage_locked(MarvelSourceSaveOwner *,uint64_t actual_save,const MarvelStageDataObject *,bool *);
bool marvel_source_save_rank_rewards(MarvelSourceSaveOwner *,uint64_t actual_save,int32_t character_index,int32_t *hp,int32_t *energy);
#endif
