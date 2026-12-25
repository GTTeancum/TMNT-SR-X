#ifndef MARVEL_PRODUCT_NATIVE_CORE_SERVICES_H
#define MARVEL_PRODUCT_NATIVE_CORE_SERVICES_H
#include "marvel_product_process_ctor.h"
#include "marvel_product_core_ctor_registration.h"
#include "marvel_product_early_settings_services.h"
#include "marvel_original_product_message_system.h"
/* Actual native product constructor services. The process/storage owner is
 * already reserved, source ctor calls themselves are verified by the same
 * GlobalServices current step; no broad boolean success receipt. */
typedef struct MarvelProductNativeCoreSourceOps {
 void *ctx;
 bool (*owns_actual_application)(void*,const MarvelProductGlobalServices*,uint64_t);
 bool (*owns_actual_network_channel)(void*,uint64_t,unsigned);
 bool (*owns_actual_network_outer_tick)(void*,uint64_t,uint64_t,float);
 bool (*owns_actual_network_login)(void*,uint64_t,bool);
 bool (*owns_actual_packet_request)(void*,uint64_t,uint64_t,unsigned,const void*,bool,const void*);
 /* After actual Main fade handoff the real postboot ContextManager owns
  * Loading; preboot snapshot is not promoted to a later source context. */
 bool (*read_actual_postboot_loading)(void*,bool*);
} MarvelProductNativeCoreSourceOps;
typedef struct MarvelProductNativeCoreServices {
 const MarvelProductNativeCoreSourceOps *source;
 MarvelProductGlobalServices *globals;
 MarvelProductProcessCtor *process;
 MarvelProductNativePlatformCtor *platform;
 MarvelProductInitialSaveOwner *saves;
 MarvelProductInputCtor *input;
 MarvelProductDebugEpicCtor *debug_epic;
 MarvelProductEarlySettingsServices *early;
 MarvelProductLocalNetwork *network;
 MarvelOriginalProductMessageSystem *messages;
 MarvelProductInitialSaveOps save_ops;
 MarvelProductInputCtorOps input_ops;
 MarvelProductDebugEpicOps debug_ops;
 MarvelProductEarlySettingsOps early_ops;
 MarvelProductLocalNetworkOps network_ops;
 SDL_threadID save_thread;
 bool prepared,epic_attempted;
} MarvelProductNativeCoreServices;
bool marvel_product_native_core_services_prepare(MarvelProductNativeCoreServices*,const MarvelProductNativeCoreSourceOps*,MarvelProductGlobalServices*,MarvelProductProcessCtor*,MarvelProductNativePlatformCtor*,MarvelProductInitialSaveOwner*,MarvelProductInputCtor*,MarvelProductDebugEpicCtor*,MarvelProductEarlySettingsServices*,MarvelProductLocalNetwork*,MarvelOriginalProductMessageSystem*);
bool marvel_product_native_core_storage(void*,uint64_t,uint64_t);
bool marvel_product_native_core_read_settings(void*,uint64_t*);
bool marvel_product_native_core_owns_fresh_settings(void*,uint64_t,uint64_t);
bool marvel_product_native_core_read_steam(void*,bool*);
bool marvel_product_native_core_read_epic_provider(void*,bool*);
bool marvel_product_native_core_read_editor(void*,bool*);
bool marvel_product_native_core_datetime(void*,int64_t*);
bool marvel_product_native_core_player_save_register(void*,unsigned,MarvelSourceSaveGame*,uint64_t*);
bool marvel_product_native_core_player_save_owns(void*,unsigned,const MarvelSourceSaveGame*,uint64_t);
#endif
