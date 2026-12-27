#ifndef MARVEL_PRODUCT_PROCESS_CTOR_H
#define MARVEL_PRODUCT_PROCESS_CTOR_H
#include "marvel_product_global_provider.h"
#include "marvel_stage01_native_boot_runtime.h"
#include "tmnx-original-process.h"
#include "marvel_product_context_state.h"
#include <SDL_thread.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_source_object_cache.h"
#include "marvel_source_fna_cache.h"
#include "marvel_original_effect_parameters.h"
#include "marvel_source_graphics_resources.h"
#include "marvel_original_manifest_files.h"
#include <stdio.h>
#endif
/* Original Paris base/process and early GameContextManager constructor
 * owner. Its content cache is reserved before global bindings, but source
 * content can only be accessed after actual GlobalContentContext visit. */
typedef struct MarvelProductProcessCtor MarvelProductProcessCtor;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
struct MarvelProductBootRenderer;
struct MarvelNativeBootTexture;
struct MarvelOriginalBinaryReaders;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
struct MarvelRecursiveMenuReader;
struct MarvelRecursiveMenuRow;
struct MarvelOriginalBinaryReaders;
typedef struct MarvelSourceSavingCache {
 const struct MarvelRecursiveMenuReader*recursive;
 const struct MarvelRecursiveMenuRow*row;
 const struct MarvelOriginalBinaryReaders*binary;
 const struct MarvelOriginalBinaryReader*anim_reader;
 MarvelCookedBytes key,anim_source,texture_raw,texture_decoded;
 const void*animation,*texture;
 MarvelSourceObjectCacheItem *anim_item,*texture_item;
 uint64_t anim_content,texture_content,anim_identity,texture_identity;
 MarvelSourceGraphicsResourceLink texture_link;
 unsigned phase;
 bool nested_locked,failed;
} MarvelSourceSavingCache;
#endif

