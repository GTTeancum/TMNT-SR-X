#ifndef MARVEL_STAGE01_PRODUCT_STAGE_CONTEXT_H
#define MARVEL_STAGE01_PRODUCT_STAGE_CONTEXT_H
#include "marvel_stage01_product_room_session.h"
/* Actual selected source Stage Context owns the Stage outer lifecycle.
 * Its Scene.Init and two original Reset visits are owned by native RoomSession;
 * legacy story world adapter is explicitly not used by this route. */
typedef enum {MARVEL_STAGE_FOCUS_REGAIN,MARVEL_STAGE_FOCUS_POST_REGAIN,MARVEL_STAGE_FOCUS_LOSE} MarvelStage01ProductFocusVisit;
typedef MarvelStage01FrameActorRef MarvelStage01ProductFocusRef;
typedef struct MarvelStage01ProductRepeatResetReceipt {
    uint64_t room_generation,previous_registry_generation,registry_generation;
    size_t set_scene_visits,authored_resets,authored_postresets,overlay_resets,overlay_postresets;
    size_t transient_unspawns,transient_uninits,visibility_visits;
    uint64_t original_collision_reset_visits;
    bool actual_complete;
} MarvelStage01ProductRepeatResetReceipt;
typedef struct MarvelStage01ProductStageSourceOps {
    void*ctx;
    bool(*owns_actual_stage_context)(void*,const MarvelNYNativeContextOwner*,const MarvelNYStoryStartup*,MarvelStage01Id);
    bool(*source_stage_step)(void*,MarvelStage01Step,const MarvelNYStoryStartup*,MarvelStage01RoomOwner*);
    /* Actual second virtual Scene2d.Reset called inside Stage.Reset.
       It is distinct from Scene2d.Init's first virtual Reset, including
       clear/rebind all current source members then transient Unspawn/Uninit,
       repeat class Reset/PostReset, actual body/collision reset. */
    bool(*reset_first_original_scene_again)(void*,MarvelStage01RoomOwner*,MarvelStage01ProductRepeatResetReceipt*);
    bool(*verify_repeat_reset)(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductRepeatResetReceipt*);
    bool(*verify_source_stage_step)(void*,MarvelStage01Step,const MarvelNYStoryStartup*,const MarvelStage01RoomOwner*);
    /* Actual Stage RoomInfo.Entrances dictionary before Scene.Init,
       original reverse order/default-first based on actual typed rows. */
    bool(*register_actual_entrance)(void*,MarvelStage01RoomOwner*,size_t,SceneObject*,MarvelSceneIdentity,MarvelCookedBytes,bool);
    bool(*verify_actual_entrance)(void*,const MarvelStage01RoomOwner*,size_t,const SceneObject*,MarvelSceneIdentity,MarvelCookedBytes,bool);
    /* Two actual original source inserted ColorOverlay objects in source
       Layer order, not guessed native list indices or stock sprites. */
    bool(*read_original_overlays)(void*,const MarvelStage01RoomOwner*,MarvelStage01ProductFocusRef[2]);
    bool(*owns_overlay)(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*);
    /* Group repopulation during actual Scene.Reset occurs before current
       source overlay Reset/PostReset; use real logical registry identity
       rather than focus-ready receipt. */
    bool(*read_original_reset_overlays)(void*,const MarvelStage01RoomOwner*,MarvelStage01ProductFocusRef[2]);
    bool(*owns_reset_overlay)(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*);
    bool(*owns_dynamic)(void*,const MarvelStage01RoomOwner*,const SceneObject*,uint64_t);
    bool(*focus_visit)(void*,MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*,MarvelStage01ProductFocusVisit);
    bool(*verify_focus_visit)(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*,MarvelStage01ProductFocusVisit);
    /* Actual Scene2d.FindOpenScene(current real StageRoom SceneInfo)
       scans original open scene list; same actual logical reference. */
    bool(*resolve_actual_open_scene)(void*,const MarvelStage01RoomOwner*,Scene**);
    /* Original Stage.Reset reads static ForcedSpawnPos before each
       Scene.Reset, restores after LoseFocus; first source room does not
       write temporary zero. These are the true shared process fields. */
    bool(*read_actual_forced_spawn_position)(void*,const MarvelStage01RoomOwner*,Vec3*);
    bool(*restore_actual_forced_spawn_position)(void*,const MarvelStage01RoomOwner*,Vec3);
    /* Source Scene2d.RepopulateGroupInfo after each actual Active store,
       exact current original forward layer wrappers (not just authored
       native objects), same mutable source group dictionary. Visit=2 first Switch; visit=4 second Switch. */
    bool(*repopulate_actual_groups)(void*,MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*,size_t,unsigned);
    bool(*verify_actual_groups)(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*,size_t,unsigned);
    /* Actual native source game context carrier and logical Renderer owner;
       selected Stage, save and participant are separately proved by launch. */
    bool(*read_actual_story_carrier)(void*,const MarvelNYStoryStartup*,C3D_RenderTarget**,GameStory**);
} MarvelStage01ProductStageSourceOps;
typedef struct MarvelStage01ProductStageContextOwner {
    MarvelStage01ProductGlobalData*global;
    MarvelNYNativeContextOwner*contexts;
    MarvelNYStoryStartup*story;
    MarvelStage01ProductRoomSession*session;
    MarvelStage01ProductStoryLaunchOwner*launch;
    MarvelStage01SourceRegistry*registry;
    const MarvelStage01ProductStageSourceOps*source;
    MarvelNYProductStageOps ops;
    MarvelStage01Boot receipt;
    MarvelStage01ProductRepeatResetReceipt repeated_reset;
    MarvelStage01ProductFocusRef*focus_rows;size_t focus_capacity,focus_count;
    MarvelStage01Id context,ticket;
    size_t stage_steps,entrances,regain_visits,post_regain_visits,lose_visits[3];
    unsigned lose_passes,stage_switch_visits;
    uint64_t switch_registry_generation;
    Vec3 saved_forced_spawn_position;
    bool source_adjust_cameras,switch_groups_in_progress,forced_spawn_saved,forced_spawn_restored,frame_layer_borrowed;
    bool prepared,entering,room_attached,scene_init_done,repeat_in_progress,focus_in_progress,focused,mounted,failed;
} MarvelStage01ProductStageContextOwner;
/* Prepare once for actual retained normal source Story. Set
 * StoryOps.product_stage to &owner.ops before global_prepare_story. */
