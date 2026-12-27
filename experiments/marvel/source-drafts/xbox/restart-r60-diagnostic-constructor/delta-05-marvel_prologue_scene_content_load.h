#ifndef MARVEL_PROLOGUE_SCENE_CONTENT_LOAD_H
#define MARVEL_PROLOGUE_SCENE_CONTENT_LOAD_H
#include "marvel_product_frontend_disc_provider.h"
#include "marvel_prologue_named_content_file.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueSceneContentLoad MarvelPrologueSceneContentLoad;
typedef enum MarvelPrologueContentPhase {
 MPC_IDLE=0,MPC_CALL,MPC_CACHE_CTOR,MPC_FILE,MPC_BINARY_SCOPE,MPC_SCENE_CTOR,
 MPC_SCENE_READ,MPC_SCENE_END,MPC_PUBLISH,MPC_RETURN,MPC_FAILED
} MarvelPrologueContentPhase;
typedef enum MarvelPrologueCacheVisit {
 MPC_GLOBAL_IS_LOADED=1,MPC_MANAGER_TRY_GET,MPC_CACHE_RECEIPT
} MarvelPrologueCacheVisit;
typedef enum MarvelPrologueContentCctor {
 MPC_PARIS_CONTENT_LOCK=1,MPC_PARIS_OBJECT_SCOPE
} MarvelPrologueContentCctor;
typedef struct MarvelPrologueSceneContentOps {
 void*ctx;
 /* Actual process source static initializer visits .cctor #9797/#9728.
    Cannot initialize late merely because a diagnostic wants a Scene. */
 bool(*owns_static_visit)(void*,const MarvelPrologueSceneContentLoad*,MarvelPrologueContentCctor);
 /* Must independently prove this is the same process static source lock
    and scope used by actual existing native ContentManager/ParisObject;
    all intervening actual source loads ended, not a second shadow lock. */
 bool(*owns_actual_static_backing)(void*,const MarvelPrologueSceneContentLoad*);
 /* Distinct explicit diagnostic LoadContent<Scene2d> call on real
    process/current ContentManager. No selected Stage, ticket or legal choice. */
 bool(*owns_diagnostic_call)(void*,const MarvelPrologueSceneContentLoad*,uint64_t,const MarvelProductContextSnapshot*);
 /* Actual retained manager and original typed ObjectCacheItem dictionary
    (not only existing port decoded-byte cache). No fake cache miss. */
 bool(*owns_actual_manager)(void*,MarvelProductContentContext);
 /* Canonical native slash form of original NormalizePath then ToLower. */
 bool(*read_actual_scene_cache)(void*,MarvelProductContentContext,MarvelCookedBytes,MarvelPrologueCacheVisit,bool*,const void**);
 /* Actual AssetPack/no replacement and DLC existing lookup source,
    plus actual debug/log/DisplayMessage source visits. */
 bool(*owns_original_no_replacement)(void*,const MarvelPrologueSceneContentLoad*);
 bool(*visit_actual_dlc_lookup_miss)(void*,const MarvelPrologueSceneContentLoad*);
 bool(*visit_asset_load_notice)(void*,const MarvelPrologueSceneContentLoad*,bool completed);
 bool(*begin_actual_cache_item)(void*,MarvelPrologueSceneContentLoad*,uint64_t*);
 bool(*owns_actual_cache_item)(void*,const MarvelPrologueSceneContentLoad*,uint64_t,bool published);
 /* Actual BinaryContentManager singleton and ReadTypeReader. */
 bool(*read_actual_scene_reader)(void*,MarvelPrologueSceneContentLoad*,MarvelCookedBytes,const void**);
 bool(*owns_actual_scene_reader)(void*,const MarvelPrologueSceneContentLoad*,const void*);
 /* #2307 reference null -> actual Scene2d .ctor before virtual BeginRead.
    Distinct diagnostic authority is actual LoadContent; R79 Stage.Init
    cannot be fabricated to invoke its normal strict constructor API. */
 bool(*construct_scene)(void*,MarvelPrologueSceneContentLoad*,const void**);
 bool(*owns_actual_scene)(void*,const MarvelPrologueSceneContentLoad*,const void*);
 /* #2307 fields/actual object and group reads/append and exact EOF.
    The source content owner sets/restores the real ParisObject scope. */
 bool(*read_scene)(void*,MarvelPrologueSceneContentLoad*,const void*,MarvelCookedBytes);
 bool(*end_scene_read)(void*,MarvelPrologueSceneContentLoad*,const void*);
 /* Actual same source manager object cache TryAdd after full Read/EndRead,
    including actual retained loading-stack/object lifetime. */
 bool(*publish_scene)(void*,MarvelPrologueSceneContentLoad*,const void*);
} MarvelPrologueSceneContentOps;
struct MarvelPrologueSceneContentLoad {
 const MarvelPrologueSceneContentOps*ops;
 MarvelProductFrontendDiscProvider*disc;
 MarvelProductProcessCtor*process;
 SDL_mutex*content_lock; /* actual original ParisContentManager static Monitor */
 SDL_threadID thread;
 uint64_t generation,visit,cache_item,names;
 MarvelProductContextSnapshot current;
 MarvelProductContentContext consumer,manager;
 MarvelPrologueNamedContentFile file;
 const void *reader,*scene;
 MarvelPrologueContentPhase phase;
 unsigned serializing_scope,saved_binary_scope,saved_scene_scope;
 bool prepared,lock_ready,scope_ready,locked,entered,published,failed;
};
MarvelCookedBytes marvel_prologue_scene_content_cache_key(void);
bool marvel_prologue_scene_content_prepare(MarvelPrologueSceneContentLoad*,const MarvelPrologueSceneContentOps*,MarvelProductFrontendDiscProvider*,MarvelProductProcessCtor*);
/* Attach only the actual process .cctor Monitor receipt. No new lock. */
bool marvel_prologue_scene_content_cctor_lock(MarvelPrologueSceneContentLoad*);
bool marvel_prologue_scene_content_cctor_scope(MarvelPrologueSceneContentLoad*);
bool marvel_prologue_scene_content_load_diagnostic(MarvelPrologueSceneContentLoad*,uint64_t,const void**);
bool marvel_prologue_scene_content_owns_constructor(const MarvelPrologueSceneContentLoad*,MarvelCookedBytes);
/* Borrowed actual physical source and typed source lifetime; no Scene.Init,
   renderer, original Story admission, publication or guest is implied. */
bool marvel_prologue_scene_content_owns_read(const MarvelPrologueSceneContentLoad*,const void*,MarvelCookedBytes);
#endif
#endif
