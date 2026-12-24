#ifndef MARVEL_STAGE01_NATIVE_BOOT_LOAD_WORKER_H
#define MARVEL_STAGE01_NATIVE_BOOT_LOAD_WORKER_H
#include "marvel_stage01_source_boot_context_manager.h"
#include <SDL_thread.h>
#include <SDL_atomic.h>
/* Actual native background source load owner. Original ContextManager
 * ThreadedLoad=true. This adapter uses a real platform thread and joins
 * actual completion, not an elapsed-time/queued-only load observation.
 * Source ContextInfo allocation, actual class Init/Reset/Load/RegainFocus
 * and global ownership are actual product callbacks, never bypassed. */
typedef struct MarvelStage01NativeBootLoadOps {
    void *ctx;
    bool (*owns_actual_request)(void*,const MarvelBootContextRequest*);
    /* Actual original source ContextManager.LoadContext worker: en-US
     * typed source load, thread type2, kill old before new context register,
     * exact source lifecycle/asset owner, actual returned ContextInfo ID.
     * Actual source resource/registry implementation must synchronize
     * worker accesses against main renderer, never run stock fallback. */
    bool (*load_original_context)(void*,const MarvelBootContextRequest*,uint64_t worker,uint64_t *actual_context);
    bool (*owns_actual_registered)(void*,MarvelSourceBootKind,uint64_t actual_context,uint64_t original_ticket);
    /* Source ContextManager.TickCutsceneFinished evaluated on main
     * native thread after worker really stops. */
    bool (*tick_cutscene_finished)(void*,uint64_t actual_context,bool*);
} MarvelStage01NativeBootLoadOps;
typedef struct MarvelStage01NativeBootLoadWorker {
    const MarvelStage01NativeBootLoadOps *ops;
    uint64_t *serial;
    MarvelBootContextRequest request;
    SDL_Thread *thread;
    SDL_TLSID worker_tls;
    SDL_atomic_t status; /* 0 idle,1 actual running,2 success,3 failure */
    uint64_t worker,actual_context;
    unsigned completed;
    bool prepared,joined,finished,failed;
} MarvelStage01NativeBootLoadWorker;
bool marvel_stage01_native_boot_load_prepare(MarvelStage01NativeBootLoadWorker *,
    const MarvelStage01NativeBootLoadOps *,uint64_t *durable_serial);
/* Direct R18 ContextManager begin_actual_load / observe_actual_load
 * adapters when ctx is this actual worker (composite can forward). */
bool marvel_stage01_native_boot_load_begin(void*,const MarvelBootContextRequest*,uint64_t *actual_worker);
bool marvel_stage01_native_boot_load_observe(void*,uint64_t worker,MarvelBootContextLoadObservation*);
/* Actual loader thread proof (thread-local identity, not queued ticket).
 * Direct native registry owns_actual_loader_worker adapter. */
bool marvel_stage01_native_boot_load_on_worker(void*,uint64_t,const MarvelBootContextRequest*);
bool marvel_stage01_native_boot_load_release(MarvelStage01NativeBootLoadWorker*);
#endif
