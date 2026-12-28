#include "marvel_original_animator_query.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool own(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,unsigned method)
{return o && c && c->animator && c->source_visit && CALL(o,owns_body,c,method);}
static bool data(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *r)
{*r=0;return CALL(o,animation_data,c,r);}
static bool animations(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *r)
{
    MarvelOriginalAnimatorRef d;
    *r=0;
    return data(o,c,&d) && d && CALL(o,animations,c,d,r) && *r;
}
bool marvel_original_animator_get_animation_count(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,int32_t *out)
{
    if (!out) return false;
    *out=0;
    MarvelOriginalAnimatorRef d,r;
    if (!own(o,c,16858) || !data(o,c,&d)) return false;
    return !d || (animations(o,c,&r) && CALL(o,animation_count,c,r,out) && *out>=0);
}
bool marvel_original_animator_get_current_animation(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{
    if (!out) return false;
    *out=0;
    MarvelOriginalAnimatorRef d,r;int32_t index;
    if (!own(o,c,16855) || !data(o,c,&d)) return false;
    return !d || (animations(o,c,&r) && CALL(o,current_animation_id,c,&index) && CALL(o,animation_at,c,r,index,out));
}
bool marvel_original_animator_get_current_animation_name(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{
    if (!out) return false;
    *out=0;
    MarvelOriginalAnimatorRef d,r;
    if (!own(o,c,16856) || !data(o,c,&d)) return false;
    if (!d) return CALL(o,interned_empty_string,c,out) && *out;
    return marvel_original_animator_get_current_animation(o,c,&r) && r && CALL(o,animation_name,c,r,out);
}
bool marvel_original_animator_get_finished(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,bool *out)
{
    if (!out) return false;
    *out=false;
    return own(o,c,16846) && CALL(o,finished_field,c,out);
}
bool marvel_original_animator_try_get_animation_by_name(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef name,int32_t *out,bool *found)
{
    if (!out || !found) return false;
    *out=-1;*found=false;
    MarvelOriginalAnimatorRef d,r=0;int32_t index;bool yes;
    if (!own(o,c,16932) || !data(o,c,&d)) return false;
    if (!d) return true;
    if (!data(o,c,&d) || !d || !CALL(o,animation_indexes_by_name,c,d,&r) || !r ||
        !CALL(o,try_get_index,c,r,name,&index,&yes)) return false;
    if (yes) {*out=index;*found=true;}
    return true;
}
static bool frames(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef list,a=0;
    *out=0;
    return animations(o,c,&list) && CALL(o,animation_at,c,list,index,&a) && a &&
        CALL(o,frames,c,a,out) && *out;
}
static bool frame_count(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,int32_t *out)
{
    MarvelOriginalAnimatorRef f;
    return frames(o,c,index,&f) && CALL(o,frame_count,c,f,out) && *out>=0;
}
static bool frame_duration(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,int32_t i,float *out)
{
    MarvelOriginalAnimatorRef f,r=0;
    return frames(o,c,index,&f) && CALL(o,frame_at,c,f,i,&r) && r &&
        CALL(o,frame_duration,c,r,out);
}
static bool valid_index(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,bool *ok)
{
    MarvelOriginalAnimatorRef d;int32_t count;
    *ok=false;
    if (!data(o,c,&d)) return false;
    if (!d || index<0) return true;
    if (!marvel_original_animator_get_animation_count(o,c,&count)) return false;
    *ok=index<count;
    return true;
}
bool marvel_original_animator_get_animation_duration(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,float *out)
{
    if (!out) return false;
    *out=0.f;
    bool ok;
    if (!own(o,c,16958) || !valid_index(o,c,index,&ok)) return false;
    if (!ok) return true;
    /* Original full overload re-reads actual Frames.Count at every loop
     * condition and actual Frames[index] per iteration. */
    float sum=0.f,d;int32_t count;
    for(int32_t i=0;;i++){
        if (!frame_count(o,c,index,&count)) return false;
        if (i>=count) break;
        if (!frame_duration(o,c,index,i,&d)) return false;
        sum+=d;
    }
    *out=sum;
    return true;
}
bool marvel_original_animator_get_animation_duration_prefix(const MarvelOriginalAnimatorQueryOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,int32_t prefix,float *out)
{
    if (!out) return false;
    *out=0.f;
    bool ok;
    if (!own(o,c,16959) || !valid_index(o,c,index,&ok)) return false;
    if (!ok) return true;
    int32_t count;
    if (!frame_count(o,c,index,&count)) return false;
    /* Original prefix < Count uses prefix; otherwise repeats a fresh
     * source Count getter once (even equality). Negative prefix is legal
     * and yields zero with no frame getter. */
    if (prefix<count) count=prefix;
    else if (!frame_count(o,c,index,&count)) return false;
    float sum=0.f,d;
    for(int32_t i=0;i<count;i++){
        if (!frame_duration(o,c,index,i,&d)) return false;
        sum+=d;
    }
    *out=sum;
    return true;
}
#undef CALL
