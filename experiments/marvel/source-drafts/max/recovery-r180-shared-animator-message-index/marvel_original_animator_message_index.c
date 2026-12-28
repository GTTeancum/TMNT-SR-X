#include "marvel_original_animator_message_index.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool own(const MarvelOriginalAnimatorMessageIndexOps *o,const MarvelOriginalAnimatorCall *c,unsigned method)
{return o && c && c->animator && c->source_visit && o->query && CALL(o,owns_body,c,method);}
static bool animations(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef d=0;
    *out=0;
    return CALL(q,animation_data,c,&d) && d && CALL(q,animations,c,d,out) && *out;
}
static bool animation(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,int32_t index,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef d=0,list;int32_t count;
    *out=0;
    if (!CALL(q,animation_data,c,&d)) return false;
    if (!d || index<0) return true;
    if (!animations(q,c,&list) || !CALL(q,animation_count,c,list,&count) || count<0) return false;
    if (index>=count) return true;
    return animations(q,c,&list) && CALL(q,animation_at,c,list,index,out) && *out;
}
static bool frames(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef *out)
{*out=0;return CALL(q,frames,c,a,out) && *out;}
static bool frame_count(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef a,int32_t *out)
{
    MarvelOriginalAnimatorRef f;
    return frames(q,c,a,&f) && CALL(q,frame_count,c,f,out) && *out>=0;
}
static bool match(const MarvelOriginalAnimatorMessageIndexOps *o,const MarvelOriginalAnimatorCall *c,
    MarvelOriginalAnimatorRef msg,bool custom,MarvelOriginalAnimatorRef name,int32_t type,bool *equal)
{
    MarvelOriginalAnimatorRef typed=0,data=0;
    *equal=false;
    if (custom) {
        int32_t actual;
        if (!CALL(o,as_custom_message,c,msg,&typed)) return false;
        if (!typed) return true;
        if (!CALL(o,custom_type,c,typed,&actual)) return false;
        *equal=actual==type;
        return true;
    }
    return CALL(o,as_string_message,c,msg,&typed) &&
        (!typed || (CALL(o,string_data,c,typed,&data) && CALL(o,string_equality,c,data,name,equal)));
}
/* Original source foreach: even an early match leaves through Dispose.
 * Once actual enumerator obtained, one finally cleanup after transport
 * failure too; no additional message read, replay or output publication. */
static bool frame_match(const MarvelOriginalAnimatorMessageIndexOps *o,const MarvelOriginalAnimatorCall *c,
    MarvelOriginalAnimatorRef a,int32_t i,bool custom,MarvelOriginalAnimatorRef name,int32_t type,bool *equal)
{
    MarvelOriginalAnimatorRef list,f=0,messages=0,en=0;
    const MarvelOriginalAnimatorQueryOps *q=o->query;
    *equal=false;
    if (!frames(q,c,a,&list) || !CALL(q,frame_at,c,list,i,&f) || !f ||
        !CALL(o,messages,c,f,&messages) || !messages || !CALL(o,get_enumerator,c,messages,&en) || !en) return false;
    bool ok=true,found=false,more;
    while (true) {
        if (!CALL(o,move_next,c,en,&more)) {ok=false;break;}
        if (!more) break;
        MarvelOriginalAnimatorRef msg=0;
        if (!CALL(o,current_message,c,en,&msg) || !match(o,c,msg,custom,name,type,&found)) {ok=false;break;}
        if (found) break;
    }
    bool retired=CALL(o,dispose_enumerator,c,en);
    if (!ok || !retired) return false;
    *equal=found;
    return true;
}
static bool search(const MarvelOriginalAnimatorMessageIndexOps *o,const MarvelOriginalAnimatorCall *c,unsigned method,int32_t index,
    bool reverse,bool custom,MarvelOriginalAnimatorRef name,int32_t type,int32_t start,int32_t *out)
{
    if (!out) return false;
    *out=-1;
    if (!own(o,c,method)) return false;
    MarvelOriginalAnimatorRef a;
    const MarvelOriginalAnimatorQueryOps *q=o->query;
    if (!animation(q,c,index,&a)) return false;
    if (!a) return true;
    int32_t count;bool equal;
    if (reverse) {
        if (!frame_count(q,c,a,&count)) return false;
        if (start>count-1) {
            if (!frame_count(q,c,a,&count)) return false;
            start=count-1;
        }
        for(int32_t i=start;i>=0;i--){
            if (!frame_match(o,c,a,i,custom,name,type,&equal)) return false;
            if (equal) {*out=i;return true;}
        }
    } else {
        for(int32_t i=start;;i++){
            if (!frame_count(q,c,a,&count)) return false;
            if (i>=count) break;
            /* Original forward start is not clamped. A negative actual
             * list index must fail, not be converted to index zero. */
            if (!frame_match(o,c,a,i,custom,name,type,&equal)) return false;
            if (equal) {*out=i;return true;}
        }
    }
    return true;
}
bool marvel_original_animator_index_of_string_message(const MarvelOriginalAnimatorMessageIndexOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,MarvelOriginalAnimatorRef name,int32_t start,int32_t *out)
{return search(o,c,16942,index,false,false,name,0,start,out);}
bool marvel_original_animator_last_index_of_string_message(const MarvelOriginalAnimatorMessageIndexOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,MarvelOriginalAnimatorRef name,int32_t start,int32_t *out)
{return search(o,c,16943,index,true,false,name,0,start,out);}
bool marvel_original_animator_index_of_custom_message(const MarvelOriginalAnimatorMessageIndexOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,int32_t type,int32_t start,int32_t *out)
{return search(o,c,16945,index,false,true,0,type,start,out);}
bool marvel_original_animator_last_index_of_custom_message(const MarvelOriginalAnimatorMessageIndexOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,int32_t type,int32_t start,int32_t *out)
{return search(o,c,16946,index,true,true,0,type,start,out);}
bool marvel_original_animator_time_until_string_message(const MarvelOriginalAnimatorMessageIndexOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,MarvelOriginalAnimatorRef name,int32_t start,float *out)
{
    if (!out) return false;
    *out=-1.f;
    int32_t found;
    return own(o,c,16944) && marvel_original_animator_index_of_string_message(o,c,index,name,start,&found) &&
        (found<0 || marvel_original_animator_get_animation_duration_prefix(o->query,c,index,found,out));
}
bool marvel_original_animator_time_until_custom_message(const MarvelOriginalAnimatorMessageIndexOps *o,const MarvelOriginalAnimatorCall *c,int32_t index,int32_t type,int32_t start,float *out)
{
    if (!out) return false;
    *out=-1.f;
    int32_t found;
    return own(o,c,16947) && marvel_original_animator_index_of_custom_message(o,c,index,type,start,&found) &&
        (found<0 || marvel_original_animator_get_animation_duration_prefix(o->query,c,index,found,out));
}
#undef CALL
