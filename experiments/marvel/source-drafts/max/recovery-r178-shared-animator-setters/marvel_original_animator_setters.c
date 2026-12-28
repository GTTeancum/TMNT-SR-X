#include "marvel_original_animator_setters.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool own(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,unsigned method)
{return o && c && c->animator && c->source_visit && o->play && o->play->query && CALL(o,owns_body,c,method);}
static bool data(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{*out=0;return CALL(q,animation_data,c,out);}
static bool anims(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef d;
    *out=0;
    return data(q,c,&d) && d && CALL(q,animations,c,d,out) && *out;
}
static bool count(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,int32_t *out)
{
    MarvelOriginalAnimatorRef list;
    return anims(q,c,&list) && CALL(q,animation_count,c,list,out) && *out>=0;
}
static bool current_anim(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef list;int32_t index;
    *out=0;
    return anims(q,c,&list) && CALL(q,current_animation_id,c,&index) && CALL(q,animation_at,c,list,index,out) && *out;
}
static bool current_frames(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef a=0;
    *out=0;
    return marvel_original_animator_get_current_animation(q,c,&a) && a && CALL(q,frames,c,a,out) && *out;
}
bool marvel_original_animator_get_current_animation_frame_count(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,int32_t *out)
{
    if (!out) return false;
    *out=0;
    MarvelOriginalAnimatorRef d,f;
    if (!own(o,c,16872) || !data(o->play->query,c,&d)) return false;
    const MarvelOriginalAnimatorQueryOps *q=o->play->query;
    return !d || (current_frames(q,c,&f) && CALL(q,frame_count,c,f,out) && *out>=0);
}
bool marvel_original_animator_get_current_frame(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{
    if (!out) return false;
    *out=0;
    if (!own(o,c,16873)) return false;
    const MarvelOriginalAnimatorPlayOps *p=o->play;
    const MarvelOriginalAnimatorQueryOps *q=p->query;
    MarvelOriginalAnimatorRef a=0,f;int32_t frame,n;
    if (!marvel_original_animator_get_current_animation(q,c,&a)) return false;
    if (!a) return true;
    if (!CALL(p,current_frame_id,c,&frame)) return false;
    if (frame<0) return true;
    if (!CALL(p,current_frame_id,c,&frame) || !current_frames(q,c,&f) ||
        !CALL(q,frame_count,c,f,&n) || n<0) return false;
    if (frame>=n) return true;
    return current_frames(q,c,&f) && CALL(p,current_frame_id,c,&frame) && CALL(q,frame_at,c,f,frame,out);
}
bool marvel_original_animator_set_current_frame_id(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,int32_t value)
{
    if (!own(o,c,16871)) return false;
    const MarvelOriginalAnimatorPlayOps *p=o->play;
    const MarvelOriginalAnimatorQueryOps *q=p->query;
    int32_t n;
    if (!marvel_original_animator_get_current_animation_frame_count(o,c,&n)) return false;
    /* #12377 signed Clamp collapses max<min to min (0), not swap. */
    int32_t max=n>0?n-1:0;
    const int32_t frame=value<0?0:value>max?max:value;
    if (!CALL(p,store_current_frame,c,frame) || !CALL(p,set_time_to_current_frame,c,0.f)) return false;
    int32_t bound;
    float time,duration;
    MarvelOriginalAnimatorRef a,f=0,r=0;
    for(int32_t i=0;;i++){
        if (!CALL(p,current_frame_id,c,&bound)) return false;
        if (i>=bound) break;
        if (!CALL(o,time_to_current_frame,c,&time) || !current_anim(q,c,&a) ||
            !CALL(q,frames,c,a,&f) || !f || !CALL(q,frame_at,c,f,i,&r) || !r ||
            !CALL(q,frame_duration,c,r,&duration) || !CALL(p,set_time_to_current_frame,c,time+duration)) return false;
    }
    return true;
}
static bool warning(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,int32_t value,bool upper)
{
    const MarvelOriginalAnimatorPlayOps *p=o->play;
    MarvelOriginalAnimatorRef manager=0,path=0,folder=0;bool editor;
    if (!CALL(p,context_manager,c,&manager) || !manager || !CALL(p,editor_mode,c,manager,&editor)) return false;
    if (editor) return true;
    if (!CALL(o,animation_set_path,c,&path) || !CALL(o,folder_safe,c,path,&folder)) return false;
    if (!upper) return CALL(o,log_invalid_negative_id,c,value,folder);
    int32_t n;
    return count(p->query,c,&n) && CALL(o,log_invalid_upper_id,c,value,folder,n);
}
static bool log_output(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef d=0;
    *out=0;
    return CALL(o,debug_settings,c,&d) && d && CALL(o,log_output,c,d,out) && *out;
}
static bool game_log(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef r;
    *out=0;
    return log_output(o,c,&r) && CALL(o,game_object_log,c,r,out) && *out;
}
static bool debug(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,bool *yes)
{
    MarvelOriginalAnimatorRef r;
    if (!log_output(o,c,&r) || !CALL(o,debug_enabled,c,r,yes)) return false;
    if (!*yes) return true;
    if (!game_log(o,c,&r) || !CALL(o,debug_enabled,c,r,yes)) return false;
    return !*yes || (game_log(o,c,&r) && CALL(o,animation_debug_enabled,c,r,yes));
}
bool marvel_original_animator_set_current_animation_id(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,int32_t value)
{
    if (!own(o,c,16854)) return false;
    const MarvelOriginalAnimatorPlayOps *p=o->play;
    const MarvelOriginalAnimatorQueryOps *q=p->query;
    if (value<0) return CALL(o,store_current_animation_id,c,0) && warning(o,c,value,false);
    MarvelOriginalAnimatorRef d,old_name=0,a,frame=0;
    if (!data(q,c,&d)) return false;
    if (!d) return true;
    bool yes;int32_t index,n;
    if (!CALL(p,set_paused,c,false) || !CALL(p,set_visible,c,true) || !debug(o,c,&yes)) return false;
    if (yes) {
        if (!CALL(q,current_animation_id,c,&index)) return false;
        yes=index>=0;
    }
    if (yes) {
        if (!marvel_original_animator_get_current_animation_name(q,c,&old_name)) return false;
    } else if (!CALL(q,interned_empty_string,c,&old_name) || !old_name) return false;
    if (!CALL(q,current_animation_id,c,&index)) return false;
    if (index==value) return true;
    if (!count(q,c,&n)) return false;
    if (n<=value) {
        if (!CALL(o,store_current_animation_id,c,0) || !warning(o,c,value,true)) return false;
    } else if (!CALL(o,store_current_animation_id,c,value)) return false;
    if (!CALL(p,store_play_reversed,c,false) || !CALL(p,store_current_frame,c,0) ||
        !CALL(o,store_looped_once,c,false) || !CALL(o,store_looping_sound,c,0) ||
        !CALL(p,set_time_to_current_frame,c,0.f) || !CALL(p,set_finished,c,false)) return false;
    if (!current_anim(q,c,&a) || !CALL(o,cycle_on_last_frame,c,a,&yes) || !CALL(o,set_cycle_on_last_frame,c,yes) ||
        !current_anim(q,c,&a) || !CALL(o,freeze_on_allowed_frames,c,a,&yes) || !CALL(o,set_freeze_on_allowed_frames,c,yes) ||
        !current_anim(q,c,&a) || !CALL(o,loop_frame,c,a,&n) || !CALL(o,set_loop_frame,c,n)) return false;
    float delay;
    if (!marvel_original_animator_get_current_frame(o,c,&frame) || !frame ||
        !CALL(q,frame_duration,c,frame,&delay) || !CALL(p,set_delay,c,delay) ||
        !CALL(p,set_has_just_changed_frame,c,true) || !debug(o,c,&yes)) return false;
    if (!yes) return true;
    MarvelOriginalAnimatorRef list,requested=0,current=0;
    /* Original diagnostic indexes requested value, not fallback index. */
    return anims(q,c,&list) && CALL(q,animation_at,c,list,value,&a) && a &&
        CALL(q,animation_name,c,a,&requested) && marvel_original_animator_get_current_animation_name(q,c,&current) &&
        CALL(o,log_animation_change,c,old_name,requested,value,current);
}
#undef CALL
