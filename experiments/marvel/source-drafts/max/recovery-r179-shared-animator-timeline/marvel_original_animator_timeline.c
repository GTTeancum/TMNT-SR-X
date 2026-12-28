#include "marvel_original_animator_timeline.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool own(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,unsigned method)
{return o && c && c->animator && c->source_visit && o->play && o->play->query && CALL(o,owns_body,c,method);}
static bool animations(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef d=0;
    *out=0;
    return CALL(q,animation_data,c,&d) && d && CALL(q,animations,c,d,out) && *out;
}
static bool frames(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef *out)
{*out=0;return a && CALL(q,frames,c,a,out) && *out;}
static bool frame_count(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef a,int32_t *out)
{
    MarvelOriginalAnimatorRef f;
    return frames(q,c,a,&f) && CALL(q,frame_count,c,f,out) && *out>=0;
}
static bool frame_duration(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef a,int32_t i,float *out)
{
    MarvelOriginalAnimatorRef f,r=0;
    return frames(q,c,a,&f) && CALL(q,frame_at,c,f,i,&r) && r && CALL(q,frame_duration,c,r,out);
}
static bool current_duration(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,float *out)
{
    int32_t id;
    return CALL(q,current_animation_id,c,&id) && marvel_original_animator_get_animation_duration(q,c,id,out);
}
bool marvel_original_animator_get_current_animation_duration(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,float *out)
{
    if (!out) return false;
    *out=0.f;
    return own(o,c,16869) && current_duration(o->play->query,c,out);
}
bool marvel_original_animator_get_current_anim_time_ratio(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,float *out)
{
    if (!out) return false;
    *out=0.f;
    if (!own(o,c,16908)) return false;
    const MarvelOriginalAnimatorPlayOps *p=o->play;
    const MarvelOriginalAnimatorQueryOps *q=p->query;
    float total,elapsed,delay,d;
    MarvelOriginalAnimatorRef frame=0,list,a=0;
    int32_t bound,index;
    if (!current_duration(q,c,&total) || !marvel_original_animator_get_current_frame(o,c,&frame) || !frame ||
        !CALL(q,frame_duration,c,frame,&elapsed) || !CALL(p,delay,c,&delay)) return false;
    elapsed-=delay;
    /* Original first duration-minus-delay, then all earlier durations,
     * fresh frame bound and data/list/current animation each iteration. */
    for(int32_t i=0;;i++){
        if (!CALL(p,current_frame_id,c,&bound)) return false;
        if (i>=bound) break;
        if (!animations(q,c,&list) || !CALL(q,current_animation_id,c,&index) ||
            !CALL(q,animation_at,c,list,index,&a) || !a || !frame_duration(q,c,a,i,&d)) return false;
        elapsed+=d;
    }
    *out=elapsed/total; /* original IEEE Single division, no clamp/zero fallback */
    return true;
}
bool marvel_original_animator_get_frame_id_at_time(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,float time,int32_t animation_id,int32_t *out)
{
    if (!out) return false;
    *out=-1;
    if (!own(o,c,16909)) return false;
    const MarvelOriginalAnimatorQueryOps *q=o->play->query;
    MarvelOriginalAnimatorRef a=0,list;
    if (animation_id>=0) {
        if (!animations(q,c,&list) || !CALL(q,animation_at,c,list,animation_id,&a)) return false;
    } else if (!marvel_original_animator_get_current_animation(q,c,&a)) return false;
    if (!a) return false;
    int32_t count;float d;
    for(int32_t i=0;;i++){
        if (!frame_count(q,c,a,&count)) return false;
        if (i>=count) break;
        if (!frame_duration(q,c,a,i,&d)) return false;
        time-=d;
        if (time<0.f) {*out=i;return true;} /* equality, unordered continue */
    }
    if (!frame_count(q,c,a,&count)) return false;
    *out=count-1;
    return true;
}
bool marvel_original_animator_get_exact_time(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,
    float *time,int32_t *frame,float *delay)
{
    if (!time || !frame || !delay || !own(o,c,16960)) return false;
    /* Original writes each byref result in this source occurrence order. */
    return CALL(o,time_to_current_frame,c,time) && CALL(o->play,current_frame_id,c,frame) && CALL(o->play,delay,c,delay);
}
bool marvel_original_animator_set_exact_time(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,
    float time,int32_t frame,float delay)
{
    if (!own(o,c,16961)) return false;
    const MarvelOriginalAnimatorPlayOps *p=o->play;
    const MarvelOriginalAnimatorQueryOps *q=p->query;
    MarvelOriginalAnimatorRef a=0;int32_t count;
    /* Source does not retain supplied time through CurrentFrameID
     * setter; original setter independently resets/recalculates it. */
    return CALL(p,set_time_to_current_frame,c,time) && marvel_original_animator_set_current_frame_id(o,c,frame) &&
        CALL(p,set_delay,c,delay) && marvel_original_animator_get_current_animation(q,c,&a) &&
        frame_count(q,c,a,&count) && (frame<count || CALL(p,set_finished,c,true));
}
bool marvel_original_animator_set_current_animation_name(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef name)
{
    if (!own(o,c,16857)) return false;
    MarvelOriginalAnimatorRef hint=0;int32_t index;
    /* Even a genuine miss (-1) reaches the original setter. */
    return CALL(o->play->query,interned_empty_string,c,&hint) && hint &&
        marvel_original_animator_get_animation_by_name(o->play,c,name,hint,&index) &&
        marvel_original_animator_set_current_animation_id(o,c,index);
}
#undef CALL
