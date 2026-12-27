#ifndef MARVEL_PRODUCT_DEBUG_EPIC_CTOR_H
#define MARVEL_PRODUCT_DEBUG_EPIC_CTOR_H
#include "marvel_stage01_product_global_services.h"
typedef struct MarvelProductDebugEpicOps {
 void *ctx;
 bool (*owns_actual_ctor)(void*,MarvelProductCtorStep);
 /* Actual native source path authority for original computed
  * CurrentDirectory/../../../debugsettings.json. Existing or inaccessible
  * cannot qualify this fresh original default-only owner. */
 bool (*read_actual_debug_config_absent)(void*,bool*);
 bool (*read_actual_editor_mode)(void*,bool*);
 bool (*read_actual_epic_provider)(void*,bool*);
 /* Actual native unavailable source Init attempt; nonzero result class,
  * not simulated EOS success or guessed credentials. */
 bool (*initialize_actual_epic_platform)(void*,bool*available,bool*success);
} MarvelProductDebugEpicOps;
typedef struct MarvelProductDebugEpicCtor {
 const MarvelProductDebugEpicOps *ops;
 MarvelProductGlobalServices *globals;
 uint64_t debug,category[11],debug_info,network_log,object_log,epic_visit;
 float debug_timer;
 const char *filter_type,*filter_name,*specific_enemy_attack;
 bool prepared,failed,debug_initialized,cheat_display_activations,epic_attempted,epic_available,epic_initialized;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 bool log_output_enabled,log_output_asset_loading;
#endif
} MarvelProductDebugEpicCtor;
bool marvel_product_debug_epic_prepare(MarvelProductDebugEpicCtor*,const MarvelProductDebugEpicOps*,MarvelProductGlobalServices*);
bool marvel_product_debug_epic_supports(MarvelProductCtorStep);
bool marvel_product_debug_epic_visit(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
bool marvel_product_debug_epic_owns(void*,MarvelProductCtorStep,uint64_t);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_product_debug_epic_asset_log_read(const MarvelProductDebugEpicCtor*,bool*,bool*);
#endif
#endif