typedef struct MarvelSourceRendererEffect {
 const char*name;
 const MarvelOriginalEffectEntry*physical;
 const MarvelOriginalEffectOwner*physical_owner;
 const struct MarvelProductBootRenderer*device; /* actual native GraphicsDevice owner */
 MarvelSourceGraphicsResourceLink graphics_resource;
 MarvelCookedBytes original;
 uint64_t identity,native_effect,generation,sampler_map_identity;
 size_t sampler_map_count;
 MarvelOriginalEffectParameterOps parameter_ops;
 MarvelOriginalEffectParameterCollection parameters;
 MarvelOriginalEffectAllocation allocations[MARVEL_FNA_EFFECT_ALLOCS];
 size_t allocation_count;
} MarvelSourceRendererEffect;
typedef struct MarvelSourceRendererShader {
 const char*type,*path;
 MarvelSourceRendererEffect*effect;
 uint64_t identity;
 /* Actual distinct source Shader and derived backing fields. */
 MarvelOriginalEffectParameter *world_view_projection_param,*diffuse_color_param,*timer_param;
 MarvelOriginalEffectParameter *palette_texture_param,*palette_id_param;
 MarvelOriginalEffectParameter *text_color_param,*text_outline_param,*texture_size_param;
 MarvelOriginalEffectParameter *text_color2_param,*gradient_y_param,*smooth_param,*is8way_param;
 unsigned parameter_phase;
 bool sync_world_view,loaded;
} MarvelSourceRendererShader;
struct MarvelProductBootRendererPriority;
typedef struct MarvelProductPriorityListObject {
 uint64_t identity,items_identity,row_identity[26];
 const struct MarvelProductBootRendererPriority*rows[26];
 const struct MarvelOriginalBinaryReader*list_reader,*row_reader[26];
 size_t count;
} MarvelProductPriorityListObject;
typedef struct MarvelProductRendererTexture {
 MarvelProductContentContext manager;
 const struct MarvelNativeBootTexture*physical;
 MarvelSourceGraphicsResourceLink graphics_resource;
 MarvelCookedBytes original;
 uint64_t identity,generation,resource,lease;
 unsigned width,height;
} MarvelProductRendererTexture;
typedef struct MarvelSourceEarlyDictionary {size_t count;} MarvelSourceEarlyDictionary;
typedef struct MarvelSourceEarlyDisplayMessage {
 const char *id;
 char *text;
 float timer;
} MarvelSourceEarlyDisplayMessage;
typedef struct MarvelSourceEarlyDisplayMessages {
 MarvelSourceEarlyDisplayMessage *asset;
 size_t count;
} MarvelSourceEarlyDisplayMessages;
#endif
typedef struct {
 void *ctx;
 bool (*owns_application)(void*,uint64_t,const MarvelStage01NativeBootRuntime*);
 bool (*owns_actual_global_load)(void*,uint64_t,MarvelCookedBytes);
 bool (*owns_actual_initial_filter)(void*,uint64_t,unsigned);
 void (*actual_exit)(void*,uint64_t);
 bool (*owns_actual_use_global_write)(void*,bool);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 /* Actual BinaryContentManager #10497 ctor gets the already-created
    ContextManager.Singleton/EditorMode before any future Player,
    Character, or GameInfo singleton table is constructed. */
 bool (*read_actual_binary_reader_editor)(void*,const MarvelProductProcessCtor*,const struct MarvelOriginalBinaryReaders*,bool*);
 bool (*read_actual_engine_object)(void*,const MarvelProductProcessCtor*,const void**,uint64_t*);
 bool (*complete_actual_engine_create_or_load)(void*,const MarvelProductProcessCtor*,uint64_t);
 /* Actual early DebugSettings/AssetPack/editor state, no generic
    source fallback authority. #9777 log branch skipped only from
    independently read actual disabled source debug field. */
 bool (*owns_actual_early_asset_route)(void*,const MarvelProductProcessCtor*,MarvelProductCtorStep,bool log_phase);
 bool (*read_actual_game_object)(void*,const MarvelProductProcessCtor*,const void**,uint64_t*);
 bool (*complete_actual_game_create_or_load)(void*,const MarvelProductProcessCtor*,uint64_t);
 bool (*owns_actual_renderer_shader_route)(void*,const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,unsigned,bool);
 /* Original FNA object-level ParameterCollection, not a union of CTAB
    executable parameters. Source unavailable remains strict. */
 bool (*complete_actual_shader_parameter_tail)(void*,MarvelProductProcessCtor*,MarvelSourceRendererShader*,unsigned);
 bool (*owns_actual_priority_list_visit)(void*,const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,bool);
 bool (*owns_actual_renderer_pixel_visit)(void*,const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,unsigned,bool);
 bool (*read_actual_menu_object)(void*,const MarvelProductProcessCtor*,const void**,uint64_t*);
 bool (*complete_actual_menu_create_or_load)(void*,const MarvelProductProcessCtor*,uint64_t);
 bool (*owns_actual_early_menu_route)(void*,const MarvelProductProcessCtor*,unsigned,bool);
 bool (*owns_actual_early_menu_return)(void*,const MarvelProductProcessCtor*,unsigned,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 /* Independent actual typed Saving AnimatorData / plain Texture2D object
    construction and native lease. Never recursively calls process owns. */
 bool (*owns_actual_saving_object)(void*,const MarvelProductProcessCtor*,unsigned,const void*,uint64_t,bool);
#endif
#endif
} MarvelProductProcessCtorOps;
struct MarvelProductProcessCtor {
 const MarvelProductProcessCtorOps *source;
 MarvelProductGlobalServices *globals;
 MarvelStage01NativeBootRuntime *boot;
 MarvelStage01ProductGlobalContent *content;
 MarvelStage01ProductGlobalContentOps content_ops;
 uint64_t generation,*serial,paris,project,context;
 SDL_threadID thread;
 SDL_mutex *message_lock,*asset_registry_lock;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 /* Actual ParisContentManager .cctor #9797 Monitor, first real global
    manager construction in Game.exe Paris .ctor #36 0x59. Separate
    from original ContextManager._assetRegistryLock and byte cache lock. */
 SDL_mutex *paris_content_monitor;
 bool paris_content_cctor;
 /* Original ParisObject._serializingScope static, not a field on a
    diagnostic reader. Access serialized by actual ContentManager monitor.
    Early EngineSettings bridge covers the first reached #10502 input;
    it does not qualify later native raw/cache reads as binary source reads. */
 unsigned paris_object_scope,engine_binary_saved_scope;
 bool paris_object_scope_initialized,engine_binary_input,engine_binary_read,engine_binary_complete;
 struct MarvelProductFrontendDiscProvider *typed_disc;
 MarvelSourceObjectCache typed_global;
 MarvelSourceObjectCacheItem *engine_cache_item;
 const char *source_working_directory;
 MarvelSourceEarlyDictionary *source_static_dlc,*source_initial_preloaded_names;
 MarvelSourceEarlyDisplayMessages *source_display_messages;
 MarvelOriginalManifestFiles source_manifest;
 MarvelOriginalManifestFilesOps manifest_ops;
 FILE *manifest_stream;
 MarvelCookedBytes manifest_raw;
 uint64_t manifest_stream_identity,manifest_static_identity,engine_binary_identity;
 bool manifest_clean_eof,engine_manifest_reached,engine_global_write,engine_global_value,engine_create_or_load_complete;
 MarvelSourceObjectCacheItem *game_cache_item;
 uint64_t game_binary_identity;
 bool game_binary_input,game_binary_read,game_binary_complete,game_manifest_reached,game_global_write,game_global_value,game_create_or_load_complete;
 MarvelSourceObjectCacheItem *menu_cache_item;
 uint64_t menu_binary_identity;
 bool menu_binary_input,menu_binary_read,menu_binary_complete,menu_manifest_reached,menu_global_write,menu_global_value,menu_create_or_load_complete;
 MarvelSourceObjectCacheItem *action_cache_item[3];
 unsigned action_scope,action_completed,action_manifest_bits;
 const struct MarvelProductBootRenderer*source_pixel_renderer;
 struct MarvelProductButtonTextureSource*source_button_owner;
 MarvelSourceFnaCache fna_global;
 MarvelSourceObjectCacheItem *early_menu_item;
 MarvelCookedBytes early_menu_source;
 uint64_t early_menu_content;
 unsigned early_menu_phase;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 MarvelSourceSavingCache saving_cache;
#endif
 MarvelSourceObjectCacheItem *shader_item[5];
 MarvelSourceRendererEffect source_effect[5];
 MarvelSourceRendererShader source_shader[5];
 MarvelSourceRendererShader *renderer_shader_field[5];
 unsigned shader_constructed,shader_count,shader_scope,shader_manifest_bits[5];
 bool shader_global_write,shader_global_value;
 bool shader_parameter_inflight;uint64_t shader_parameter_visit;
 MarvelSourceObjectCacheItem *priority_cache_item;
 MarvelProductPriorityListObject priority_list;
 MarvelCookedBytes priority_source;
 uint64_t priority_cache_identity;
 bool priority_input,priority_manifest,priority_binary,priority_complete;
 MarvelSourceObjectCacheItem *renderer_pixel_item[2];
 MarvelProductRendererTexture renderer_pixel[2];
 const MarvelProductRendererTexture *renderer_pixel_field[2];
 unsigned renderer_pixel_count,renderer_pixel_scope,renderer_pixel_manifest_bits[2];
 const struct MarvelPrologueTextureCache *manifest_texture_cache;
 const struct MarvelProloguePhysicalTexture *manifest_texture_actor;
 MarvelProductContentContext manifest_texture_manager;
 MarvelCookedBytes manifest_texture_path;
 const MarvelSourceObjectCacheItem *manifest_bg_item[2];
 MarvelProductContentContext manifest_bg_manager[2];
 unsigned manifest_texture_phase,manifest_bg_bits[2];
 const struct MarvelProductPreloadAssembly *source_json_assembly;
 const void *source_global_compressed_json_cache;
 uint64_t source_global_compressed_json_identity;
#endif
 const char *project_name,*culture,*content_root;
 Animator loading_animation;
 const void *display_shader,*display_data,*post_shader,*post_data;
 int loading_text;
 unsigned delay_hide_splash,early_filter;
 bool threaded_load,threaded_save,display_enabled;
 MarvelProductContextState source_context_state;
 bool prepared,failed,exit_registered,exit_called,initial_filter_applied;
};
bool marvel_product_process_ctor_prepare(MarvelProductProcessCtor*,const MarvelProductProcessCtorOps*,MarvelProductGlobalServices*,MarvelStage01NativeBootRuntime*,MarvelStage01ProductGlobalContent*,uint64_t,uint64_t*);
bool marvel_product_process_ctor_bind_leaves(MarvelProductProcessCtor*,MarvelProductGlobalProviderOps*);
bool marvel_product_process_ctor_visit(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
bool marvel_product_process_ctor_owns(void*,MarvelProductCtorStep,uint64_t);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Read the retained real process ContentManager static Monitor receipt.
   Does not create, enter, or attest all prior content reads used it. */
bool marvel_product_process_content_monitor_read(const MarvelProductProcessCtor*,SDL_mutex**);
bool marvel_product_process_bind_global_typed_cache(MarvelProductProcessCtor*,struct MarvelProductFrontendDiscProvider*);
/* Same actual process source static manifest, queried first by real
   original EngineSettings LoadParisBinary occurrence, never late Scene. */
bool marvel_product_process_engine_owns_global_write(const MarvelProductProcessCtor*,bool);
bool marvel_product_process_engine_create_or_load_finish(MarvelProductProcessCtor*);
bool marvel_product_process_game_owns_global_write(const MarvelProductProcessCtor*,bool);
bool marvel_product_process_game_input_begin(MarvelProductProcessCtor*);
bool marvel_product_process_game_binary_begin(MarvelProductProcessCtor*,MarvelCookedBytes);
bool marvel_product_process_game_input_end(MarvelProductProcessCtor*,bool);
bool marvel_product_process_game_create_or_load_finish(MarvelProductProcessCtor*);
bool marvel_product_process_menu_owns_global_write(const MarvelProductProcessCtor*,bool);
bool marvel_product_process_menu_input_begin(MarvelProductProcessCtor*);
bool marvel_product_process_menu_binary_begin(MarvelProductProcessCtor*,MarvelCookedBytes);
bool marvel_product_process_menu_input_end(MarvelProductProcessCtor*,bool);
bool marvel_product_process_menu_create_or_load_finish(MarvelProductProcessCtor*);
bool marvel_product_process_renderer_shaders(MarvelProductProcessCtor*,struct MarvelProductBootRenderer*);
bool marvel_product_process_shader_owns_global_write(const MarvelProductProcessCtor*,bool);
bool marvel_product_process_shader_owns_effect_read(const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,const char*);
bool marvel_product_process_shader_effect_begin(MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,const MarvelOriginalEffectOwner*,unsigned,MarvelCookedBytes);
bool marvel_product_process_shader_finish_parameters(MarvelProductProcessCtor*,MarvelSourceRendererShader*,unsigned);
bool marvel_product_process_priority_begin(MarvelProductProcessCtor*,struct MarvelProductBootRenderer*);
bool marvel_product_process_priority_raw(const MarvelProductProcessCtor*);
bool marvel_product_process_priority_binary(MarvelProductProcessCtor*,MarvelCookedBytes);
bool marvel_product_process_priority_list_ctor(MarvelProductProcessCtor*,MarvelCookedBytes);
bool marvel_product_process_priority_row_ctor(MarvelProductProcessCtor*,const struct MarvelProductBootRendererPriority*,size_t,MarvelCookedBytes);
bool marvel_product_process_priority_row_add(MarvelProductProcessCtor*,size_t);
bool marvel_product_process_priority_end(MarvelProductProcessCtor*,struct MarvelProductBootRenderer*,bool);
bool marvel_product_process_priority_owns(const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*);
bool marvel_product_process_button_manifest_probe(MarvelProductProcessCtor*,const struct MarvelProductButtonTextureSource*,const char*,bool*);
bool marvel_product_process_button_asset_notice(MarvelProductProcessCtor*,const struct MarvelProductButtonTextureSource*,const char*,bool);
bool marvel_product_process_renderer_pixel_load(MarvelProductProcessCtor*,struct MarvelProductBootRenderer*,unsigned);
bool marvel_product_process_renderer_pixels_own(const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*);
bool marvel_product_process_early_menu_begin(MarvelProductProcessCtor*,unsigned,MarvelSourceObjectCacheItem**);
bool marvel_product_process_early_menu_owns_raw(const MarvelProductProcessCtor*,unsigned);
bool marvel_product_process_early_menu_binary(MarvelProductProcessCtor*,unsigned,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
bool marvel_product_process_early_menu_owns_read(const MarvelProductProcessCtor*,unsigned,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
bool marvel_product_process_early_menu_end(MarvelProductProcessCtor*,unsigned,bool);
bool marvel_product_process_early_menu_owns_completed(const MarvelProductProcessCtor*,unsigned,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
bool marvel_product_process_saving_anim_begin(MarvelProductProcessCtor*,const struct MarvelRecursiveMenuReader*,const struct MarvelRecursiveMenuRow*,MarvelCookedBytes,MarvelSourceObjectCacheItem**);
bool marvel_product_process_saving_anim_owns_raw(const MarvelProductProcessCtor*,MarvelCookedBytes);
bool marvel_product_process_saving_anim_read(MarvelProductProcessCtor*,const MarvelSourceObjectCacheItem*,struct MarvelOriginalBinaryReaders*,MarvelCookedBytes*,uint64_t*);
bool marvel_product_process_saving_anim_publish(MarvelProductProcessCtor*,const MarvelSourceObjectCacheItem*,const void*,uint64_t);
bool marvel_product_process_saving_texture_begin(MarvelProductProcessCtor*,const void*,uint64_t,MarvelSourceObjectCacheItem**);
bool marvel_product_process_saving_texture_read(MarvelProductProcessCtor*,const MarvelSourceObjectCacheItem*,MarvelCookedBytes*,MarvelCookedBytes*,uint64_t*);
bool marvel_product_process_saving_texture_register(MarvelProductProcessCtor*,const MarvelSourceObjectCacheItem*,const void*,uint64_t);
bool marvel_product_process_saving_texture_publish(MarvelProductProcessCtor*,const MarvelSourceObjectCacheItem*,const void*,uint64_t);
bool marvel_product_process_saving_owns_anim(const MarvelProductProcessCtor*,const void*,uint64_t);
bool marvel_product_process_saving_owns_texture(const MarvelProductProcessCtor*,const void*,uint64_t);
bool marvel_product_process_saving_abort(MarvelProductProcessCtor*);
#endif

bool marvel_product_process_action_load(MarvelProductProcessCtor*);
bool marvel_product_process_action_owns_raw(const MarvelProductProcessCtor*,MarvelCookedBytes);
 /* Same process source manifest FileExists, real pending nested named
   Texture2D source #9791 then #9793 (no later lazy initialization). */
bool marvel_product_process_texture_manifest_probe(MarvelProductProcessCtor*,const struct MarvelPrologueTextureCache*,const struct MarvelProloguePhysicalTexture*,MarvelProductContentContext,MarvelCookedBytes,bool json);
/* Exact actual global CacheJsonFiles source worker stores the existing
   empty dictionary object into the real process global manager. */
bool marvel_product_process_bind_global_json_cache(MarvelProductProcessCtor*,const struct MarvelProductPreloadAssembly*,const void*,uint64_t);
bool marvel_product_process_global_json_cache_empty(const MarvelProductProcessCtor*);
bool marvel_product_process_texture_manifest_owns_probes(const MarvelProductProcessCtor*,const struct MarvelPrologueTextureCache*,const struct MarvelProloguePhysicalTexture*,MarvelProductContentContext,MarvelCookedBytes);
bool marvel_product_process_engine_input_begin(MarvelProductProcessCtor*);
bool marvel_product_process_engine_binary_begin(MarvelProductProcessCtor*,MarvelCookedBytes);
bool marvel_product_process_engine_input_end(MarvelProductProcessCtor*,bool actual_read_complete);
#endif
bool marvel_product_process_context_read(const MarvelProductProcessCtor*,uint64_t*,bool*,bool*);
bool marvel_product_process_early_filter(MarvelProductProcessCtor*,unsigned);
bool marvel_product_process_initial_filter_owns(const MarvelProductProcessCtor*);
bool marvel_product_process_exit(MarvelProductProcessCtor*);
#endif
