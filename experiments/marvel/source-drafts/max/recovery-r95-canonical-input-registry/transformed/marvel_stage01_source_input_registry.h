#ifndef MARVEL_STAGE01_SOURCE_INPUT_REGISTRY_H
#define MARVEL_STAGE01_SOURCE_INPUT_REGISTRY_H
#include "marvel_stage01_source_gameplay_controller.h"
#include "cooked_boot_settings.h"
#include "marvel_source_input_reset_atomic.h"
/* One actual source InputActionManager, all original Menu and Player
 * sets from strict EngineSettings.InputActionSets path. Original object
 * identities, source constructor ten empty custom family lists and
 * nullable override/priority fields retained; no fake default from an
 * unavailable existing Settings.cfg. Normal one-local scope. */
typedef struct MarvelSourceInputRecord {
    uint64_t identity;
    const MarvelCookedPlayerInputAction *action;
    const MarvelSourceMenuAction *menu_action;
    size_t custom_count[10];
    bool override_present,priority_present;
    atomic_bool was_just_reset;
} MarvelSourceInputRecord;
typedef struct MarvelSourceInputRegistryOps {
    void *ctx;
    bool (*owns_original_content)(void *,uint64_t source_generation,MarvelCookedBytes key,MarvelCookedBytes bytes);
    /* Actual native retained SettingsSaveGame constructor/Reset/Load
     * outcome: only genuine missing original filename accepted. Existing
     * unsupported config or read failure is not fresh settings. */
    bool (*owns_missing_settings)(void *,uint64_t storage,uint64_t source_generation,MarvelCookedBytes filename);
    bool (*owns_settings_input_defaults)(void *,uint64_t actual_settings_id,uint64_t source_generation);
    bool (*owns_controller_visit)(void *,uint64_t controller,uint64_t context,uint64_t visit);
    bool (*owns_controller_tick)(void *,uint64_t controller,uint64_t visit);
} MarvelSourceInputRegistryOps;
typedef struct MarvelSourceInputRegistry {
    const MarvelSourceInputRegistryOps *ops;
    uint64_t id,generation,settings_id,storage;
    MarvelCookedBytes root,menu_key,player_key;
    MarvelSourceMenuCatalog menu;
    MarvelCookedPlayerInputAction player_actions[15];
    MarvelCookedPlayerInputData player_inputs[28];
    MarvelCookedPlayerInputDirection player_directions[2];
    MarvelCookedPlayerInputCatalog player;
    MarvelSourceInputRecord record[32];
    uint64_t direction_identity[4];
    size_t record_count;
    MarvelSourceControllerOwner *controller;
    MarvelSourceGameplayController *gameplay;
    bool ready,settings_ready,visual_readonly,source_product_ctor,shared_reset_bound;
    atomic_bool failed;
} MarvelSourceInputRegistry;
/* Actual original InputActionManager ctor before LoadActionSets. */
bool marvel_source_input_registry_product_ctor(MarvelSourceInputRegistry*,uint64_t,uint64_t*);
bool marvel_source_input_registry_load(MarvelSourceInputRegistry *,const MarvelSourceInputRegistryOps *,
    uint64_t *serial,uint64_t source_generation,const MarvelCookedBootEngineSettings *,MarvelCookedBytes root,
    MarvelCookedBytes actual_menu,MarvelCookedBytes actual_player);
/* Exact source typed Menu/Player catalogs and actual fresh settings
 * for disconnected display-only source MenuController.DefaultController.
 * No registered input controller, tick/override or user action capability. */
bool marvel_source_input_registry_load_visual(MarvelSourceInputRegistry *,const MarvelSourceInputRegistryOps *,
    uint64_t *serial,uint64_t source_generation,const MarvelCookedBootEngineSettings *,MarvelCookedBytes root,
    MarvelCookedBytes actual_menu,MarvelCookedBytes actual_player);
/* Explicit source input-default qualification of actual fresh Settings
 * lifetime. Source .cctor #504 SprintOnAnalogFlick default false. */
bool marvel_source_input_registry_fresh_settings(MarvelSourceInputRegistry *,uint64_t actual_settings_id,uint64_t storage);
bool marvel_source_input_registry_bind_shared_resets(MarvelSourceInputRegistry *,void *,
    bool(*owns_actual_binding)(void *,const MarvelSourceInputRegistry *));
bool marvel_source_input_shared_menu_reset_read(void *,uint64_t,const MarvelSourceMenuAction *,bool *);
bool marvel_source_input_shared_menu_reset_tick(void *,uint64_t,const MarvelSourceMenuAction *);
bool marvel_source_input_shared_player_reset_read(void *,uint64_t,const MarvelCookedPlayerInputAction *,bool *);
bool marvel_source_input_shared_player_reset_tick(void *,uint64_t,const MarvelCookedPlayerInputAction *);
bool marvel_source_input_registry_bind_controller(MarvelSourceInputRegistry *,MarvelSourceControllerOwner *);
bool marvel_source_input_registry_bind_gameplay(MarvelSourceInputRegistry *,MarvelSourceGameplayController *);
bool marvel_source_input_registry_sprint_analog_flick(void *,bool *);
/* Actual global InputActionManager Reset or Tick source visit. Do not
 * reset per-ActionID Held timers here; original global InputAction only. */
bool marvel_source_input_registry_menu_set_reset(MarvelSourceInputRegistry*);
bool marvel_source_input_registry_global_reset(MarvelSourceInputRegistry *);
bool marvel_source_input_registry_global_tick(MarvelSourceInputRegistry *);
/* Actual input owner if user changes settings or original source modifies
 * effective customization/priority; current default-only scope then
 * refuses affected branch instead of silently using old authored list. */
bool marvel_source_input_registry_invalidate_default(MarvelSourceInputRegistry *,const MarvelCookedPlayerInputAction *,
    bool override_present,bool priority_present,size_t custom_family0_count);
/* Concrete callbacks for native MenuController and GamePlayerController
 * (shared ctx is registry, actual context-proof adapter in ops). */
bool marvel_source_input_owns_menu(void *,const MarvelSourceMenuCatalog *);
bool marvel_source_input_menu_custom_count(void *,uint64_t,const MarvelSourceMenuAction *,size_t *);
bool marvel_source_input_menu_override_present(void *,uint64_t,const MarvelSourceMenuAction *,bool *);
bool marvel_source_input_menu_priority_absent(void *,uint64_t,const MarvelSourceMenuAction *,bool *);
bool marvel_source_input_owns_visit(void *,uint64_t context,uint64_t visit);
bool marvel_source_input_owns_sets(void *,uint64_t,const MarvelSourceMenuCatalog *,const MarvelCookedPlayerInputCatalog *);
bool marvel_source_input_owns_player_visit(void *,uint64_t,uint64_t,uint64_t);
bool marvel_source_input_player_priority(void *,uint64_t,const MarvelCookedPlayerInputAction *,bool,bool *);
bool marvel_source_input_player_custom_count(void *,uint64_t,const MarvelCookedPlayerInputAction *,size_t *);
bool marvel_source_input_player_override_present(void *,uint64_t,const MarvelCookedPlayerInputAction *,bool *);
bool marvel_source_input_game_pause_absent(void *,uint64_t);
bool marvel_source_input_owns_player_tick(void *,uint64_t,uint64_t);
#endif
