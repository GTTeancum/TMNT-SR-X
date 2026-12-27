#ifndef MARVEL_STAGE01_PRODUCT_GLOBAL_DATA_H
#define MARVEL_STAGE01_PRODUCT_GLOBAL_DATA_H
#include "marvel_stage01_source_global_boot_order.h"
#include <SDL_mutex.h>
#include "marvel_stage01_source_input_registry.h"
#include "marvel_stage01_source_save_owner.h"
/* Actual production global typed source ContentManager cache. Stable
 * owned original decoded bytes/epoch shared by real global service owners,
 * not the readonly title/character visual scope. */
typedef struct MarvelStage01ProductGlobalContentOps {
    void *ctx;
    bool (*owns_global_epoch)(void*,uint64_t);
    /* Real source reached global LoadContentAsset occurrence (actual global
     * manager/no current context or source-approved global routing). */
    bool (*owns_global_load)(void*,uint64_t,MarvelCookedBytes canonical);
} MarvelStage01ProductGlobalContentOps;
typedef struct MarvelStage01ProductGlobalFile {
    char key[192];
    MarvelCookedBytes bytes;
    uint8_t sha256[32];
} MarvelStage01ProductGlobalFile;
typedef struct MarvelStage01ProductGlobalContent {
    const MarvelStage01ProductGlobalContentOps *ops;
    SDL_mutex *lock;
    MarvelStage01ProductGlobalFile files[160];
    /* Monotonic exact normalized path index, under the same source
     * cache mutex. Zero means absent; otherwise 1+actual file ordinal. */
    uint16_t key_index[512];
    uint64_t generation;
    size_t count,source_bytes;
    uint8_t window[4096];
    char path[512];
    bool prepared,failed;
} MarvelStage01ProductGlobalContent;
bool marvel_stage01_product_global_content_prepare(MarvelStage01ProductGlobalContent*,const MarvelStage01ProductGlobalContentOps*,uint64_t);
bool marvel_stage01_product_global_content_read(void*,MarvelCookedBytes,size_t,MarvelCookedBytes*);
bool marvel_stage01_product_global_content_owns(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
bool marvel_stage01_product_global_content_retire(MarvelStage01ProductGlobalContent*,void*,bool(*owns_retirement)(void*,const MarvelStage01ProductGlobalContent*));
/* Actual normal source data/service owners. Real native storage and actual
 * source service call/context/MessageSystem/input/network are upstream.
 * Does not accept EULA or choose any player/hero/stage. */
typedef struct MarvelStage01ProductGlobalDataOps {
    void *ctx;
    bool (*owns_source_visit)(void*,MarvelSourceGlobalBootStep);
    /* Original lazy CharacterManager singleton may first construct on
     * actual CharacterManagerPreload worker before source Init. */
    bool (*owns_character_manager_construct)(void*,uint64_t actual_manager);
    bool (*owns_storage)(void*,uint64_t storage,uint64_t generation);
    /* Actual original SettingsSaveGame fresh source ctor/reset/load and
     * default source input fields, native absence independently checked. */
    bool (*owns_fresh_settings)(void*,uint64_t settings,uint64_t generation);
    bool (*owns_controller_visit)(void*,uint64_t controller,uint64_t context,uint64_t visit);
    bool (*owns_controller_tick)(void*,uint64_t controller,uint64_t visit);
    /* Real original PlayerSaves row at reached Paris.LoadAllSaves;
     * original SaveSystem Tick/worker completed native load independently. */
    bool (*owns_initial_player_save_request)(void*,unsigned player,unsigned slot);
    bool (*owns_missing_save_completion)(void*,const MarvelSourceSaveGame*);
    bool (*send_save_done_loading9)(void*,const MarvelSourceSaveGame*);
    bool (*owns_actual_join)(void*,uint64_t visit,unsigned player_id,uint64_t controller,uint64_t save);
    bool (*send_player_added3)(void*,const MarvelSourcePlayer*);
    bool (*read_actual_game_mode)(void*,unsigned*);
    bool (*energy_bar_filled)(void*,const MarvelSourcePlayer*);
    bool (*write_player_packet10)(void*,const MarvelSourcePlayer*);
    bool (*read_earlier_spawn_view)(void*,uint64_t scene,uint64_t participant,MarvelStage01EarlierSpawnView*);
    bool (*resolve_template_identity)(void*,uint64_t character,MarvelCookedBytes key,bool beyond,uint64_t*);
    bool (*read_source_dlc_unlocked)(void*,MarvelCookedBytes,bool*);
    /* Actual MissionSelect accepted source mutation and original
     * Story MainMenu source clear separately, never default override. */
    bool (*owns_stage_selection)(void*,const MarvelStageDataObject*);
} MarvelStage01ProductGlobalDataOps;
typedef struct MarvelStage01ProductGlobalData {
    const MarvelStage01ProductGlobalDataOps *ops;
    MarvelStage01ProductGlobalContent *content;
    uint64_t generation,storage,*serial,character_manager,player_manager,settings_identity;
    MarvelCookedBytes engine_source,game_source,menu_source,stage_source;
    MarvelCookedBootEngineSettings engine;
    MarvelCookedBootMenuSettings menu;
    MarvelCookedStage01Globals game;
    int32_t energy_per_bar;
    MarvelStageDataObject stages[64];
    MarvelStageDataCatalogOwner stage_catalog;
    const MarvelStageDataObject *current_stage;
    MarvelNYStoryGlobals story_globals;
    MarvelNYStoryStartup *story;
    char character_keys[64][192];
    MarvelCookedBytes character_source[64];
    MarvelStage01CharacterInfo character[64];
    const MarvelStage01CharacterInfo *ordered[64];
    MarvelCookedRoleField *character_fields[64];
    size_t character_count;
    MarvelSourceCharacterCatalog catalog;
    MarvelSourceSaveSettings save_settings;
    MarvelSourceSaveOwner save;
    struct MarvelProductPlayerSaveRegistry *player_saves;
    MarvelSourceSaveOps save_ops;
    MarvelSourceInputRegistry input;
    MarvelSourceInputRegistryOps input_ops;
    MarvelSourcePlayerManager players;
    MarvelSourcePlayerOps player_ops;
    bool prepared,failed,input_loaded,settings_ready,stage_loaded,characters_loaded,players_constructed,players_ready,save_requested,save_ready,inventory_complete;
} MarvelStage01ProductGlobalData;
/* Exact retained original Engine/Game source from actual global cache.
 * Menu source is separately admitted at the actual original MenuSettings
 * source LoadContent occurrence, authorized by owns_global_load. GameInfo.Init
 * is empty and cannot be used as evidence of this load. */
bool marvel_stage01_product_global_data_prepare(MarvelStage01ProductGlobalData*,const MarvelStage01ProductGlobalDataOps*,
    MarvelStage01ProductGlobalContent*,MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t storage,uint64_t *serial);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_stage01_product_global_menu_source_read(MarvelStage01ProductGlobalData*);
bool marvel_stage01_product_global_menu_source_decode(MarvelStage01ProductGlobalData*);
#endif
bool marvel_stage01_product_global_menu_load(MarvelStage01ProductGlobalData*);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_stage01_product_global_input_source_read(MarvelStage01ProductGlobalData*,unsigned,MarvelCookedBytes*);
bool marvel_stage01_product_global_input_source_decode(MarvelStage01ProductGlobalData*,unsigned,MarvelCookedBytes);
bool marvel_stage01_product_global_input_source_finish(MarvelStage01ProductGlobalData*);
#endif
bool marvel_stage01_product_global_input_load(MarvelStage01ProductGlobalData*);
bool marvel_stage01_product_global_settings_fresh(MarvelStage01ProductGlobalData*,uint64_t actual_settings_id);
bool marvel_stage01_product_global_stage_list(MarvelStage01ProductGlobalData*);
bool marvel_stage01_product_global_character_manager(MarvelStage01ProductGlobalData*,uint64_t actual_manager);
bool marvel_stage01_product_global_players_prepare(MarvelStage01ProductGlobalData*,uint64_t actual_player_manager);
/* Original Paris.LoadAllSaves request only, no synchronous Ready. */
bool marvel_stage01_product_global_prepare_save_ops(MarvelStage01ProductGlobalData*);
bool marvel_stage01_product_global_bind_player_saves(MarvelStage01ProductGlobalData*,struct MarvelProductPlayerSaveRegistry*);
bool marvel_stage01_product_global_save_requests_owns(MarvelStage01ProductGlobalData*);
bool marvel_stage01_product_global_request_save(MarvelStage01ProductGlobalData*);
/* Actual later native SaveSystem completion with real source absence. */
bool marvel_stage01_product_global_load_save(MarvelStage01ProductGlobalData*);
bool marvel_stage01_product_global_ready(const MarvelStage01ProductGlobalData*);
bool marvel_stage01_product_global_owns_catalog(void*,const MarvelSourceCharacterCatalog*);
bool marvel_stage01_product_global_owns_save_catalog(void*,const MarvelSourceCharacterCatalog*,const MarvelStageDataCatalogOwner*,const MarvelSourceSaveSettings*);
bool marvel_stage01_product_global_set_current_stage(void*,const MarvelStageDataObject*);
bool marvel_stage01_product_global_clear_current_stage(void*);
bool marvel_stage01_product_global_read_stage_lock(void*,uint64_t,const MarvelStageDataObject*,bool*);
/* Real original Story native startup uses the exact already-owned global
 * source data and StageList native identities, no duplicate file/cache
 * or actual source Init. Caller retains actual Story buffers/ops. */
bool marvel_stage01_product_global_prepare_story(MarvelStage01ProductGlobalData*,MarvelNYStoryStartup*,
    const MarvelNYStoryOps*,MarvelNYStoryBuffers*);
bool marvel_stage01_product_global_adopt_story(void*,const MarvelNYStoryGlobals*);
bool marvel_stage01_product_global_lookup_confirmed(void*,const MarvelCookedStageRow*,MarvelStage01Id*);
bool marvel_stage01_product_global_commit_story_stage(void*,MarvelStage01Id);
#endif
