#ifndef MARVEL_PRODUCT_PLATFORM_CONTROLLERS_H
#define MARVEL_PRODUCT_PLATFORM_CONTROLLERS_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
/* Original Paris..ctor inputRetry=80; original InitPlatform/UpdatePlatform
 * reaches same InitControllers function. Initial participant registration
 * is not an actual title button event, selection, gameplay, or consent. */
typedef enum MarvelPlatformControllerCaller {MARVEL_PLATFORM_INITIALIZE,MARVEL_PLATFORM_UPDATE} MarvelPlatformControllerCaller;
typedef struct MarvelProductPlatformControllerOps {
 void *ctx;
 bool (*owns_source_paris)(void*,uint64_t);
 bool (*owns_reached_call)(void*,MarvelPlatformControllerCaller,uint64_t);
 bool (*read_input_manager_ready)(void*,bool*);
 /* Exact actual native plugged-in source type/instance or source -1.
  * A real platform registry must independently qualify this result. */
 bool (*read_plugged_controller)(void*,int32_t*,uint64_t*);
 bool (*read_local_player_count)(void*,size_t*);
 /* Source PlayerManager.AddPlayer(actual type, actual instance, true)
  * including original reset/SetReady/MarkSaveUsed/message3 semantics.
  * Type6 is actual original keyboard fallback, not fake attached pad. */
 bool (*add_original_player)(void*,int32_t,uint64_t,bool,uint64_t*);
 bool (*owns_added_player)(void*,uint64_t,int32_t,uint64_t);
 bool (*add_source_action_modifier)(void*,const char*,const char*);
 bool (*owns_source_action_modifier)(void*,const char*,const char*);
} MarvelProductPlatformControllerOps;
typedef struct MarvelProductPlatformController {
 const MarvelProductPlatformControllerOps *ops;
 uint64_t paris,last_visit,initial_player,initial_instance;
 int32_t input_retry,initial_type;
 size_t modifiers;
 bool prepared,failed,initialized;
} MarvelProductPlatformController;
bool marvel_product_platform_controller_prepare(MarvelProductPlatformController*,const MarvelProductPlatformControllerOps*,uint64_t);
bool marvel_product_platform_controller_visit(MarvelProductPlatformController*,MarvelPlatformControllerCaller,uint64_t);
bool marvel_product_platform_controller_ready(const MarvelProductPlatformController*);
#endif
