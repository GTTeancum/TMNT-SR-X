#ifndef MARVEL_PRODUCT_EARLY_SETTINGS_SERVICES_H
#define MARVEL_PRODUCT_EARLY_SETTINGS_SERVICES_H
#include "marvel_product_initial_save_owner.h"
#include "marvel_product_local_network.h"
/* Actual first original UGC/Loc/Network singleton visits, reached from
 * initial SaveSystem worker's virtual DoneLoading before global Init. */
typedef struct MarvelProductEarlySettingsOps {
 void *ctx;
 bool (*owns_current_original_settings_visit)(void*,const MarvelProductInitialSaveOwner*,MarvelInitialSaveKind);
 bool (*read_actual_steam_initialized)(void*,bool*);
 bool (*read_actual_editor_mode)(void*,bool*);
 bool (*actual_local_datetime_now)(void*,int64_t*);
 bool (*apply_actual_context_filter_zero)(void*,uint64_t*);
 bool (*owns_actual_context_filter_zero)(void*,uint64_t);
} MarvelProductEarlySettingsOps;
typedef struct MarvelProductEarlySettingsServices {
 const MarvelProductEarlySettingsOps *ops;
 MarvelProductInitialSaveOwner *save;
 MarvelProductLocalNetwork *network;
 const MarvelProductLocalNetworkOps *network_ops;
 SDL_mutex *ugc_lock;
 uint64_t ugc_manager,ugc_import,loc_manager,locale_subscription,network_manager,filter_context;
 int64_t loc_last_load;
 MarvelOriginalLocOwner *loc; /* same actual later original Loc.Init data owner */
 bool prepared,failed,ugc_imported,loc_ctor,loc_subscribed,ugc_fetch_reached,filter_applied,login_reached;
} MarvelProductEarlySettingsServices;
bool marvel_product_early_settings_prepare(MarvelProductEarlySettingsServices*,const MarvelProductEarlySettingsOps*,MarvelProductInitialSaveOwner*,MarvelProductLocalNetwork*,const MarvelProductLocalNetworkOps*);
bool marvel_product_early_settings_import_ugc(void*,const MarvelProductInitialSaveOwner*,uint64_t,uint64_t*);
bool marvel_product_early_settings_owns_ugc(void*,uint64_t,uint64_t);
bool marvel_product_early_settings_filter(void*,const MarvelProductInitialSaveOwner*,unsigned);
bool marvel_product_early_settings_language(void*,const MarvelProductInitialSaveOwner*,const char*);
bool marvel_product_early_settings_login(void*,const MarvelProductInitialSaveOwner*,bool);
bool marvel_product_early_settings_owns_tail(void*,const MarvelProductInitialSaveOwner*);
#endif
