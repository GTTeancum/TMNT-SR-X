#ifndef MARVEL_PRODUCT_SOURCE_SINGLETONS_H
#define MARVEL_PRODUCT_SOURCE_SINGLETONS_H
#include "marvel_stage01_product_global_services.h"
typedef struct MarvelProductSourceSingletonOps {
 void *ctx;
 bool (*owns_actual_application)(void*,uint64_t);
 /* Actual source type registration from Paris ctor, not simply a symbol. */
 bool (*owns_player_manager_type)(void*);
 bool (*owns_character_manager_getter)(void*);
 bool (*owns_player_manager_getter)(void*);
 bool (*owns_game_info_getter)(void*);
 bool (*read_actual_editor_mode)(void*,bool*);
 bool (*owns_actual_gameinfo_mutation)(void*,unsigned property,unsigned value);
 bool (*owns_actual_context_manager)(void*,uint64_t);
} MarvelProductSourceSingletonOps;
typedef struct MarvelProductSourceSingletons {
 const MarvelProductSourceSingletonOps *ops;
 MarvelProductGlobalServices *globals;
 uint64_t generation,*serial,player,character,game_info,names,context_manager;
 unsigned game_mode,difficulty,main_menu_save_state,arcade_continues_left;
 size_t randomized_fx_count,preloaded_names_count;
 bool prepared,failed,character_initialized,game_info_initialized,preloaded_names_initialized;
} MarvelProductSourceSingletons;
bool marvel_product_source_singletons_prepare(MarvelProductSourceSingletons*,const MarvelProductSourceSingletonOps*,MarvelProductGlobalServices*);
bool marvel_product_source_player_singleton(void*,uint64_t*);
bool marvel_product_source_character_singleton(void*,uint64_t*);
bool marvel_product_source_character_construct_owns(void*,uint64_t);
bool marvel_product_source_character_init(void*,uint64_t,uint64_t*);
bool marvel_product_source_character_owns_init(void*,uint64_t,uint64_t);
bool marvel_product_source_game_info_get(MarvelProductSourceSingletons*,uint64_t*);
bool marvel_product_source_game_info_init(MarvelProductSourceSingletons*,uint64_t*);
bool marvel_product_source_game_info_owns(const MarvelProductSourceSingletons*,uint64_t);
bool marvel_product_source_game_info_mode(void*,unsigned*);
bool marvel_product_source_game_info_difficulty(void*,unsigned*);
bool marvel_product_source_game_info_main_save_state(void*,unsigned*);
bool marvel_product_source_game_info_set(MarvelProductSourceSingletons*,unsigned property,unsigned actual_value);
bool marvel_product_source_preloaded_names(MarvelProductSourceSingletons*,uint64_t context_manager,uint64_t*);
bool marvel_product_source_preloaded_names_owns(void*,uint64_t*);
#endif
