#ifndef MARVEL_ORIGINAL_VIDEO_LOGICAL_SOURCE_H
#define MARVEL_ORIGINAL_VIDEO_LOGICAL_SOURCE_H
#if defined(TMNX_MARVEL_VIDEO_LOGICAL_SOURCE) && defined(TMNX_MARVEL_FNA_CONTEXT_SOURCE) && defined(TMNX_MARVEL_FNA_RETIRE_SOURCE)
#include "marvel_stage01_native_boot_runtime.h"
#include "marvel_source_fna_managers.h"
/* No decoder or native endpoint in this source object. The single existing
   session.video remains the physical player and verified source proof. */
typedef struct MarvelOriginalVideoLogicalSource MarvelOriginalVideoLogicalSource;
typedef struct MarvelOriginalVideoPlayerSource {
 uint64_t identity,arrays[6],stopwatch;
 unsigned array_lengths[6];
 float volume;
 bool constructed,disposed,looped,muted;
 unsigned initial_state;
} MarvelOriginalVideoPlayerSource;
typedef struct MarvelOriginalVideoAssetSource {
 uint64_t identity,device_identity;
 const void*device;
 uint64_t source_generation;
 uint8_t source_sha[32];
 unsigned width,height;
 float fps;
 bool ctor_duration_max,needs_duration_hack,published;
} MarvelOriginalVideoAssetSource;
typedef enum {MVLS_PLAYER=1,MVLS_LOAD_BEGIN,MVLS_LOAD_RETURN,MVLS_FSM_INIT,MVLS_VIDEO_CLEAR,MVLS_PLAYER_DISPOSED} MarvelVideoLogicalPhase;
typedef struct MarvelVideoLogicalOps {
 void*ctx;
 bool(*owns_actual_phase)(void*,const MarvelOriginalVideoLogicalSource*,MarvelVideoLogicalPhase);
 /* True #2448/#2458 same source static backing plus actual #19868 FSM/Fade
    constructor receipt. No duplicate native decoder/desktop audio pointer. */
 bool(*owns_actual_ctor)(void*,const MarvelOriginalVideoLogicalSource*);
 bool(*next_identity)(void*,uint64_t*);
 /* Actual #20055/#9777 selected manager (current narrow branch local),
    static Paris Monitor acquired before old native disc lock, complete
    prior cache history and real fresh stack Item; FNA #4255/#4258 XNB
    miss, #4425 normalized original OGV, #4260 actual graphics service.
    This callback returns only with exact source load in flight; no OGV
    decode and no publication here. */
 bool(*begin_actual_load)(void*,MarvelOriginalVideoLogicalSource*);
 /* Actual #2423 source metadata from same verified original OGV, not
    native ETC1 dimensions. Actual raw source path and no second decoder.
    Caller must independently prove same source GraphicsDevice and item. */
 bool(*owns_actual_raw_video)(void*,const MarvelOriginalVideoLogicalSource*,const MarvelStage01OriginalVideoSourceLease*);
 /* Actual #9777 DONE notice and monitor release or failure cleanup.
    Must balance even partial failed begin; no success inferred. */
 bool(*end_actual_load)(void*,MarvelOriginalVideoLogicalSource*,bool);
 /* Real four source AddState delegate identities on same #19868 FSM. */
 bool(*init_actual_fsm)(void*,MarvelOriginalVideoLogicalSource*);
} MarvelVideoLogicalOps;
struct MarvelOriginalVideoLogicalSource {
 const MarvelVideoLogicalOps*ops;
 MarvelStage01NativeBootRuntime*runtime;
 MarvelStage01NativeBootVideoLogicalOps session_ops;
 const MarvelStage01NativeBootContextInfo*record;
 MarvelSourceFnaManager*manager;
 MarvelSourceObjectCacheItem*item;
 const void*device;
 uint64_t device_identity,context,ticket,worker;
 SDL_threadID thread;
 MarvelOriginalVideoPlayerSource player;
 MarvelOriginalVideoAssetSource asset;
 const MarvelOriginalVideoPlayerSource*player_field;
 const MarvelOriginalVideoAssetSource*video_field;
 unsigned phase;
 bool bound,load_inflight,load_complete,fsm_complete,failed;
};
bool marvel_original_video_logical_bind(MarvelOriginalVideoLogicalSource*,const MarvelVideoLogicalOps*,MarvelStage01NativeBootRuntime*);
#endif
#endif
