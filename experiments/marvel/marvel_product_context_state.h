#ifndef MARVEL_PRODUCT_CONTEXT_STATE_H
#define MARVEL_PRODUCT_CONTEXT_STATE_H
#include "marvel_stage01_source_boot_frontend.h"
#include <SDL_mutex.h>
#include <SDL_atomic.h>
struct MarvelStage01NativeBootRuntime;
struct MarvelProductGlobalServices;
/* Same original ContextManager source instance from its early constructor.
 * Original Loading getter = justDoneLoading || actual loader IsAlive ||
 * (LoadingState != 5 && LoadingState != 3). Actual CurrentContextInfo is
 * registry top, installed BEFORE original Init and not manager commit. */
typedef struct MarvelProductContextSnapshot {
 uint64_t context,ticket,worker,manager,generation;
 MarvelSourceBootKind kind;
 unsigned loading_state;
 bool loading,use_global_content,editor,worker_alive,just_done,handed_off;
 const void *actual_source_object;
} MarvelProductContextSnapshot;
typedef struct MarvelProductContextState {
 const struct MarvelStage01NativeBootRuntime *boot;
 const struct MarvelProductGlobalServices *globals;
 SDL_mutex *mutex;
 SDL_atomic_t use_global_content,failed;
 uint64_t manager,generation,context,ticket,worker,pending_ticket,source_context;
 MarvelSourceBootKind kind,pending_kind;
 const void *actual_source_object;
 void *source;
 bool (*owns_actual_use_global_write)(void*,bool);
 unsigned loading_state;
 bool ready,worker_alive,just_done,handed_off;
} MarvelProductContextState;
bool marvel_product_context_state_prepare(MarvelProductContextState*,const struct MarvelStage01NativeBootRuntime*,const struct MarvelProductGlobalServices*,uint64_t,uint64_t,void*,bool(*)(void*,bool));
bool marvel_product_context_state_owns_boot(const MarvelProductContextState*,const struct MarvelStage01NativeBootRuntime*,const struct MarvelProductGlobalServices*);
bool marvel_product_context_state_read(const MarvelProductContextState*,MarvelProductContextSnapshot*);
bool marvel_product_context_state_use_global(MarvelProductContextState*,bool);
/* Internal hooks called ONLY from actual original corresponding source
 * request/worker/registry/fade events, workers never infer manager commit. */
bool marvel_product_context_state_request(MarvelProductContextState*,uint64_t,uint64_t,MarvelSourceBootKind);
bool marvel_product_context_state_worker_begin(MarvelProductContextState*,uint64_t,uint64_t);
bool marvel_product_context_state_worker_end(MarvelProductContextState*,uint64_t);
bool marvel_product_context_state_register(MarvelProductContextState*,uint64_t,uint64_t,uint64_t,MarvelSourceBootKind,const void*);
bool marvel_product_context_state_retire(MarvelProductContextState*,uint64_t);
bool marvel_product_context_state_done(MarvelProductContextState*,uint64_t,uint64_t,uint64_t);
bool marvel_product_context_state_clear_done(MarvelProductContextState*);
bool marvel_product_context_state_faded(MarvelProductContextState*);
bool marvel_product_context_state_handoff(MarvelProductContextState*,uint64_t,uint64_t);
#endif
