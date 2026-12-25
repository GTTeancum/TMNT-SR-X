#ifndef MARVEL_PRODUCT_PLAYER_SAVE_REGISTRY_H
#define MARVEL_PRODUCT_PLAYER_SAVE_REGISTRY_H
#include "marvel_stage01_product_global_services.h"
/* Original first PlayerManager.GetSingleton publishes actual empty manager,
 * then Init allocates one SaveGame per MaxPlayers. Each ctor's virtual
 * ResetHeroProgression reaches actual CharacterManager.GetSingleton. */
typedef struct MarvelProductPlayerSaveRegistryOps {
 void *ctx;
 bool (*owns_original_manager_init)(void*,uint64_t,const MarvelSourcePlayerManager*);
 bool (*owns_original_save_ctor)(void*,uint64_t,unsigned,const MarvelSourceSaveGame*);
 bool (*register_original_save)(void*,unsigned,MarvelSourceSaveGame*,uint64_t*);
 bool (*owns_registered_save)(void*,unsigned,const MarvelSourceSaveGame*,uint64_t);
 bool (*owns_actual_request_visit)(void*,unsigned,const MarvelSourceSaveGame*);
 bool (*owns_actual_missing_load_visit)(void*,unsigned,const MarvelSourceSaveGame*);
} MarvelProductPlayerSaveRegistryOps;
typedef struct MarvelProductPlayerSaveRegistry {
 const MarvelProductPlayerSaveRegistryOps *ops;
 MarvelProductGlobalServices *globals;
 MarvelSourceSaveOwner additional[3]; /* actual seat0 is GlobalData.save */
 uint64_t receipts[4];
 unsigned constructing,registered,requested,completed;
 const MarvelSourceSaveGame *current_loading;
 bool prepared,failed,initializing,initialized,request_started,load_started;
} MarvelProductPlayerSaveRegistry;
bool marvel_product_player_saves_prepare(MarvelProductPlayerSaveRegistry*,const MarvelProductPlayerSaveRegistryOps*,MarvelProductGlobalServices*);
bool marvel_product_player_saves_init(MarvelProductPlayerSaveRegistry*);
bool marvel_product_player_saves_owns(const MarvelProductPlayerSaveRegistry*);
bool marvel_product_player_saves_request(MarvelProductPlayerSaveRegistry*);
bool marvel_product_player_saves_owns_requests(const MarvelProductPlayerSaveRegistry*);
bool marvel_product_player_saves_finish_missing(MarvelProductPlayerSaveRegistry*);
MarvelSourceSaveOwner *marvel_product_player_saves_find(MarvelProductPlayerSaveRegistry*,uint64_t);
bool marvel_product_player_saves_owns_load(const MarvelProductPlayerSaveRegistry*,const MarvelSourceSaveGame*);
#endif
