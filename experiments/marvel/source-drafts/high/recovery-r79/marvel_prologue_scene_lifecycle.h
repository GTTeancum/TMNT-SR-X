#ifndef MARVEL_PROLOGUE_SCENE_LIFECYCLE_H
#define MARVEL_PROLOGUE_SCENE_LIFECYCLE_H
#include "marvel_prologue_scene_owner.h"
#include "marvel_product_prologue_stage_source.h"
#include "marvel_product_prologue_camera.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueSceneLifecycle MarvelPrologueSceneLifecycle;
typedef enum MarvelPrologueSceneLifePhase {MPSL_READ=1,MPSL_READ_TAIL,MPSL_LOADED,MPSL_INIT,MPSL_RESET,MPSL_CAMERA_LIST,MPSL_GROUP_READ,MPSL_GROUP_QUERY} MarvelPrologueSceneLifePhase;
typedef struct MarvelPrologueSourceGroupMember {MarvelCookedGuid guid;uint64_t identity;} MarvelPrologueSourceGroupMember;
typedef struct MarvelPrologueSourceGroup {
 const MarvelStage01TypedGroup *typed;
 MarvelCookedBytes name;
 int32_t difficulty,type;
 MarvelPrologueSourceGroupMember **members;
 size_t count,capacity;
 uint64_t identity,members_identity;
} MarvelPrologueSourceGroup;
typedef struct MarvelPrologueGroupBucket {int32_t type;MarvelPrologueSceneList*groups;} MarvelPrologueGroupBucket;
typedef struct MarvelPrologueLoadedPlayfield {
 const void*object,*layers[3];uint64_t incarnation;
 MarvelCookedBytes key,decoded;
} MarvelPrologueLoadedPlayfield;
typedef enum MarvelPrologueSceneViewArray {MPSL_HUD_VIEWS=1,MPSL_WIPE_VIEWS} MarvelPrologueSceneViewArray;
typedef struct MarvelPrologueSceneStaticViews {const void*array;size_t count;} MarvelPrologueSceneStaticViews;
typedef struct MarvelPrologueSceneLifecycleOps {
 void*ctx;
 /* Actual selected R79 Stage/retained ContentManager/worker original
    #20057/#2307 and current #13169/#13172 source visits. */
 bool(*owns_actual_visit)(void*,const MarvelPrologueSceneLifecycle*,MarvelPrologueSceneLifePhase,unsigned);
 bool(*owns_reader_source)(void*,const MarvelPrologueSceneLifecycle*,MarvelCookedBytes,MarvelCookedBytes,bool*incoming_null);
 bool(*read_base_begin)(void*,MarvelPrologueSceneLifecycle*); /* #10519 actual BeginRead, scope3 */
 bool(*read_raw_data_mode)(void*,bool*); /* original retail false, #9767 */
 bool(*owns_loaded_scene)(void*,const MarvelPrologueSceneLifecycle*); /* actual ContentManager EndRead/cache publication */
 bool(*retain_group)(void*,MarvelPrologueSceneLifecycle*,MarvelPrologueSourceGroup*,uint64_t*,uint64_t*);
 bool(*retain_member)(void*,MarvelPrologueSceneLifecycle*,MarvelPrologueSourceGroup*,MarvelPrologueSourceGroupMember*,uint64_t*);
 bool(*owns_group)(void*,const MarvelPrologueSceneLifecycle*,const MarvelPrologueSourceGroup*);
 bool(*retain_group_type_list)(void*,MarvelPrologueSceneLifecycle*,int32_t,MarvelPrologueSceneList*,uint64_t*);
 bool(*owns_group_type_list)(void*,const MarvelPrologueSceneLifecycle*,int32_t,const MarvelPrologueSceneList*);
 /* Actual #13036 LoadPlayfield at reader setter, actual source
    ContentManager typed retained three layers, #16529 InitLayers actual
    already-authored GameObjectLayer (no replacement or empty fallback). */
 bool(*load_playfield_source)(void*,MarvelPrologueSceneLifecycle*,MarvelCookedBytes,MarvelPrologueLoadedPlayfield*);
 bool(*owns_playfield_source)(void*,const MarvelPrologueSceneLifecycle*,const MarvelPrologueLoadedPlayfield*);
 bool(*init_loaded_layers)(void*,MarvelPrologueSceneLifecycle*,const MarvelPrologueLoadedPlayfield*);
 /* Actual process-static View arrays and real RenderTarget2D owner. */
 bool(*read_static_views)(void*,MarvelPrologueSceneViewArray,MarvelPrologueSceneStaticViews*);
 bool(*read_max_players)(void*,unsigned*);
 bool(*create_static_view_array)(void*,MarvelPrologueSceneViewArray,size_t,MarvelPrologueSceneStaticViews*);
 bool(*read_view_target)(void*,const MarvelPrologueSceneStaticViews*,size_t,const void**);
 bool(*create_view_target)(void*,const MarvelPrologueSceneStaticViews*,size_t,const void**);
 bool(*owns_view_target)(void*,const MarvelPrologueSceneStaticViews*,size_t,const void*);
 bool(*base_init)(void*,MarvelPrologueSceneLifecycle*);
 bool(*pool_manager_init)(void*,MarvelPrologueSceneLifecycle*);
 bool(*read_hud_initialized)(void*,const void*,bool*);
 bool(*clear_minimap_override)(void*,MarvelPrologueSceneLifecycle*);
 bool(*add_graphics_reset)(void*,MarvelPrologueSceneLifecycle*);
 bool(*owns_stage_room)(void*,const MarvelPrologueSceneLifecycle*,const MarvelPrologueStageScene*);
 bool(*scene_info_visit)(void*,MarvelPrologueSceneLifecycle*,bool init,unsigned round);
 bool(*player_reset_between_levels)(void*,MarvelPrologueSceneLifecycle*); /* actual same PlayerManager iteration, not one invented player */
 bool(*read_level_start_cutscene_disabled)(void*,bool*);
 bool(*base_reset)(void*,MarvelPrologueSceneLifecycle*);
 bool(*reset_source_pause_fields)(void*,MarvelPrologueSceneLifecycle*); /* actual pause flags before Active store */
 bool(*reset_source_alpha_fields)(void*,MarvelPrologueSceneLifecycle*); /* actual alpha mask source stores after Active */
 bool(*set_animation_messages_disabled)(void*,MarvelPrologueSceneLifecycle*,bool);
 bool(*hud_reset)(void*,MarvelPrologueSceneLifecycle*,bool post);
 bool(*read_should_reset)(void*,bool*);
 bool(*actual_players_start_game)(void*,MarvelPrologueSceneLifecycle*);
 bool(*damage_display_reset)(void*,MarvelPrologueSceneLifecycle*,unsigned);
 bool(*owns_damage_reset)(void*,const MarvelPrologueSceneLifecycle*,unsigned);
 bool(*current_context_is_scene)(void*,bool*);
 bool(*play_scene_music)(void*,MarvelPrologueSceneLifecycle*,bool);
 bool(*set_reset_tile_speed_modifiers)(void*,MarvelPrologueSceneLifecycle*,bool);
 bool(*main_shader_reset)(void*,MarvelPrologueSceneLifecycle*);
 bool(*set_ambient_transparent)(void*,MarvelPrologueSceneLifecycle*,bool foreground);
 bool(*set_music_dim)(void*,float);
 bool(*gameinfo_scene_reset)(void*,MarvelPrologueSceneLifecycle*,unsigned);
 bool(*spawn_players)(void*,MarvelPrologueSceneLifecycle*,bool,Vec3,bool);
 bool(*read_difficulty)(void*,int32_t*);
 bool(*read_game_mode_name)(void*,MarvelCookedBytes*);
 bool(*remove_game_object)(void*,MarvelPrologueSceneLifecycle*,const MarvelPrologueLayerItem*,bool);
 /* The exact source R90 same physical current camera and Renderer. */
 bool(*owns_camera)(void*,const MarvelPrologueSceneLifecycle*,const MarvelProloguePhysicalCamera*);
 bool(*read_actual_camera_index)(void*,const MarvelPrologueSceneLifecycle*,int*);
 bool(*read_screen_size)(void*,float*,float*);
 bool(*camera_render_view)(void*,MarvelProloguePhysicalCamera*,int,int,int,int);
 bool(*camera_zoom)(void*,MarvelProloguePhysicalCamera*,float);
 bool(*camera_type)(void*,MarvelProloguePhysicalCamera*,int);
 bool(*camera_force_reset)(void*,MarvelProloguePhysicalCamera*);
 bool(*camera_update_position)(void*,MarvelProloguePhysicalCamera*,float);
} MarvelPrologueSceneLifecycleOps;
struct MarvelPrologueSceneLifecycle {
 const MarvelPrologueSceneLifecycleOps*ops;
 MarvelProductPrologueStageSource*stage;
 MarvelPrologueSceneOwner*scene;
 MarvelProductPrologueLayer*layer;
 const MarvelStage01TypedCatalog*catalog;
 const MarvelCookedSceneData*source;
 MarvelCookedBytes key,decoded;
 MarvelPrologueLoadedPlayfield loaded_playfield;
 MarvelProloguePlayfieldRuntime*playfield;
 MarvelPrologueNativeMapOwner*native_map;
 MarvelCookedHeight*height_rows;
 const MarvelPrologueCollisionManagerOps*collision_ops;
 const MarvelProloguePlayfieldRuntimeOps*playfield_ops;
 const MarvelPrologueNativeMapOwnerOps*map_ops;
 MarvelPrologueCollisionResetReceipt collision_receipt;
 MarvelPrologueSceneList retired_group_type_lists;
 unsigned reset_round,active_stores,groups_read,members_read,flatten_comparisons;
 bool prepared,read_complete,loaded,initialized,initializing,resetting,registry_list_locked,failed;
 bool request_spawner_check,animation_messages_disabled,paused,pause_disabled,sustain_looped_sounds,joining_network_game,hide_hud,editor_has_changes;
 MarvelPrologueSceneLifePhase phase;
};
bool marvel_prologue_scene_lifecycle_prepare(MarvelPrologueSceneLifecycle*,const MarvelPrologueSceneLifecycleOps*,MarvelProductPrologueStageSource*,MarvelPrologueSceneOwner*,MarvelProductPrologueLayer*,const MarvelStage01TypedCatalog*,const MarvelCookedSceneData*,MarvelCookedBytes,MarvelCookedBytes,MarvelProloguePlayfieldRuntime*,MarvelPrologueNativeMapOwner*,MarvelCookedHeight*,const MarvelPrologueCollisionManagerOps*,const MarvelProloguePlayfieldRuntimeOps*,const MarvelPrologueNativeMapOwnerOps*);
bool marvel_prologue_scene_lifecycle_read(MarvelPrologueSceneLifecycle*,const MarvelPrologueSceneOwnerOps*,const MarvelProductPrologueLayerOps*,uint64_t scene_id,uint64_t generation,MarvelProductSceneOpenOwner*,const MarvelSourceCollisionCacheOps*,size_t body_capacity);
bool marvel_prologue_scene_lifecycle_read_tail(MarvelPrologueSceneLifecycle*,MarvelProductPrologueLayer*);
bool marvel_prologue_scene_lifecycle_loaded(MarvelPrologueSceneLifecycle*);
bool marvel_prologue_scene_lifecycle_init(MarvelPrologueSceneLifecycle*,const MarvelPrologueStageScene*);
bool marvel_prologue_scene_lifecycle_reset(MarvelPrologueSceneLifecycle*,const MarvelPrologueStageScene*);
bool marvel_prologue_scene_lifecycle_register_begin(MarvelPrologueSceneLifecycle*,MarvelProductPrologueLayer*);
bool marvel_prologue_scene_lifecycle_register_end(MarvelPrologueSceneLifecycle*,MarvelProductPrologueLayer*);
bool marvel_prologue_scene_lifecycle_collision_reset(MarvelPrologueSceneLifecycle*,MarvelProloguePlayfieldRuntime*,unsigned);
bool marvel_prologue_scene_lifecycle_owns_collision_reset(const MarvelPrologueSceneLifecycle*,const MarvelProloguePlayfieldRuntime*,unsigned);
bool marvel_prologue_scene_lifecycle_group_by_name(MarvelPrologueSceneLifecycle*,MarvelCookedBytes,const MarvelPrologueSourceGroup**);
bool marvel_prologue_scene_lifecycle_group_member(const MarvelPrologueSceneLifecycle*,const MarvelPrologueSourceGroup*,size_t,MarvelCookedGuid*);
bool marvel_prologue_scene_lifecycle_camera_contains(MarvelPrologueSceneLifecycle*,const MarvelProloguePhysicalCamera*,bool*);
bool marvel_prologue_scene_lifecycle_camera_add(MarvelPrologueSceneLifecycle*,MarvelProloguePhysicalCamera*);
bool marvel_prologue_scene_lifecycle_camera_remove(MarvelPrologueSceneLifecycle*,MarvelProloguePhysicalCamera*);
bool marvel_prologue_scene_lifecycle_current_camera(MarvelPrologueSceneLifecycle*,MarvelProloguePhysicalCamera**);
#endif
#endif
