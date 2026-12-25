#ifndef MARVEL_PRODUCT_FRONTEND_DISC_PROVIDER_H
#define MARVEL_PRODUCT_FRONTEND_DISC_PROVIDER_H
#define MARVEL_PRODUCT_DISC_LOAD_ROUTE_V2 1
#include "marvel_product_process_ctor.h"
#include "marvel_product_frontend_content_owner.h"
#include "marvel_product_context_state.h"
#include "marvel_stage01_native_menu_owner.h"
/* Concrete original native disc/cache owner. Root supplies only actual
 * reached source ContextManager selection and event/renderer boundaries;
 * no callback may substitute a synthetic ContextInfo or resource lease. */
typedef struct MarvelProductFrontendDiscProvider MarvelProductFrontendDiscProvider;
typedef struct MarvelProductFrontendLoadRoute {
 /* Actual original overload arguments, not inferred from key. The
  * single-arg source overload reads UseGlobalContentManager into
  * force_global; explicit overload can override it. */
 bool force_global,use_global,uses_default_overload,force_reload;
 bool preloaded_names_present,named_global,is_actual_global_loading_thread;
} MarvelProductFrontendLoadRoute;
typedef struct MarvelProductFrontendDiscSourceOps {
 void *ctx;
 /* Actual original source global worker thread, not arbitrary native worker.
  * Main and real BootRuntime loader are independently checked below. */
 bool (*owns_current_global_worker)(void*,uint64_t generation);
 /* Actual reached ContextManager.LoadContent call and authored route flags.
  * Provider resolves actual current context, ForceGlobal, source-global
  * preloaded dictionary and current source UseGlobalContentManager. */
 bool (*read_actual_load_route)(void*,const MarvelProductContentContext*,MarvelCookedBytes,MarvelProductFrontendLoadRoute*);
 bool (*owns_actual_language_change)(void*,int);
 bool (*set_actual_japanese)(void*,bool);
 bool (*send_actual_language_changed)(void*);
 bool (*owns_actual_native_load)(void*,const MarvelProductAnimatorSource*,bool paged);
 bool (*owns_actual_existing_master)(void*,const MarvelProductAnimatorSource*,const MarvelRetainedAnimAsset*);
 bool (*owns_actual_view_release)(void*,const MarvelProductContentContext*,const MarvelFrontendAnimLease*);
 /* The actual source Context.Uninit/Dispose and native rendering fence,
  * checked independently. Never imply either from context replacement. */
 bool (*owns_actual_context_retirement)(void*,const MarvelProductContentContext*,const MarvelRetainedAnimAsset*);
 bool (*owns_actual_completed_frame)(void*,uint64_t);
 bool (*owns_actual_promotion)(void*,const MarvelProductAnimatorSource*,const MarvelRetainedAnimAsset*);
 bool (*owns_actual_global_retired)(void*,uint64_t);
} MarvelProductFrontendDiscSourceOps;
typedef struct MarvelProductFrontendDiscFile {
 char key[192];
 MarvelCookedBytes decoded;
} MarvelProductFrontendDiscFile;
typedef struct MarvelProductFrontendDiscContext {
 MarvelProductContentContext source;
 const MarvelStage01NativeBootContextInfo *record;
 uint64_t worker,ticket;
 MarvelProductFrontendDiscFile *files;
 size_t count,capacity;
 bool allocated,attached,retired;
} MarvelProductFrontendDiscContext;
typedef struct MarvelProductFontReadOccurrence {
 char key[192];
 uint8_t sha[32];
 uint64_t manager,generation;
 size_t extent;
 MarvelFrontendFontSourceKind kind;
 /* Actual source default-overload UseGlobalContentManager read. List
  * explicit override is independently identified by kind. */
 bool default_use_global,accepted;
} MarvelProductFontReadOccurrence;
typedef enum MarvelProductEarlyMenuKind {
 MARVEL_EARLY_MENU_SAVING=0,MARVEL_EARLY_MENU_POPUP=1,MARVEL_EARLY_MENU_DLC=2,
 MARVEL_EARLY_MENU_MULTIDASH=3,MARVEL_EARLY_MENU_COUNT=4
} MarvelProductEarlyMenuKind;
typedef struct MarvelProductEarlyMenuRead {
 MarvelCookedBytes source;
 const MarvelFrontendMenu *typed;
 uint64_t identity,manager;
} MarvelProductEarlyMenuRead;
struct MarvelProductFrontendDiscProvider {
 const MarvelProductFrontendDiscSourceOps *source;
 MarvelProductProcessCtor *process;
 MarvelStage01NativeBootRuntime *boot;
 MarvelProductGlobalServices *globals;
 MarvelProductFrontendContentOwner *frontend;
 MarvelProductFrontendContentOps ops;
 MarvelProductFrontendSharedLock frontend_lock;
 MarvelFrontendFontSourceRoute font_route;
 MarvelProductFontReadOccurrence font_files[32],font_pending;
 size_t font_count;
 MarvelProductEarlyMenuRead early_menu[MARVEL_EARLY_MENU_COUNT];
 const MarvelNativeMenuControl *early_control;
 MarvelProductEarlyMenuKind early_kind;
 char early_pending[192];
 MarvelRetainedAnimOwner master;
 MarvelCookedBytes controller_manifest;
 uint8_t master_sha[32],controller_sha[32];
 uint64_t generation,global_manager;
 MarvelProductFrontendDiscContext contexts[3];
 size_t contexts_used;
 bool prepared,global_active,failed;
};
/* Resource prequalification only. Reads approved exact Product100 MANB
 * and MCBT metadata from actual mounted DVD; zero ANM sheet residency. */
