#ifndef MARVEL_LEVEL01_BASIC_TYPED_MESSAGE_OWNER_H
#define MARVEL_LEVEL01_BASIC_TYPED_MESSAGE_OWNER_H

#include "fx.h"
#include "marvel_typed_animation_messages.h"

/* Bound only after actual source Basic/BasicShadow GUID and native BasicAnim
 * actor/Animator match the current room's real factory/registry publication.
 * Pool, audio, scene message and global camera/flash providers are actual
 * original product owners, not generic stock event-name bridges.
 */
typedef struct {
    void *ctx;
    Scene *room;
    BasicAnim *body;
    unsigned original_concrete_basic_type; /* 1 BasicAnimated, 2 BasicShadow */
    bool (*current_original_owner)(void*,const Scene*,const BasicAnim*,const Animator*);
    bool (*owns_original_origin)(void*,const BasicAnim*,const AnimSet*);
    bool (*original_message_gate)(void*,const Scene*,const BasicAnim*,bool*);
    bool (*qualify_exact_sound)(void*,const BasicAnim*,const AnimSet*,const char*);
    bool (*qualify_custom)(void*,const BasicAnim*,const AnimSet*,const MarvelTypedAnimationValue*);
    bool (*deliver_custom)(void*,BasicAnim*,const AnimSet*,const MarvelTypedAnimationValue*);
    AnimMarvelMessageOps native;
} MarvelLevel01BasicMessageOwner;

static inline bool marvel_basic_message_same_actor(const MarvelLevel01BasicMessageOwner *b,
                                                     const Animator *a)
{
    return b&&b->room&&b->body&&b->body->scene==b->room&&b->body->obj.kind==OBJ_BASICANIM&&
        a==&b->body->anim&&(b->original_concrete_basic_type==1||b->original_concrete_basic_type==2)&&
        b->current_original_owner&&b->current_original_owner(b->ctx,b->room,b->body,a);
}
static inline bool marvel_basic_message_gate(void *ctx,const Animator *a,bool *enabled)
{
    MarvelLevel01BasicMessageOwner *b=ctx;
    return enabled&&marvel_basic_message_same_actor(b,a)&&b->original_message_gate&&
        b->original_message_gate(b->ctx,b->room,b->body,enabled);
}
static inline bool marvel_basic_message_origin(MarvelLevel01BasicMessageOwner *b,
                                                const Animator *a,const AnimSet *origin)
{
    return marvel_basic_message_same_actor(b,a)&&origin&&origin->marvelClipMeta&&
        b->owns_original_origin&&b->owns_original_origin(b->ctx,b->body,origin);
}
static inline bool marvel_basic_message_qualify(void *ctx,const Animator *a,
    const AnimSet *origin,uint32_t kind,int32_t custom,const char *data)
{
    MarvelLevel01BasicMessageOwner *b=ctx;
    if(!data||!marvel_basic_message_origin(b,a,origin))return false;
    if(kind==TANM_MSG_SOUND)
        return !*data || (b->qualify_exact_sound&&b->qualify_exact_sound(b->ctx,b->body,origin,data));
    if(marvel_original_exact_basic_noop(kind,custom))return true;
    if(kind!=TANM_MSG_MARVEL_CUSTOM||!b->qualify_custom||!b->deliver_custom)return false;
    MarvelTypedAnimationValue v;
    return marvel_decode_typed_animation_value(custom,data,&v)&&
        b->qualify_custom(b->ctx,b->body,origin,&v);
}
static inline bool marvel_basic_message_deliver(void *ctx,const Animator *a,
    const AnimSet *origin,uint32_t kind,int32_t custom,const char *data)
{
    MarvelLevel01BasicMessageOwner *b=ctx;
    if(!data||!marvel_basic_message_origin(b,a,origin))return false;
    /* Source-proved actual no-op for these exact original Basic types; the
     * complete custom numeric/value stays in v4 message metadata.
     * No-op here does NOT apply to actual Character/Player/Spawner owners. */
    if(marvel_original_exact_basic_noop(kind,custom))return true;
    if(kind!=TANM_MSG_MARVEL_CUSTOM||!b->deliver_custom)return false;
    MarvelTypedAnimationValue v;
    return marvel_decode_typed_animation_value(custom,data,&v)&&
        b->deliver_custom(b->ctx,b->body,origin,&v);
}
#ifdef TMNX_MARVEL_STATIC_SOUND_ID
static inline bool marvel_basic_message_static_sound_id(void*ctx,const Animator*a,const AnimSet*origin,const char*data)
{
    MarvelLevel01BasicMessageOwner*b=ctx;
    return data&&*data&&marvel_basic_message_origin(b,a,origin)&&b->qualify_exact_sound&&
        b->qualify_exact_sound(b->ctx,b->body,origin,data);
}
#endif
static inline bool marvel_level01_bind_basic_typed_messages(MarvelLevel01BasicMessageOwner *owner)
{
    if(!owner||!owner->body||!marvel_basic_message_same_actor(owner,&owner->body->anim)||
        !owner->original_message_gate||!owner->owns_original_origin)
        return false;
    owner->native=(AnimMarvelMessageOps){.ctx=owner,.gate=marvel_basic_message_gate,
        .canDeliver=marvel_basic_message_qualify,.deliver=marvel_basic_message_deliver
#ifdef TMNX_MARVEL_STATIC_SOUND_ID
        ,.qualifySoundId=marvel_basic_message_static_sound_id
#endif
    };
    return animatorBindMarvelMessages(&owner->body->anim,&owner->native);
}

#endif

