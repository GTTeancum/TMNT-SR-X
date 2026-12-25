#ifndef MARVEL_PRODUCT_NATIVE_TITLE_INPUT_H
#define MARVEL_PRODUCT_NATIVE_TITLE_INPUT_H
#include "marvel_product_native_main_services.h"
#include "marvel_native_initial_player.h"
/* Actual normal source title rejoin. No test input, source menu fallback,
 * legal acceptance or selected HeroInfo. The real request from removing
 * the initial source player remains pending for genuine SaveSystem work. */
typedef struct MarvelProductNativeTitleInputOps {
 void *ctx;
 bool (*owns_actual_player_manager_tick)(void*,uint64_t visit,float dt);
 bool (*send_actual_removed5)(void*,const MarvelSourcePlayer*);
 bool (*read_actual_context_ready)(void*,uint64_t context,bool*);
} MarvelProductNativeTitleInputOps;
typedef struct MarvelProductNativeTitleInput {
 const MarvelProductNativeTitleInputOps *source;
 MarvelProductNativeMainServices *main;
 MarvelNativeInitialPlayer *starter;
 MarvelProductOriginalTypeRegistry *types;
 MarvelSourceControllerOwner controller;
 MarvelSourceGameplayController gameplay;
 MarvelSourceControllerOwnerOps menu_ops;
 MarvelSourceGameplayControllerOps game_ops;
 MarvelFrontendTitlePress press;
 MarvelSourcePlayer *constructing,*player;
 uint64_t context,visit,scan,source_frame,source_tick;
 float tick_dt;
 bool prepared,preparing_join,join_prepared,joining,joined,frame_live,ticking,failed;
} MarvelProductNativeTitleInput;
bool marvel_product_native_title_input_prepare(MarvelProductNativeTitleInput*,const MarvelProductNativeTitleInputOps*,MarvelProductNativeMainServices*,MarvelNativeInitialPlayer*,MarvelProductOriginalTypeRegistry*);
/* Exact current actual raw title occurrence, no synthesized edge. */
bool marvel_product_native_title_input_prepare_join(void*,const MarvelFrontendTitlePress*,unsigned*,uint64_t*,uint64_t*);
bool marvel_product_native_title_input_owns_join(void*,uint64_t,unsigned,uint64_t,uint64_t);
bool marvel_product_native_title_input_add(void*,uint64_t,unsigned,uint64_t,uint64_t,MarvelSourcePlayer**);
bool marvel_product_native_title_input_owns_removed5(void*,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_owns_added3(void*,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_set_controller(void*,uint64_t,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_commit_wait(void*,uint64_t,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_ready(void*,uint64_t,uint64_t,bool*,bool*);
bool marvel_product_native_title_input_begin_context(MarvelProductNativeTitleInput*,uint64_t,float);
bool marvel_product_native_title_input_player_tick(MarvelProductNativeTitleInput*,uint64_t,float);
bool marvel_product_native_title_input_owns_player(const MarvelProductNativeTitleInput*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);
bool marvel_product_native_title_input_button_family(void*,uint64_t,int32_t*,int32_t*,bool*);
bool marvel_product_native_title_input_menu_direction(void*,uint64_t,uint64_t,float*,float*);
#endif
