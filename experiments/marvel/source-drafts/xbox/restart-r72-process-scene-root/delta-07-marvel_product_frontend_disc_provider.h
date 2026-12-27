#ifndef MARVEL_PRODUCT_FRONTEND_DISC_PROVIDER_H
#define MARVEL_PRODUCT_FRONTEND_DISC_PROVIDER_H
#define MARVEL_PRODUCT_DISC_LOAD_ROUTE_V2 1
#include "marvel_product_process_ctor.h"
#include "marvel_product_frontend_content_owner.h"
#include "marvel_product_context_state.h"
#include "marvel_stage01_native_menu_owner.h"
#include "marvel_stage01_native_logo_content.h"
#include "marvel_stage01_opening_video_proof_owner.h"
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
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 MarvelSourceObjectCache typed_cache;
 /* Original real #9766 local constructor CLR null. Original #9772
    ordinary direct caller is global worker only, not local manager. */
 const void *compressed_json_cache;
#endif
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
struct MarvelProductNativeOverlayBoot;
struct MarvelProductMultiDashOwner;
struct MarvelProductDashItem;
typedef struct MarvelProductEarlyMenuRead {
 MarvelCookedBytes source;
 const MarvelFrontendMenu *typed;
 uint64_t identity,manager;
} MarvelProductEarlyMenuRead;
struct MarvelProductMainMenuInit;
struct MarvelProductMainMenuItem;
typedef struct MarvelProductRegisteredMainMenu {
 MarvelProductContentContext consumer,owner;
 MarvelCookedBytes source;
 const MarvelFrontendMenu *typed;
 const MarvelNativeMenuControl *control;
 const struct MarvelProductMainMenuInit *notification_main;
 const struct MarvelProductMainMenuItem *notification_item;
 uint64_t identity,ticket;
 char pending[192],raw_pending[192];
} MarvelProductRegisteredMainMenu;
typedef struct MarvelProductRegisteredLogoContent {
 MarvelProductContentContext consumer,static_owner;
 MarvelNativeLogoTextureOwner texture;
 MarvelControllerOriginalContent raw_source;
 MarvelStage01NativeLogoProductAnimOps animation;
 MarvelCookedBytes raw;
 uint64_t ticket,native_static_serial;
 unsigned next;
 const MarvelSourceLogoInfo *inflight;
 char global_pending[192];
 bool prepared;
} MarvelProductRegisteredLogoContent;
typedef struct MarvelProductRegisteredVideoContent {
 MarvelProductContentContext consumer,owner;
 MarvelStage01OpeningVideoProofOwner *proof;
 uint64_t ticket;
 bool loading,accepted,consumer_retired;
} MarvelProductRegisteredVideoContent;
struct MarvelProductFrontendDiscProvider {
 const MarvelProductFrontendDiscSourceOps *source;
 MarvelProductProcessCtor *process;
 MarvelStage01NativeBootRuntime *boot;
 MarvelProductGlobalServices *globals;
 MarvelProductFrontendContentOwner *frontend;
 MarvelProductFrontendContentOps ops;
 MarvelProductFrontendSharedLock frontend_lock;
 MarvelRetainedAnimSharedLock master_lock;
 MarvelFrontendFontSourceRoute font_route;
 MarvelProductFontReadOccurrence font_files[32],font_pending;
 size_t font_count;
 MarvelProductEarlyMenuRead early_menu[MARVEL_EARLY_MENU_COUNT];
 const MarvelNativeMenuControl *early_control;
 const struct MarvelProductNativeOverlayBoot *early_notification_root;
 const struct MarvelProductMultiDashOwner *early_notification_dash;
 const struct MarvelProductDashItem *early_notification_item;
 MarvelProductEarlyMenuKind early_kind;
 char early_pending[192];
 MarvelProductRegisteredMainMenu main_menu;
 MarvelProductRegisteredLogoContent logo_source;
 MarvelProductRegisteredVideoContent video_source;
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
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Actual current local/global manager identity only, not a cache
   completeness or load-occurrence proof. Caller must independently
   own the original source Monitor and exact source load scope. */
bool marvel_product_frontend_disc_typed_cache(MarvelProductFrontendDiscProvider*,MarvelProductContentContext,MarvelSourceObjectCache**);
bool marvel_product_frontend_disc_json_cache_miss(MarvelProductFrontendDiscProvider*,MarvelProductContentContext,MarvelCookedBytes);
#endif
bool marvel_product_frontend_disc_lock(void*);
bool marvel_product_frontend_disc_unlock(void*);
/* Original pre-CurrentContextInfo source GameMenu loads and exact typed
 * control resource occurrences through the actual process Global manager.
 * Root content load callback may delegate only the exact current pending
 * actual key to owns_early_global_load. */
bool marvel_product_frontend_disc_read_early_menu(MarvelProductFrontendDiscProvider*,MarvelProductEarlyMenuKind,const char*,uint64_t*,MarvelCookedBytes*);
bool marvel_product_frontend_disc_bind_early_typed(MarvelProductFrontendDiscProvider*,MarvelProductEarlyMenuKind,uint64_t,const MarvelFrontendMenu*);
bool marvel_product_frontend_disc_begin_early_dash_notification(MarvelProductFrontendDiscProvider*,const struct MarvelProductNativeOverlayBoot*,const struct MarvelProductMultiDashOwner*,const struct MarvelProductDashItem*);
bool marvel_product_frontend_disc_end_early_dash_notification(MarvelProductFrontendDiscProvider*,const struct MarvelProductDashItem*);
bool marvel_product_frontend_disc_begin_early_control(MarvelProductFrontendDiscProvider*,MarvelProductEarlyMenuKind,const MarvelNativeMenuControl*);
bool marvel_product_frontend_disc_end_early_control(MarvelProductFrontendDiscProvider*,const MarvelNativeMenuControl*);
bool marvel_product_frontend_disc_owns_early_global_load(MarvelProductFrontendDiscProvider*,uint64_t,MarvelCookedBytes);
bool marvel_product_frontend_disc_owns_early_raw(void*,const MarvelProductContentContext*,MarvelCookedBytes);
/* Original registered Main ContextInfo/ContentManager exists before its
 * source class constructor. Actual default LoadContent may still select
 * the actual global manager using live UseGlobal or existing global key. */
bool marvel_product_frontend_disc_read_registered_main_menu(MarvelProductFrontendDiscProvider*,uint64_t actual_context,uint64_t actual_ticket,const char*,uint64_t*,MarvelCookedBytes*);
bool marvel_product_frontend_disc_bind_registered_main_typed(MarvelProductFrontendDiscProvider*,uint64_t actual_context,uint64_t actual_ticket,uint64_t content,const MarvelFrontendMenu*);
bool marvel_product_frontend_disc_begin_registered_main_notification(MarvelProductFrontendDiscProvider*,const struct MarvelProductMainMenuInit*,const struct MarvelProductMainMenuItem*);
bool marvel_product_frontend_disc_end_registered_main_notification(MarvelProductFrontendDiscProvider*,const struct MarvelProductMainMenuItem*);
bool marvel_product_frontend_disc_owns_registered_main_menu(MarvelProductFrontendDiscProvider*,uint64_t actual_context,uint64_t actual_ticket,uint64_t content,const MarvelFrontendMenu*);
bool marvel_product_frontend_disc_begin_registered_main_control(MarvelProductFrontendDiscProvider*,uint64_t actual_context,uint64_t actual_ticket,const MarvelNativeMenuControl*);
bool marvel_product_frontend_disc_end_registered_main_control(MarvelProductFrontendDiscProvider*,const MarvelNativeMenuControl*);
bool marvel_product_frontend_disc_owns_registered_global_load(MarvelProductFrontendDiscProvider*,uint64_t,MarvelCookedBytes);
/* Actual exact source NinePatch/texture visit selects existing global
 * MMTX cache if original default route does; no second source texture. */
bool marvel_product_frontend_disc_load_registered_main_texture(MarvelProductFrontendDiscProvider*,MarvelProductMenuTextureContent*local,MarvelProductMenuTextureContent*global,MarvelCookedBytes,const MarvelNativeControllerTexture**);
/* Actual registered Logo context resource preparation: only private
 * manifest metadata. Actual first/subsequent source LoadNextLogo visits
 * acquire shared native master through real ContentManager routing. */
bool marvel_product_frontend_disc_prepare_logo_content(MarvelProductFrontendDiscProvider*,MarvelStage01NativeLogoContent*,uint64_t actual_context,uint64_t actual_ticket,const char *animation_manifest,const uint8_t[32],const char *static_manifest,const uint8_t[32]);
bool marvel_product_frontend_disc_owns_logo_global_load(MarvelProductFrontendDiscProvider*,uint64_t,MarvelCookedBytes);
bool marvel_product_frontend_disc_retire_logo_global(MarvelProductFrontendDiscProvider*,uint64_t completed_frame);
/* Actual VideoContext.Init source LoadContent<Video> after original base
 * Init and display-shader disable, on actual registered loader. This is
 * not a preloaded video object or an invented scope. */
bool marvel_product_frontend_disc_prepare_video_source(MarvelProductFrontendDiscProvider*,MarvelStage01OpeningVideoProofOwner*,
 uint64_t context,uint64_t ticket,MarvelCookedBytes original_key,const char *manifest,const uint8_t expected_sha[32]);
bool marvel_product_frontend_disc_owns_video_source(MarvelProductFrontendDiscProvider*,const MarvelStage01OriginalVideoSourceLease*,uint64_t context);
/* Called only after actual VideoContext.Uninit and VideoPlayer.Dispose,
 * source native decoder/audio/source borrows detached, before registry
 * retires this real ContextInfo. Actual global cache remains retained. */
bool marvel_product_frontend_disc_retire_video_source(MarvelProductFrontendDiscProvider*,MarvelStage01OpeningVideoProofOwner*,uint64_t context,uint64_t completed_frame);
bool marvel_product_frontend_disc_retire_video_global(MarvelProductFrontendDiscProvider*,uint64_t completed_frame);

#endif
