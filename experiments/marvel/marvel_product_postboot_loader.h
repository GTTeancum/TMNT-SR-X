#ifndef MARVEL_PRODUCT_POSTBOOT_LOADER_H
#define MARVEL_PRODUCT_POSTBOOT_LOADER_H
#include "marvel_stage01_product_application_owner.h"
#include "marvel_product_context_state.h"
#include <SDL_thread.h>
/* Actual normal postboot original ContextManager loader owner. No
   source context is synthesized by this module. The genuine subtype
   provider must own old/new original registry, resource lifetimes,
   source worker suspension and each reached source method. */
typedef struct MarvelProductPostbootCreated {
    uint64_t context;
    const void*actual_source_object;
    MarvelCookedBytes actual_type;
} MarvelProductPostbootCreated;
typedef struct MarvelProductPostbootSourceOps {
    void*ctx;
    bool(*owns_actual_root)(void*,const MarvelStage01ProductApplicationOwner*);
    bool(*owns_actual_fixed_visit)(void*,uint64_t,float);
    /* Original derived SwitchToContext/thread start source leaves. */
    bool(*before_actual_load)(void*,const MarvelNYNativeCurrentContext*,MarvelNYNativeContextKind,uint64_t);
    bool(*enter_actual_loader)(void*,uint64_t,SDL_threadID); /* source culture and affinity */
    bool(*suspend_actual_global_loading)(void*,bool); /* actual original pool + native renderer owner */
    bool(*kill_actual_current)(void*,const MarvelNYNativeCurrentContext*); /* actual Uninit/content retire */
    bool(*reload_actual_asset_packs_if_needed)(void*);
    bool(*clear_actual_received_sync)(void*);
    /* Original actual ContentManager ctor + source registered ContextInfo
       for destination; must NOT run actual subtype Init yet. */
    bool(*create_actual_registered)(void*,MarvelNYNativeContextKind,uint64_t,uint64_t,MarvelProductPostbootCreated*);
    /* After exact subtype Init/Reset entry: real Load, RegainFocus, network
       channel and actual PlayerManager.ReadyUp source tail. */
    bool(*finish_actual_load)(void*,MarvelNYNativeContextKind,uint64_t,uint64_t);
    bool(*read_actual_loading_finished)(void*,uint64_t,bool*);
    /* Actual source DoneLoading selected branch, not assuming boot-empty
       controller/save branch. Executes source Context virtual FadeIn,
       source request timing, loading visibility and Message14 when reached. */
    bool(*finish_actual_done_loading)(void*,uint64_t,uint64_t,const MarvelNYNativeCurrentContext*);
    bool(*tick_actual_debug_prefix)(void*,float);
    bool(*tick_actual_loading_overlays)(void*,float);
    bool(*tick_actual_popup_and_read_gates)(void*,float,MarvelBootContextTickGates*);
    bool(*pause_actual_current)(void*);
    bool(*tick_actual_dlc_tail)(void*,float);
} MarvelProductPostbootSourceOps;
typedef struct MarvelProductPostbootLoader {
    const MarvelProductPostbootSourceOps*source;
    MarvelStage01ProductApplicationOwner*app;
    MarvelProductContextState*state;
    MarvelNYNativeAsyncOps ops;
    SDL_Thread*thread;
    SDL_threadID main_thread,native_thread;
    uint64_t worker,ticket,last_visit;
    MarvelNYNativeCurrentContext old;
    MarvelNYNativeContextKind target;
    MarvelProductPostbootCreated created;
    SDL_atomic_t status,diagnostic_phase;
    bool prepared,source_inflight,observed_stopped;
} MarvelProductPostbootLoader;
/* Prepare after actual BootRuntime and before product BindPostbootContext.
   h.context.actual_async must point at this exact owner ops. */
bool marvel_product_postboot_loader_prepare(MarvelProductPostbootLoader*,MarvelStage01ProductApplicationOwner*,MarvelProductContextState*,const MarvelProductPostbootSourceOps*);
bool marvel_product_postboot_context_tick(void*,MarvelNYNativeContextOwner*,uint64_t,float);
#endif
