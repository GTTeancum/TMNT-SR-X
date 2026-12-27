#ifndef MARVEL_PRODUCT_NATIVE_TITLE_INPUT_H
#define MARVEL_PRODUCT_NATIVE_TITLE_INPUT_H
#include "marvel_product_native_main_services.h"
#include "marvel_native_initial_player.h"
/* Actual normal source title rejoin. No test input, source menu fallback,
 * legal acceptance or selected HeroInfo. The real request from removing
 * the initial source player remains pending for genuine SaveSystem work. */
struct MarvelProductNativeTitleInput;
struct MarvelProductPostbootRootBinding;
/* Actual original source input phases, not a retained flag or synthetic edge. */
typedef enum MarvelRetainedTitleInputPhase {
 MARVEL_RETAINED_TITLE_MAIN_TICK=1,
 MARVEL_RETAINED_TITLE_POPUP_TICK,
 MARVEL_RETAINED_TITLE_PLAYER_TICK
} MarvelRetainedTitleInputPhase;
typedef enum MarvelCanonicalTitleJoinPhase {
 MARVEL_CANONICAL_TITLE_PRE_REMOVE=1,MARVEL_CANONICAL_TITLE_BIND_ACTIONS
} MarvelCanonicalTitleJoinPhase;
typedef struct MarvelProductNativeTitleInputOps {
 void *ctx;
 bool (*owns_actual_player_manager_tick)(void*,uint64_t visit,float dt);
 bool (*send_actual_removed5)(void*,const MarvelSourcePlayer*);
 /* Original Game.exe #1875 MemberRef0x799 ContextManager.Ready
  * (ParisEngine #20039 Fadestate==0), NOT SaveSystem.Ready. */
 bool (*read_actual_context_ready)(void*,uint64_t context,bool*);
 /* Optional authenticated capability for the actual repeat-title route:
  * source MessageSystem repeat visits and real port-native Save rewrite.
  * No first-title change if unbound; fail closed before removing old row. */
 bool (*owns_actual_repeat_title_route)(void*,const struct MarvelProductNativeTitleInput*);
 /* Independent same-root source scan authority for posthandoff only;
  * must authenticate exact actual phase and current fixed input scan. */
 bool (*owns_retained_source_input)(void*,const struct MarvelProductNativeTitleInput*,const struct MarvelProductPostbootRootBinding*,MarvelRetainedTitleInputPhase,uint64_t,float,uint64_t);

 /* Read-only support check before actual source RemoveAllPlayers. Must
  * prove old participant, exact retained source Save/port writer, current
  * raw press and Message5/3 route; absent callback never removes. */
 bool (*owns_actual_first_title_route)(void*,const struct MarvelProductNativeTitleInput*,const MarvelFrontendTitlePress*,const MarvelSourcePlayer*);
    bool (*owns_actual_canonical_title_join)(void*,const struct MarvelProductNativeTitleInput*,const MarvelSourceInputRegistry*,MarvelCanonicalTitleJoinPhase);
} MarvelProductNativeTitleInputOps;
struct MarvelProductEulaPopupOwner;
struct MarvelProductProcessPlayerRowsScope;
struct MarvelProductMissionControllerScope;
struct MarvelProductCharacterControllerScope;
typedef struct MarvelProductRetiredTitleController {
 struct MarvelProductRetiredTitleController *next;
 uint64_t id,player,join_visit,attachment_generation,context,source_generation;
 unsigned native_seat;
} MarvelProductRetiredTitleController;
typedef struct MarvelProductNativeTitleInput {
 const MarvelProductNativeTitleInputOps *source;
 MarvelProductNativeMainServices *main;
 MarvelNativeInitialPlayer *starter;
 MarvelProductOriginalTypeRegistry *types;
 const struct MarvelProductPostbootRootBinding *postboot;
 struct MarvelProductEulaPopupOwner *eula_popup;
 MarvelProductRetiredTitleController *retired;
 MarvelSourceControllerOwner controller;
 MarvelSourceGameplayController gameplay;
 MarvelSourceControllerOwnerOps menu_ops;
 MarvelSourceGameplayControllerOps game_ops;
 MarvelFrontendTitlePress press;
 MarvelSourcePlayer *constructing,*player;
 uint64_t context,visit,join_token,scan,source_frame,source_tick;
 uint64_t wait_ready_visit,wait_ready_save,wait_getter_visit;
 bool wait_ready,wait_ready_eula;
 float tick_dt;
 _Atomic(const char*) active_set;
 unsigned wait_direction_visits,wait_action_visits,player_getter_phase,player_getter_visits,wait_getter_phase,wait_getter_visits;
 bool prepared,preparing_join,join_prepared,joining,joined,frame_live,ticking,failed,removing_physical;
 MarvelProductGlobalServices *canonical_globals;
 uint64_t canonical_visit,canonical_old_id,canonical_old_join,canonical_save,canonical_manager,canonical_network;
 bool canonical_netinfo_pending,canonical_bound,canonical_complete;
 uint64_t source_input_handle;
 bool source_test_controller_disconnection;
 struct MarvelProductProcessPlayerRowsScope *process_rows;
 bool process_worker_ticking;
 struct MarvelProductMissionControllerScope *mission_scope;
 struct MarvelProductCharacterWorkerRowsScope *character_worker_rows;
 bool character_worker_ticking;
 struct MarvelProductCharacterControllerScope *character_scope;
} MarvelProductNativeTitleInput;
bool marvel_product_native_title_input_prepare(MarvelProductNativeTitleInput*,const MarvelProductNativeTitleInputOps*,MarvelProductNativeMainServices*,MarvelNativeInitialPlayer*,MarvelProductOriginalTypeRegistry*);
/* Bind actual already registered postboot root, before real handoff.
 * No physical join, modal result, Save mutation or input is generated. */
