#ifndef MARVEL_STAGE01_PRODUCT_STORY_LAUNCH_OWNER_H
#define MARVEL_STAGE01_PRODUCT_STORY_LAUNCH_OWNER_H
#include "marvel_stage01_product_global_data.h"
#include "marvel_ny_native_context_owner.h"
#include "marvel_stage01_product_story_join.h"
#include "marvel_stage01_product_attack_join.h"
#include "marvel_stage01_product_settings_join.h"
/* Real source frontend/context/selected participant to native Level
 * launch bridge. All authority comes from actual retained original
 * source objects; the class diagnostic cannot acquire this lease. */
typedef struct MarvelStage01ProductStoryLaunchHooks {
    void*ctx;
    bool(*owns_confirmed_player_selection)(void*,const MarvelNYStoryStartup*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);
    bool(*owns_original_graphics_audio_controller)(void*,const GameRunProductLaunchView*);
    bool(*prepare_original_session)(void*,C3D_RenderTarget*,const GameRunProductLaunchView*);
    /* Per-table actual runtime authority: original source rows, native
       local render/frame/actor class handlers, source external pools,
       and no-local-row proof. Metadata presence alone cannot pass. */
    bool(*owns_runtime_section)(void*,const MarvelStage01RoomOwner*,const MarvelProductLevelView*,const MarvelProductSectionDisposition*);
    bool(*owns_reached_settings_consumers)(void*,const MarvelProductCombinedSettings*);
    bool(*bind_original_participants)(void*,const GameRunProductLaunchView*,void*,Scene*);
    bool(*run_original_session)(void*,C3D_RenderTarget*,const GameRunProductLaunchView*,void*,Scene*,GameStory*);
    void(*release_original_session)(void*,const GameRunProductLaunchView*);
} MarvelStage01ProductStoryLaunchHooks;
typedef struct MarvelStage01ProductStoryLaunchOwner {
    MarvelStage01ProductGlobalData *global;
    MarvelNYNativeContextOwner *contexts;
    MarvelNativeAttackOwner *attack;
    MarvelStage01RoomOwner *room;
    const MarvelStage01ProductStoryLaunchHooks *source;
    MarvelCookedBytes priorities;
    const GameStory *actual_story;
    GameRunProductLaunchView actual;
    MarvelProductLevelView profile;
    MarvelStage01ProductSettingsOwner settings;
    MarvelStage01ProductSettingsOps settings_ops;
    GameRunProductSessionOps ops;
    size_t section_visits;
    bool prepared,acquired,session_prepared,profile_owned,bound_participants,running,released,failed;
} MarvelStage01ProductStoryLaunchOwner;
bool marvel_stage01_product_story_launch_prepare(MarvelStage01ProductStoryLaunchOwner*,MarvelStage01ProductGlobalData*,
    MarvelNYNativeContextOwner*,MarvelNativeAttackOwner*,MarvelStage01RoomOwner*,MarvelCookedBytes actual_priorities,
    const MarvelStage01ProductStoryLaunchHooks*);
const GameRunProductSessionOps*marvel_stage01_product_story_launch_ops(const MarvelStage01ProductStoryLaunchOwner*);
bool marvel_stage01_product_story_launch_selection(MarvelStage01ProductStoryLaunchOwner*,MarvelStage01SelectionVisit*);
bool marvel_stage01_product_story_launch_ready(MarvelStage01ProductStoryLaunchOwner*,const MarvelStage01SelectionVisit*);
bool marvel_stage01_product_story_launch_level(MarvelStage01ProductStoryLaunchOwner*,const MarvelStage01RoomOwner*,const void*,size_t);
/* Entry only at actual source native Stage context launch; read only
 * legal flag; no simulated controller, Start, EULA or selection. */
bool marvel_stage01_product_story_launch_run(MarvelStage01ProductStoryLaunchOwner*,C3D_RenderTarget*,GameStory*);
#endif
