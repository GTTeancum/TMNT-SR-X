#ifndef MARVEL_PRODUCT_NATIVE_LOCAL_SERVICES_H
#define MARVEL_PRODUCT_NATIVE_LOCAL_SERVICES_H
#include "marvel_product_native_core_services.h"
/* Exact source-local service targets, source original archive absence
 * independently authorized by complete MAPA manifest and native DVD probe. */
typedef struct MarvelProductNativeLocalOps {
 void *ctx;
 bool (*owns_actual_application)(void*,const MarvelProductGlobalServices*,uint64_t);
 bool (*owns_actual_outer_visit)(void*,MarvelSourceGlobalBootStep,uint64_t);
} MarvelProductNativeLocalOps;
typedef struct MarvelProductNativeLocalServices {
 const MarvelProductNativeLocalOps*source;
 MarvelProductNativeCoreServices*core;
 MarvelProductLocalServices*local;
 MarvelProductLocalServicesOps ops;
 uint64_t stats,leaderboards,analytics,network_messages,packs,iap;
 uint8_t absence[122];
 bool prepared,absence_admitted;
} MarvelProductNativeLocalServices;
bool marvel_product_native_local_prepare(MarvelProductNativeLocalServices*,const MarvelProductNativeLocalOps*,MarvelProductNativeCoreServices*,MarvelProductLocalServices*);
#endif
