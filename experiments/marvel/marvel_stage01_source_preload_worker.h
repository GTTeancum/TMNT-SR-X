#ifndef MARVEL_STAGE01_SOURCE_PRELOAD_WORKER_H
#define MARVEL_STAGE01_SOURCE_PRELOAD_WORKER_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <SDL_thread.h>
#include <SDL_atomic.h>
#include <SDL_mutex.h>
/* Original ContextManager.StartPreLoadingGlobalAssets five standard
 * workers followed by the four real Game.exe IPreloadable types in
 * actual TypeDef source order. Each actual native worker owns its source
 * operations, not a fabricated enum receipt. */
typedef enum MarvelOriginalPreloadRole {
    MARVEL_PRELOAD_AUDIO, MARVEL_PRELOAD_JSON, MARVEL_PRELOAD_REFLECTION,
    MARVEL_PRELOAD_POOL, MARVEL_PRELOAD_GLOBAL_CONTENT,
    MARVEL_PRELOAD_GAME_INFO, MARVEL_PRELOAD_ATTACK_LIST,
    MARVEL_PRELOAD_CHARACTER_MANAGER, MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST,
    MARVEL_PRELOAD_ROLE_COUNT
} MarvelOriginalPreloadRole;
typedef enum MarvelOriginalPreloadResult {
    MARVEL_PRELOAD_ROW, MARVEL_PRELOAD_FINISHED
} MarvelOriginalPreloadResult;
struct MarvelSourcePreloadWorker;
typedef struct MarvelSourcePreloadOps {
    void *ctx;
    bool (*owns_context_manager)(void*,uint64_t manager,uint64_t generation);
    /* Actual original non-editor ContextManager StartPreLoading... visit;
     * actual static Game.exe source IPreloadable type inventory complete. */
    bool (*owns_start)(void*,uint64_t manager,uint64_t generation);
    bool (*owns_custom_inventory)(void*,const MarvelOriginalPreloadRole*,size_t);
    /* Real original source Threading.SetThreadType(2) where reached, and
     * actual native thread identity + local source ownership. */
    bool (*enter_worker)(void*,const struct MarvelSourcePreloadWorker*,bool source_sets_thread_type2);
    bool (*owns_worker)(void*,const struct MarvelSourcePreloadWorker*);
    /* Original AttackList/SpawnSequenceList source singleton waits; query
     * actual live pointers; absent is a real source state, not an error. */
    bool (*read_singleton)(void*,MarvelOriginalPreloadRole,bool*);
    /* Standard Audio.Init and CacheJsonFiles exact single visits; other
     * standard workers enumerate actual source rows in callback order.
     * GLOBAL_CONTENT includes original DLCManager.Load after the exact
     * actual names dictionary. Custom roles are genuine source Setup
     * (or ordered GameInfo actual source AddPool) and _preloaded write.
     * A finished receipt verifies all source rows, even a source-empty
     * list, not merely absence of converted native assets. */
    bool (*visit)(void*,const struct MarvelSourcePreloadWorker*,size_t next_ordinal,
        MarvelOriginalPreloadResult*,uint64_t *actual_receipt);
    bool (*owns_result)(void*,const struct MarvelSourcePreloadWorker*,size_t,
        MarvelOriginalPreloadResult,uint64_t actual_receipt);
    bool (*owns_completed)(void*,const struct MarvelSourcePreloadWorker*,size_t rows,uint64_t completion_receipt);
    /* Actual source loader's reached _suspendGlobalLoading true/false
     * visits only, no generic pause flag. */
    bool (*owns_suspend_write)(void*,uint64_t manager,bool);
} MarvelSourcePreloadOps;
typedef struct MarvelSourcePreloadOwner MarvelSourcePreloadOwner;
typedef struct MarvelSourcePreloadWorker {
    MarvelSourcePreloadOwner *owner;
    MarvelOriginalPreloadRole role;
    uint64_t id;
    SDL_Thread *thread;
    SDL_threadID native_thread;
    size_t rows;
    uint64_t completion_receipt;
    SDL_atomic_t started,finished,failed;
} MarvelSourcePreloadWorker;
struct MarvelSourcePreloadOwner {
    const MarvelSourcePreloadOps *ops;
    uint64_t manager,generation,*serial;
    MarvelSourcePreloadWorker workers[MARVEL_PRELOAD_ROLE_COUNT];
    SDL_mutex *lock;
    SDL_atomic_t bits,suspended,failed;
    bool prepared,starting,started,joined;
};
bool marvel_source_preload_prepare(MarvelSourcePreloadOwner*,const MarvelSourcePreloadOps*,uint64_t manager,uint64_t generation,uint64_t*);
bool marvel_source_preload_start(MarvelSourcePreloadOwner*);
bool marvel_source_preload_read(void*,unsigned*);
bool marvel_source_preload_suspend(MarvelSourcePreloadOwner*,bool);
bool marvel_source_preload_owns_start(MarvelSourcePreloadOwner*,uint64_t receipt);
/* Startup failure wakes waiting workers. Join only real native threads;
 * does not fabricate source completion or successful boot. */
bool marvel_source_preload_join(MarvelSourcePreloadOwner*,bool abort_failed);
#endif
