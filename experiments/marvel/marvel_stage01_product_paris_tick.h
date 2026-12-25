#ifndef MARVEL_STAGE01_PRODUCT_PARIS_TICK_H
#define MARVEL_STAGE01_PRODUCT_PARIS_TICK_H
#include <stdbool.h>
#include <stdint.h>
/* Actual original Game.exe Paris.Tick #52 source order. The outer host
 * frame lease is independent of any individual fixed ContextManager visit.
 * Source globals must be real same-session instances; no stub operations. */
typedef enum MarvelParisTickVisit {
    MARVEL_PARIS_RENDERER_TICK, MARVEL_PARIS_SAVE_TICK, MARVEL_PARIS_ACHIEVEMENT_TICK,
    MARVEL_PARIS_INPUT_TICK, MARVEL_PARIS_ACTION_TICK, MARVEL_PARIS_CONTEXT_TICK,
    MARVEL_PARIS_EPIC_TICK, MARVEL_PARIS_PLATFORM_TICK, MARVEL_PARIS_PLAYER_TICK,
    MARVEL_PARIS_IAP_TICK, MARVEL_PARIS_NETWORK_TICK, MARVEL_PARIS_GAMEINFO_TICK
} MarvelParisTickVisit;
typedef struct MarvelProductParisTickOps {
    void *ctx;
    bool (*owns_outer_frame)(void*,uint64_t,float);
    bool (*read_init_state)(void*,bool*,bool*);
    bool (*start_init)(void*);
    bool (*finish_init)(void*);
    bool (*read_source_frame_step)(void*,float*);
    bool (*read_game_active)(void*,bool*);
    bool (*read_steam_overlay)(void*,bool*);
    bool (*set_input_game_active)(void*,bool);
    bool (*set_context_frame_changed)(void*,bool);
    bool (*read_context_frame_changed)(void*,bool*);
    /* Fixed-step visits get unique source visit IDs (same ID within one
     * fixed step); outer visits get the real outer frame ID separately. */
    bool (*visit)(void*,MarvelParisTickVisit,uint64_t outer,uint64_t fixed,float);
    bool (*audio_tick)(void*,uint64_t outer,float,bool game_active,bool frame_changed);
    bool (*read_music_debug_trace)(void*,bool*);
    bool (*read_button_just_pressed)(void*,unsigned,unsigned,bool*);
    bool (*clear_music_trace_logs)(void*);
    bool (*read_should_exit)(void*,bool*);
    bool (*uninit)(void*);
    bool (*exit_game)(void*);
} MarvelProductParisTickOps;
typedef struct MarvelProductParisTick {
    const MarvelProductParisTickOps *ops;
    float frame_accumulator,audio_dt;
    uint64_t last_outer,next_fixed;
    bool prepared,failed,exited,audio_visit_live,audio_game_active,audio_frame_changed;
} MarvelProductParisTick;
/* Source CLR fresh _frameAccumulator=0, before actual StartInit. */
bool marvel_product_paris_tick_prepare(MarvelProductParisTick*,const MarvelProductParisTickOps*);
bool marvel_product_paris_tick(MarvelProductParisTick*,uint64_t,float elapsed);
/* Genuine synchronous original AudioManager.Tick source occurrence. */
bool marvel_product_paris_tick_owns_audio_visit(const MarvelProductParisTick*,uint64_t,float,bool,bool);
#endif
