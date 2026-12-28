#include "marvel_original_animator_play_request.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool own(const MarvelOriginalAnimatorPlayOps *o,const MarvelOriginalAnimatorCall *c,unsigned method)
{return o && c && c->animator && c->source_visit && CALL(o,owns_body,c,method);}
bool marvel_original_animator_get_animation_by_name(const MarvelOriginalAnimatorPlayOps *o,const MarvelOriginalAnimatorCall *c,
    MarvelOriginalAnimatorRef name,MarvelOriginalAnimatorRef hint,int32_t *out)
{
    if (!out) return false;
    *out=-1;
    bool found,editor;
    int32_t id;
    if (!own(o,c,16931) || !marvel_original_animator_try_get_animation_by_name(o->query,c,name,&id,&found)) return false;
    if (!found) {
        MarvelOriginalAnimatorRef message=0,manager=0;
        /* EditorMode getter result is popped, not used to skip warning. */
        if (!CALL(o,format_missing_animation,c,name,hint,&message) || !message ||
            !CALL(o,context_manager,c,&manager) || !manager || !CALL(o,editor_mode,c,manager,&editor) ||
            !CALL(o,warn_missing_animation,c,message)) return false;
    }
    *out=id;
    return true;
}
bool marvel_original_animator_replay_request(const MarvelOriginalAnimatorPlayOps *o,const MarvelOriginalAnimatorCall *c,bool reset_reverse)
{
    MarvelOriginalAnimatorRef frame=0;
    if (!own(o,c,16911) || !CALL(o,current_frame,c,&frame)) return false;
    if (!frame) return true;
    if (reset_reverse && !CALL(o,store_play_reversed,c,false)) return false;
    bool reverse;
    int32_t index=0,count;
    if (!CALL(o,play_reversed,c,&reverse)) return false;
    if (reverse) {
        if (!CALL(o,current_animation_frame_count,c,&count) || count<0) return false;
        index=count-1;
    }
    float duration;
    return CALL(o,store_current_frame,c,index) && CALL(o,set_has_just_changed_frame,c,true) &&
        CALL(o,set_time_to_current_frame,c,0.f) && CALL(o,set_visible,c,true) &&
        CALL(o,set_paused,c,false) && CALL(o,set_finished,c,false) &&
        CALL(o,current_frame,c,&frame) && frame && o->query &&
        CALL(o->query,frame_duration,c,frame,&duration) && CALL(o,set_delay,c,duration);
}
bool marvel_original_animator_play_request(const MarvelOriginalAnimatorPlayOps *o,const MarvelOriginalAnimatorCall *c,
    MarvelOriginalAnimatorRef name,bool preserve_progress,float speed,MarvelOriginalAnimatorRef hint)
{
    int32_t frame,old_id,new_id,current;
    float delay;
    if (!own(o,c,16910) || !o->query || !CALL(o,current_frame_id,c,&frame) ||
        !CALL(o,delay,c,&delay) || !CALL(o->query,current_animation_id,c,&old_id) ||
        !marvel_original_animator_get_animation_by_name(o,c,name,hint,&new_id)) return false;
    if (new_id>=0 && !CALL(o,set_current_animation_id,c,new_id)) return false;
    if (!CALL(o->query,current_animation_id,c,&current)) return false;
    if (preserve_progress) {
        if (!CALL(o,set_current_frame_id,c,frame) || !CALL(o,set_delay,c,delay)) return false;
    } else if (current==old_id && !marvel_original_animator_replay_request(o,c,false)) return false;
    return CALL(o,set_play_speed,c,speed);
}
static bool object_own(const MarvelOriginalAnimatedObjectPlayOps *o,const MarvelOriginalAnimatedObjectCall *c,unsigned method)
{return o && c && c->object && c->source_visit && CALL(o,owns_body,c,method);}
static bool object_animator(const MarvelOriginalAnimatedObjectPlayOps *o,const MarvelOriginalAnimatedObjectCall *c,MarvelOriginalAnimatorRef *out)
{*out=0;return CALL(o,animator,c,out) && *out;}
static bool object_play(const MarvelOriginalAnimatedObjectPlayOps *o,const MarvelOriginalAnimatedObjectCall *c,
    MarvelOriginalAnimatorRef animator,MarvelOriginalAnimatorRef name,bool preserve,float speed,MarvelOriginalAnimatorRef hint)
{
    MarvelOriginalAnimatorCall a={0};
    return CALL(o,animator_play_visit,c,animator,&a) && a.animator==animator && a.source_visit &&
        marvel_original_animator_play_request(o->play,&a,name,preserve,speed,hint);
}
bool marvel_original_animated_object_play_request(const MarvelOriginalAnimatedObjectPlayOps *o,const MarvelOriginalAnimatedObjectCall *c,
    MarvelOriginalAnimatorRef name,bool preserve,float speed)
{
    bool reenable,enabled;
    MarvelOriginalAnimatorRef animator,hint=0;
    if (!object_own(o,c,17793) || !CALL(o,reenable_animation_messages,c,&reenable)) return false;
    if (reenable) {
        /* Actual #17751 getter delegates to actual Animator; #17752
         * setter independently reads actual Animator again. */
        if (!object_animator(o,c,&animator) || !CALL(o,enable_animation_messages,c,animator,&enabled)) return false;
        if (!enabled && (!object_animator(o,c,&animator) || !CALL(o,set_enable_animation_messages,c,animator,true))) return false;
    }
    return object_animator(o,c,&animator) && CALL(o,name,c,&hint) &&
        object_play(o,c,animator,name,preserve,speed,hint);
}
bool marvel_original_basic_animated_object_play_request(const MarvelOriginalAnimatedObjectPlayOps *o,const MarvelOriginalAnimatedObjectCall *c,
    MarvelOriginalAnimatorRef name,bool preserve,float speed)
{
    MarvelOriginalAnimatorRef animator,hint=0;
    return object_own(o,c,17872) && object_animator(o,c,&animator) &&
        CALL(o,interned_empty_string,c,&hint) && hint &&
        object_play(o,c,animator,name,preserve,speed,hint);
}
#undef CALL
