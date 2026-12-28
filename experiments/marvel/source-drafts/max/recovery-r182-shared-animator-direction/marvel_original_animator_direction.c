#include "marvel_original_animator_direction.h"
#include <limits.h>
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool own(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,unsigned method)
{return o && c && c->animator && c->source_visit && o->play && o->play->query && CALL(o,owns_body,c,method);}
static bool request_direction(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,unsigned method,bool reversed)
{
    if (!own(o,c,method)) return false;
    const MarvelOriginalAnimatorPlayOps *p=o->play;
    const MarvelOriginalAnimatorQueryOps *q=p->query;
    MarvelOriginalAnimatorRef d=0,list=0,a=0,frames=0,frame=0;
    int32_t index,n,old;
    if (!CALL(p,store_play_reversed,c,reversed) || !CALL(q,animation_data,c,&d) || !d ||
        !CALL(q,animations,c,d,&list) || !list || !CALL(q,current_animation_id,c,&index) ||
        !CALL(q,animation_at,c,list,index,&a) || !a || !CALL(q,frames,c,a,&frames) || !frames ||
        !CALL(q,frame_count,c,frames,&n) || n<0 || !CALL(p,current_frame_id,c,&old)) return false;
    /* Original unchecked Int32 (Count - old - 1), including an unusual
     * source old value. Do not add a direction-equality test or clamp
     * here: the actual original CurrentFrameID setter does the clamp. */
    int64_t mirror=(int64_t)n-(int64_t)old-1;
    if (mirror>INT32_MAX) mirror-=INT64_C(4294967296);
    float delay;
    return marvel_original_animator_set_current_frame_id(o,c,(int32_t)mirror) &&
        marvel_original_animator_get_current_frame(o,c,&frame) && frame &&
        CALL(q,frame_duration,c,frame,&delay) && CALL(p,set_delay,c,delay);
}
bool marvel_original_animator_play_reversed_request(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c)
{return request_direction(o,c,16917,true);}
bool marvel_original_animator_play_forward_request(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c)
{return request_direction(o,c,16918,false);}
bool marvel_original_animator_stop_request(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c)
{return own(o,c,16912) && CALL(o->play,set_visible,c,false) && CALL(o->play,set_paused,c,true);}
bool marvel_original_animator_resume_request(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c)
{return own(o,c,16913) && CALL(o->play,set_visible,c,true) && CALL(o->play,set_paused,c,false);}
bool marvel_original_animator_get_is_playing_reversed(const MarvelOriginalAnimatorSetterOps *o,const MarvelOriginalAnimatorCall *c,bool *out)
{
    if (!out) return false;
    *out=false;
    return own(o,c,16897) && CALL(o->play,play_reversed,c,out);
}
#undef CALL
