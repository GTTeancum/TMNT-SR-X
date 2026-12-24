#ifndef MARVEL_PRODUCT_CHARACTER_SETUP_H
#define MARVEL_PRODUCT_CHARACTER_SETUP_H
#include "marvel_character_palette_owner.h"
#include "marvel_original_global_pool_runtime.h"
#include "marvel_product_frontend_content_owner.h"
enum {MARVEL_CHARACTER_SOURCE_ANIM_IDS=22};
typedef struct MarvelProductCharacterBinding {
    const MarvelCookedRoleField *typed_id;
    const MarvelCharacterPaletteSourceRow *source_data;
    const AnimSet *native_metadata;
    bool source_assigned,cache_invalidated;
} MarvelProductCharacterBinding;
typedef struct MarvelProductCharacterRow {
    const MarvelStage01CharacterInfo *character;
    const MarvelCharacterPaletteSourceRow *animator;
    const AnimSet *native_metadata;
    const MarvelRetainedAnimAsset *native_asset;
    uint64_t rank_character_id;
    const MarvelCookedRoleField *rank_palette;
    MarvelProductCharacterBinding animation[MARVEL_CHARACTER_SOURCE_ANIM_IDS];
    MarvelCookedBytes internal_id,impact_pool;
    bool animator_initialized,rank_source_assigned,character_id_set,initialized,pool_added;
} MarvelProductCharacterRow;
typedef struct MarvelProductCharacterSetupOps {
    void *ctx;
    bool (*owns_original_worker)(void*,uint64_t manager);
    bool (*owns_catalog)(void*,const MarvelSourceCharacterCatalog*);
    /* Actual original CharacterManager.Setup temporary global content
     * scope; saves/restores real prior state. Source body owner same
     * actual global source GameObjectPoolManager. */
    bool (*begin_global_content)(void*);
    bool (*end_global_content)(void*);
    bool (*resolve_actual_animator_source)(void*,const MarvelStage01CharacterInfo*,MarvelCookedBytes*,uint64_t*);
    /* Actual Animator2dData.Init source ordered clip Init + case-insensitive
     * name dictionary, source native metadata lease. No eager GPU needed
     * solely for metadata; native body Init actual required pages separate. */
    bool (*initialize_original_animator)(void*,const MarvelCharacterPaletteSourceRow*,const AnimSet**);
    bool (*owns_initialized_animator)(void*,const MarvelCharacterPaletteSourceRow*,const AnimSet*);
    /* Actual source CollectionID setter/PropertyChanged/cache invalidate;
     * source fresh AnimationID instance has no other animator bound. */
    bool (*assign_source_animation_id)(void*,const MarvelProductCharacterRow*,unsigned,const MarvelProductCharacterBinding*);
    bool (*owns_source_animation_id)(void*,const MarvelProductCharacterRow*,unsigned,const MarvelProductCharacterBinding*);
    bool (*assign_rank_palette_source)(void*,const MarvelProductCharacterRow*);
    bool (*set_character_id)(void*,const MarvelProductCharacterRow*);
    bool (*owns_initialized_character)(void*,const MarvelProductCharacterRow*);
    bool (*add_impact_pool)(void*,MarvelCookedBytes,int32_t,bool);
    bool (*owns_impact_pool)(void*,MarvelCookedBytes,int32_t,bool);
    /* Actual selected-independent eagerly authored subtype pool per
     * CharacterInfo.ActorTemplate, EngineSettings.MaxPlayers=4. Requires
     * genuine four native source class bodies, same global source owner. */
    bool (*add_hero_pool)(void*,const MarvelProductCharacterRow*,int32_t,bool);
    bool (*owns_hero_pool)(void*,const MarvelProductCharacterRow*,int32_t,bool);
} MarvelProductCharacterSetupOps;
typedef struct MarvelProductCharacterSetup {
    const MarvelProductCharacterSetupOps *ops;
    const MarvelSourceCharacterCatalog *catalog;
    MarvelCharacterPaletteOwner *palettes;
    MarvelProductFrontendContentOwner *content;
    MarvelOriginalGlobalPoolRuntime *global;
    MarvelProductCharacterRow rows[15];
    uint64_t generation,*serial;
    size_t initialized,pools,impact_pools;
    unsigned player_max;
    bool prepared,started,complete,failed;
} MarvelProductCharacterSetup;
bool marvel_product_character_setup_prepare(MarvelProductCharacterSetup*,const MarvelProductCharacterSetupOps*,
    const MarvelSourceCharacterCatalog*,MarvelCharacterPaletteOwner*,MarvelProductFrontendContentOwner*,MarvelOriginalGlobalPoolRuntime*,uint64_t generation,unsigned source_max_players,uint64_t*);
bool marvel_product_character_setup_run(MarvelProductCharacterSetup*);
bool marvel_product_character_setup_still_live(const MarvelProductCharacterSetup*);
#endif
