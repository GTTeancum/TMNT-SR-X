#include "marvel_original_actor_fsm_constructor.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,n,c) ((o)->n && (o)->n((o)->ctx,(c)))
static bool fown(const MarvelOriginalFSMConstructorOps *o,const MarvelOriginalFSMCall *c,unsigned m)
{return o && c && c->fsm && c->source_visit && CALL(o,owns_body,c,m);}
bool marvel_original_fsm_ctor(const MarvelOriginalFSMConstructorOps *o,const MarvelOriginalFSMCall *c)
{
    MarvelOriginalAnimatorRef states=0;
    return fown(o,c,9747) && CALL(o,store_current_state,c,255) && CALL(o,store_next_state,c,255) &&
        CALL(o,store_previous_state,c,255) && CALL(o,new_state_collection,c,&states) && states &&
        CALL(o,store_state_collection,c,states) && CALL0(o,system_object_ctor,c);
}
bool marvel_original_fsm_init(const MarvelOriginalFSMConstructorOps *o,const MarvelOriginalFSMCall *c)
{return fown(o,c,9748) && CALL(o,store_current_state,c,255) && CALL(o,store_has_changed,c,false);}
bool marvel_original_fsm_uninit(const MarvelOriginalFSMConstructorOps *o,const MarvelOriginalFSMCall *c)
{
    MarvelOriginalAnimatorRef states=0;
    return fown(o,c,9755) && CALL(o,store_current_state,c,255) &&
        CALL(o,state_collection,c,&states) && states && CALL(o,clear_states,c,states);
}
static bool own(const MarvelOriginalActorConstructorOps *o,const MarvelOriginalGameObjectCall *c,unsigned m)
{return o && c && c->object && c->source_visit && o->life && CALL(o,owns_body,c,m);}
bool marvel_original_actor2d_ctor(const MarvelOriginalActorConstructorOps *o,const MarvelOriginalGameObjectCall *c)
{
    MarvelOriginalFSMCall fsm={0};
    /* Actual newobj and pre-base retained FSM and empty rect fields. */
    return own(o,c,9027) && CALL(o,new_fsm,c,&fsm) && fsm.fsm && fsm.fsm!=c->object && fsm.source_visit &&
        marvel_original_fsm_ctor(o->fsm,&fsm) && CALL(o,store_fsm,c,fsm.fsm) &&
        CALL0(o,store_collision_box_empty,c) && marvel_original_animated_object_ctor(o->animated,c) &&
        CALL(o,set_face_right_on_start,c,true) && CALL(o->life,set_body_component,c,0);
}
static bool body(const MarvelOriginalActor2dLifecycleOps *l,const MarvelOriginalGameObjectCall *c,MarvelOriginalAnimatorRef *out)
{*out=0;return CALL(l,body_component,c,out) && *out;}
bool marvel_original_actor2d_create_body(const MarvelOriginalActorConstructorOps *o,const MarvelOriginalGameObjectCall *c)
{
    if (!own(o,c,9062)) return false;
    const MarvelOriginalActor2dLifecycleOps *l=o->life;
    MarvelOriginalActorCollisionRect box;
    bool empty;
    MarvelOriginalAnimatorRef b=0;
    if (!CALL(o,collision_box,c,&box) || !CALL(o,rectangle_is_empty,c,box,&empty)) return false;
    if (empty) return true;
    if (!CALL(l,body_component,c,&b)) return false;
    if (b) return true;
    if (!CALL(o,collision_box,c,&box) || !CALL(o,new_rigid_body,c,c->object,box,&b) || !b || b==c->object ||
        !CALL(l,set_body_component,c,b)) return false;
    int32_t offset;
    MarvelOriginalAnimatedResetVec3 pos;
    /* All four original post-publication source BodyComponent getters
     * are separate. Source actual rigid body properties only; no solve. */
    return body(l,c,&b) && CALL(o,collision_camera_bounds_offset_horizontal,c,&offset) &&
        CALL(o,set_body_camera_bounds_offset_horizontal,c,b,offset) &&
        body(l,c,&b) && CALL(o,collision_camera_bounds_offset_vertical,c,&offset) &&
        CALL(o,set_body_camera_bounds_offset_vertical,c,b,offset) &&
        body(l,c,&b) && CALL(l,position,c,&pos) && CALL(l,set_body_position,c,b,pos) &&
        body(l,c,&b) && CALL(l,body_reset,c,b);
}
#undef CALL
#undef CALL0
