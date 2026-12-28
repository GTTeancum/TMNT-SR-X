#include "marvel_original_animated_object_reset.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,n,c) ((o)->n && (o)->n((o)->ctx,(c)))
static bool own(const MarvelOriginalAnimatedObjectResetOps *o,const MarvelOriginalAnimatedObjectCall *c,unsigned method)
{
    return o && c && c->object && c->source_visit && o->identity && o->animator &&
        o->animator->setter && o->animator->setter->play && o->animator->setter->play->query && CALL(o,owns_body,c,method);
}
static bool animator(const MarvelOriginalAnimatedObjectResetOps *o,const MarvelOriginalAnimatedObjectCall *c,MarvelOriginalAnimatorRef *out)
{*out=0;return CALL(o->identity,animator,c,out) && *out;}
static bool visit(const MarvelOriginalAnimatedObjectResetOps *o,const MarvelOriginalAnimatedObjectCall *c,MarvelOriginalAnimatorRef a,unsigned method,MarvelOriginalAnimatorCall *out)
{
    *out=(MarvelOriginalAnimatorCall){0};
    return CALL(o->identity,animator_visit,c,a,method,out) && out->animator==a && out->source_visit;
}
static bool reset_animator(const MarvelOriginalAnimatedObjectResetOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    MarvelOriginalAnimatorRef a;MarvelOriginalAnimatorCall call;
    return animator(o,c,&a) && visit(o,c,a,16900,&call) && marvel_original_animator_reset(o->animator,&call);
}
static bool editor(const MarvelOriginalAnimatedObjectResetOps *o,const MarvelOriginalAnimatedObjectCall *c,bool *yes)
{
    MarvelOriginalAnimatorRef manager=0;
    return CALL(o,context_manager,c,&manager) && manager && CALL(o,editor_mode,c,manager,yes);
}
static bool visible(const MarvelOriginalAnimatedObjectResetOps *o,const MarvelOriginalAnimatedObjectCall *c,bool yes)
{
    MarvelOriginalAnimatorRef a;MarvelOriginalAnimatorCall call;
    return animator(o,c,&a) && visit(o,c,a,16889,&call) && CALL(o->animator->setter->play,set_visible,&call,yes);
}
bool marvel_original_animated_object_reset(const MarvelOriginalAnimatedObjectResetOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    if (!own(o,c,17765) || !CALL0(o,base_game_object_reset,c) || !reset_animator(o,c)) return false;
    MarvelOriginalAnimatorRef a;
    MarvelOriginalAnimatorCall call;
    bool yes;
    /* Original object setter #17752 independently reads Animator. */
    if (!CALL(o,enable_animation_messages_on_start,c,&yes) || !animator(o,c,&a) ||
        !visit(o,c,a,16885,&call) || !CALL(o->animator,set_enable_animation_messages,&call,yes) ||
        !CALL(o,set_master_visibility,c,true) || !CALL(o,set_invisible_from_blinking,c,false) ||
        !CALL(o,face_right_on_start,c,&yes) || !CALL(o,set_object_horizontal_flipped,c,!yes)) return false;
    MarvelOriginalAnimatedResetVec3 pos,offset;
    if (!animator(o,c,&a) || !CALL(o,position,c,&pos) || !CALL(o,animation_offset,c,&offset)) return false;
    /* Original Vector3 addition followed by Animator.SetPosition(Vector3)
     * -> #12402 ParisMath.To2D(X,Y-Z). Logical position metadata only. */
    MarvelOriginalAnimatedResetVec3 sum={pos.x+offset.x,pos.y+offset.y,pos.z+offset.z};
    MarvelOriginalAnimatedResetVec2 point={sum.x,sum.y-sum.z};
    return CALL(o,set_animator_position2d,c,a,point) && animator(o,c,&a) && CALL(o,apply_retained_anim_color,c,a);
}
bool marvel_original_basic_animated_object_apply_shader_palette_index(const MarvelOriginalAnimatedObjectResetOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    if (!own(o,c,17860)) return false;
    const MarvelOriginalAnimatorDataLifecycleOps *l=o->animator;
    const MarvelOriginalAnimatorQueryOps *q=l->setter->play->query;
    MarvelOriginalAnimatorRef a,d=0;
    MarvelOriginalAnimatorCall call;
    bool indexed;
    if (!animator(o,c,&a) || !visit(o,c,a,16815,&call) || !CALL(q,animation_data,&call,&d)) return false;
    if (!d) return true;
    if (!animator(o,c,&a) || !visit(o,c,a,16815,&call) || !CALL(q,animation_data,&call,&d) || !d ||
        !CALL(o,has_indexed_shader,c,d,&indexed)) return false;
    if (!indexed) return true;
    int32_t index;
    return animator(o,c,&a) && CALL(o,shader_palette_index,c,&index) && visit(o,c,a,16866,&call) &&
        CALL(l,set_current_shader_palette_index,&call,index);
}
bool marvel_original_basic_animated_object_reset(const MarvelOriginalAnimatedObjectResetOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    if (!own(o,c,17857) || !CALL0(o,base_game_object_reset,c) || !CALL0(o,store_animation_offset_zero,c) ||
        !CALL(o,store_fade_duration,c,0.f) || !CALL(o,store_fade_state,c,0) || !reset_animator(o,c)) return false;
    MarvelOriginalAnimatorRef a,id=0;
    MarvelOriginalAnimatorCall call;
    const MarvelOriginalAnimatorDataLifecycleOps *l=o->animator;
    const MarvelOriginalAnimatorSetterOps *s=l->setter;
    bool show,yes;
    if (!animator(o,c,&a) || !CALL(o,apply_retained_anim_color,c,a) || !CALL(o,start_active,c,&show)) return false;
    if (show && !CALL(o,start_visible,c,&show)) return false;
    if (!editor(o,c,&yes) || (!yes && !visible(o,c,show))) return false;
    if (!CALL(o->identity,animation_id,c,&id) || !id || !CALL(o,animation_id_is_empty,c,id,&yes)) return false;
    int32_t index;
    if (!yes) {
        MarvelOriginalAnimationIDCall ic={0};
        if (!animator(o,c,&a) || !CALL(o->identity,animation_id,c,&id) || !id ||
            !CALL(o->identity,id_visit,c,id,17054,&ic) || ic.id!=id || !ic.source_visit ||
            !marvel_original_animation_id_get_anim_id(o->identity->id,&ic,&index) ||
            !visit(o,c,a,16854,&call) || !marvel_original_animator_set_current_animation_id(s,&call,index)) return false;
    }
    if (!marvel_original_basic_animated_object_apply_shader_palette_index(o,c) ||
        !animator(o,c,&a) || !CALL(o,initial_frame,c,&index) || !visit(o,c,a,16871,&call) ||
        !marvel_original_animator_set_current_frame_id(s,&call,index) ||
        !CALL(o,horizontal_flip,c,&yes) || !CALL(o,set_object_horizontal_flipped,c,yes) ||
        !animator(o,c,&a) || !CALL(o,vertical_flip,c,&yes) || !visit(o,c,a,16883,&call) ||
        !CALL(l,set_vertical_flipped,&call,yes)) return false;
    float degrees;
    if (!animator(o,c,&a) || !CALL(o,rotation_degrees,c,&degrees) || !visit(o,c,a,16894,&call) ||
        !CALL(l,set_rotation,&call,.01745329238474369f*degrees) || !editor(o,c,&yes)) return false;
    if (yes) return true;
    if (!visible(o,c,show) || !CALL(o,use_random_frame,c,&yes)) return false;
    if (!yes) return true;
    /* Original retains first setter receiver, independently reads second
     * Animator frame-count receiver, actual RNG then setter. */
    MarvelOriginalAnimatorRef count_anim;
    MarvelOriginalAnimatorCall count_call;
    int32_t count;
    return animator(o,c,&a) && animator(o,c,&count_anim) && visit(o,c,count_anim,16872,&count_call) &&
        marvel_original_animator_get_current_animation_frame_count(s,&count_call,&count) &&
        CALL(o,random_frame,c,0,count-1,&index) && visit(o,c,a,16871,&call) &&
        marvel_original_animator_set_current_frame_id(s,&call,index);
}
#undef CALL
#undef CALL0
