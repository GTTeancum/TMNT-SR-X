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
 unsigned postboot_kind;
 MarvelCookedBytes postboot_type;
 bool postboot_bound,postboot_should_render_loading,exiting;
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
 bool ready,context_initialized,worker_alive,just_done,handed_off;
 unsigned postboot_kind,postboot_pending_kind;
 MarvelCookedBytes postboot_type;
 bool postboot_bound,postboot_should_render_loading,exiting;
} MarvelProductContextState;
bool marvel_product_context_state_prepare(MarvelProductContextState*,const struct MarvelStage01NativeBootRuntime*,const struct MarvelProductGlobalServices*,uint64_t,uint64_t,void*,bool(*)(void*,bool));
bool marvel_product_context_state_owns_boot(const MarvelProductContextState*,const struct MarvelStage01NativeBootRuntime*,const struct MarvelProductGlobalServices*);
bool marvel_product_context_state_read(const MarvelProductContextState*,MarvelProductContextSnapshot*);
/* Only actual #20081 after same source RequestFadeOut. */
bool marvel_product_context_state_mark_exiting(MarvelProductContextState*,uint64_t context,uint64_t ticket,const void*actual_source_object);
bool marvel_product_context_state_use_global(MarvelProductContextState*,bool);
/* Internal hooks called ONLY from actual original corresponding source
 * request/worker/registry/fade events, workers never infer manager commit. */
bool marvel_product_context_state_initialize_loading(MarvelProductContextState*,const struct MarvelProductGlobalServices*,uint64_t);
bool marvel_product_context_state_request(MarvelProductContextState*,uint64_t,uint64_t,MarvelSourceBootKind);
bool marvel_product_context_state_worker_begin(MarvelProductContextState*,uint64_t,uint64_t);
bool marvel_product_context_state_worker_end(MarvelProductContextState*,uint64_t);
bool marvel_product_context_state_register(MarvelProductContextState*,uint64_t,uint64_t,uint64_t,MarvelSourceBootKind,const void*);
bool marvel_product_context_state_retire(MarvelProductContextState*,uint64_t);
bool marvel_product_context_state_done(MarvelProductContextState*,uint64_t,uint64_t,uint64_t);
bool marvel_product_context_state_clear_done(MarvelProductContextState*);
bool marvel_product_context_state_faded(MarvelProductContextState*);
bool marvel_product_context_state_handoff(MarvelProductContextState*,uint64_t,uint64_t);
/* Actual original LoadContext worker before retirement or registration.
   Read source pending identity and Loading under the same mutex; never
   inspect mutable pending fields outside this synchronized source visit. */
bool marvel_product_context_state_owns_loader_wait(const MarvelProductContextState*,const struct MarvelStage01NativeBootRuntime*,
    uint64_t worker,uint64_t ticket,uint64_t prior,MarvelSourceBootKind target);
/* Actual postboot path uses this SAME original ContextManager source
   state and mutex after real Main handoff. Native kind values are exact
   MarvelNYNativeContextKind. Callback caller owns actual source phases,
   worker TLS and registered current ContextInfo, no second manager. */
bool marvel_product_context_state_postboot_request(MarvelProductContextState*,uint64_t old,unsigned old_kind,unsigned target,uint64_t ticket);
bool marvel_product_context_state_postboot_worker_begin(MarvelProductContextState*,uint64_t worker,uint64_t ticket);
bool marvel_product_context_state_postboot_owns_loader(const MarvelProductContextState*,uint64_t old,unsigned old_kind,unsigned target,uint64_t ticket,uint64_t worker);
/* Actual process PlayerManager.Tick may overlap the retained first
 * Main-to-Mission loader. No CurrentContextInfo object/path is read. */
bool marvel_product_context_state_owns_first_mission_worker(const MarvelProductContextState*,uint64_t old,uint64_t ticket,uint64_t worker);
/* Actual first Main-to-Mission pending fade before #20091 worker birth. */
bool marvel_product_context_state_owns_first_mission_fade(const MarvelProductContextState*,uint64_t old,uint64_t old_ticket,uint64_t ticket,const void*actual_main);
/* Distinct actual MissionSelect -> CharacterSelect source request. */
bool marvel_product_context_state_owns_mission_character_fade(const MarvelProductContextState*,uint64_t,uint64_t,uint64_t,const void*);
bool marvel_product_context_state_owns_mission_character_worker(const MarvelProductContextState*,uint64_t,uint64_t,uint64_t);

bool marvel_product_context_state_postboot_retire(MarvelProductContextState*,uint64_t old);
/* Actual source ContextInfo is appended BEFORE ContentManager/Context ctor.
 * The actual Context field is null until original ctor returns; clear again
 * after actual Uninit+Dispose, before original Content.Unload/Dispose. */
bool marvel_product_context_state_postboot_add_info(MarvelProductContextState*,uint64_t id,uint64_t ticket,uint64_t worker,unsigned kind);
bool marvel_product_context_state_postboot_set_path(MarvelProductContextState*,uint64_t id,uint64_t worker,MarvelCookedBytes actual_path);
bool marvel_product_context_state_postboot_set_object(MarvelProductContextState*,uint64_t id,uint64_t worker,const void* actual_object);
bool marvel_product_context_state_postboot_clear_object(MarvelProductContextState*,uint64_t id,uint64_t worker,const void* actual_object);
bool marvel_product_context_state_postboot_worker_end(MarvelProductContextState*,uint64_t worker);
bool marvel_product_context_state_postboot_done(MarvelProductContextState*,uint64_t worker,uint64_t ticket,uint64_t id);
bool marvel_product_context_state_postboot_clear_render_loading(MarvelProductContextState*,uint64_t,uint64_t);
bool marvel_product_context_state_postboot_clear_done(MarvelProductContextState*);
bool marvel_product_context_state_postboot_faded(MarvelProductContextState*);
struct MarvelNYNativeAsyncState;
bool marvel_product_context_state_postboot_read_async(void*,struct MarvelNYNativeAsyncState*);
#endif
