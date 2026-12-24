#ifndef MARVEL_LEVEL01_LIVE_DRAW_BRIDGE_H
#define MARVEL_LEVEL01_LIVE_DRAW_BRIDGE_H
#include "marvel_level01_original_draw_owner.h"
#include "marvel_level01_basic_live_actions.h"
#include "marvel_stage01_paired_stage_metadata_gate.h"
#include "marvel_stage01_source_admission.h"
#include "marvel_native_artifact_manifest.h"
#include "marvel_stage01_source_registry.h"
#include "marvel_stage01_product_common_owner.h"

typedef struct MarvelLevel01LiveDrawBridge MarvelLevel01LiveDrawBridge;
typedef struct {
    MarvelLevel01LiveDrawBridge *bridge;
    BasicAnim *body;
    bool shell_constructed,source_init,source_reset,source_postreset,source_visibility,source_reset_inflight;
    uint64_t init_registry_generation,reset_registry_generation,postreset_registry_generation,visibility_registry_generation;
    size_t source_reset_visits,source_postreset_visits,source_visibility_visits;
    bool source_has_focus,source_just_regained_focus;
    size_t source_lose_focus,source_regain_focus,source_post_regain_focus;
    size_t emitted;
    const LvlObject *exact_native_row;
    const MarvelStage01BasicReceipt *source;
    GameRunProductOriginalAnimationView body_view,blob_view;
    MarvelLevel01BasicMessageOwner messages;
    MarvelLevel01BasicLiveActionOwner actions;
} MarvelLevel01LiveBasicBinding;

/* Other original owners remain mandatory: actual source scene audio/event
 * gates, FX pool/camera/flash dispatcher and actual non-Basic actor draw
 * projections (enemy/player/particle/spawner), not stock substitutes. */
typedef enum {MARVEL_BASIC_SOURCE_INIT=1,MARVEL_BASIC_SOURCE_RESET,MARVEL_BASIC_SOURCE_POSTRESET,
    MARVEL_BASIC_SOURCE_VISIBILITY} MarvelLevel01BasicSourceVisit;
typedef enum {MARVEL_SOURCE_FOCUS_LOSE,MARVEL_SOURCE_FOCUS_REGAIN,MARVEL_SOURCE_FOCUS_POST_REGAIN} MarvelLevel01SourceFocusVisit;
typedef struct {
    void *ctx;
    bool (*owns_actual_basic_visit)(void*,const MarvelStage01RoomOwner*,const BasicAnim*,MarvelLevel01BasicSourceVisit);
    bool (*owns_actual_basic_focus)(void*,const MarvelStage01RoomOwner*,const BasicAnim*,MarvelLevel01SourceFocusVisit);
    bool (*owns_actual_source_rng)(void*,const Scene*);
    bool (*read_actual_visible_rect)(void*,const Scene*,Rect,bool*);
    bool (*original_message_gate)(void*,const MarvelStage01RoomOwner*,const BasicAnim*,bool*);
    bool (*qualify_original_sound)(void*,const BasicAnim*,const char*);
    bool (*qualify_original_custom)(void*,const BasicAnim*,const AnimSet*,const MarvelTypedAnimationValue*);
    bool (*deliver_original_custom)(void*,BasicAnim*,const AnimSet*,const MarvelTypedAnimationValue*);
    bool (*collect_other_actor_draw)(void*,const MarvelStage01RoomOwner*,const SceneObject*,StageActor*,size_t,size_t*);
    bool (*verify_other_actor_draw)(void*,const MarvelStage01RoomOwner*,const SceneObject*,const StageActor*);
} MarvelLevel01LiveDrawServices;

struct MarvelLevel01LiveDrawBridge {
    MarvelStage01RoomOwner *room;
    const MarvelStage01SourceAdmission *source;
    const MarvelStage01PairedStageInput *paired_stage;
    const MarvelStage01PlacedWriter *placed;
    const MarvelStage01BasicWriter *basics;
    const MarvelStage01StageAppend *stage_appends;
    size_t stage_append_count;
    const MarvelNativeArtifactManifest *artifacts;
    MarvelLevel01LiveDrawServices services;
    MarvelStage01SourceRegistry *source_registry;
    MarvelStage01ProductCommonOwner *source_common;
    MarvelLevel01OriginalDrawOwner owner;
    MarvelLevel01LiveBasicBinding *bindings;
    size_t binding_capacity;
    uint32_t *sprite_source_plus_one,*anim_source_plus_one;
    size_t sprite_capacity,anim_capacity;
    uint8_t priorities_buffer[4096],scratch[4096];
    char path[256];
    MarvelCookedBytes priorities,shadow_priority;
    float shadow_opacity;
    int shadow_type;
    AnimSet shadow_metadata; /* independently verified source-native schema, no draw view */
    bool prepared,finished;
};

/* Actual RoomOwner.prepare_original_resources substep before first factory.
 * Uses same retained source conversion and exact native Stage bytes; reads
 * actual original RenderPriorities; full original Engine/GameSettings
 * readers capture shadow globals from exact retained source spans. */
bool marvel_level01_prepare_live_draw_bridge(MarvelLevel01LiveDrawBridge *,MarvelStage01RoomOwner *);
/* Product-only exact shell and source lifecycle. Source router supplies
 * actual phase and camera ownership; CLASS_PROOF cannot call this route. */
bool marvel_level01_owns_live_basic_shell(void*,const MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,const SceneObject*);
bool marvel_level01_live_basic_visit(void*,MarvelStage01RoomOwner*,SceneObject*,MarvelLevel01BasicSourceVisit);
bool marvel_level01_live_basic_verify_visit(void*,const MarvelStage01RoomOwner*,const SceneObject*,MarvelLevel01BasicSourceVisit);
bool marvel_level01_live_basic_focus(void*,MarvelStage01RoomOwner*,SceneObject*,MarvelLevel01SourceFocusVisit);
bool marvel_level01_live_basic_verify_focus(void*,const MarvelStage01RoomOwner*,const SceneObject*,MarvelLevel01SourceFocusVisit);
/* Direct RoomOps.bind_original_actor_visual and finish_original_draw
 * adapters; ctx is the real retained bridge (or caller forwards it). */
bool marvel_level01_bind_live_actor_visual(void *,MarvelStage01RoomOwner *,size_t,const LvlObject *,SceneObject *);
bool marvel_level01_finish_live_draw(void *,MarvelStage01RoomOwner *);
/* Actual product frame collection uses source owners exclusively for all
 * non-Basic classes; no stock sceneActors cast is allowed. */
bool marvel_level01_collect_live_other_actor(void*,const GameRunProductLaunchView*,const Scene*,
    const void*,void*,size_t,size_t*);
/* Product session's actual native gathered draw-array verification. */
bool marvel_level01_verify_live_draw_actors(void *,const GameRunProductLaunchView *,const Scene *,
    const void *actual_stage,const void *actual_actors,size_t actor_count);
/* After original RoomOwner retirement; no release of native actor views,
 * which remain game cache-owned through actual native LevelFree. */
void marvel_level01_retire_live_draw_bridge(MarvelLevel01LiveDrawBridge *);
#endif
