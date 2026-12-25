#ifndef MARVEL_PRODUCT_PROCESS_CTOR_H
#define MARVEL_PRODUCT_PROCESS_CTOR_H
#include "marvel_product_global_provider.h"
#include "marvel_stage01_native_boot_runtime.h"
#include "tmnx-original-process.h"
#include <SDL_thread.h>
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
 const char *project_name,*culture,*content_root;
 Animator loading_animation;
 const void *display_shader,*display_data,*post_shader,*post_data;
 int loading_text;
 unsigned delay_hide_splash,early_filter;
 bool threaded_load,threaded_save,display_enabled,use_global_content;
 bool prepared,failed,exit_registered,exit_called,initial_filter_applied;
};
bool marvel_product_process_ctor_prepare(MarvelProductProcessCtor*,const MarvelProductProcessCtorOps*,MarvelProductGlobalServices*,MarvelStage01NativeBootRuntime*,MarvelStage01ProductGlobalContent*,uint64_t,uint64_t*);
bool marvel_product_process_ctor_bind_leaves(MarvelProductProcessCtor*,MarvelProductGlobalProviderOps*);
bool marvel_product_process_ctor_visit(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
bool marvel_product_process_ctor_owns(void*,MarvelProductCtorStep,uint64_t);
bool marvel_product_process_context_read(const MarvelProductProcessCtor*,uint64_t*,bool*,bool*);
bool marvel_product_process_early_filter(MarvelProductProcessCtor*,unsigned);
bool marvel_product_process_initial_filter_owns(const MarvelProductProcessCtor*);
bool marvel_product_process_exit(MarvelProductProcessCtor*);
#endif
