#ifndef MARVEL_PRODUCT_COMMON_PRECONTEXT_H
#define MARVEL_PRODUCT_COMMON_PRECONTEXT_H
#include "marvel_stage01_product_common_owner.h"
#include "marvel_stage01_native_boot_runtime.h"
#include "marvel_product_context_state.h"
#include "marvel_product_boot_worker_owner.h"
#include "marvel_product_collision_flags.h"
#include "marvel_product_local_network.h"
/* Concrete shared real normal startup source authority for CommonOwner
 * before actual Scene exists. Same early ContextManager, original native
 * workers, source global data, network local backend and static collision
 * flag. Product later forwards live scene/message operations separately. */
typedef struct MarvelProductCommonPrecontext {
    MarvelProductGlobalServices *globals;
    MarvelProductBootWorkerOwner *workers;
    MarvelStage01NativeBootRuntime *boot;
    MarvelProductContextState *context;
    MarvelProductCollisionFlagOwner *collision;
    MarvelProductLocalNetwork *network;
    MarvelStage01ProductCommonOwner *common;
    uint64_t generation;
    bool prepared;
} MarvelProductCommonPrecontext;
bool marvel_product_common_precontext_prepare(MarvelProductCommonPrecontext*,MarvelProductGlobalServices*,
    MarvelProductBootWorkerOwner*,MarvelStage01NativeBootRuntime*,MarvelProductContextState*,
    MarvelProductCollisionFlagOwner*,MarvelProductLocalNetwork*,MarvelStage01ProductCommonOwner*);
bool marvel_product_common_precontext_owns_globals(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
bool marvel_product_common_precontext_owns_worker(void*);
bool marvel_product_common_precontext_read_flags(void*,MarvelProductEngineFlags*);
bool marvel_product_common_precontext_owns_frontend(void*,uint64_t);
bool marvel_product_common_precontext_owns_global_write(void*,bool);
bool marvel_product_common_precontext_set_global(void*,bool);
bool marvel_product_common_precontext_read_collision(void*,bool*);
bool marvel_product_common_precontext_set_collision(void*,bool);
#endif
