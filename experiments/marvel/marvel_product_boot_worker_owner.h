#ifndef MARVEL_PRODUCT_BOOT_WORKER_OWNER_H
#define MARVEL_PRODUCT_BOOT_WORKER_OWNER_H
#include "marvel_stage01_product_global_services.h"
#include "marvel_product_preload_leaves.h"
/* Actual nine SDL source workers with original ContextManager source
 * identity, actual current worker thread and original Threading affinity
 * behavior on the native single-CPU platform. */
typedef struct MarvelProductBootWorkerOwnerOps {
 void *ctx;
 bool (*owns_original_context_manager)(void*,uint64_t,uint64_t);
 /* Exact actual original complete IPreloadable source TypeDef order. */
 bool (*owns_custom_source_inventory)(void*,const MarvelOriginalPreloadRole*,size_t);
 /* Actual native platform count. Original Threading.SetThreadType returns
  * without affinity changes if processor count <2. No fake source TLS. */
 bool (*read_native_cpu_count)(void*,unsigned*);
 /* Genuine source LoadContext worker _suspendGlobalLoading write visit. */
 bool (*owns_suspend_visit)(void*,uint64_t,bool);
} MarvelProductBootWorkerOwnerOps;
typedef struct MarvelProductBootWorkerRow {
 const MarvelSourcePreloadWorker *worker;
 uint64_t id;
 SDL_threadID thread;
 bool source_affinity_visit,registered;
} MarvelProductBootWorkerRow;
typedef struct MarvelProductBootWorkerOwner {
 const MarvelProductBootWorkerOwnerOps *ops;
 MarvelProductGlobalServices *globals;
 MarvelProductPreloadLeaves *leaves;
 MarvelSourcePreloadOwner source;
 MarvelSourcePreloadOps source_ops;
 MarvelProductBootWorkerRow row[MARVEL_PRELOAD_ROLE_COUNT];
 SDL_mutex *registry;
 uint64_t manager,generation;
 unsigned cpu_count;
 bool prepared,failed;
} MarvelProductBootWorkerOwner;
bool marvel_product_boot_worker_owner_prepare(MarvelProductBootWorkerOwner*,const MarvelProductBootWorkerOwnerOps*,MarvelProductGlobalServices*,MarvelProductPreloadLeaves*,uint64_t,uint64_t,uint64_t*);
bool marvel_product_boot_worker_owner_current(void*,const MarvelSourcePreloadWorker*);
bool marvel_product_boot_worker_owner_current_role(MarvelProductBootWorkerOwner*,MarvelOriginalPreloadRole);
bool marvel_product_boot_worker_owner_suspend(void*,bool);
#endif
