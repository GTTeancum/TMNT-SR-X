#include "marvel_original_animator_data_lifecycle.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,n,c) ((o)->n && (o)->n((o)->ctx,(c)))
static bool own(const MarvelOriginalAnimatorDataLifecycleOps *o,const MarvelOriginalAnimatorCall *c,unsigned method)
{return o && c && c->animator && c->source_visit && o->setter && o->setter->play && o->setter->play->query && CALL(o,owns_body,c,method);}
static bool count(const MarvelOriginalAnimatorQueryOps *q,const MarvelOriginalAnimatorCall *c,int32_t *out)
{
    MarvelOriginalAnimatorRef d=0,list=0;
    return CALL(q,animation_data,c,&d) && d && CALL(q,animations,c,d,&list) && list &&
        CALL(q,animation_count,c,list,out) && *out>=0;
}
static bool min_properties(const MarvelOriginalAnimatorDataLifecycleOps *o,const MarvelOriginalAnimatorCall *c)
{
    int32_t n;
    return CALL(o,animation_texture_id_min,c,&n) && CALL(o,set_current_animation_texture_id,c,n) &&
        CALL(o,shader_palette_index_min,c,&n) && CALL(o,set_current_shader_palette_index,c,n);
}
bool marvel_original_animator_set_animation_data(const MarvelOriginalAnimatorDataLifecycleOps *o,const MarvelOriginalAnimatorCall *c,
    MarvelOriginalAnimatorRef new_data,bool reset)
{
    if (!own(o,c,16901)) return false;
    const MarvelOriginalAnimatorSetterOps *s=o->setter;
    const MarvelOriginalAnimatorPlayOps *p=s->play;
    const MarvelOriginalAnimatorQueryOps *q=p->query;
    MarvelOriginalAnimatorRef d=0,delegate=0;
    int32_t target=0,n,index;
    if (!CALL(o,store_animation_data,c,new_data) || !CALL(p,store_current_frame,c,0) ||
        !CALL(p,set_time_to_current_frame,c,0.f) || !CALL(q,animation_data,c,&d)) return false;
    if (d) {
        if (!count(q,c,&n)) return false;
        if (n>0) {
            /* Source field read precedes second actual count lookup.
             * #12377 signed Clamp max<min collapses to min. */
            if (!CALL(q,current_animation_id,c,&index) || !count(q,c,&n)) return false;
            const int32_t max=n>0?n-1:0;
            target=index<0?0:index>max?max:index;
        }
    }
    if (!reset) {
        if (!CALL(q,current_animation_id,c,&index)) return false;
        reset=index>target;
    }
    if (reset && (!CALL(s,store_current_animation_id,c,-1) ||
        !marvel_original_animator_set_current_animation_id(s,c,target) || !min_properties(o,c))) return false;
    /* Original final Delay=0 even if setter chose actual frame duration. */
    return CALL(p,set_delay,c,0.f) && CALL(p,set_finished,c,false) &&
        CALL(o,animation_data_changed,c,&delegate) &&
        (!delegate || CALL(o,invoke_animation_data_changed,c,delegate,c->animator,0));
}
bool marvel_original_animator_reset(const MarvelOriginalAnimatorDataLifecycleOps *o,const MarvelOriginalAnimatorCall *c)
{
    if (!own(o,c,16900)) return false;
    const MarvelOriginalAnimatorSetterOps *s=o->setter;
    const MarvelOriginalAnimatorPlayOps *p=s->play;
    const MarvelOriginalAnimatorQueryOps *q=p->query;
    bool enabled;int32_t index;
    if (!CALL(o,enable_animation_messages,c,&enabled) || !CALL(o,set_enable_animation_messages,c,false) ||
        !CALL(q,current_animation_id,c,&index) || !CALL(s,store_current_animation_id,c,-1) ||
        !marvel_original_animator_set_current_animation_id(s,c,index<0?0:index) ||
        !CALL(o,set_enable_animation_messages,c,enabled)) return false;
    return CALL0(o,set_anim_color_white,c) && min_properties(o,c) &&
        CALL(o,set_blink_type,c,0) && CALL(o,set_blink_texture,c,0) && CALL0(o,set_blink_color_white,c) &&
        CALL(o,set_blink_time,c,.1f) && CALL(o,set_scale,c,1.f) &&
        CALL(o,set_horizontal_flipped,c,false) && CALL(o,set_vertical_flipped,c,false) &&
        CALL(o,set_rotation,c,0.f) && CALL(p,set_play_speed,c,1.f) &&
        CALL(s,store_looped_once,c,false) && CALL(s,store_looping_sound,c,0);
}
bool marvel_original_animator_clear_anim_message_handler(const MarvelOriginalAnimatorDataLifecycleOps *o,const MarvelOriginalAnimatorCall *c)
{
    return own(o,c,16903) && CALL(o,store_string_message_handler,c,0) && CALL(o,store_custom_message_handler,c,0);
}
bool marvel_original_animator_has_animation_by_name(const MarvelOriginalAnimatorDataLifecycleOps *o,const MarvelOriginalAnimatorCall *c,
    MarvelOriginalAnimatorRef name,bool *out)
{
    if (!out) return false;
    *out=false;
    int32_t index;
    return own(o,c,16930) && marvel_original_animator_try_get_animation_by_name(o->setter->play->query,c,name,&index,out);
}
#undef CALL
#undef CALL0
