#ifndef MARVEL_PRODUCT_LOCAL_SERVICES_H
#define MARVEL_PRODUCT_LOCAL_SERVICES_H
#include "marvel_stage01_source_global_boot_order.h"
#include "marvel_product_local_network.h"
#include <SDL_mutex.h>
/* Native actual original local platform branches only. No Steam/EOS connection,
 * achievement completion, purchase, analytics post, or online leaderboard. */
typedef struct MarvelProductStatInfo {const char *id; uint8_t source_type;} MarvelProductStatInfo;
typedef struct MarvelProductLocalServicesOps {
 void *ctx;
 bool (*owns_epoch)(void*,uint64_t);
 bool (*owns_reached_step)(void*,MarvelSourceGlobalBootStep);
 bool (*read_steam_initialized)(void*,bool*);
 /* Actual registrations by native ContentManager and full original source
  * inventory, plus actual native original AssetPacks folder lookup.
  * Missing from a handpicked scoped DVD does NOT prove source absence. */
 bool (*source_asset_pack_folder)(void*,bool *archive_exists,bool *native_exists);
 bool (*source_language)(void*,bool voice,const char **actual_name);
 bool (*source_debug_pack_count)(void*,size_t*);
 /* Actual source platform singleton object identity and source no-op leaf
  * target, not merely the boot step number. */
 bool (*owns_target)(void*,MarvelSourceGlobalBootStep,uint64_t*);
 bool (*owns_outer_visit)(void*,MarvelSourceGlobalBootStep,uint64_t);
} MarvelProductLocalServicesOps;
typedef struct MarvelProductLocalServices {
 const MarvelProductLocalServicesOps *ops;
 MarvelProductLocalNetwork *network;
 uint64_t epoch,receipt[MARVEL_GLOBAL_BOOT_COUNT];
 MarvelProductStatInfo stats[19],dummy;
 size_t stat_count,analytics_stack,purchases,leaderboards,loaded_packs,enabled_packs;
 SDL_sem *analytics_gate;
 SDL_mutex *analytics_lock;
 const char *text_language,*voice_language;
 bool prepared,failed,stats_initialized,stats_ready,can_update_stats,
 analytics_initialized,leaderboards_initialized,asset_packs_created,asset_packs_enabled,packs_checked,
 pack_should_reload,iap_initialized,iap_needs_refresh;
} MarvelProductLocalServices;
bool marvel_product_local_services_prepare(MarvelProductLocalServices*,const MarvelProductLocalServicesOps*,MarvelProductLocalNetwork*,uint64_t);
bool marvel_product_local_services_visit(void*,MarvelSourceGlobalBootStep,uint64_t*);
bool marvel_product_local_services_owns(void*,MarvelSourceGlobalBootStep,uint64_t);
bool marvel_product_local_services_supports(MarvelSourceGlobalBootStep);
bool marvel_product_local_services_read_packs_enabled(void*,bool*);
bool marvel_product_local_services_iap_tick(MarvelProductLocalServices*,uint64_t);
bool marvel_product_local_services_leaderboards_tick(MarvelProductLocalServices*,uint64_t);
#endif
