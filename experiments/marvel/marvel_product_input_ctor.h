#ifndef MARVEL_PRODUCT_INPUT_CTOR_H
#define MARVEL_PRODUCT_INPUT_CTOR_H
#include "marvel_stage01_product_global_services.h"
#include "tmnx-original-pad.h"
/* Original ctor InputManager -> InputActionManager -> Load -> Init ->
 * Reset -> Input.Init, actual source backend snapshot; no player/controller
 * creation, no injected input. Original Steam-only Init branch requires
 * native Steam owner and is not silently replaced. */
typedef struct MarvelProductInputCtorOps {
 void *ctx;
 bool (*owns_actual_ctor)(void*,MarvelProductCtorStep);
 bool (*owns_actual_input_backend)(void*);
 bool (*read_actual_steam_initialized)(void*,bool*);
} MarvelProductInputCtorOps;
typedef struct MarvelProductInputCtor {
 const MarvelProductInputCtorOps *ops;
 MarvelProductGlobalServices *globals;
 uint64_t input_manager,action_manager;
 SDL_threadID main_thread;
 TmnxOriginalPadSample initial_pad[4];
 uint64_t source_scan;
 /* Actual source direction Init creates four InputActionID wrappers each. */
 uint64_t direction_wrapper[4][4],direction_target[4][4];
 bool prepared,failed,input_constructed,action_constructed,loaded,initialized,reset,input_initialized,japanese,game_active;
} MarvelProductInputCtor;
bool marvel_product_input_ctor_prepare(MarvelProductInputCtor*,const MarvelProductInputCtorOps*,MarvelProductGlobalServices*);
bool marvel_product_input_ctor_supports(MarvelProductCtorStep);
bool marvel_product_input_ctor_visit(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
bool marvel_product_input_ctor_owns(void*,MarvelProductCtorStep,uint64_t);
#endif