bool marvel_product_frontend_disc_prepare(MarvelProductFrontendDiscProvider*,const MarvelProductFrontendDiscSourceOps*,
 MarvelProductProcessCtor*,MarvelStage01NativeBootRuntime*,MarvelProductGlobalServices*,MarvelProductFrontendContentOwner*,size_t view_capacity);
/* Actual source global ContentManager initialization at source
 * MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT, after ProcessCtor creates context. */
bool marvel_product_frontend_disc_activate_global(MarvelProductFrontendDiscProvider*);
/* Actual source LoadContext worker, before source registry registration.
 * Allocates independent native cache for actual original context; source
 * ContextInfo attached by the real subsequent registry current record. */
bool marvel_product_frontend_disc_create_context(void*,const MarvelBootContextRequest*);
/* Call at actual source context retirement, after all native source views
 * retired and actual completed frame. Releases only this original cache. */
bool marvel_product_frontend_disc_retire_context(MarvelProductFrontendDiscProvider*,uint64_t context,uint64_t completed_frame);
bool marvel_product_frontend_disc_read_context(void*,MarvelProductContentContext*);
bool marvel_product_frontend_disc_lock(void*);
bool marvel_product_frontend_disc_unlock(void*);
/* Original pre-CurrentContextInfo source GameMenu loads and exact typed
 * control resource occurrences through the actual process Global manager.
 * Root content load callback may delegate only the exact current pending
 * actual key to owns_early_global_load. */
bool marvel_product_frontend_disc_read_early_menu(MarvelProductFrontendDiscProvider*,MarvelProductEarlyMenuKind,const char*,uint64_t*,MarvelCookedBytes*);
bool marvel_product_frontend_disc_bind_early_typed(MarvelProductFrontendDiscProvider*,MarvelProductEarlyMenuKind,uint64_t,const MarvelFrontendMenu*);
bool marvel_product_frontend_disc_begin_early_control(MarvelProductFrontendDiscProvider*,MarvelProductEarlyMenuKind,const MarvelNativeMenuControl*);
bool marvel_product_frontend_disc_end_early_control(MarvelProductFrontendDiscProvider*,const MarvelNativeMenuControl*);
bool marvel_product_frontend_disc_owns_early_global_load(MarvelProductFrontendDiscProvider*,uint64_t,MarvelCookedBytes);
bool marvel_product_frontend_disc_owns_early_raw(void*,const MarvelProductContentContext*,MarvelCookedBytes);

#endif
