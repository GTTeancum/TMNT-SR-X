#ifndef MARVEL_STAGE01_SOURCE_BOOT_CONTEXT_MANAGER_H
#define MARVEL_STAGE01_SOURCE_BOOT_CONTEXT_MANAGER_H
#include "marvel_stage01_source_boot_frontend.h"
/* Source-only pre-title ContextManager implementation. Own real queued
 * identity, actual source fade, actual loading worker completion order,
 * actual source virtual FadeIn and Message14. Native product providers
 * must own global StartInit, source context allocations/registry and
 * original thread completion; never infer completed loading from delay. */
typedef struct MarvelBootContextRequest {
    MarvelSourceBootKind from,target;
    uint64_t source_context,ticket;
    MarvelCookedBytes type,video_path,after_video;
    float duration;
    uint8_t rgba[4];
    bool fade_music,initial;
} MarvelBootContextRequest;
typedef struct MarvelBootContextLoadObservation {
    uint64_t actual_context,worker;
    bool alive,stopped,source_tick_cutscene_finished;
} MarvelBootContextLoadObservation;
typedef struct MarvelBootContextTickGates {
    bool popup_visible,popup_tick_base;
    bool cheat_visible,debug_level_visible,debug_save_visible,debug_multiplayer_paused,freeze_context;
    bool editor,network_connected,game_active,have_local_host;
} MarvelBootContextTickGates;
typedef struct MarvelBootContextManagerOps {
    void *ctx;
    /* Actual source startup globals, exact original GameSettings and actual
     * original ContextManager.ThreadedLoad configuration (true in original).
     * Root native product must prove source load queues, not fixture values. */
    bool (*owns_global_boot)(void*,const MarvelSourceBootFrontendFields*);
    bool (*owns_switch_occurrence)(void*,const MarvelBootContextRequest*);
    bool (*fade_original_music)(void*,float);
    /* Actual source GameContextManager asset-pack branch, ResetReady, loading
     * animation request and actual thread/context worker creation. Worker
     * must uninit old, install actual ContextInfo before source Init/Reset/
     * Load, then RegainFocus and source LoadContext tail. */
    bool (*begin_actual_load)(void*,const MarvelBootContextRequest*,uint64_t*actual_worker);
    bool (*observe_actual_load)(void*,uint64_t,MarvelBootContextLoadObservation*);
    bool (*owns_actual_registered)(void*,MarvelSourceBootKind,uint64_t actual_context,uint64_t ticket);
    bool (*source_virtual_context_fade_in)(void*,uint64_t);
    bool (*source_loading_animation_visible)(void*,bool);
    bool (*source_send_message14)(void*);
    bool (*owns_frame_visit)(void*,uint64_t,float);
    /* Exact original first DebugLevelSelect/DebugSaveGameEditor/
     * DebugMultiplayerMenu/CheatManager and shader timer prefix. */
    bool (*tick_debug_prefix)(void*,float);
    /* Exact original log/save-icon/loading-animation Tick portion. */
    bool (*tick_loading_overlays)(void*,float);
    /* Actual source Popup.Tick + source branch gates. */
    bool (*tick_popup_and_read_gates)(void*,float,MarvelBootContextTickGates*);
    bool (*tick_registered_context)(void*,MarvelSourceBootKind,uint64_t,uint64_t visit,float);
    bool (*source_pause_current_context)(void*);
    bool (*tick_dlc_tail)(void*,float);
} MarvelBootContextManagerOps;
typedef struct MarvelBootContextManager {
    const MarvelBootContextManagerOps *ops;
    const MarvelSourceBootFrontendFields *fields;
    uint64_t *serial;
    MarvelBootContextRequest next;
    MarvelSourceBootKind current_kind;
    uint64_t current,entered_ticket,worker,last_visit;
    unsigned loading_state; /* original 0 request,4 fade-in,5 normal */
    bool prepared,failed,request_pending,just_done_loading,should_render_loading,ticking;
} MarvelBootContextManager;
/* At actual original Paris.StartInit request only, before any active
 * source context. Start initial Logo switch at original zero fade. */
bool marvel_boot_context_manager_prepare(MarvelBootContextManager *,const MarvelBootContextManagerOps *,
    const MarvelSourceBootFrontendFields *,uint64_t *durable_serial);
bool marvel_boot_context_manager_switch_video(void*,uint64_t,MarvelCookedBytes,MarvelCookedBytes,float,const uint8_t[4],bool,bool);
bool marvel_boot_context_manager_switch_main(void*,uint64_t,MarvelCookedBytes,float,const uint8_t[4],bool,bool);
bool marvel_boot_context_manager_fade_in(void*,uint64_t,float);
bool marvel_boot_context_manager_fade_out(void*,uint64_t,float,const uint8_t[4],bool);
bool marvel_boot_context_manager_read_fade(void*,uint64_t,unsigned*);
bool marvel_boot_context_manager_owns_context(void*,MarvelSourceBootKind,uint64_t);
bool marvel_boot_context_manager_owns_entry(void*,MarvelSourceBootKind,uint64_t,uint64_t);
/* Tick exact source ContextManager order at actual global frame.
 * Actual Loading state means source context tick gated, not fake EOF.
 * MainMenu source continues via real registered provider. */
bool marvel_boot_context_manager_tick(MarvelBootContextManager*,uint64_t visit,float dt);
#endif
