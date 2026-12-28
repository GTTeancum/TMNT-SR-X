#include "marvel_original_animated_object_init.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,n,c) ((o)->n && (o)->n((o)->ctx,(c)))
static bool own(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c,unsigned method)
{return o && c && c->object && c->source_visit && CALL(o,owns_body,c,method);}
static bool animator(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c,MarvelOriginalAnimatorRef *out)
{*out=0;return CALL(o,animator,c,out) && *out;}
static bool animator_call(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c,MarvelOriginalAnimatorRef a,unsigned method,MarvelOriginalAnimatorCall *out)
{
    *out=(MarvelOriginalAnimatorCall){0};
    return CALL(o,animator_visit,c,a,method,out) && out->animator==a && out->source_visit;
}
static bool init_animator(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    MarvelOriginalAnimatorRef a;
    MarvelOriginalAnimatorCall call;
    return animator(o,c,&a) && animator_call(o,c,a,16898,&call) &&
        marvel_original_animator_init(o->animator_init,&call);
}
static bool add_handlers(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c,unsigned string,unsigned custom)
{
    MarvelOriginalAnimatorRef a;
    return animator(o,c,&a) && CALL(o,add_string_message_handler,c,a,c->object,string) &&
        animator(o,c,&a) && CALL(o,add_custom_message_handler,c,a,c->object,custom);
}
static bool bind_id(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c,bool texture)
{
    MarvelOriginalAnimatorRef id=0,a;
    MarvelOriginalAnimationIDCall call={0};
    /* Original reads respective ID field before actual Animator getter. */
    return (texture?CALL(o,animation_texture_id,c,&id):CALL(o,animation_id,c,&id)) && id &&
        animator(o,c,&a) && CALL(o,id_visit,c,id,16780,&call) && call.id==id && call.source_visit &&
        marvel_original_animation_id_set_source(o->id,&call,a);
}
bool marvel_original_animated_object_init(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    return own(o,c,17760) && CALL0(o,base_game_object_init,c) &&
        init_animator(o,c) && add_handlers(o,c,17761,17762);
}
bool marvel_original_basic_animated_object_init(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    if (!own(o,c,17853) || !CALL0(o,base_game_object_init,c)) return false;
    MarvelOriginalAnimatorRef a,path=0;
    MarvelOriginalAnimatorCall call;
    return animator(o,c,&a) && CALL(o,animation_set,c,&path) &&
        animator_call(o,c,a,16842,&call) && marvel_original_animator_set_animation_set_path(o->animator_path,&call,path) &&
        init_animator(o,c) && add_handlers(o,c,17854,17855) &&
        bind_id(o,c,false) && bind_id(o,c,true);
}
static bool uninit(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c,unsigned method)
{
    MarvelOriginalAnimatorRef a;
    MarvelOriginalAnimatorCall call;
    return own(o,c,method) && animator(o,c,&a) && animator_call(o,c,a,16899,&call) &&
        marvel_original_animator_uninit(o->animator_init,&call) && CALL0(o,base_game_object_uninit,c);
}
bool marvel_original_animated_object_uninit(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c)
{return uninit(o,c,17764);}
bool marvel_original_basic_animated_object_uninit(const MarvelOriginalAnimatedObjectInitOps *o,const MarvelOriginalAnimatedObjectCall *c)
{return uninit(o,c,17861);}
#undef CALL
#undef CALL0
