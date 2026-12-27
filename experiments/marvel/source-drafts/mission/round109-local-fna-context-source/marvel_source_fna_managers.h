#ifndef MARVEL_SOURCE_FNA_MANAGERS_H
#define MARVEL_SOURCE_FNA_MANAGERS_H
#include "marvel_source_fna_cache.h"
#include "marvel_source_object_cache.h"
#include <SDL_mutex.h>
typedef struct MarvelSourceFnaManager MarvelSourceFnaManager;
typedef struct MarvelSourceFnaWeakRef {
 const MarvelSourceFnaManager *target;
 uint64_t identity,target_identity;
} MarvelSourceFnaWeakRef;
typedef struct MarvelSourceGameServices {
 const void*game;
 uint64_t game_identity,identity,dictionary_identity;
 /* The actual early GameServiceContainer dictionary starts empty.
    GraphicsDeviceManager's later real AddService is a separate source
    occurrence; this owner does not infer it from native renderer. */
 bool constructed;
} MarvelSourceGameServices;
typedef struct MarvelSourceFnaManagerRegistry {
 const void*process;
 uint64_t generation,lock_identity,list_identity,header_identity,platform_identity;
 SDL_mutex*mutex;
 MarvelSourceFnaWeakRef**rows;
 size_t count,capacity;
 uint8_t header[4],platforms[16];
 void*ctx;
 bool(*next_identity)(void*,uint64_t*);
 bool initialized,failed;
} MarvelSourceFnaManagerRegistry;
struct MarvelSourceFnaManager {
 const void*process;
 const MarvelSourceGameServices*services;
 const char*root_directory;
 const void*cached_graphics_device;uint64_t cached_graphics_device_identity;
 MarvelSourceFnaManagerRegistry*registry;
 MarvelSourceFnaCache*cache;
 MarvelSourceObjectCache*typed;
 MarvelSourceFnaWeakRef*weak;
 uint64_t identity,generation,extensions_identity,typed_dictionary_identity,loading_stack_identity;
 const char*extensions[3];
 unsigned constructor_visits,unload_visits,dispose_visits;
 bool paris,constructed,disposed,failed;
};
/* Only actual FNA Game ctor #1581 before its ordinary Game.Content. */
bool marvel_source_game_services_ctor(MarvelSourceGameServices*,const void*,uint64_t,void*,bool(*)(void*,uint64_t*));
/* #4264 actual first FNA ContentManager type initialization. */
bool marvel_source_fna_managers_cctor(MarvelSourceFnaManagerRegistry*,const void*,uint64_t,void*,bool(*)(void*,uint64_t*));
/* Original FNA #4250 (ordinary Game.Content) or Paris #9766 -> #4251.
   Actual source identity allocated by caller in same reached newobj. */
bool marvel_source_fna_manager_ctor(MarvelSourceFnaManager*,MarvelSourceFnaManagerRegistry*,MarvelSourceFnaCache*,MarvelSourceObjectCache*,const MarvelSourceGameServices*,uint64_t,const char*);
bool marvel_source_fna_manager_owns(MarvelSourceFnaManagerRegistry*,const MarvelSourceFnaManager*,uint64_t);
bool marvel_source_fna_manager_count(MarvelSourceFnaManagerRegistry*,size_t*);
/* Exact reached #20096 explicit Unload then Dispose (second virtual
   Unload), only when independently proven source lists are really empty.
   Nonempty source resources require actual original Dispose callbacks;
   no generic clear or fake resource release. */
bool marvel_source_fna_manager_retire_empty(MarvelSourceFnaManagerRegistry*,MarvelSourceFnaManager*);
#endif
