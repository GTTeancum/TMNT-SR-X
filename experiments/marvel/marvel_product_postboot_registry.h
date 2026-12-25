#ifndef MARVEL_PRODUCT_POSTBOOT_REGISTRY_H
#define MARVEL_PRODUCT_POSTBOOT_REGISTRY_H
#include "marvel_product_postboot_loader.h"
/* Actual original ContextInfo list: first Story route has one active Context.
 * Borrow the existing real Boot Main row until original KillCurrentContext
 * removes it. New rows are the actual native ContextInfo records (not a
 * second ContextManager or fake active ID). Retired records remain receipts. */
typedef struct MarvelProductPostbootInfo {
 uint64_t context,ticket,worker,content;
 MarvelNYNativeContextKind kind;
 MarvelCookedBytes path;
 const void *content_object,*object;
 unsigned base_init,base_reset,base_uninit,source_load,regain_focus;
 bool appended,content_ready,path_assigned,constructed,loaded,retired;
} MarvelProductPostbootInfo;
typedef struct MarvelProductPostbootRegistryOps {
 void *ctx;
 bool (*owns_actual_application)(void*,const MarvelStage01ProductApplicationOwner*);
 /* Exact retained original SwitchToContext string and requested subtype;
    provider must independently authenticate actual accepted source visit. */
 bool (*read_actual_request_path)(void*,MarvelNYNativeContextKind,uint64_t,uint64_t,MarvelCookedBytes*);
 /* Source #20060 actual local ContentManager ctor after ContextInfo.Add.
    Source ONECONTENTMANAGER false must be independently proved. */
 bool (*create_actual_content_manager)(void*,const MarvelProductPostbootInfo*,uint64_t*,const void**);
 bool (*owns_actual_content_manager)(void*,const MarvelProductPostbootInfo*);
 bool (*construct_actual_context)(void*,const MarvelProductPostbootInfo*,const void**);
 bool (*owns_actual_context_object)(void*,const MarvelProductPostbootInfo*);
 /* Actual same prior Main native source object and content owner. These
    callbacks must execute original subtype Uninit, Dispose, Unload, Dispose,
    respectively; Uninit must call the base-uninit hook at the reached site. */
 bool (*uninit_actual_main)(void*,const MarvelStage01NativeBootContextInfo*);
 bool (*dispose_actual_main)(void*,const MarvelStage01NativeBootContextInfo*);
 bool (*unload_actual_main_content)(void*,const MarvelStage01NativeBootContextInfo*);
 bool (*dispose_actual_main_content)(void*,const MarvelStage01NativeBootContextInfo*);
 bool (*uninit_actual_context)(void*,const MarvelProductPostbootInfo*);
 bool (*dispose_actual_context)(void*,const MarvelProductPostbootInfo*);
 bool (*unload_actual_content)(void*,const MarvelProductPostbootInfo*);
 bool (*dispose_actual_content)(void*,const MarvelProductPostbootInfo*);
 /* Original Context.Init/Reset literal ret receipts and actual reached source
    Base.Uninit SetChannel(255). No inferred receipt from source subtype ID. */
 bool (*owns_actual_base_visit)(void*,uint64_t,MarvelNYNativeContextKind,unsigned);
 bool (*set_actual_channel255)(void*,uint64_t,MarvelNYNativeContextKind);
 bool (*owns_actual_init_reset)(void*,const MarvelProductPostbootInfo*);
 bool (*load_actual_context)(void*,const MarvelProductPostbootInfo*);
 bool (*regain_actual_context_focus)(void*,const MarvelProductPostbootInfo*);
 bool (*finish_actual_load_tail)(void*,const MarvelProductPostbootInfo*);
} MarvelProductPostbootRegistryOps;
typedef struct MarvelProductPostbootRegistry {
 const MarvelProductPostbootRegistryOps*source;
 MarvelStage01ProductApplicationOwner*app;
 MarvelProductPostbootLoader*loader;
 MarvelProductContextState*state;
 MarvelProductPostbootInfo rows[4],*current;
 unsigned count,inflight;
 uint64_t inflight_context;
 SDL_atomic_t failed;
 bool prepared,main_retired;
} MarvelProductPostbootRegistry;
typedef struct MarvelProductPostbootRegistrySnapshot {
 MarvelProductContextSnapshot source;
 MarvelNYNativeContextKind kind;
 bool loaded;
} MarvelProductPostbootRegistrySnapshot;
/* Prepare after actual BootRuntime/loader, before source postboot binding. */
bool marvel_product_postboot_registry_prepare(MarvelProductPostbootRegistry*,MarvelStage01ProductApplicationOwner*,MarvelProductPostbootLoader*,const MarvelProductPostbootRegistryOps*);
/* Actual source provider adapters for R40 postboot loader. */
bool marvel_product_postboot_registry_create(void*,MarvelNYNativeContextKind,uint64_t ticket,uint64_t worker,MarvelProductPostbootCreated*);
bool marvel_product_postboot_registry_kill(void*,const MarvelNYNativeCurrentContext*);
bool marvel_product_postboot_registry_finish_load(void*,MarvelNYNativeContextKind,uint64_t ticket,uint64_t context);
/* Actual source subtype base occurrences (1=Init,2=Reset,3=Uninit).
 * Init/Reset only new actual own loader source; Uninit includes actual Main.
 * Base receipt is granted only at independent actual subtype virtual site. */
bool marvel_product_postboot_registry_base_visit(MarvelProductPostbootRegistry*,uint64_t context,MarvelNYNativeContextKind,unsigned visit);
/* For source ContentManager route during actual staged ctor, including
   Context==null. This proves native row and actual current source phase. */
bool marvel_product_postboot_registry_owns_info(const MarvelProductPostbootRegistry*,const MarvelProductPostbootInfo*,unsigned phase);
/* Synchronized current source identity. While worker alive, main may read
   snapshot only (loaded=false); mutable native row never read from main.
   The actual worker may prove its own current object for source Init/Reset. */
bool marvel_product_postboot_registry_read(const MarvelProductPostbootRegistry*,MarvelProductPostbootRegistrySnapshot*);
bool marvel_product_postboot_registry_read_active(void*,MarvelNYNativeCurrentContext*);
#endif
