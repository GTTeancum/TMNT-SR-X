#ifndef MARVEL_STAGE01_FRONTEND_SCOPE_DATA_OWNER_H
#define MARVEL_STAGE01_FRONTEND_SCOPE_DATA_OWNER_H
#include "marvel_stage01_frontend_scope_display.h"
#include "marvel_retained_anim_owner.h"
/* Independent actual source display scope, not live ContextManager, host
 * save, input participant or user selection. Native DVD and read-only U:
 * observations are required. The content owner retains exact typed bytes
 * and paged native masters throughout this registered scope lifetime. */
typedef struct MarvelFrontendScopeDataOps {
    void *ctx;
    bool (*read_source)(void *,MarvelCookedBytes key,size_t cap,MarvelCookedBytes *);
    bool (*owns_source)(void *,MarvelCookedBytes key,MarvelCookedBytes,uint64_t generation);
    MarvelRetainedAnimOwner *animation_masters;
} MarvelFrontendScopeDataOps;
typedef struct MarvelFrontendScopeDataOwner {
    const MarvelFrontendScopeDataOps *content;
    uint64_t generation,storage,settings_identity,manager_identity;
    uint32_t phase;
    bool character,inventory_complete,ready,failed;
    size_t character_count,menus;
    char character_keys[64][160];
    MarvelCookedBytes character_bytes[64];
    MarvelStage01CharacterInfo characters[64];
    const MarvelStage01CharacterInfo *ordered[64];
    MarvelCookedRoleField *fields[64];
    MarvelCookedBootEngineSettings engine;
    MarvelCookedStage01Globals game;
    MarvelCookedBytes engine_bytes,game_bytes,stage_bytes,priorities;
    MarvelSourceCharacterCatalog catalog;
    MarvelStageDataObject stages[64];
    MarvelStageDataCatalogOwner stage_catalog;
    MarvelSourceSaveSettings save_settings;
    MarvelSourceSaveOwner save;
    MarvelSourceSaveOps save_ops;
    MarvelFrontendMenu menu[2];
    MarvelFrontendScopeOps scope_ops;
    MarvelFrontendRenderScope scope,panels[4];
    MarvelFrontendRenderScope *panel_ptrs[4];
    MarvelSourceInputRegistry input;
    MarvelSourceInputRegistryOps input_ops;
    MarvelSourceDefaultMenuVisual display_controller;
    MarvelSourceHeroGridScope hero_grid;
} MarvelFrontendScopeDataOwner;
/* actual_storage is the caller's real native readonly U: mount identity;
 * generation is the same immutable disc content owner's generation. Call
 * hidScanInput before the character scope (requires physically absent
 * seat0). Actual slot must be absent, never an existing unsupported save.
 * On failure retain source objects for diagnosis, never authorize navigation. */
bool marvel_frontend_scope_data_prepare(MarvelFrontendScopeDataOwner *,
    const MarvelFrontendScopeDataOps *,uint64_t *serial,uint64_t generation,uint64_t actual_storage,bool character);
bool marvel_frontend_scope_data_ready(const MarvelFrontendScopeDataOwner *);
#endif
