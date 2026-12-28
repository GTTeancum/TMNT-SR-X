#ifndef MARVEL_ORIGINAL_ACTOR_FSM_CONSTRUCTOR_H
#define MARVEL_ORIGINAL_ACTOR_FSM_CONSTRUCTOR_H
#include "marvel_original_actor2d_lifecycle.h"
#include "marvel_original_animation_constructors.h"

/* Generic actual source FSM metadata receiver. No registered states
 * invented, no Tick/actual transition. */
typedef struct MarvelOriginalFSMCall {
    MarvelOriginalAnimatorRef fsm;
    uint64_t source_visit;
} MarvelOriginalFSMCall;
typedef struct MarvelOriginalFSMConstructorOps {
    void *ctx;
    bool (*owns_body)(void *,const MarvelOriginalFSMCall *,unsigned);
    /* Original CLR Byte fields, sentinel 255. */
    bool (*store_current_state)(void *,const MarvelOriginalFSMCall *,uint8_t);
    bool (*store_next_state)(void *,const MarvelOriginalFSMCall *,uint8_t);
    bool (*store_previous_state)(void *,const MarvelOriginalFSMCall *,uint8_t);
    bool (*store_has_changed)(void *,const MarvelOriginalFSMCall *,bool);
    bool (*new_state_collection)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef *);
    bool (*store_state_collection)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef);
    bool (*state_collection)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef *);
    bool (*clear_states)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef);
    bool (*system_object_ctor)(void *,const MarvelOriginalFSMCall *);
} MarvelOriginalFSMConstructorOps;
bool marvel_original_fsm_ctor(const MarvelOriginalFSMConstructorOps *,const MarvelOriginalFSMCall *);
bool marvel_original_fsm_init(const MarvelOriginalFSMConstructorOps *,const MarvelOriginalFSMCall *);
bool marvel_original_fsm_uninit(const MarvelOriginalFSMConstructorOps *,const MarvelOriginalFSMCall *);

typedef struct MarvelOriginalActorCollisionRect {int32_t x,y,width,height;} MarvelOriginalActorCollisionRect;
typedef struct MarvelOriginalActorConstructorOps {
    void *ctx;
    const MarvelOriginalActor2dLifecycleOps *life; /* R190 same body fields */
    const MarvelOriginalAnimatedObjectConstructorOps *animated; /* R186 */
    const MarvelOriginalFSMConstructorOps *fsm;
    bool (*owns_body)(void *,const MarvelOriginalGameObjectCall *,unsigned);
    /* Actual newobj reservation/visit; publish only after actual source
     * ctor. No generated FSM or actor in host test. */
    bool (*new_fsm)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalFSMCall *);
    bool (*store_fsm)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*store_collision_box_empty)(void *,const MarvelOriginalGameObjectCall *);
    bool (*set_face_right_on_start)(void *,const MarvelOriginalGameObjectCall *,bool);
    bool (*collision_box)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalActorCollisionRect *);
    bool (*rectangle_is_empty)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalActorCollisionRect,bool *);
    /* Actual source newobj RigidBody(owner,collisionRect) external
     * constructor receipt. No new allocation or collision mechanics
     * performed by this shared source wrapper or abstract fixture. */
    bool (*new_rigid_body)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalActorCollisionRect,MarvelOriginalAnimatorRef *);
    bool (*collision_camera_bounds_offset_horizontal)(void *,const MarvelOriginalGameObjectCall *,int32_t *);
    bool (*collision_camera_bounds_offset_vertical)(void *,const MarvelOriginalGameObjectCall *,int32_t *);
    bool (*set_body_camera_bounds_offset_horizontal)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,int32_t);
    bool (*set_body_camera_bounds_offset_vertical)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,int32_t);
} MarvelOriginalActorConstructorOps;
bool marvel_original_actor2d_ctor(const MarvelOriginalActorConstructorOps *,const MarvelOriginalGameObjectCall *);
bool marvel_original_actor2d_create_body(const MarvelOriginalActorConstructorOps *,const MarvelOriginalGameObjectCall *);
#endif
