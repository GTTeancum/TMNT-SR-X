#ifndef MARVEL_PRODUCT_BOOT_CONTEXT_TAIL_OWNER_H
#define MARVEL_PRODUCT_BOOT_CONTEXT_TAIL_OWNER_H
#include "marvel_product_native_boot_router.h"
#include "marvel_product_boot_overlay_runtime.h"
#include "marvel_product_context_state.h"
/* Actual original ContextManager Load/Tick leaves joined to the same
 * product AppOwner and native source Root. No selected Stage or player
 * is inferred. The empty original boot-player branch is explicit. */
typedef struct MarvelProductBootContextTailOps {
    void*ctx;
    bool (*owns_actual_root)(void*,const MarvelStage01ProductApplicationOwner*);
    /* Executes original four debug menu Tick visits in order on actual
       closed/retail state, or refuses if a reached unsupported branch. */
    bool (*tick_actual_debug_menus)(void*,MarvelProductDebugOwner*,float);
    bool (*read_actual_save_loading)(void*,bool*);
    bool (*read_actual_button_type)(void*,unsigned,const TmnxOriginalPadSample*,unsigned*,bool*);
    bool (*complete_actual_pack_reload)(void*);
    /* Actual native renderer's original forced sampler state. Source
       AnisotropicClamp vs null, not a fabricated visual effect. */
    bool (*set_actual_forced_sampler)(void*,const MarvelProductBootRenderer*,uint64_t,bool);
    bool (*owns_actual_forced_sampler)(void*,const MarvelProductBootRenderer*,uint64_t,bool);
    /* Actual UpdatePlayers visit and source no-party/no pending sync
       before consuming the source ReadyUp in original PlayerManager.Tick. */
    bool (*owns_actual_empty_player_tick)(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float);
    bool (*prepare_actual_logo_content)(void*,MarvelStage01NativeLogoContent*,uint64_t);
    bool (*prepare_actual_video_source)(void*,MarvelStage01OpeningVideoProofOwner*,uint64_t);
    bool (*owns_actual_video_source)(void*,const MarvelStage01OriginalVideoSourceLease*,uint64_t);
    bool (*retire_actual_video_source)(void*,MarvelStage01OpeningVideoProofOwner*,uint64_t,uint64_t);
    bool (*owns_actual_load_tail)(void*,const MarvelBootContextRequest*,uint64_t);
    /* Optional live local-controller path. Required only on the reached
       nonempty source list, never fabricated for the boot-empty case.
       Actual ResetReady and SetReady mutate original ReadyContext on the
       exact PlayerInfo. NetInfo must be genuinely null, so no per-player
       Packet2 is generated in SetReady. */
    bool (*owns_actual_local_player)(void*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);
    bool (*reset_actual_player_ready)(void*,MarvelSourcePlayer*,uint64_t ticket);
    bool (*set_actual_player_ready)(void*,MarvelSourcePlayer*,uint64_t source_context,MarvelCookedBytes stripped_path);
    bool (*owns_actual_local_player_tick)(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float);
    bool (*owns_actual_process_player_tail)(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float);
} MarvelProductBootContextTailOps;
typedef struct MarvelProductBootContextTailOwner {
    const MarvelProductBootContextTailOps*source;
    MarvelStage01ProductApplicationOwner*app;
    MarvelProductNativeOuterFrame*outer;
    MarvelProductBootOverlayRuntime*overlays;
    MarvelProductBootRenderRegistration*render;
    MarvelProductLocalServices*local;
    MarvelSourcePlayerManager*players;
    MarvelProductNativeBootSource ops;
    float display_shader_timer;
    uint64_t last_ready_fixed,last_reset_ticket,last_load_context,last_sampler_context,packet_visit;
    unsigned channel_value;
    unsigned debug_ticks,pause_visits,ready_resets,load_tails,ready_up_visits,display_writes,sampler_writes;
    MarvelProductContextSnapshot ready_context;
    MarvelCookedBytes ready_name;
    uint64_t ready_fixed;
    bool ready_capture_live;
    bool prepared,failed,forced_sampler,player_getter_live,packet_reset_live,channel_write_live;
    uint64_t process_ready_online_fixed;
    bool process_ready_online;
} MarvelProductBootContextTailOwner;
bool marvel_product_boot_context_tail_prepare(MarvelProductBootContextTailOwner*,const MarvelProductBootContextTailOps*,
    MarvelStage01ProductApplicationOwner*,MarvelProductNativeOuterFrame*,MarvelProductBootOverlayRuntime*,
    MarvelProductBootRenderRegistration*,MarvelProductLocalServices*);
const MarvelProductNativeBootSource*marvel_product_boot_context_tail_ops(const MarvelProductBootContextTailOwner*);
bool marvel_product_boot_context_tail_before_load(void*,const MarvelBootContextRequest*);
bool marvel_product_boot_context_tail_player_tick(MarvelProductBootContextTailOwner*,uint64_t outer,uint64_t fixed,float);
bool marvel_product_boot_context_tail_player_tick_process(MarvelProductBootContextTailOwner*,uint64_t outer,uint64_t fixed,float);
bool marvel_product_boot_context_tail_owns_player_getter(const MarvelProductBootContextTailOwner*);
bool marvel_product_boot_context_tail_owns_resetready_packet(const MarvelProductBootContextTailOwner*,uint64_t,uint64_t,unsigned,const void*,bool,const void*);
bool marvel_product_boot_context_tail_owns_network_channel(const MarvelProductBootContextTailOwner*,uint64_t,unsigned);
bool marvel_product_boot_context_tail_owns_display_toggle(void*,uint64_t,bool);
bool marvel_product_boot_context_tail_read_shader_timer(const MarvelProductBootContextTailOwner*,float*);
/* Exact current original PlayerManager.Tick SetReady snapshot, held
   through the synchronous source local-player setter only. */
bool marvel_product_boot_context_tail_owns_ready_capture(const MarvelProductBootContextTailOwner*,const MarvelSourcePlayer*,uint64_t,uint64_t,MarvelCookedBytes);
#endif
