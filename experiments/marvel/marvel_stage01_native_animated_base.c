#include "marvel_stage01_native_animated_base.h"
#include <math.h>
#include <string.h>

static bool finite3(Vec3 v)
{ return isfinite(v.x)&&isfinite(v.y)&&isfinite(v.z); }
bool marvel_stage01_native_animated_is_live(const MarvelStage01NativeAnimatedBase *a)
{
    return a && a->bound && !a->failed && a->object && a->animator && a->input && a->ops &&
        a->input->source_descriptor && a->input->source_generation && a->input->source_lease &&
        a->input->allocation_generation && a->input->anim_data &&
        a->ops->owns_subject && a->ops->owns_subject(a->ops->ctx,a);
}
static bool fail(MarvelStage01NativeAnimatedBase *a,const char *why)
{
    if (a && !a->failed) {
        a->failed=true;
        if (a->ops && a->ops->fault) a->ops->fault(a->ops->ctx,a,why);
    }
    return false;
}
static bool visit(MarvelStage01NativeAnimatedBase *a,MarvelStage01AnimatedVisit v,float dt)
{
    return marvel_stage01_native_animated_is_live(a) && a->ops->visit &&
        a->ops->visit(a->ops->ctx,a,v,dt) && marvel_stage01_native_animated_is_live(a);
}
static bool invalidate(MarvelStage01NativeAnimatedBase *a)
{
    bool active;
    return a->ops->active_collision_manager &&
        a->ops->active_collision_manager(a->ops->ctx,&active) &&
        (!active || (a->ops->invalidate_game_object && a->ops->invalidate_game_object(a->ops->ctx,a->object)));
}
static bool gate(void *ctx,const Animator *native,bool *enabled)
{
    MarvelStage01NativeAnimatedBase *a=ctx;
    if (!marvel_stage01_native_animated_is_live(a) || native!=a->animator || !enabled) return false;
    if (!a->animation_messages_enabled) {*enabled=false;return true;}
    return a->ops->animation_gate && a->ops->animation_gate(a->ops->ctx,a,enabled);
}
static bool can_deliver(void *ctx,const Animator *native,const AnimSet *origin,uint32_t kind,
    int32_t custom,const char *exact)
{
    MarvelStage01NativeAnimatedBase *a=ctx;
    return marvel_stage01_native_animated_is_live(a) && native==a->animator &&
        origin && origin->anims==a->input->anim_data->anims &&
        origin->frames==a->input->anim_data->frames &&
        origin->marvelClipMeta==a->input->anim_data->marvelClipMeta &&
        origin->marvelMsgMeta==a->input->anim_data->marvelMsgMeta &&
        exact && a->ops->animation_can_deliver &&
        a->ops->animation_can_deliver(a->ops->ctx,a,native,origin,kind,custom,exact);
}
#ifdef TMNX_MARVEL_STATIC_SOUND_ID
static bool qualify_sound(void *ctx,const Animator *native,const AnimSet *origin,const char *exact)
{
    MarvelStage01NativeAnimatedBase *a=ctx;
    return marvel_stage01_native_animated_is_live(a)&&native==a->animator&&origin&&exact&&*exact&&
        origin->anims==a->input->anim_data->anims&&origin->frames==a->input->anim_data->frames&&
        origin->marvelClipMeta==a->input->anim_data->marvelClipMeta&&origin->marvelMsgMeta==a->input->anim_data->marvelMsgMeta&&
        a->ops->animation_qualify_sound&&a->ops->animation_qualify_sound(a->ops->ctx,a,native,origin,exact);
}
#endif
static bool deliver(void *ctx,const Animator *native,const AnimSet *origin,uint32_t kind,
    int32_t custom,const char *exact)
{
    MarvelStage01NativeAnimatedBase *a=ctx;
    if (!can_deliver(ctx,native,origin,kind,custom,exact) ||
        !a->ops->animation_deliver || !a->ops->animation_deliver(a->ops->ctx,a,native,origin,kind,custom,exact))
        return fail(a,"original typed animation message");
    return marvel_stage01_native_animated_is_live(a);
}
static void event(void *ctx,const Animator *native,const char *message)
{
    MarvelStage01NativeAnimatedBase *a=ctx;bool enabled;
    if (!gate(ctx,native,&enabled)) { fail(a,"original source animation event ownership");return; }
    if (enabled) (void)deliver(ctx,native,native->set,TANM_MSG_EVENT,0,message);
}
bool marvel_stage01_native_animated_bind(MarvelStage01NativeAnimatedBase *a,SceneObject *object,Animator *animator,
    const MarvelStage01NativeAnimatedInput *i,const MarvelStage01NativeAnimatedOps *o)
{
    if (!a || a->bound || !object || !animator || !i || !o || !o->owns_subject ||
        !o->visit || !o->animation_gate || !o->animation_can_deliver || !o->animation_deliver || !o->fault ||
        !i->animator_key.data || !i->animator_key.size || !object->vt || object->initialized) return false;
    *a=(MarvelStage01NativeAnimatedBase){.object=object,.animator=animator,.input=i,.ops=o,
        .bound=true,.animation_messages_enabled=true,.master_visibility=true,.orientation=i->orientation};
    memcpy(a->current_rgba,i->rgba,4);
    if (!marvel_stage01_native_animated_is_live(a) || !i->anim_data->hdr ||
        !i->anim_data->anims || !i->anim_data->frames || !i->anim_data->hdr->animCount ||
        !finite3(object->pos)) return fail(a,"original animated typed bind");
    /* Actual typed source owner already assigned native initial object
     * pose/StartActive before virtual Init, pooled naming is caller's. */
    a->animator_position=object->pos;
    return true;
}
bool marvel_stage01_native_animated_set_position(MarvelStage01NativeAnimatedBase *a,Vec3 v)
{
    if (!marvel_stage01_native_animated_is_live(a) || !finite3(v) || !finite3(a->animation_offset)) return false;
    Vec3 old=a->object->pos;
    if (old.x!=v.x || old.y!=v.y || old.z!=v.z) {
        a->object->pos=v;a->dirty=true; /* source GameObject2d.set_Dirty plain field */
    }
    if (!a->object->initialized) a->object->initialPos=v;
    a->animator_position=(Vec3){v.x+a->animation_offset.x,v.y+a->animation_offset.y,v.z+a->animation_offset.z};
    return finite3(a->animator_position);
}
bool marvel_stage01_native_animated_set_flipped(MarvelStage01NativeAnimatedBase *a,bool flipped)
{
    if (!marvel_stage01_native_animated_is_live(a)) return false;
    /* Native animator drawing receives object flip; source stores Animator
     * flip first, then base GameObject2d flag (one native carrier field). */
    a->object->flipped=flipped;return true;
}
bool marvel_stage01_native_animated_set_active(MarvelStage01NativeAnimatedBase *a,bool value)
{
    if (!marvel_stage01_native_animated_is_live(a) || !invalidate(a)) return false;
    a->object->active=value;return true;
}
bool marvel_stage01_native_animated_init(MarvelStage01NativeAnimatedBase *a)
{
    if (!marvel_stage01_native_animated_is_live(a) || a->initialized || a->object->initialized) return false;
    /* ParisObject.Init: HasFocus/Initialized, AddMessageLinks only nonpool. */
    a->has_focus=true;a->object->initialized=true;
    if (!a->object->pooled && !visit(a,MARVEL_ANIM_ADD_MESSAGE_LINKS,0)) return fail(a,"original ParisObject.Init");
    /* Original nonvirtual ParisObject.InitDefaultPropertyValues(false)
     * is an actual empty source method. No pretend producer is required. */
    a->object->disposed=false; /* actual GameObject2d.set_Disposed(false) */
    /* Original Animator2d.Init uses already loaded real AnimationData and
     * resets visibility/blink/reversed/audio, subscribes both source message
     * event kinds. Native backing and source message receiver were proved. */
    animatorInit(a->animator,a->input->anim_data);
    a->object->animAudible=true;
    a->animator->audible=&a->object->animAudible;
    a->animator->visible=true;a->animator->reversed=false;a->animator->audioOff=false;
    if (!visit(a,MARVEL_ANIM_ANIMATOR_DATA_INIT,0)) return fail(a,"original Animator2dData.Init");
    a->typed_messages=(AnimMarvelMessageOps){.ctx=a,.gate=gate,.canDeliver=can_deliver,.deliver=deliver
#ifdef TMNX_MARVEL_STATIC_SOUND_ID
        ,.qualifySoundId=a->ops->animation_qualify_sound?qualify_sound:NULL
#endif
    };
    if (a->animator->set->marvelClipMeta) {
        if (!animatorBindMarvelMessages(a->animator,&a->typed_messages))
            return fail(a,"original v4 typed animator owner");
    } else {
        /* Source-proven v3 sets may have only native string/audio messages.
         * Actual primary source v4 must not be silently downcast here. */
        a->animator->onEvent=event;a->animator->eventCtx=a;
    }
    a->initialized=true;
    return marvel_stage01_native_animated_is_live(a);
}
bool marvel_stage01_native_animated_reset(MarvelStage01NativeAnimatedBase *a)
{
    if (!marvel_stage01_native_animated_is_live(a) || !a->initialized) return false;
    a->has_focus=true;
    if (a->object->pooled && !visit(a,MARVEL_ANIM_ADD_MESSAGE_LINKS,0)) return fail(a,"original ParisObject.Reset");
    a->activation_by_visibility=false;
    bool editor,group=false;
    const MarvelStage01NativeAnimatedOps *o=a->ops;
    if (!o->read_editor || !o->read_visibility_group || !o->set_active || !o->set_flipped ||
        !o->set_force_sync || !o->set_position || !o->read_editor(o->ctx,&editor)) return fail(a,"original editor state");
    if (editor) {
        if (!o->set_active(o->ctx,a,true)) return fail(a,"original editor Active");
    } else {
        if (!o->read_visibility_group(o->ctx,a,&group) || !o->set_active(o->ctx,a,!group&&a->object->startActive))
            return fail(a,"original visibility-group Active");
        a->activation_by_visibility=group;
    }
    if (!o->set_flipped(o->ctx,a,false) || !o->set_force_sync(o->ctx,a,false) ||
        !visit(a,MARVEL_ANIM_SET_LINK_NULL,0) || !visit(a,MARVEL_ANIM_SET_LINK_TYPE_NONE,0) ||
        !visit(a,MARVEL_ANIM_CLEAR_RENDER_PRIORITY,0) || !visit(a,MARVEL_ANIM_CLEAR_HITS,0) ||
        !visit(a,MARVEL_ANIM_RESET_HANDOFF,0) ||
        !o->set_position(o->ctx,a,a->object->initialPos) || !invalidate(a))
        return fail(a,"original GameObject2d.Reset");
    animatorReset(a->animator); /* no message replay on reset */
    a->source_blink_type=0;a->source_is_blinking=false; /* source Animator2d.Reset -> set_BlinkType(0) */
    a->animation_messages_enabled=a->input->enable_messages_on_start;
    a->master_visibility=true;a->invisible_from_blinking=false;
    if (!o->set_flipped(o->ctx,a,!a->input->face_right_on_start) ||
        !marvel_stage01_native_animated_set_position(a,a->object->pos)) return fail(a,"original AnimatedGameObject.Reset");
    memcpy(a->current_rgba,a->input->rgba,4);
    return marvel_stage01_native_animated_is_live(a);
}
bool marvel_stage01_native_animated_play(MarvelStage01NativeAnimatedBase *a,const char *name,bool keep,float speed)
{
    if (!marvel_stage01_native_animated_is_live(a) || !a->initialized || !name || !isfinite(speed)) return false;
    if (a->input->reenable_messages_on_play) a->animation_messages_enabled=true;
    Animator *n=a->animator;
    int id=animFind(n->set,name);
    if (id<0 || !animatorRequireMarvelClip(n,(unsigned)id)) return fail(a,"missing or unowned reached original animation"); /* no native index0 substitute */
    int prior=n->anim,frame=n->frame;float delay=n->delay;
    animatorSetAnim(n,id);
    if (a->failed || animatorMarvelMessageFault(n)) return fail(a,"original animation message");
    if (keep) { animatorSetFrame(n,frame);n->delay=delay; }
    else if (n->anim==prior) animatorReplay(n);
    n->playSpeed=speed;
    return !animatorMarvelMessageFault(n) && marvel_stage01_native_animated_is_live(a);
}
bool marvel_stage01_native_animated_tick(MarvelStage01NativeAnimatedBase *a,float dt)
{
    if (!marvel_stage01_native_animated_is_live(a)||!a->initialized||!isfinite(dt)||dt<0) return false;
    animatorTick(a->animator,dt);
    if (a->failed || animatorMarvelMessageFault(a->animator) || (a->animator->finished&&!visit(a,MARVEL_ANIM_ANIMATION_FINISHED,0)) ||
        !visit(a,MARVEL_ANIM_TICK_HITS,dt)) return fail(a,"original AnimatedGameObject.Tick");
    float frequency;bool connected;
    if (!a->ops->read_network_frequency || !a->ops->read_network_frequency(a->ops->ctx,a,&frequency)||!isfinite(frequency) ||
        (frequency>0 && (!a->ops->read_network_connected || !a->ops->read_network_connected(a->ops->ctx,&connected) ||
            (connected&&!visit(a,MARVEL_ANIM_TICK_HANDOFF,dt))))) return fail(a,"original GameObject2d network Tick");
    return marvel_stage01_native_animated_is_live(a);
}
/* Source Math.Round uses nearest-even, independent of host rounding mode. */
static float nearest_even(float x)
{
    double lo=floor((double)x),f=(double)x-lo;
    if (f>.5 || (f==.5 && fmod(lo,2.)!=0.)) lo+=1.;
    return (float)lo;
}
bool marvel_stage01_native_animated_post_tick(MarvelStage01NativeAnimatedBase *a)
{
    float x,y;
    if (!marvel_stage01_native_animated_is_live(a)||!a->initialized ||
        !a->ops->read_sector_size || !a->ops->read_sector_size(a->ops->ctx,&x,&y) || !isfinite(x)||!isfinite(y)||x<=0||y<=0 ||
        !finite3(a->object->pos)) return false;
    a->sector_x=nearest_even(a->object->pos.x/x);a->sector_y=nearest_even(a->object->pos.y/y);
    a->just_regained_focus=false;return true;
}
