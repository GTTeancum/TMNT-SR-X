#ifndef MARVEL_NATIVE_INITIAL_PLAYER_H
#define MARVEL_NATIVE_INITIAL_PLAYER_H
#include "marvel_product_native_platform_input.h"
#include "marvel_product_player_save_registry.h"
#include "marvel_product_original_type_registry.h"
typedef struct MarvelNativeInitialPlayerOps {
 void *ctx;
 bool (*owns_actual_update_players)(void*,uint64_t,float);
 bool (*owns_actual_reset_ready)(void*);
 bool (*owns_actual_ready_up)(void*,uint64_t);
} MarvelNativeInitialPlayerOps;
typedef struct MarvelNativeInitialPlayer {
 const MarvelNativeInitialPlayerOps *source;
 MarvelNativePlatformInput *platform;
 MarvelProductNativeCoreServices *core;
 MarvelProductPlayerSaveRegistry *saves;
 MarvelProductOriginalTypeRegistry *types;
 MarvelSourceControllerOwner controller;
 MarvelSourceGameplayController gameplay;
 MarvelSourceControllerOwnerOps menu_ops;
 MarvelSourceGameplayControllerOps game_ops;
 MarvelSourcePlayer *player,*constructing;
 uint64_t visit,context,source_tick;
 float tick_dt;
 bool prepared,adding,ready,ticking,failed,active_menu;
} MarvelNativeInitialPlayer;
bool marvel_native_initial_player_prepare(MarvelNativeInitialPlayer*,const MarvelNativeInitialPlayerOps*,MarvelNativePlatformInput*,MarvelProductNativeCoreServices*,MarvelProductPlayerSaveRegistry*,MarvelProductOriginalTypeRegistry*);
bool marvel_native_initial_player_add(void*,int32_t,uint64_t,bool,uint64_t*);
bool marvel_native_initial_player_owns(void*,uint64_t,int32_t,uint64_t);
bool marvel_native_initial_player_owns_added3(void*,const MarvelSourcePlayer*);
bool marvel_native_initial_player_owns_player(void*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);
bool marvel_native_initial_player_tick(MarvelNativeInitialPlayer*,uint64_t,float);
bool marvel_native_initial_player_reset_ready(MarvelNativeInitialPlayer*);
bool marvel_native_initial_player_ready_up(MarvelNativeInitialPlayer*,uint64_t);
bool marvel_native_initial_player_button_family(void*,uint64_t,int32_t*,int32_t*,bool*);
bool marvel_native_initial_player_set_menu(void*,const MarvelSourcePlayer*);
bool marvel_native_initial_player_no_menu_input(void*,uint64_t);
#endif
