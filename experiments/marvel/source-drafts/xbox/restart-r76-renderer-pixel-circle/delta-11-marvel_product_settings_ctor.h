#ifndef MARVEL_PRODUCT_SETTINGS_CTOR_H
#define MARVEL_PRODUCT_SETTINGS_CTOR_H
#include "marvel_stage01_product_global_services.h"
/* Actual typed global source singleton registrations. CutsceneContext
 * default reads exact authored GameSettings string; no fabricated context. */
typedef struct {
 MarvelProductGlobalServices *globals;
 MarvelCookedBootEngineSettings engine;
 MarvelCookedBytes engine_source,game_source,menu_source,default_context;
 uint64_t generation,*serial,engine_id,game_id,menu_id,cutscene_default_id;
 bool prepared,failed;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 const char *engine_filename,*game_filename,*menu_filename;
 const struct MarvelDeathAnimation *game_enemy_death_animation;
 bool engine_game_loaded,game_game_loaded,menu_game_loaded;
#endif
} MarvelProductSettingsCtor;
bool marvel_product_settings_ctor_prepare(MarvelProductSettingsCtor*,MarvelProductGlobalServices*);
bool marvel_product_settings_ctor_supports(MarvelProductCtorStep);
bool marvel_product_settings_ctor_visit(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
bool marvel_product_settings_ctor_owns(void*,MarvelProductCtorStep,uint64_t);
bool marvel_product_settings_ctor_default_context(const MarvelProductSettingsCtor*,MarvelCookedBytes*);
#endif
