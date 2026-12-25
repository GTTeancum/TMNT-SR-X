#ifndef MARVEL_PRODUCT_NATIVE_PLATFORM_INPUT_H
#define MARVEL_PRODUCT_NATIVE_PLATFORM_INPUT_H
#include "marvel_product_native_core_services.h"
#include "marvel_product_platform_controllers.h"
typedef struct MarvelNativePlatformInputOps {
 void *ctx;
 bool (*owns_actual_update)(void*,uint64_t);
 bool (*add_player)(void*,int32_t,uint64_t,bool,uint64_t*);
 bool (*owns_player)(void*,uint64_t,int32_t,uint64_t);
} MarvelNativePlatformInputOps;
typedef struct MarvelNativePlatformInput {
 const MarvelNativePlatformInputOps *source;
 MarvelProductNativeCoreServices *core;
 MarvelProductPlatformController *controller;
 MarvelProductPlatformControllerOps ops;
 uint64_t scan,instance;
 int32_t type;
 size_t alias_count;
 const char *aliases[8],*target[8];
 bool prepared;
} MarvelNativePlatformInput;
bool marvel_native_platform_input_prepare(MarvelNativePlatformInput*,const MarvelNativePlatformInputOps*,MarvelProductNativeCoreServices*,MarvelProductPlatformController*);
#endif
