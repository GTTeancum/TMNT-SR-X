#ifndef MARVEL_PRODUCT_PROCESS_CTOR_H
#define MARVEL_PRODUCT_PROCESS_CTOR_H
#include "marvel_product_global_provider.h"
#include "marvel_stage01_native_boot_runtime.h"
#include "tmnx-original-process.h"
#include "marvel_product_context_state.h"
#include <SDL_thread.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_source_object_cache.h"
#endif
/* Original Paris base/process and early GameContextManager constructor
 * owner. Its content cache is reserved before global bindings, but source
 * content can only be accessed after actual GlobalContentContext visit. */
typedef struct MarvelProductProcessCtor MarvelProductProcessCtor;
typedef struct {
 void *ctx;
 bool (*owns_application)(void*,uint64_t,const MarvelStage01NativeBootRuntime*);
 bool (*owns_actual_global_load)(void*,uint64_t,MarvelCookedBytes);
 bool (*owns_actual_initial_filter)(void*,uint64_t,unsigned);
 void (*actual_exit)(void*,uint64_t);
 bool (*owns_actual_use_global_write)(void*,bool);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 bool (*read_actual_engine_object)(void*,const MarvelProductProcessCtor*,const void**,uint64_t*);
#endif
} MarvelProductProcessCtorOps;
struct MarvelProductProcessCtor {
 const MarvelProductProcessCtorOps *source;
 MarvelProductGlobalServices *globals;
 MarvelStage01NativeBootRuntime *boot;
 MarvelStage01ProductGlobalContent *content;
 MarvelStage01ProductGlobalContentOps content_ops;
 uint64_t generation,*serial,paris,project,context;
 SDL_threadID thread;
 SDL_mutex *message_lock,*asset_registry_lock;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 /* Actual ParisContentManager .cctor #9797 Monitor, first real global
    manager construction in Game.exe Paris .ctor #36 0x59. Separate
    from original ContextManager._assetRegistryLock and byte cache lock. */
 SDL_mutex *paris_content_monitor;
 bool paris_content_cctor;
 /* Original ParisObject._serializingScope static, not a field on a
    diagnostic reader. Access serialized by actual ContentManager monitor.
    Early EngineSettings bridge covers the first reached #10502 input;
    it does not qualify later native raw/cache reads as binary source reads. */
 unsigned paris_object_scope,engine_binary_saved_scope;
 bool paris_object_scope_initialized,engine_binary_input,engine_binary_read,engine_binary_complete;
 struct MarvelProductFrontendDiscProvider *typed_disc;
 MarvelSourceObjectCache typed_global;
 MarvelSourceObjectCacheItem *engine_cache_item;
#endif
 const char *project_name,*culture,*content_root;
 Animator loading_animation;
 const void *display_shader,*display_data,*post_shader,*post_data;
 int loading_text;
 unsigned delay_hide_splash,early_filter;
 bool threaded_load,threaded_save,display_enabled;
 MarvelProductContextState source_context_state;
 bool prepared,failed,exit_registered,exit_called,initial_filter_applied;
};
bool marvel_product_process_ctor_prepare(MarvelProductProcessCtor*,const MarvelProductProcessCtorOps*,MarvelProductGlobalServices*,MarvelStage01NativeBootRuntime*,MarvelStage01ProductGlobalContent*,uint64_t,uint64_t*);
bool marvel_product_process_ctor_bind_leaves(MarvelProductProcessCtor*,MarvelProductGlobalProviderOps*);
bool marvel_product_process_ctor_visit(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
bool marvel_product_process_ctor_owns(void*,MarvelProductCtorStep,uint64_t);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Read the retained real process ContentManager static Monitor receipt.
   Does not create, enter, or attest all prior content reads used it. */
bool marvel_product_process_content_monitor_read(const MarvelProductProcessCtor*,SDL_mutex**);
bool marvel_product_process_bind_global_typed_cache(MarvelProductProcessCtor*,struct MarvelProductFrontendDiscProvider*);
bool marvel_product_process_engine_input_begin(MarvelProductProcessCtor*);
bool marvel_product_process_engine_binary_begin(MarvelProductProcessCtor*,MarvelCookedBytes);
bool marvel_product_process_engine_input_end(MarvelProductProcessCtor*,bool actual_read_complete);
#endif
bool marvel_product_process_context_read(const MarvelProductProcessCtor*,uint64_t*,bool*,bool*);
bool marvel_product_process_early_filter(MarvelProductProcessCtor*,unsigned);
bool marvel_product_process_initial_filter_owns(const MarvelProductProcessCtor*);
bool marvel_product_process_exit(MarvelProductProcessCtor*);
#endif
