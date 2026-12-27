#ifndef MARVEL_SOURCE_FNA_RETIREMENT_H
#define MARVEL_SOURCE_FNA_RETIREMENT_H
#include "marvel_source_fna_managers.h"
#include <SDL_thread.h>
#ifdef TMNX_MARVEL_FNA_RETIRE_SOURCE
typedef struct MarvelSourceFnaRetirement MarvelSourceFnaRetirement;
typedef enum MarvelSourceFnaRetirePhase {
 MSFR_PREFLIGHT=1,MSFR_ENTER,MSFR_VALUE,MSFR_UNINIT,MSFR_STACK_CLEAR,MSFR_TYPED_CLEAR,
 MSFR_DISPOSE_OBJECT,MSFR_DISPOSABLE_CLEAR,MSFR_FNA_CLEAR,MSFR_LEAVE,MSFR_MANAGER_DISPOSE,MSFR_DONE
} MarvelSourceFnaRetirePhase;
typedef struct MarvelSourceFnaRetireOps {
 void*ctx;
 /* Actual old ContextInfo.Context field null, same local ContentManager
    field, #20096 exact live loader and real original static Monitor.
    Pure source ownership/phase receipt, no source operation dispatch. */
 bool(*owns_phase)(void*,const MarvelSourceFnaRetirement*,MarvelSourceFnaRetirePhase,unsigned,size_t);
 /* Independent actual complete prior typed/FNA source history and
    detached source consumers. No raw cache, empty shape or atlas alias. */
 bool(*owns_complete_history)(void*,const MarvelSourceFnaRetirement*);
 /* Original ConcurrentDictionary.Values traversal, not insertion-order
    assumption. Pure retained source key/object identity. */
 bool(*read_actual_value)(void*,const MarvelSourceFnaRetirement*,size_t,const MarvelSourceObjectCacheItem**);
 /* Source #9786 isinst ParisObject TypeDef2228; only actual true class
    invokes Initialized getter. Never infer from port enum. */
 bool(*read_actual_paris_class)(void*,const MarvelSourceFnaRetirement*,const MarvelSourceObjectCacheItem*,bool*);
 bool(*read_actual_initialized)(void*,const MarvelSourceFnaRetirement*,const MarvelSourceObjectCacheItem*,bool*);
 bool(*actual_uninit)(void*,const MarvelSourceFnaRetirement*,const MarvelSourceObjectCacheItem*);
 bool(*owns_actual_uninit)(void*,const MarvelSourceFnaRetirement*,const MarvelSourceObjectCacheItem*);
 /* Retained original stack Item even when Obj null (GameMenu excluded
    from dictionary). Root proves each actual stack item and no dangling
    source consumer, prior source result. */
 bool(*owns_stack_item)(void*,const MarvelSourceFnaRetirement*,const MarvelSourceObjectCacheItem*);
 /* Genuine virtual IDisposable.Dispose and actual resulting native
    resource/graphics weak reference/IsDisposed receipt. Source Video
    isn't in this List; it does NOT receive such a call. */
 bool(*dispose_actual_fna)(void*,const MarvelSourceFnaRetirement*,const MarvelFnaObjectEntry*);
 bool(*owns_actual_fna_disposed)(void*,const MarvelSourceFnaRetirement*,const MarvelFnaObjectEntry*);
 /* Pure lifetime proof before native GC-equivalent backing free. The
    actual managed source Clear already ended cache visibility earlier. */
 bool(*owns_detached_item_release)(void*,const MarvelSourceFnaRetirement*,const MarvelSourceObjectCacheItem*);
} MarvelSourceFnaRetireOps;
struct MarvelSourceFnaRetirement {
 MarvelSourceFnaManagerRegistry*registry;
 MarvelSourceFnaManager*manager;
 SDL_mutex*monitor;
 const MarvelSourceFnaRetireOps*ops;
 const void*actual_old_context;
 uint64_t context,ticket,worker,frame;
 SDL_threadID thread;
 MarvelSourceObjectCacheItem**detached_items;
 size_t detached_count;
 const MarvelSourceObjectCacheItem*current_value;
 const MarvelFnaObjectEntry*current_disposable;
 unsigned round,uninit_count,dispose_count;
 size_t index;
 MarvelSourceFnaRetirePhase phase;
 bool prepared,entered,locked,failed,complete,backing_released;
};
bool marvel_source_fna_retirement_prepare(MarvelSourceFnaRetirement*,MarvelSourceFnaManagerRegistry*,MarvelSourceFnaManager*,SDL_mutex*,const MarvelSourceFnaRetireOps*,const void*,uint64_t,uint64_t,uint64_t,uint64_t);
/* Source #20096 first explicit virtual Unload, then Dispose invokes
   second virtual Unload, then source weak manager removal. */
bool marvel_source_fna_retirement_run(MarvelSourceFnaRetirement*);
/* Native backing release is not original source Dispose; actual GC
   eligibility depends on independently detached native source receipts. */
bool marvel_source_fna_retirement_release_detached(MarvelSourceFnaRetirement*);
#endif
#endif
