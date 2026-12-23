#ifndef MARVEL_LEVEL01_BASIC_LIVE_ACTIONS_H
#define MARVEL_LEVEL01_BASIC_LIVE_ACTIONS_H
#include <math.h>
#include <string.h>
#include "fx.h"
#include "anim.h"

/* Actual original cast owner resolves its retained source GUID/native room
 * member and source animation path; never reselect by display name or use
 * another actor's Animator. The native mutable fields are scoped to actual
 * source-bound Basic/BasicShadow body, no stock placeholder. */
typedef struct {
    void *ctx;
    Scene *room;
    BasicAnim *body;
    const char *canonical_original_set;
    bool (*current_original_actor)(void*,const Scene*,const BasicAnim*);
} MarvelLevel01BasicLiveActionOwner;
static inline bool marvel_basic_live_action_current(const MarvelLevel01BasicLiveActionOwner *o)
{
    return o&&o->room&&o->body&&o->body->obj.kind==OBJ_BASICANIM&&o->body->scene==o->room&&
        o->body->data&&o->body->marvelVisualBound&&!o->body->marvelVisualFault&&
        o->body->anim.set&&o->body->marvelBodyView&&o->body->marvelBodyView->blob==o->body->anim.set->blob&&
        !animatorMarvelMessageFault(&o->body->anim)&&o->canonical_original_set&&
        !strcmp(o->canonical_original_set,o->body->data->animSet)&&o->current_original_actor&&
        o->current_original_actor(o->ctx,o->room,o->body);
}
/* Original Basic virtual Position writes base object position then Animator
 * position=(Position+AnimationOffset). Native body sidecar keeps exact
 * offset separate from object sort/floor and raw spawn-message position. */
static inline bool marvel_basic_live_set_position(MarvelLevel01BasicLiveActionOwner *o,Vec3 position)
{
    if(!marvel_basic_live_action_current(o)||!isfinite(position.x)||!isfinite(position.y)||!isfinite(position.z))return false;
    sceneInvalidate(o->room,&o->body->obj);
    o->body->obj.pos=position;
    return true;
}
static inline bool marvel_basic_live_set_animation_offset(MarvelLevel01BasicLiveActionOwner *o,Vec3 offset)
{
    if(!marvel_basic_live_action_current(o)||!isfinite(offset.x)||!isfinite(offset.y)||!isfinite(offset.z))return false;
    o->body->marvelAnimationOffset=offset;
    return true;
}
static inline bool marvel_basic_live_set_horizontal_flip(MarvelLevel01BasicLiveActionOwner *o,bool flip)
{
    if(!marvel_basic_live_action_current(o))return false;
    o->body->obj.flipped=flip;
    return true;
}
static inline bool marvel_basic_live_positions(const MarvelLevel01BasicLiveActionOwner *o,Vec3 *object,Vec3 *animator,bool *flip)
{
    if(!object||!animator||!flip||!marvel_basic_live_action_current(o))return false;
    *object=o->body->obj.pos;Vec3 d=o->body->marvelAnimationOffset;
    *animator=(Vec3){object->x+d.x,object->y+d.y,object->z+d.z};
    *flip=o->body->obj.flipped;return true;
}
static inline bool marvel_basic_live_get_rgba(const MarvelLevel01BasicLiveActionOwner *o,uint8_t rgba[4])
{
    if(!rgba||!marvel_basic_live_action_current(o))return false;
    memcpy(rgba,o->body->marvelAnimRGBA,4);
    rgba[3]=(uint8_t)(fminf(fmaxf(o->body->alpha,0),1)*255.f+.5f);
    return true;
}
static inline bool marvel_basic_live_set_rgba(MarvelLevel01BasicLiveActionOwner *o,const uint8_t rgba[4])
{
    if(!rgba||!marvel_basic_live_action_current(o))return false;
    memcpy(o->body->marvelAnimRGBA,rgba,4);
    o->body->alpha=rgba[3]/255.f;
    return true;
}
static inline bool marvel_basic_live_get_clip(const MarvelLevel01BasicLiveActionOwner *o,const char **name,int *frame,bool *visible)
{
    if(!name||!frame||!visible||!marvel_basic_live_action_current(o))return false;
    const Animator*a=&o->body->anim;
    if(a->anim<0||a->anim>=a->set->hdr->animCount)return false;
    const TanmAnim*c=&a->set->anims[a->anim];
    if(c->name>=a->set->hdr->stringBytes||!memchr(a->set->strings+c->name,0,a->set->hdr->stringBytes-c->name))return false;
    *name=a->set->strings+c->name;*frame=a->frame;*visible=a->visible;return true;
}
static inline bool marvel_basic_live_set_visible(MarvelLevel01BasicLiveActionOwner *o,bool visible)
{
    if(!marvel_basic_live_action_current(o))return false;
    o->body->anim.visible=visible;return true;
}
static inline bool marvel_basic_live_play_exact(MarvelLevel01BasicLiveActionOwner *o,const char *name,bool keepFrame,float speed)
{
    if(!name||!*name||!isfinite(speed)||speed<=0||!marvel_basic_live_action_current(o))return false;
    Animator*a=&o->body->anim;
    int clip=-1;
    for(unsigned i=0;i<a->set->hdr->animCount;i++){
        const TanmAnim*c=&a->set->anims[i];
        if(c->name>=a->set->hdr->stringBytes||!memchr(a->set->strings+c->name,0,a->set->hdr->stringBytes-c->name))return false;
        if(!strcmp(name,a->set->strings+c->name)){if(clip>=0)return false;clip=(int)i;}
    }
    if(clip<0||!animatorRequireMarvelClip(a,(unsigned)clip)||
       !animLoadRequiredVariantClip(o->body->marvelBodyView,(unsigned)clip,o->body->marvelVariant)||
       !animRequiredVariantClipReady(o->body->marvelBodyView,(unsigned)clip,o->body->marvelVariant))return false;
    animatorPlay(a,name,keepFrame,speed);
    return a->anim==clip&&!animatorMarvelMessageFault(a);
}
#endif
