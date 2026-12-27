#ifndef MARVEL_PRODUCT_PARIS_RUNTIME_OWNER_H
#define MARVEL_PRODUCT_PARIS_RUNTIME_OWNER_H
#include "marvel_product_boot_occurrence_root.h"
#include "marvel_product_late_save_worker.h"
#include "marvel_product_native_core_services.h"
/* Concrete same process Paris.Tick source callback router. Actual native
 * game-active/quit/input/participant update providers remain explicit. */
typedef struct MarvelProductParisRuntimeSourceOps {
 void*ctx;
 bool(*owns_actual_root)(void*,const MarvelStage01ProductApplicationOwner*);
 bool(*read_actual_game_active)(void*,bool*);
 bool(*read_actual_should_exit)(void*,bool*);
 bool(*update_actual_players)(void*,MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float);
 /* Actual ButtonRender detection for real nonempty source roster. No
    fake player or input; renderer empty-list branch is direct here. */
 bool(*read_actual_button_flash)(void*,const MarvelSourcePlayerManager*,unsigned,unsigned,bool,bool*);
 bool(*read_actual_debug_music_trace)(void*,bool*);
 bool(*read_actual_debug_button)(void*,unsigned,unsigned,bool*);
 bool(*clear_actual_debug_music_trace)(void*);
 bool(*uninit_actual_application)(void*);
 bool(*exit_actual_game)(void*);
 bool(*draw_actual_postboot)(void*,const MarvelStage01ProductApplicationOwner*,uint64_t);
 bool(*read_actual_process_player_tail)(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float,bool*);
 bool(*finish_actual_process_player_tail)(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float);
} MarvelProductParisRuntimeSourceOps;
typedef struct MarvelProductParisRuntimeOwner {
 const MarvelProductParisRuntimeSourceOps*source;
 MarvelStage01ProductApplicationOwner*app;
 MarvelProductNativeOuterFrame*outer;
 MarvelProductParisTick*paris;
 MarvelProductNativeCoreServices*core;
 MarvelProductBootOccurrenceRoot*occurrence;
 MarvelProductLateSaveWorker*save;
 MarvelProductParisTickOps paris_ops;
 MarvelProductNativeOuterFrameOps outer_ops;
 TmnxOriginalPadSample pads[4];
 float button_flash[28][4],key_flash[256][4];
 uint64_t source_scan,last_input_fixed,platform_token,platform_fixed,save_outer;
 size_t renderer_ticks,button_tests,key_tests,input_ticks,action_ticks,achievement_ticks,epic_ticks,gameinfo_ticks;
 bool prepared,frame_changed,platform_inflight,player_getter_inflight,player_update_inflight,disable_button_flash;
 MarvelSourcePlayerManager *player_rows_owner;
 uint64_t player_rows_outer,player_rows_fixed,last_player_rows,last_platform_fixed;
 float player_rows_dt;
 bool player_rows_inflight;
} MarvelProductParisRuntimeOwner;
bool marvel_product_paris_runtime_prepare(MarvelProductParisRuntimeOwner*,const MarvelProductParisRuntimeSourceOps*,
 MarvelStage01ProductApplicationOwner*,MarvelProductNativeOuterFrame*,MarvelProductParisTick*,MarvelProductNativeCoreServices*,
 MarvelProductBootOccurrenceRoot*,MarvelProductLateSaveWorker*);
bool marvel_product_paris_runtime_prepare_outer(MarvelProductParisRuntimeOwner*);
bool marvel_product_paris_runtime_resume_startinit(MarvelProductParisRuntimeOwner*);
bool marvel_product_paris_runtime_step(MarvelProductParisRuntimeOwner*);
bool marvel_product_paris_runtime_owns_player_rows(const MarvelProductParisRuntimeOwner*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float dt);
bool marvel_product_paris_runtime_owns_player_getter(const MarvelProductParisRuntimeOwner*);
bool marvel_product_paris_runtime_owns_platform_visit(const MarvelProductParisRuntimeOwner*,MarvelPlatformControllerCaller,uint64_t);
bool marvel_product_paris_runtime_owns_empty_player_tick(void*,const MarvelSourcePlayerManager*,uint64_t,uint64_t,float);
bool marvel_product_paris_runtime_button_type(void*,unsigned,const TmnxOriginalPadSample*,unsigned*,bool*);
/* Readonly actual post-outer completed frame receipt. Distinct from
 * source in-flight renderer retirement fence; verifies real target pixels. */
bool marvel_product_paris_runtime_read_completed(MarvelProductParisRuntimeOwner*,uint64_t context,uint64_t*,uint32_t*,uint32_t*);
/* Exact source ButtonRender.DetectButton/KeyFlash for genuine logical
 * initial keyboard controller on the native XID-only backend. No fake key
 * state; refuses an actual physical controller (separate raw owner). */
bool marvel_product_paris_runtime_physical_flash(void*,const MarvelSourcePlayerManager*,unsigned,unsigned,bool,bool*);
bool marvel_product_paris_runtime_keyboard_flash(void*,const MarvelSourcePlayerManager*,unsigned,unsigned,bool,bool*);
/* Actual original UpdatePlayers empty monitor/list branch. Distinct from
 * actual nonempty local PlayerInfo/Controller source tick. */
bool marvel_product_paris_runtime_update_empty(void*,MarvelSourcePlayerManager*,uint64_t,uint64_t,float);
#endif
