#ifndef MARVEL_PRODUCT_ENGINE_INITIALIZE_H
#define MARVEL_PRODUCT_ENGINE_INITIALIZE_H
#include "marvel_product_native_platform_ctor.h"
#include <SDL_mutex.h>
/* Source FNA Game.Initialize and ParisEngine.VirtualKeyboard.Init.
 * Product original dashboard has an empty Game.Components collection.
 * Steamworks.NET CallbackDispatcher registration is managed-only: no
 * Steam API call is made on this original source path. */
typedef struct MarvelProductEngineInitialize {
 MarvelProductGlobalServices *globals;
 MarvelProductNativePlatformCtor *platform;
 SDL_mutex *callback_lock;
 uint64_t renderer,graphics_service,device_disposing,keyboard_callback;
 unsigned component_visits,callback_type,callback_count;
 bool prepared,initialized,failed,load_content_reached,device_disposing_registered,game_server,keyboard_registered;
} MarvelProductEngineInitialize;
bool marvel_product_engine_initialize_prepare(MarvelProductEngineInitialize*,MarvelProductGlobalServices*,MarvelProductNativePlatformCtor*);
bool marvel_product_engine_initialize_visit(MarvelProductEngineInitialize*,uint64_t*);
bool marvel_product_engine_initialize_owns(const MarvelProductEngineInitialize*,uint64_t);
#endif
