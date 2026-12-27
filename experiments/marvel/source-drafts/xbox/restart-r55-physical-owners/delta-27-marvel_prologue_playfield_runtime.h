#ifndef MARVEL_PROLOGUE_PLAYFIELD_RUNTIME_H
#define MARVEL_PROLOGUE_PLAYFIELD_RUNTIME_H
#include "marvel_prologue_collision_source.h"
#include "scene.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProloguePlayfieldRuntime MarvelProloguePlayfieldRuntime;
typedef enum {MPF_INIT=1,MPF_RESET,MPF_COLLISION_RESET,MPF_HEIGHT_QUERY} MarvelProloguePlayfieldVisit;
/* Actual retained native CollisionMap backing lengths from real native
 * loader/admission. No fabricated map strips or stock Stage01 dimensions. */
typedef struct MarvelPrologueNativeMapLease {
 const CollisionMap*map;
 size_t strip_count[6],value_count[6];
 uint64_t allocation;
} MarvelPrologueNativeMapLease;
typedef struct MarvelProloguePlayfieldRuntimeOps {
 void*ctx;
 /* Real R79 selected Prologue Stage / source context ticket / native
    Scene and source registry membership, and precise live method phase. */
 bool(*owns_actual_visit)(void*,const MarvelProloguePlayfieldRuntime*,MarvelProloguePlayfieldVisit,unsigned);
 bool(*owns_actual_playfield_source)(void*,const MarvelProloguePlayfieldRuntime*,MarvelCookedBytes,MarvelCookedBytes);
 bool(*owns_actual_collision_manager_init)(void*,const MarvelProloguePlayfieldRuntime*);
 bool(*read_shadow_target)(void*,const MarvelProloguePlayfieldRuntime*,const void**);
 bool(*create_original_shadow_target)(void*,const MarvelProloguePlayfieldRuntime*,const void**);
 bool(*bind_original_render_list_shadow)(void*,const MarvelProloguePlayfieldRuntime*,const void*);
 bool(*read_editor)(void*,bool*);
 /* Original noneditor two InsertGameObject(index0,source BG then FG,true). */
 bool(*insert_original_overlay)(void*,const MarvelProloguePlayfieldRuntime*,bool foreground);
 bool(*init_original_layer)(void*,const MarvelProloguePlayfieldRuntime*,unsigned,const void*);
 bool(*hide_original_collision_layer)(void*,const MarvelProloguePlayfieldRuntime*,const void*);
 bool(*clear_original_tilesets)(void*,const MarvelProloguePlayfieldRuntime*);
 bool(*read_original_tileset)(void*,const MarvelProloguePlayfieldRuntime*,const void*layer,const void**);
 bool(*reset_original_tileset)(void*,const MarvelProloguePlayfieldRuntime*,const void*);
 bool(*append_original_tileset)(void*,const MarvelProloguePlayfieldRuntime*,const void*);
 bool(*set_freeze_tile_animations)(void*,const MarvelProloguePlayfieldRuntime*,bool);
 bool(*tick_original_tileset)(void*,const MarvelProloguePlayfieldRuntime*,const void*,float);
 bool(*publish_actual_heightmap)(void*,const MarvelProloguePlayfieldRuntime*,const MarvelCookedTileLayer*,const MarvelCookedHeight*,size_t);
 bool(*read_actual_native_map)(void*,const MarvelProloguePlayfieldRuntime*,MarvelPrologueNativeMapLease*);
 bool(*owns_actual_native_map)(void*,const MarvelProloguePlayfieldRuntime*,const MarvelPrologueNativeMapLease*);
 bool(*owns_actual_heightmap)(void*,const MarvelProloguePlayfieldRuntime*,const MarvelCookedHeight*,size_t);
 bool(*set_shadows_enabled)(void*,const MarvelProloguePlayfieldRuntime*,bool);
 bool(*set_hide_overlay)(void*,const MarvelProloguePlayfieldRuntime*,bool);
 bool(*reset_original_layer)(void*,const MarvelProloguePlayfieldRuntime*,unsigned,const void*,unsigned);
 /* Actual DamageDisplay.Reset immediately precedes original
    CollisionManager.Reset; provider owns actual source cache and body refs,
    not a generic empty or stock source pass. */
 bool(*owns_actual_damage_reset)(void*,const MarvelProloguePlayfieldRuntime*,unsigned);
 bool(*reset_original_collision_manager)(void*,const MarvelProloguePlayfieldRuntime*,unsigned);
 bool(*owns_actual_collision_reset)(void*,const MarvelProloguePlayfieldRuntime*,unsigned);
} MarvelProloguePlayfieldRuntimeOps;
struct MarvelProloguePlayfieldRuntime {
 const MarvelProloguePlayfieldRuntimeOps*ops;
 const void*stage_owner,*actual_playfield,*actual_registry,*layers[3],*shadow,*tilesets[2];
 Scene*scene;uint64_t context,ticket,scene_id,incarnation;
 MarvelCookedBytes source_key,decoded;
 MarvelCookedTileLayer collision;
 MarvelCookedHeight*heights;size_t count;
 MarvelPrologueNativeMapLease native;
 unsigned tile_count,layer_inits,resets,collision_resets,heightmap_generation_visits;
 bool prepared,initialized,failed,heightmap_publish_live;
};
bool marvel_prologue_playfield_runtime_prepare(MarvelProloguePlayfieldRuntime*,const MarvelProloguePlayfieldRuntimeOps*,const void*,const void*,const void*,Scene*,uint64_t,uint64_t,uint64_t,uint64_t,const void*const[3],MarvelCookedBytes,MarvelCookedBytes,MarvelCookedHeight*,size_t);
bool marvel_prologue_playfield_runtime_init(MarvelProloguePlayfieldRuntime*);
/* Exact original #16550 completed generation, inside actual source publish only. */
bool marvel_prologue_playfield_runtime_owns_heightmap_publish(const MarvelProloguePlayfieldRuntime*,const MarvelCookedTileLayer*,const MarvelCookedHeight*,size_t);
bool marvel_prologue_playfield_runtime_reset(MarvelProloguePlayfieldRuntime*,unsigned);
bool marvel_prologue_playfield_runtime_owns_collision_reset(MarvelProloguePlayfieldRuntime*,unsigned);
bool marvel_prologue_playfield_runtime_collision_reset(MarvelProloguePlayfieldRuntime*,unsigned);
bool marvel_prologue_playfield_runtime_read_height(MarvelProloguePlayfieldRuntime*,float,float,MarvelCookedHeight*);
bool marvel_prologue_playfield_runtime_read_screen_height(MarvelProloguePlayfieldRuntime*,float,float,float*);
#endif
#endif
