#ifndef MARVEL_STAGE01_NATIVE_ANIMATED_BASE_H
#define MARVEL_STAGE01_NATIVE_ANIMATED_BASE_H
#include "cooked_scene_read.h"
#include "animdata.h"
#include "scene.h"

typedef struct MarvelStage01NativeAnimatedBase MarvelStage01NativeAnimatedBase;

typedef struct MarvelStage01NativeAnimatedInput {
    const void *source_descriptor; /* actual complete typed original object */
    uint64_t source_generation,source_lease,allocation_generation;
    MarvelCookedObjectPrefix prefix;
    MarvelCookedBytes animator_key;
    const AnimSet *anim_data; /* actual retained source-backed native view */
    uint8_t rgba[4];
    int32_t orientation,audibility_zone[4];
    bool enable_messages_on_start,reenable_messages_on_play,face_right_on_start;
} MarvelStage01NativeAnimatedInput;

typedef enum MarvelStage01AnimatedVisit {
    MARVEL_ANIM_ADD_MESSAGE_LINKS,
    MARVEL_ANIM_INIT_DEFAULT_PROPERTIES,
    MARVEL_ANIM_ANIMATOR_DATA_INIT,
    MARVEL_ANIM_CLEAR_RENDER_PRIORITY,
    MARVEL_ANIM_RESET_HANDOFF,
    MARVEL_ANIM_CLEAR_HITS,
    MARVEL_ANIM_SET_LINK_NULL,
    MARVEL_ANIM_SET_LINK_TYPE_NONE,
    MARVEL_ANIM_ANIMATION_FINISHED,
    MARVEL_ANIM_TICK_HITS,
    MARVEL_ANIM_TICK_HANDOFF
} MarvelStage01AnimatedVisit;
typedef struct MarvelStage01NativeAnimatedOps {
    void *ctx;
    /* Actual class-selected retained typed object, physical animator
     * backing, native allocation generation and exact original owner. */
    bool (*owns_subject)(void *,const MarvelStage01NativeAnimatedBase *);
    /* Native source virtual operations. Actor2d class forwards to its
     * source body-specific overrides; ordinary FX calls base setters.
     * No stock SceneObject/Animation fallback. */
    bool (*set_active)(void *,MarvelStage01NativeAnimatedBase *,bool);
    bool (*set_position)(void *,MarvelStage01NativeAnimatedBase *,Vec3);
    bool (*set_flipped)(void *,MarvelStage01NativeAnimatedBase *,bool);
    bool (*set_force_sync)(void *,MarvelStage01NativeAnimatedBase *,bool);
    bool (*read_editor)(void *,bool *);
    bool (*read_visibility_group)(void *,const MarvelStage01NativeAnimatedBase *,bool *);
    bool (*active_collision_manager)(void *,bool *);
    bool (*invalidate_game_object)(void *,SceneObject *);
    bool (*visit)(void *,MarvelStage01NativeAnimatedBase *,MarvelStage01AnimatedVisit,float);
    /* Actual source string/custom message receiver, exact retained v4
     * message operands; native audio messages remain their real audio
     * manager route. Never swallow unknown reached messages as success. */
    bool (*animation_gate)(void *,const MarvelStage01NativeAnimatedBase *,bool *scene_allows);
    bool (*animation_can_deliver)(void *,const MarvelStage01NativeAnimatedBase *,const Animator *,
        const AnimSet *origin,uint32_t kind,int32_t custom,const char *exact);
    bool (*animation_deliver)(void *,MarvelStage01NativeAnimatedBase *,const Animator *,
        const AnimSet *origin,uint32_t kind,int32_t custom,const char *exact);
    /* Optional static source SoundID lookup in an authentic Loading
     * context only. Never a runtime playback success. */
    bool (*animation_qualify_sound)(void *,const MarvelStage01NativeAnimatedBase *,const Animator *,const AnimSet *,const char *);
    bool (*read_network_frequency)(void *,const MarvelStage01NativeAnimatedBase *,float *);
    bool (*read_network_connected)(void *,bool *);
    bool (*read_sector_size)(void *,float *,float *);
    void (*fault)(void *,MarvelStage01NativeAnimatedBase *,const char *);
} MarvelStage01NativeAnimatedOps;

struct MarvelStage01NativeAnimatedBase {
    SceneObject *object;
    Animator *animator;
    const MarvelStage01NativeAnimatedInput *input;
    const MarvelStage01NativeAnimatedOps *ops;
    Vec3 animation_offset,animator_position;
    float sector_x,sector_y;
    bool bound,initialized,failed,has_focus,dirty,activation_by_visibility,
        force_sync,master_visibility,invisible_from_blinking,animation_messages_enabled,
        just_regained_focus;
    AnimMarvelMessageOps typed_messages; /* actual v4 owner pinned for native life */
    uint8_t current_rgba[4];
    int32_t orientation;
    int32_t source_blink_type;
    bool source_is_blinking,source_editor_hidden;
};

bool marvel_stage01_native_animated_bind(MarvelStage01NativeAnimatedBase *,SceneObject *,Animator *,
    const MarvelStage01NativeAnimatedInput *,const MarvelStage01NativeAnimatedOps *);
bool marvel_stage01_native_animated_init(MarvelStage01NativeAnimatedBase *);
bool marvel_stage01_native_animated_reset(MarvelStage01NativeAnimatedBase *);
bool marvel_stage01_native_animated_tick(MarvelStage01NativeAnimatedBase *,float);
bool marvel_stage01_native_animated_post_tick(MarvelStage01NativeAnimatedBase *);
bool marvel_stage01_native_animated_play(MarvelStage01NativeAnimatedBase *,const char *,bool,float);
/* Original AnimatedGameObject setter portions; virtual caller resolves
 * actual class adjustment first. Direct native object position is not a
 * fake body; Actor2d additionally writes real displacement position. */
bool marvel_stage01_native_animated_set_position(MarvelStage01NativeAnimatedBase *,Vec3);
bool marvel_stage01_native_animated_set_flipped(MarvelStage01NativeAnimatedBase *,bool);
bool marvel_stage01_native_animated_set_active(MarvelStage01NativeAnimatedBase *,bool);
bool marvel_stage01_native_animated_is_live(const MarvelStage01NativeAnimatedBase *);
#endif
