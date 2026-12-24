#include "marvel_stage01_sound_trigger_body_owner.h"
#include "marvel_source_axis_playfield.h"
#include <math.h>
static bool current(void*u,const Scene*s,uint64_t generation)
{
    MarvelStage01SoundTriggerBodyOwner*o=u;MarvelCommonContext c;
    return o&&o->prepared&&!o->failed&&o->domain&&o->domain->prepared&&!o->domain->failed&&o->common&&
       o->registry&&o->registry->room==o->common->room&&o->registry->room->scene==s&&
       o->registry->room->room_generation==generation&&marvel_stage01_product_common_read_context(o->common,&c)&&
       c.active_scene==s&&c.room_generation==generation&&!c.editor&&!c.network_connected;
}
static MarvelSourceCollisionBodyRef ref(MarvelStage01NativeSoundTrigger*t)
{return (MarvelSourceCollisionBodyRef){&t->rigid,&t->obj,t->rigid.allocation};}
static bool member(MarvelStage01SoundTriggerBodyOwner*o,MarvelStage01NativeSoundTrigger*t)
{
    const MarvelStage01SourceRegistryRow*r=NULL;Scene*s=o&&o->registry?o->registry->room->scene:NULL;
    return o&&t&&s&&current(o,s,o->registry->room->room_generation)&&
       t->rigid.constructed&&t->scene==s&&t->ops&&t->ops->body_lifecycle==&o->lifecycle&&
       marvel_stage01_source_registry_find_body(o->registry,&t->obj,&r)&&r&&r->source&&r->source->type==MARVEL_COOKED_STAGE_SOUND_TRIGGER&&
       !r->pooled&&!r->external&&!r->pending&&r->native_row==t->native_row&&
       marvel_stage01_native_sound_trigger_member(t,s,&o->registry->room->identities,r->member_id);
}
static MarvelStage01NativeSoundTrigger*from_ref(MarvelStage01SoundTriggerBodyOwner*o,const MarvelSourceCollisionBodyRef*r)
{
    if(!o||!r||!r->actual_body||!r->object||!r->allocation)return NULL;
    for(size_t i=0;i<o->count;++i){MarvelStage01NativeSoundTrigger*t=o->rows[i];
      if(t&&r->actual_body==&t->rigid&&r->object==&t->obj&&r->allocation==t->rigid.allocation)return member(o,t)?t:NULL;}
    return NULL;
}
static bool owns(void*u,const MarvelSourceCollisionBodyRef*r){return from_ref(u,r)!=NULL;}
static bool construct(void*u,MarvelStage01NativeSoundTrigger*t)
{
    MarvelStage01SoundTriggerBodyOwner*o=u;
    if(!member(o,t)||!o->serial||*o->serial==UINT64_MAX||o->count>=3||t->rigid.allocation||
       t->rigid.previous.x||t->rigid.previous.y||t->rigid.previous.z||!t->body_enabled||t->body_type||
       t->body_mask!=UINT16_MAX||t->collide_with_tiles!=UINT16_MAX)return false;
    t->rigid.allocation=++*o->serial;o->rows[o->count++]=t;return true;
}
static bool invalidate(void*u,MarvelStage01NativeSoundTrigger*t)
{
    MarvelStage01SoundTriggerBodyOwner*o=u;MarvelSourceCollisionBodyRef r=ref(t);
    return from_ref(o,&r)&&marvel_stage01_collision_domain_invalidate_trigger(o->domain,r);
}
static bool cleanup(void*u,const MarvelSourceCollisionBodyRef*r)
{MarvelStage01NativeSoundTrigger*t=from_ref(u,r);return t&&!t->rigid.linked_children;}
static bool cleanup_actual(void*u,MarvelStage01NativeSoundTrigger*t)
{MarvelSourceCollisionBodyRef r=ref(t);return cleanup(u,&r);}
static bool state(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceCollisionBodyState*out)
{
    MarvelStage01NativeSoundTrigger*t=from_ref(u,r);
    if(!t||!out)return false;
    *out=(MarvelSourceCollisionBodyState){.owner_scene=t->scene,.mask=t->body_mask,.type=t->body_type,
        .enabled=t->body_enabled,.link_with_collided_objects=t->rigid.link_with_collided_objects};return true;
}
static BodyBox box(const MarvelStage01NativeSoundTrigger*t)
{return (BodyBox){t->source.zone.x,t->source.zone.y,t->source.zone.w,t->source.zone.h};}
static bool contact(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyContactState*out)
{
    MarvelStage01NativeSoundTrigger*t=from_ref(u,r);if(!t||!out)return false;
    MarvelStage01SoundRigidState*b=&t->rigid;
    if(b->invalid_quadrant){if(!marvel_source_body_collision_quadrant(box(t),b->position,&b->quadrant_x,&b->quadrant_y))return false;b->invalid_quadrant=false;}
    *out=(MarvelSourceBodyContactState){.pose={.rect=box(t),.position=b->position,.previous=b->previous,.quadrant_x=b->quadrant_x,.quadrant_y=b->quadrant_y},
        .correction=b->correction,.link_displacement=b->link_displacement,.type=t->body_type,.playfield_type=0,.collide_with_tiles=t->collide_with_tiles,
        .fell_thru=b->fell_thru,.fall_thru=b->fall_thru,.can_go_up=b->can_go_up,.link_parent=b->linked_parent,
        .link_with_collided_objects=b->link_with_collided_objects};
    return true;
}
static bool commit(void*u,const MarvelSourceCollisionBodyRef*r,Vec3 p)
{
    MarvelStage01NativeSoundTrigger*t=from_ref(u,r);
    return t&&marvel_stage01_native_sound_trigger_set_position(t,p);
}
static bool zero(Vec3 p){return p.x==0.f&&p.y==0.f&&p.z==0.f;}
static bool phase(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyFramePhase phase,float dt,const Rect*camera)
{
    MarvelStage01SoundTriggerBodyOwner*o=u;MarvelStage01NativeSoundTrigger*t=from_ref(u,r);
    if(!t||!t->body_enabled||t->body_type!=COL_TRIGGER||t->body_mask!=COL_PLAYER||t->collide_with_tiles||!isfinite(dt)||dt<0)return false;
    MarvelStage01SoundRigidState*b=&t->rigid;
    switch(phase){
    case MARVEL_SOURCE_BODY_DISPLACE:
        /* Actual Trigger constructor IsMovedByTick/passive flags false;
         * zero native displacement speed/accel source state. */
        if(!zero(b->speed)||!zero(b->accel)||!zero(b->passive))return false;
        b->correction=(Vec3){0};b->was_inside_pit=b->inside_pit;b->inside_pit=false;return true;
    case MARVEL_SOURCE_BODY_CAMERA:
        if(!camera)return false;b->camera_correction=(Vec3){0};return true; /* actual mask lacks source1024 */
    case MARVEL_SOURCE_BODY_PLAYFIELD:return true; /* actual mask lacks source playfield1 */
    case MARVEL_SOURCE_BODY_LINKS:return !b->linked_children;
    case MARVEL_SOURCE_BODY_FALLTHRU:b->fall_thru=b->fell_thru=false;return true;
    case MARVEL_SOURCE_BODY_LINK_OWNER_POSITION:return !b->linked_parent;
    case MARVEL_SOURCE_BODY_POST:{
        b->previous=b->intermediate=b->position;
        BodyBox inner=box(t);inner.x++;inner.y++;inner.w-=2;inner.h-=2;
        int16_t floor;
        if(!o->registry->room->plan->original->playfield.is_3d||inner.w<=0||inner.h<=0||
           !marvel_source_exact_rectangle_floor(&o->registry->room->prepared.floor,inner,b->position.x,b->position.y,&floor))return false;
        b->floor_height=fminf((float)floor,b->position.z);b->floor_ignoring_pits=fmaxf(b->floor_height,0.f);return true;}
    default:return false;
    }
}
static bool collide(void*u,const MarvelSourceCollisionBodyRef*r,const MarvelSourceCollisionBodyRef*other)
{
    MarvelStage01SoundTriggerBodyOwner*o=u;MarvelStage01NativeSoundTrigger*t=from_ref(u,r);
    const MarvelStage01SourceRegistryRow*v=NULL;
    /* Source Trigger.OnCollision invokes original DoTrigger(other.Owner);
     * exact typed source proves TriggerOnce=false, TriggeredBy empty,
     * nonempty SoundID, source direct message11 and real audio channel-1.
     * High source domain returns original OnCollision false, no repulse. */
    return t&&other&&other->object&&other->allocation&&
       marvel_stage01_source_registry_find_body(o->registry,other->object,&v)&&v&&v->member_id&&
       o->send_original_to(o->message_ctx,t->scene,&t->obj,other->object,11)&&
       t->ops->play_original_sound(t->ops->ctx,&t->source,-1);
}
bool marvel_stage01_sound_trigger_body_prepare(MarvelStage01SoundTriggerBodyOwner*o,MarvelStage01ProductCommonOwner*c,
    MarvelStage01SourceRegistry*r,MarvelStage01CollisionDomain*d,uint64_t*serial,void*ctx,
    bool(*send)(void*,Scene*,SceneObject*,SceneObject*,int32_t))
{
    if(!o||o->prepared||!c||!c->prepared||!r||!r->prepared||r->room!=c->room||!d||!d->prepared||
       !serial||!ctx||!send)return false;
    *o=(MarvelStage01SoundTriggerBodyOwner){.common=c,.registry=r,.domain=d,.serial=serial,.message_ctx=ctx,.send_original_to=send,
        .lifecycle={o,construct,invalidate,cleanup_actual},.source={o,current,owns,state,contact,cleanup,commit,phase,collide},.prepared=true};
    if(!marvel_stage01_collision_domain_attach_triggers(d,&o->source)){o->failed=true;return false;}return true;
}
