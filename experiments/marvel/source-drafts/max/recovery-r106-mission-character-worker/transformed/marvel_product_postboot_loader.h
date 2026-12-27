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
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    /* Actual #20091 GameInfo.Singleton, get_CurrentStageData, same
       distinct Prologue object, before virtual Init and ResetReady. */
    bool(*read_actual_prologue_stage_data)(void*,const MarvelNYNativeCurrentContext*,uint64_t,const MarvelStageDataObject**);
#endif
    bool(*enter_actual_loader)(void*,uint64_t,SDL_threadID); /* source culture and affinity */
    /* Original #20079 _suspendGlobalLoading=true before actual Renderer.Start,
       Renderer.Stop just after source RegainFocus; suspend remains through
       the subsequent GC/log/WaitForGameSync/network/ReadyUp source tail. */
    bool(*suspend_actual_global_loading)(void*,bool);
    bool(*begin_actual_renderer_loading)(void*);
    bool(*end_actual_renderer_loading)(void*);
    bool(*kill_actual_current)(void*,const MarvelNYNativeCurrentContext*); /* actual Uninit/content retire */
    bool(*reload_actual_asset_packs_if_needed)(void*);
    bool(*clear_actual_received_sync)(void*);
    /* Original actual ContextInfo append, ContentManager ctor, source
       path, actual Context ctor/assignment in that order. Must publish
       to shared state via exact staged source calls; no subtype Init yet. */
    bool(*create_actual_registered)(void*,MarvelNYNativeContextKind,uint64_t,uint64_t,MarvelProductPostbootCreated*);
    /* After exact subtype Init/Reset entry: real Load and RegainFocus. */
    bool(*finish_actual_load)(void*,MarvelNYNativeContextKind,uint64_t,uint64_t);
    /* After real Renderer.Stop, original remaining source cleanup/log and
       network channel + actual PlayerManager.ReadyUp. No second Load. */
    bool(*finish_actual_load_tail)(void*,MarvelNYNativeContextKind,uint64_t,uint64_t);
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
typedef enum MarvelProductPostbootPlayerEarlyPhase {
 MARVEL_POSTBOOT_PLAYER_DONE_LOADING=1,
 MARVEL_POSTBOOT_PLAYER_CLEAR_JUST_DONE,
 MARVEL_POSTBOOT_PLAYER_FADED_IN
} MarvelProductPostbootPlayerEarlyPhase;
typedef struct MarvelProductPostbootWorkerPlayerObservation {
    uint64_t visit,old_context,ticket,worker;
    float dt;
    bool started,pending_fade,accepted_fixed,current_dispatched;
    MarvelProductPostbootPlayerEarlyPhase postload;
    uint64_t current_context,completed_worker;
} MarvelProductPostbootWorkerPlayerObservation;
struct MarvelProductMissionCharacterReceipt;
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
    bool prepared,main_only,source_inflight,popup_gate_live,observed_stopped,done_loading_source;
    bool debug_gate_live,loading_gate_live,pause_gate_live,dlc_gate_live;
    MarvelProductPostbootWorkerPlayerObservation worker_player_observation,pending_player_observation,accepted_player_observation,postload_player_observation;
    uint64_t first_mission_old_context,first_mission_completed_worker,first_mission_completed_ticket,first_mission_completed_context;
    uint64_t before_load_ticket,before_load_worker;
    bool before_load_live;
    bool registry_create_live; /* actual loader TLS create callback, not telemetry */
    const struct MarvelProductMissionCharacterReceipt *character_receipt;
    MarvelProductPostbootWorkerPlayerObservation character_accepted,character_pending,character_worker,character_postload;
    uint64_t character_completed_worker,character_completed_ticket,character_completed_context;
} MarvelProductPostbootLoader;
/* Prepare after actual BootRuntime and before product BindPostbootContext.
   h.context.actual_async must point at this exact owner ops. */
bool marvel_product_postboot_loader_prepare_retained_main(MarvelProductPostbootLoader*,MarvelStage01ProductApplicationOwner*,MarvelProductContextState*,const MarvelProductPostbootSourceOps*);
bool marvel_product_postboot_loader_prepare(MarvelProductPostbootLoader*,MarvelStage01ProductApplicationOwner*,MarvelProductContextState*,const MarvelProductPostbootSourceOps*);
/* Actual source DoneLoading after loading animation hides, before Message14. */
bool marvel_product_postboot_loader_clear_render_loading(MarvelProductPostbootLoader*,uint64_t worker,uint64_t ticket,const MarvelNYNativeCurrentContext*);
/* Exact completed source Context.Tick observation, not an input receipt. */
bool marvel_product_postboot_loader_read_worker_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);
/* Separate completed pending-fade Context.Tick occurrence: no worker. */
bool marvel_product_postboot_loader_read_pending_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);
/* Same fixed as a genuine newly queued Main/Popup first Mission action.
 * Observed only after the completed current/Popup and DLC source tail. */
bool marvel_product_postboot_loader_read_accepted_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);
/* Original DoneLoading/clear_just_done/faded-in early returns, after
 * genuine first Mission ContextInfo registration and worker retirement. */
bool marvel_product_postboot_loader_read_postload_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);
/* Distinct actual MissionSelect -> CharacterSelect source phases.
 * These observations never alias first Main->Mission receipts. */
bool marvel_product_postboot_loader_bind_character_receipt(MarvelProductPostbootLoader*,const struct MarvelProductMissionCharacterReceipt*);
bool marvel_product_postboot_loader_read_character_accepted(const MarvelProductPostbootLoader*,uint64_t,float,MarvelProductPostbootWorkerPlayerObservation*);
bool marvel_product_postboot_loader_read_character_pending(const MarvelProductPostbootLoader*,uint64_t,float,MarvelProductPostbootWorkerPlayerObservation*);
bool marvel_product_postboot_loader_read_character_worker(const MarvelProductPostbootLoader*,uint64_t,float,MarvelProductPostbootWorkerPlayerObservation*);
bool marvel_product_postboot_loader_read_character_postload(const MarvelProductPostbootLoader*,uint64_t,float,MarvelProductPostbootWorkerPlayerObservation*);


/* Actual #20091 before worker/source shouldRenderLoading is published.
 * Only valid synchronously inside the reached before_actual_load hook. */
bool marvel_product_postboot_loader_owns_first_mission_reset(const MarvelProductPostbootLoader*,uint64_t old,uint64_t ticket,uint64_t visit);

bool marvel_product_postboot_context_tick(void*,MarvelNYNativeContextOwner*,uint64_t,float);
/* Actual current postboot native loader TLS and source ticket, usable by
   source registry/renderer/content leaves while source worker is live. */
bool marvel_product_postboot_loader_owns_worker(const MarvelProductPostbootLoader*,uint64_t ticket,uint64_t worker);
#endif
