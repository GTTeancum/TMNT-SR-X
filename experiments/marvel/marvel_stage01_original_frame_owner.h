#ifndef MARVEL_STAGE01_ORIGINAL_FRAME_OWNER_H
#define MARVEL_STAGE01_ORIGINAL_FRAME_OWNER_H
#include "marvel_stage01_original_wave_owner.h"
typedef enum MarvelStage01FrameVisit {
    MARVEL_FRAME_RESET_CACHE_AND_SHOULD_RESET,MARVEL_FRAME_BASE_CONTEXT_TICK,
    MARVEL_FRAME_PLAYFIELD_PRE_GO_TICK,MARVEL_FRAME_GO_LAYER_BASE_TICK,
    MARVEL_FRAME_PLAYFIELD_POST_GO_TICK_AND_TILESETS,MARVEL_FRAME_COLLISION_INVALIDATE_AND_BODY_TICK,
    MARVEL_FRAME_ATTACK_BOX_COLLISION,MARVEL_FRAME_PAUSED_OR_JOINING_CAMERA_HUD,
    MARVEL_FRAME_MAIN_HUD,MARVEL_FRAME_SET_TILE_FREEZE,
    MARVEL_FRAME_PLAYFIELD_PRE_GO_POSTTICK,MARVEL_FRAME_GO_LAYER_BASE_POSTTICK_AND_REMOVE,
    MARVEL_FRAME_GO_LAYER_OUTSIDE_SCENE_AND_LINKS,MARVEL_FRAME_PLAYFIELD_POST_GO_POSTTICK,
    MARVEL_FRAME_CAMERA_UPDATE_POSITION,MARVEL_FRAME_DAMAGE_DISPLAY,
    MARVEL_FRAME_DEBUG_AND_ADJUST_CAMERAS,MARVEL_FRAME_SPAWN_PLAYERS,
    MARVEL_FRAME_CLEAN_LOCK_AND_FAILSAFE,MARVEL_FRAME_RESET_IF_REQUESTED,MARVEL_FRAME_SCENE_INFO_POSTTICK
} MarvelStage01FrameVisit;
typedef enum MarvelStage01ActorFrameVisit {
    MARVEL_ACTOR_FRAME_INIT_LOAD,MARVEL_ACTOR_FRAME_PRETICK,MARVEL_ACTOR_FRAME_TICK,
    MARVEL_ACTOR_FRAME_POSTTICK,MARVEL_ACTOR_FRAME_BODY_DISABLE,MARVEL_ACTOR_FRAME_VISIBILITY
} MarvelStage01ActorFrameVisit;
typedef struct MarvelStage01FrameContext {
    float speed_ratio; /* actual original after cheat multipliers and one-frame step */
    bool paused,joining_network,scene_ready,everyone_ready,active_scene,playfield_present;
} MarvelStage01FrameContext;
typedef struct MarvelStage01ActorFramePredicates {
    bool should_tick,ticked_when_not_ready,should_process,needs_visibility;
} MarvelStage01ActorFramePredicates;
/* Original logical source layer reference: physical native body OR
   genuine retained source Texture/ColorOverlay. No synthetic native body. */
typedef struct MarvelStage01FrameActorRef {
    SceneObject*body;
    const MarvelStage01TypedActor*source;
    MarvelSceneIdentity member;
    uint64_t incarnation,room_generation;
    size_t source_ordinal;
    const void*native_overlay;
    uint64_t overlay_allocation;
    bool texture,overlay,dynamic;
} MarvelStage01FrameActorRef;
typedef struct MarvelStage01OriginalFrameOps {
    void *ctx;
    bool (*read_source_context)(void *,const MarvelStage01RoomOwner *,MarvelStage01FrameContext *);
    bool (*tick_source_freeze_frame)(void *,Scene *,float,bool *consumed);
    bool (*visit_source)(void *,Scene *,MarvelStage01FrameVisit,float);
    /* Genuine native member, current source registry or actual separately
     * owned source overlay/participant. Never infer source type from kind. */
    bool (*owns_member)(void *,const Scene *,const SceneObject *,uint64_t);
    bool (*predicates)(void *,const Scene *,const SceneObject *,MarvelStage01ActorFramePredicates *);
    bool (*actor_visit)(void *,Scene *,SceneObject *,MarvelStage01ActorFrameVisit,float);
    bool (*actor_verify)(void *,const Scene *,const SceneObject *,MarvelStage01ActorFrameVisit);
    /* Product actual full source layer in original forward order. The
       returned source-owned stable list is borrowed for this synchronous
       pass; any newly appended source members enter the next pass. */
    bool (*read_original_layer)(void*,Scene*,const MarvelStage01FrameActorRef**,size_t*);
    bool (*release_original_layer)(void*,Scene*,const MarvelStage01FrameActorRef*,size_t);
    bool (*read_logical_member)(void*,const Scene*,const MarvelStage01FrameActorRef*,
        bool*initialized,bool*active,MarvelStage01ActorFramePredicates*);
    bool (*logical_actor_visit)(void*,Scene*,const MarvelStage01FrameActorRef*,MarvelStage01ActorFrameVisit,float);
    bool (*logical_actor_verify)(void*,const Scene*,const MarvelStage01FrameActorRef*,MarvelStage01ActorFrameVisit);
    bool (*resume_post_allowed)(void *,const Scene *);
    void (*fault)(void *);
} MarvelStage01OriginalFrameOps;

typedef struct MarvelStage01OriginalFrameOwner {
    MarvelStage01RoomOwner *room;
    MarvelStage01OriginalWaveOwner *wave;
    const MarvelStage01OriginalFrameOps *source;
    SceneOriginalFrameOps native;
    MarvelStage01FrameActorRef *tick_snapshot;
    size_t capacity,count;
    uint64_t frames_completed;
    SceneObject *active_actor_visit;
    uint64_t active_actor_incarnation;
    MarvelStage01ActorFrameVisit active_actor_phase;
    MarvelStage01FrameActorRef active_logical_visit;
    bool actor_visit_in_progress,logical_visit_in_progress;
    MarvelStage01FrameVisit active_source_phase;
    float active_source_delta;
    bool configured,failed,in_frame,post_pending,source_phase_in_progress;
    float pending_delta;
} MarvelStage01OriginalFrameOwner;
bool marvel_stage01_original_frame_owner_prepare(MarvelStage01OriginalFrameOwner *,MarvelStage01RoomOwner *,
    MarvelStage01OriginalWaveOwner *,const MarvelStage01OriginalFrameOps *,MarvelStage01FrameActorRef *,size_t);
/* Source concrete actor handler must be reached from current real
 * Scene frame/actor phase, not a direct synthetic Start call. */
bool marvel_stage01_original_frame_actor_current(const MarvelStage01OriginalFrameOwner*,const Scene*,
    const SceneObject*,MarvelStage01ActorFrameVisit);
bool marvel_stage01_original_frame_logical_current(const MarvelStage01OriginalFrameOwner*,const Scene*,
    const MarvelStage01FrameActorRef*,MarvelStage01ActorFrameVisit);
bool marvel_stage01_original_frame_phase_current(const MarvelStage01OriginalFrameOwner*,const Scene*,MarvelStage01FrameVisit,float);
#endif
