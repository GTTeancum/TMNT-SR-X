#include "marvel_original_actor2d_lifecycle.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,n,c) ((o)->n && (o)->n((o)->ctx,(c)))
static bool own(const MarvelOriginalActor2dLifecycleOps *o,const MarvelOriginalGameObjectCall *c,unsigned method)
{return o && c && c->object && c->source_visit && CALL(o,owns_body,c,method);}
static bool body(const MarvelOriginalActor2dLifecycleOps *o,const MarvelOriginalGameObjectCall *c,MarvelOriginalAnimatorRef *out)
{*out=0;return CALL(o,body_component,c,out) && *out;}
bool marvel_original_actor2d_init(const MarvelOriginalActor2dLifecycleOps *o,const MarvelOriginalGameObjectCall *c)
{
    if (!own(o,c,9051)) return false;
    MarvelOriginalAnimatorRef fsm=0;bool initialized;
    return CALL0(o,create_body,c) && CALL(o,fsm,c,&fsm) && fsm && CALL(o,fsm_init,c,fsm) &&
        CALL(o,initialized,c,&initialized) && (initialized || CALL0(o,add_states,c)) &&
        marvel_original_animated_object_init(o->animated_init,c);
}
bool marvel_original_actor2d_uninit(const MarvelOriginalActor2dLifecycleOps *o,const MarvelOriginalGameObjectCall *c)
{
    if (!own(o,c,9060) || !marvel_original_animated_object_uninit(o->animated_init,c)) return false;
    MarvelOriginalAnimatorRef fsm=0,b=0;
    if (!CALL(o,fsm,c,&fsm) || !fsm || !CALL(o,fsm_uninit,c,fsm) || !CALL(o,body_component,c,&b)) return false;
    /* Original test and subsequent body getter are distinct. */
    return !b || (body(o,c,&b) && CALL(o,body_destroy,c,b) && CALL(o,set_body_component,c,0));
}
bool marvel_original_actor2d_reset(const MarvelOriginalActor2dLifecycleOps *o,const MarvelOriginalGameObjectCall *c)
{
    if (!own(o,c,9061) || !marvel_original_animated_object_reset(o->animated_reset,c) ||
        !CALL(o,store_time_off_ground,c,0.f)) return false;
    bool yes;
    MarvelOriginalAnimatorRef b=0,d=0;
    if (!CALL(o,face_right_on_start,c,&yes) || !CALL(o,set_horizontal_flipped,c,!yes) ||
        !CALL(o,body_component,c,&b)) return false;
    if (!b) return true;
    MarvelOriginalAnimatedResetVec3 pos;
    /* Original independently retrieves actual body for each source
     * property/method; no replacement rigid body, physics or integration. */
    return body(o,c,&b) && CALL(o,body_reset,c,b) &&
        body(o,c,&b) && CALL(o,start_active,c,&yes) && CALL(o,set_body_enabled,c,b,yes) &&
        body(o,c,&b) && CALL(o,set_fall_thru,c,b,false) &&
        body(o,c,&b) && CALL(o,position,c,&pos) && CALL(o,set_body_position,c,b,pos) &&
        body(o,c,&b) && CALL(o,body_displacement,c,b,&d) && d && CALL(o,set_displacement_enabled,c,d,true);
}
#undef CALL
#undef CALL0