bool marvel_stage01_product_stage_context_prepare(MarvelStage01ProductStageContextOwner*,MarvelStage01ProductGlobalData*,
    MarvelNYNativeContextOwner*,MarvelNYStoryStartup*,MarvelStage01ProductRoomSession*,MarvelStage01ProductStoryLaunchOwner*,
    MarvelStage01SourceRegistry*,const MarvelStage01ProductStageSourceOps*,MarvelStage01ProductFocusRef*,size_t);
/* Real NativeContextOwner reached actual Stage entry; must not call old
 * marvel_ny_story_stage_init/reset or force illustration completion. */
bool marvel_stage01_product_stage_reached_entry(MarvelStage01ProductStageContextOwner*,MarvelStage01Id ticket,MarvelStage01Id context);
/* Source Stage.Load attaches RoomInfo and entrance dictionary before
 * actual source Scene.Init. Called after native exact physical shells. */
bool marvel_stage01_product_stage_attach_room(MarvelStage01ProductStageContextOwner*,MarvelStage01RoomOwner*);
/* After complete actual source Scene.Init/Reset and actor visits, before
 * the native RoomOwner publishes the room or first source frame. */
bool marvel_stage01_product_stage_owns_repeat(void*,const MarvelStage01RoomOwner*,unsigned);
bool marvel_stage01_product_stage_finish_scene(MarvelStage01ProductStageContextOwner*,MarvelStage01RoomOwner*);
/* Original reached Scene2d.Tick DEBUG_AND_ADJUST_CAMERAS branch:
   clear actual _adjustCameras backing before actual UpdateCameras. */
bool marvel_stage01_product_stage_consume_camera_adjust(MarvelStage01ProductStageContextOwner*,Scene*,
    void*,bool(*)(void*,const MarvelStage01RoomOwner*),bool(*)(void*,MarvelStage01RoomOwner*));
/* Actual current published source layer borrowed by the real original
   frame owner. Includes genuine 5 Texture +2 ColorOverlay carriers. */
bool marvel_stage01_product_stage_read_frame_layer(void*,Scene*,const MarvelStage01FrameActorRef**,size_t*);
bool marvel_stage01_product_stage_release_frame_layer(void*,Scene*,const MarvelStage01FrameActorRef*,size_t);
/* The same original RepopulateGroupInfo also runs before HUD.Reset
   in both Scene.Reset source visits (index visit 1 and 3). */
bool marvel_stage01_product_stage_read_reset_group_layer(MarvelStage01ProductStageContextOwner*,MarvelStage01RoomOwner*,
    const MarvelStage01ProductFocusRef**,size_t*,unsigned*);
#endif