bool marvel_product_native_title_input_bind_postboot(MarvelProductNativeTitleInput*,const struct MarvelProductPostbootRootBinding*);
/* Exact current actual raw title occurrence, no synthesized edge. */
bool marvel_product_native_title_input_prepare_join(void*,const MarvelFrontendTitlePress*,unsigned*,uint64_t*,uint64_t*);
bool marvel_product_native_title_input_owns_join(void*,uint64_t,unsigned,uint64_t,uint64_t);
bool marvel_product_native_title_input_add(void*,uint64_t,unsigned,uint64_t,uint64_t,MarvelSourcePlayer**);
bool marvel_product_native_title_input_owns_player_getter(const MarvelProductNativeTitleInput*);
bool marvel_product_native_title_input_owns_removed5(void*,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_owns_added3(void*,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_set_controller(void*,uint64_t,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_commit_wait(void*,uint64_t,const MarvelSourcePlayer*);
/* Read-only current source SaveBase.Ready and unaccepted bit under
 * original shared SaveSystem lock. Neither mutates nor authorizes. */
bool marvel_product_native_title_input_owns_unaccepted_ready_save(const MarvelProductNativeTitleInput*,uint64_t);
bool marvel_product_native_title_input_ready(void*,uint64_t,uint64_t,bool*,bool*);
bool marvel_product_native_title_input_begin_context(MarvelProductNativeTitleInput*,uint64_t,float);
bool marvel_product_native_title_input_player_tick(MarvelProductNativeTitleInput*,uint64_t,float);
/* Actual process PlayerManager source authority, never a UI frame. */
bool marvel_product_native_title_input_bind_process_rows(MarvelProductNativeTitleInput*,struct MarvelProductProcessPlayerRowsScope*);
bool marvel_product_native_title_input_player_tick_worker(MarvelProductNativeTitleInput*,uint64_t outer,uint64_t visit,float dt);
bool marvel_product_native_title_input_bind_mission_scope(MarvelProductNativeTitleInput*,struct MarvelProductMissionControllerScope*);
bool marvel_product_native_title_input_begin_mission(MarvelProductNativeTitleInput*,uint64_t,float);
bool marvel_product_native_title_input_tick_mission(MarvelProductNativeTitleInput*,uint64_t,uint64_t,float);
bool marvel_product_native_title_input_bind_character_scope(MarvelProductNativeTitleInput*,struct MarvelProductCharacterControllerScope*);
bool marvel_product_native_title_input_begin_character(MarvelProductNativeTitleInput*,uint64_t,float);
bool marvel_product_native_title_input_tick_character(MarvelProductNativeTitleInput*,uint64_t,uint64_t,float);
bool marvel_product_native_title_input_bind_character_worker(MarvelProductNativeTitleInput*,struct MarvelProductCharacterWorkerRowsScope*);
bool marvel_product_native_title_input_tick_character_worker(MarvelProductNativeTitleInput*,uint64_t,uint64_t,float);
/* Independent retained row identity; caller must authenticate actual process
 * context/worker phase and same persisted Save separately. No UI reads. */
bool marvel_product_native_title_input_owns_process_row(const MarvelProductNativeTitleInput*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_owns_player(const MarvelProductNativeTitleInput*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_wait_menu_actions(MarvelProductNativeTitleInput*,const MarvelProductMenuContext*,uint64_t,float);
bool marvel_product_native_title_input_set_menu(void*,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_owns_display_controller(const MarvelProductNativeTitleInput*,uint64_t);
/* Source removed Controller may be retained by existing UI only; never input. */
bool marvel_product_native_title_input_retained_family(const MarvelProductNativeTitleInput*,uint64_t,unsigned*);
bool marvel_product_native_title_input_button_family(void*,uint64_t,int32_t*,int32_t*,bool*);
bool marvel_product_native_title_input_menu_direction(void*,uint64_t,uint64_t,float*,float*);
#endif
