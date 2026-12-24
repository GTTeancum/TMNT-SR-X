#ifndef MARVEL_STAGE01_SOURCE_GLOBAL_BOOT_ORDER_H
#define MARVEL_STAGE01_SOURCE_GLOBAL_BOOT_ORDER_H
#include "marvel_stage01_source_boot_frontend.h"
#include "cooked_boot_settings.h"
/* Actual Paris.Initialize/StartInit source ordered owner. Every reached
 * component must return a genuine source/native registry receipt; no
 * fixture global boot or bypass of actual platform/services. */
typedef enum MarvelSourceGlobalBootStep {
    MARVEL_GLOBAL_ENGINE_INITIALIZE,MARVEL_GLOBAL_STATS_ADD,MARVEL_GLOBAL_STATS_INIT,
    MARVEL_GLOBAL_RENDERER_INIT,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT,MARVEL_GLOBAL_APPLY_DISPLAY_FILTER,MARVEL_GLOBAL_DLC_INIT,
    MARVEL_GLOBAL_LEADERBOARDS,MARVEL_GLOBAL_ANALYTICS_INIT,MARVEL_GLOBAL_NETWORK_MESSAGE_INIT,MARVEL_GLOBAL_GAMEINFO_INIT,
    MARVEL_GLOBAL_PRELOADED_NAMES,MARVEL_GLOBAL_LOC_INIT,MARVEL_GLOBAL_ASSET_PACKS_CREATE,MARVEL_GLOBAL_ASSET_PACKS_ENABLE,
    MARVEL_GLOBAL_DEBUG_ASSET_PACKS,MARVEL_GLOBAL_DEFAULT_ASSET_PACKS,MARVEL_GLOBAL_TEXT_LANGUAGE_PACK,MARVEL_GLOBAL_VO_LANGUAGE_PACK,
    MARVEL_GLOBAL_DEBUG_LEVEL_MENU,MARVEL_GLOBAL_DEBUG_SAVE_MENU,MARVEL_GLOBAL_DEBUG_NETWORK_MENU,
    MARVEL_GLOBAL_ANIMATION_MESSAGE_INIT,MARVEL_GLOBAL_CHEAT_MENU,MARVEL_GLOBAL_PARIS_CHEATS,MARVEL_GLOBAL_DEBUG_STATS,
    MARVEL_GLOBAL_PLATFORM_INIT,MARVEL_GLOBAL_CURSOR,MARVEL_GLOBAL_FONTS,MARVEL_GLOBAL_PRELOAD_START,MARVEL_GLOBAL_STAGE_LIST,
    MARVEL_GLOBAL_INITIAL_CONTEXT,
    MARVEL_GLOBAL_VALIDATE_ACHIEVEMENTS,MARVEL_GLOBAL_ADD_ACHIEVEMENT_ROWS,MARVEL_GLOBAL_ACHIEVEMENTS_INIT,
    MARVEL_GLOBAL_MULTI_SAVE_ACHIEVEMENT_INIT,MARVEL_GLOBAL_MULTI_SAVE_REQUEST_LOAD,
    MARVEL_GLOBAL_ADD_GAME_PACKETS,MARVEL_GLOBAL_NETWORK_CHANNELS,MARVEL_GLOBAL_IAP_INIT,MARVEL_GLOBAL_PRIORITY_LIST,
    MARVEL_GLOBAL_ATTACK_LIST,MARVEL_GLOBAL_SPAWN_SEQUENCE_LIST,MARVEL_GLOBAL_CHARACTER_MANAGER,
    MARVEL_GLOBAL_LOAD_ALL_SAVES,MARVEL_GLOBAL_BOOT_COUNT
} MarvelSourceGlobalBootStep;
typedef struct MarvelSourceGlobalBootOps {
    void *ctx;
    bool (*owns_original_settings)(void*,MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t generation);
    /* Full actual reached source operation and independently actual
     * source/native ownership receipt. For ADD_ACHIEVEMENT_ROWS preserve
     * source enumeration order; debug/language packs actual source manager
     * owns the source records or proves genuinely absent pack. */
    bool (*visit)(void*,MarvelSourceGlobalBootStep,uint64_t *actual_receipt);
    bool (*owns_step)(void*,MarvelSourceGlobalBootStep,uint64_t actual_receipt);
    /* Actual EngineSettings.HasOnlineMultiplayer and GameInfo.DebugAssetPackPaths,
     * not inferred from offline product or default assets. */
    bool (*read_original_boot_branches)(void*,bool *has_online,size_t *debug_pack_count);
    bool (*read_actual_asset_packs_enabled)(void*,bool*);
    /* Actual ContextManager.StartPreLoadingGlobalAssets worker/bitset. */
    bool (*read_actual_preload_state)(void*,unsigned*);
    /* Actual stable global source ownership epoch remains alive across
     * context transitions; no passage from isolated diagnostic boot. */
    bool (*owns_live_boot_epoch)(void*,uint64_t generation);
} MarvelSourceGlobalBootOps;
typedef struct MarvelSourceGlobalBootOrder {
    const MarvelSourceGlobalBootOps *ops;
    MarvelSourceBootFrontendFields fields;
    MarvelCookedBootEngineSettings engine_fields;
    MarvelCookedBytes engine,game;
    uint64_t generation,receipts[MARVEL_GLOBAL_BOOT_COUNT];
    unsigned visits;
    bool prepared,failed,initial_request_reached,initializing,initialized,start_returned,queue_in_flight;
} MarvelSourceGlobalBootOrder;
bool marvel_source_global_boot_prepare(MarvelSourceGlobalBootOrder*,const MarvelSourceGlobalBootOps*,MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t generation);
bool marvel_source_global_boot_start(MarvelSourceGlobalBootOrder*);
bool marvel_source_global_boot_finish_init(MarvelSourceGlobalBootOrder*,bool *finished_this_visit);
/* Initial native ContextManager request is reached at exact StartInit
 * position, before achievement/combat/character tail. Native loader may
 * start only after StartInit returned; not merely from queued prefix. */
bool marvel_source_global_boot_owns(void*,const MarvelSourceBootFrontendFields*,MarvelCookedBytes engine,uint64_t generation);
bool marvel_source_global_boot_loader_allowed(const MarvelSourceGlobalBootOrder*);
#endif
