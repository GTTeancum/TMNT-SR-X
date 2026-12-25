#ifndef MARVEL_PRODUCT_PLAYER_TYPE_AUTHORITY_H
#define MARVEL_PRODUCT_PLAYER_TYPE_AUTHORITY_H
#include "marvel_product_original_type_registry.h"
#include "marvel_product_source_singletons.h"
#include "marvel_product_player_save_registry.h"
#include "marvel_product_initial_save_owner.h"
/* Exact original PlayerManager Type metadata joined to the same actual
 * SourceSingletons/PlayerSaveRegistry/SaveSystem. No duplicate source
 * manager or SaveGame allocation and no EULA/input mutation. */
typedef struct MarvelProductPlayerTypeAuthoritySource {
    void*ctx;
    /* Actual reached SaveSystem later native missing-slot worker/load
       occurrence (not merely a filename or type receipt). */
    bool(*owns_actual_missing_load)(void*,const MarvelProductPlayerSaveRegistry*,unsigned,const MarvelSourceSaveGame*);
} MarvelProductPlayerTypeAuthoritySource;
typedef struct MarvelProductPlayerTypeAuthority {
    MarvelProductGlobalServices*globals;
    MarvelProductOriginalTypeRegistry*types;
    MarvelProductSourceSingletons*singletons;
    MarvelProductPlayerSaveRegistry*saves;
    MarvelProductInitialSaveOwner*initial;
    const MarvelProductPlayerTypeAuthoritySource*source;
    MarvelProductPlayerSaveRegistryOps save_ops;
    bool prepared;
} MarvelProductPlayerTypeAuthority;
bool marvel_product_player_type_authority_prepare(MarvelProductPlayerTypeAuthority*,MarvelProductGlobalServices*,
    MarvelProductOriginalTypeRegistry*,MarvelProductSourceSingletons*,MarvelProductPlayerSaveRegistry*,MarvelProductInitialSaveOwner*,
    const MarvelProductPlayerTypeAuthoritySource*);
/* Direct SourceSingletons.owns_player_manager_type provider. */
bool marvel_product_player_type_authority_owns_manager(void*);
/* Explicit source type qualification for actual selected local AddPlayer.
   Caller still proves actual input edge, controller, save and reached join. */
bool marvel_product_player_type_authority_owns_local_types(const MarvelProductPlayerTypeAuthority*,uint64_t actual_save);
#endif
