#include "marvel_stage01_collision_domain.h"
#include "marvel_source_axis_playfield.h"
#include <math.h>
#include <float.h>
#ifndef FLT_TRUE_MIN
#define FLT_TRUE_MIN 0x1p-149f  /* original CLR Single.Epsilon exact binary32 */
#endif
#include <string.h>
static const Vec3 zero={0,0,0};
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static bool live(const MarvelStage01CollisionDomain*d){return d&&d->prepared&&!d->failed&&d->common&&d->common->prepared&&!d->common->failed&&
 d->common->room&&d->pickups&&d->pickups->prepared&&!d->pickups->failed&&d->pickups->scope&&
 &d->pickups->scope->proof->room==d->common->room&&d->cache.prepared&&!d->cache.failed&&d->common->collision_cache==&d->cache;}
static bool fail(MarvelStage01CollisionDomain*d){if(d)d->failed=true;return false;}
static bool context(const MarvelStage01CollisionDomain*d,MarvelCommonContext*out){
 return live(d)&&out&&d->common->ops&&d->common->ops->read_context&&d->common->ops->read_context(d->common->ops->ctx,out)&&
  !out->editor&&!out->network_connected&&out->active_scene==d->common->room->scene&&out->room_generation==d->cache.scene_generation;
}
static MarvelStage01PickupEagerEntry *physical(const MarvelStage01CollisionDomain*d,const MarvelStage01LivePickup*p){
 if(!live(d)||!p||!p->body_present||!p->admitted||p->failed||p->room!=d->common->room||p->native.scene!=p->room->scene||
  !p->ops||!p->ops->owns_actual||!p->ops->owns_actual(p->ops->ctx,p))return NULL;
 MarvelStage01PickupEagerEntry*v=NULL;
 for(size_t i=0;i<d->pickups->count;i++)if(d->pickups->entries[i].pickup==p){if(v)return NULL;v=d->pickups->entries+i;}
 if(!v||!v->allocation||!v->body_constructed||!v->member||v->body_enabled!=p->native.bodyEnabled||
  v->source!=p->room->plan->catalog->objects+p->join->source_ordinal||
  v->collision_box.x!=p->source.body_box.x||v->collision_box.y!=p->source.body_box.y||v->collision_box.w!=p->source.body_box.w||v->collision_box.h!=p->source.body_box.h)return NULL;
 return v;
}
static MarvelStage01PickupCollisionEntry*entry(MarvelStage01CollisionDomain*d,const MarvelStage01LivePickup*p){
 if(!live(d)||!p)return NULL;MarvelStage01PickupCollisionEntry*v=NULL;
 for(size_t i=0;i<d->pickup_count;i++)if(d->pickup[i].pickup==p){if(v)return NULL;v=d->pickup+i;}
 return v&&v->prepared&&v->body==physical(d,p)&&v->allocation==v->body->allocation&&v->room_generation==d->cache.scene_generation?v:NULL;
}
static MarvelStage01PickupCollisionEntry*from_ref(MarvelStage01CollisionDomain*d,const MarvelSourceCollisionBodyRef*r){
 if(!live(d)||!r)return NULL;
 for(size_t i=0;i<d->pickup_count;i++){MarvelStage01PickupCollisionEntry*v=d->pickup+i;
  if(v->body==r->actual_body&&v->pickup&&r->object==&v->pickup->native.obj&&r->allocation==v->allocation)return entry(d,v->pickup);}
 return NULL;
}
static MarvelSourceCollisionBodyRef ref_of(const MarvelStage01PickupCollisionEntry*v){return(MarvelSourceCollisionBodyRef){v->body,&v->pickup->native.obj,v->allocation};}
static bool trigger_ref(const MarvelStage01CollisionDomain*d,const MarvelSourceCollisionBodyRef*r)
{
 /* Stage01 actual source native trigger body owner is a separate
  * non-Actor2d class; do not cast to Character, fake a stock Trigger3D
  * body or infer a source identity from a native pointer. */
 return live(d)&&r&&r->actual_body&&r->object&&r->object->kind==OBJ_MARVEL_SOUND_TRIGGER&&r->allocation&&d->triggers&&
  d->triggers->current_scene(d->triggers->ctx,d->cache.active_scene,d->cache.scene_generation)&&
  d->triggers->owns_ref(d->triggers->ctx,r);
}
static bool read(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceCollisionBodyState*out){
 MarvelStage01CollisionDomain*d=u;if(!live(d)||!r||!out)return false;
 if(marvel_stage01_common_runtime_collision_actor(d->common,r))return marvel_stage01_common_runtime_read_collision_body(d->common,r,out);
 MarvelStage01PickupCollisionEntry*v=from_ref(d,r);if(!v){
  return trigger_ref(d,r)&&d->triggers->read_state(d->triggers->ctx,r,out);
 }
 const MarvelStage01LivePickup*p=v->pickup;
 if(p->collision_type>UINT16_MAX||p->collision_mask>UINT16_MAX)return false;
 *out=(MarvelSourceCollisionBodyState){.owner_scene=p->native.scene,.mask=(uint16_t)p->collision_mask,
  .type=(uint16_t)p->collision_type,.enabled=p->native.bodyEnabled,.link_with_collided_objects=v->link_with_collided_objects};return true;
}
static bool cleanup_pickup(MarvelStage01CollisionDomain*d,MarvelStage01PickupCollisionEntry*v){
 if(!v)return false;
 if(v->linked_children_count&&(!d->hooks||!d->hooks->pickup_cleanup_links||!d->hooks->pickup_cleanup_links(d->hooks->ctx,v)))return false;
 return !v->linked_children_count; /* real source Reset creates empty linked list, no guessed children */
}
static bool cleanup(void*u,const MarvelSourceCollisionBodyRef*r){
 MarvelStage01CollisionDomain*d=u;if(!live(d)||!r)return false;
 if(marvel_stage01_common_runtime_collision_actor(d->common,r))return marvel_stage01_common_runtime_cleanup_collision_body(d->common,r);
 MarvelStage01PickupCollisionEntry*v=from_ref(d,r);
 return v?cleanup_pickup(d,v):trigger_ref(d,r)&&d->triggers->cleanup_links(d->triggers->ctx,r);
}
bool marvel_stage01_collision_domain_prepare(MarvelStage01CollisionDomain*d,MarvelStage01CommonRuntime*c,
 MarvelStage01PickupEagerRuntime*p,size_t cap,const MarvelStage01CollisionDomainHooks*h){
 if(!d||d->prepared||!c||!c->prepared||c->failed||!c->room||!c->room->scene||c->collision_cache||!p||!p->prepared||p->failed||
  !p->scope||p->scope->init_active||&p->scope->proof->room!=c->room||c->capacity>SIZE_MAX-9||cap<c->capacity+9)return false;
 d->common=c;d->pickups=p;d->hooks=h;d->cache_ops=(MarvelSourceCollisionCacheOps){d,read,cleanup};
 if(!marvel_source_collision_cache_prepare(&d->cache,c->room->scene,c->room->room_generation,&d->cache_ops,cap)||
  !marvel_stage01_common_runtime_attach_collision_cache(c,&d->cache))return fail(d);
 d->prepared=true;return live(d);
}
bool marvel_stage01_collision_domain_attach_triggers(MarvelStage01CollisionDomain*d,const MarvelStage01TriggerBodyOps*o)
{
 if(!live(d)||d->triggers||d->cache.update_visits||d->cache.reset_visits||d->common->capacity>SIZE_MAX-12||d->cache.capacity<d->common->capacity+12||!o||!o->ctx||!o->current_scene||!o->owns_ref||
   !o->read_state||!o->read_contact||!o->cleanup_links||!o->commit_position||!o->phase||!o->on_collision)return false;
 /* Scoped source scene becomes Active at original Init. Source owner
  * authenticates current active Scene for every actual body callback. */
 d->triggers=o;return true;
}
bool marvel_stage01_collision_domain_invalidate_trigger(MarvelStage01CollisionDomain*d,MarvelSourceCollisionBodyRef r)
{
 MarvelCommonContext c;
 if(!context(d,&c)||!trigger_ref(d,&r))return fail(d);
 if(c.collision_invalidation_disabled)return true;
 if(!marvel_source_collision_cache_invalidate(&d->cache,r,false))return fail(d);
 return marvel_stage01_common_runtime_invalidate_game_object(d->common,r.object);
}
bool marvel_stage01_collision_domain_pickup_reset(MarvelStage01CollisionDomain*d,MarvelStage01LivePickup*p){
 MarvelCommonContext c;if(!context(d,&c))return fail(d);
 MarvelStage01PickupEagerEntry*body=physical(d,p);if(!body||!body->body_reset||!body->body_invalid||!body->body_moved_by_tick||
  body->fall_thru||body->fell_thru||body->override_decel||!body->body_affected_by_passive||!finite3(p->body_position))return fail(d);
 MarvelStage01PickupCollisionEntry*v=entry(d,p);
 if(!v){if(d->pickup_count>=9)return fail(d);v=d->pickup+d->pickup_count++;
  *v=(MarvelStage01PickupCollisionEntry){.body=body,.pickup=p,.allocation=body->allocation,.room_generation=c.room_generation,.can_go_up=true,.prepared=true};
 }else if(!cleanup_pickup(d,v))return fail(d);
 /* Actual source RigidBody.Reset clears LinkWithCollidedObjects,
  * LinkParent/flags, hit/fallthrough and displacement prediction. No
  * InvalidateRigidBody call here: only original set_Enabled below. */
 v->link_with_collided_objects=false;v->linked_parent=(MarvelSourceCollisionBodyRef){0};v->linked_children_count=0;
 v->gravity_modified=false;v->was_inside_pit=false;v->displacement_enabled=true;
 v->pushed_against=(MarvelSourceCollisionBodyRef){0};v->link_displacement=zero;v->link_ignore=v->fallthrough_link=false;
 /* Original RigidBody constructor initializes PlayfieldType=0 and
  * CanGoUpThroughFallThrough=true. Pickup source Init/Reset does not
  * overwrite these values. Repeated Reset retains both. */
 v->ignore_walls=false; /* original Reset; CanTreatPitLikeFloor retains ctor/source writes */
 return true;
}
bool marvel_stage01_collision_domain_pickup_invalidate(MarvelStage01CollisionDomain*d,MarvelStage01LivePickup*p){
 MarvelCommonContext c;MarvelStage01PickupCollisionEntry*v=entry(d,p);
 if(!v||!context(d,&c))return fail(d);
 if(c.collision_invalidation_disabled)return true; /* original CollisionManager.DisableInvalidate */
 if(!marvel_source_collision_cache_invalidate(&d->cache,ref_of(v),false))return fail(d);
 return marvel_stage01_common_runtime_invalidate_game_object(d->common,&p->native.obj);
}
bool marvel_stage01_collision_domain_pickup_cleanup(MarvelStage01CollisionDomain*d,MarvelStage01LivePickup*p){
 return live(d)&&cleanup_pickup(d,entry(d,p));
}
static BodyBox box(const MarvelStage01PickupCollisionEntry*v){Rect r=v->body->collision_box;return(BodyBox){r.x,r.y,r.w,r.h};}
static bool set_body(MarvelStage01PickupCollisionEntry*v,Vec3 p){
 if(!v||!finite3(p)||!finite3(v->pickup->body_position))return false;
 Vec3 prior=v->pickup->body_position;
 /* Original RigidBody.set_Position uses Abs > Single.Epsilon. */
 if(fabsf(p.x-prior.x)>FLT_TRUE_MIN||fabsf(p.y-prior.y)>FLT_TRUE_MIN)v->body->body_invalid=true;
 v->pickup->body_position=p;return true;
}
static bool set_owner(MarvelStage01PickupCollisionEntry*v,Vec3 p){
 MarvelStage01LivePickup*a=v->pickup;
 return a->base.ops&&a->base.ops->set_position&&a->base.ops->set_position(a->base.ops->ctx,&a->base,p)&&
  a->native.obj.pos.x==p.x&&a->native.obj.pos.y==p.y&&a->native.obj.pos.z==p.z;
}
bool marvel_stage01_collision_domain_pickup_pose(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyCollisionPose*out){
 MarvelStage01CollisionDomain*d=u;MarvelStage01PickupCollisionEntry*v=from_ref(d,r);
 if(!out||!live(d)||s!=d->cache.active_scene)return false;
 if(!v){MarvelSourceBodyContactState a;if(!trigger_ref(d,r)||!d->triggers->read_contact(d->triggers->ctx,r,&a))return false;*out=a.pose;return true;}
 if(v->pickup->native.scene!=s)return false;
 BodyBox b=box(v);if(v->body->body_invalid){
  if(!marvel_source_body_collision_quadrant(b,v->pickup->body_position,&v->quadrant_x,&v->quadrant_y))return false;
  v->body->body_invalid=false;
 }
 *out=(MarvelSourceBodyCollisionPose){b,v->pickup->body_position,v->body->previous,v->quadrant_x,v->quadrant_y};return true;
}
bool marvel_stage01_collision_domain_pickup_commit(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*r,Vec3 p){
 MarvelStage01CollisionDomain*d=u;MarvelStage01PickupCollisionEntry*v=from_ref(d,r);
 if(!live(d)||s!=d->cache.active_scene||!finite3(p))return false;
 return v?set_body(v,p)&&set_owner(v,p):trigger_ref(d,r)&&d->triggers->commit_position(d->triggers->ctx,r,p);
}
/* Exact source actual body contact state. Native sidecars are retained by
 * the same physical source Character/Pickup owner; pointer identity alone
 * never proves a source body. */
static bool contact_read(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyContactState*out)
{
 MarvelStage01CollisionDomain*d=u;MarvelCommonContext x;
 if(!out||!r||!context(d,&x))return false;
 MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_collision_actor(d->common,r);
 if(e){
  MarvelStage01NativeCommonActor*a=e->common;Character*c=e->character;
  if(!a||!c||!a->body_present||c->scene!=x.active_scene||a->collide_with_tiles>UINT16_MAX)return false;
  if(a->body_invalid_quadrant){if(!marvel_source_body_collision_quadrant(c->box,a->body_position,&a->body_quadrant_x,&a->body_quadrant_y))return false;a->body_invalid_quadrant=false;}
  *out=(MarvelSourceBodyContactState){.pose={c->box,a->body_position,c->previousPos,a->body_quadrant_x,a->body_quadrant_y},
   .correction=c->col.correction,.link_displacement=a->body_link_displacement,.type=c->collisionType,
   .playfield_type=a->body_playfield_type,.collide_with_tiles=(uint16_t)a->collide_with_tiles,
   .fell_thru=a->fell_thru,.fall_thru=a->fall_thru,.fallthrough_link=a->body_fallthrough_link,
   .can_go_up=a->body_can_go_up_through_fallthrough,.disable_x=a->body_disable_repulse_x,.disable_y=a->body_disable_repulse_y,
   .link_parent=a->body_link_parent!=NULL,.link_ignore=a->body_link_ignore,.link_with_collided_objects=a->body_link_with_collided_objects};
  return true;
 }
 MarvelStage01PickupCollisionEntry*v=from_ref(d,r);
 if(!v)return trigger_ref(d,r)&&d->triggers->read_contact(d->triggers->ctx,r,out);
 MarvelStage01LivePickup*p=v->pickup;MarvelSourceBodyCollisionPose pose;
 if(p->collision_type>UINT16_MAX||p->collide_with_tiles>UINT16_MAX||!marvel_stage01_collision_domain_pickup_pose(d,x.active_scene,r,&pose))return false;
 *out=(MarvelSourceBodyContactState){.pose=pose,.correction=p->native.col.correction,.link_displacement=v->link_displacement,
    .type=(uint16_t)p->collision_type,.playfield_type=v->playfield_type,.collide_with_tiles=(uint16_t)p->collide_with_tiles,
    .fell_thru=v->body->fell_thru,.fall_thru=v->body->fall_thru,.fallthrough_link=v->fallthrough_link,.can_go_up=v->can_go_up,
    .disable_x=v->body->disable_repulse_x,.disable_y=v->body->disable_repulse_y,.link_parent=v->linked_parent.actual_body!=NULL,
    .link_ignore=v->link_ignore,.link_with_collided_objects=v->link_with_collided_objects};
 return true;
}
static bool contact_correction(void*u,const MarvelSourceCollisionBodyRef*r,Vec3 p)
{
 MarvelStage01CollisionDomain*d=u;if(!live(d)||!finite3(p))return false;
 MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_collision_actor(d->common,r);
 if(e){e->character->col.correction=p;e->character->colIsStill=false;return true;}
 MarvelStage01PickupCollisionEntry*v=from_ref(d,r);if(!v)return false;
 v->pickup->native.col.correction=p;return true;
}
static bool contact_fell(void*u,const MarvelSourceCollisionBodyRef*r)
{
 MarvelStage01CollisionDomain*d=u;if(!live(d))return false;
 MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_collision_actor(d->common,r);
 if(e){e->common->fell_thru=true;return true;}
 MarvelStage01PickupCollisionEntry*v=from_ref(d,r);if(!v)return false;v->body->fell_thru=true;return true;
}
static bool contact_push(void*u,const MarvelSourceCollisionBodyRef*r,const MarvelSourceCollisionBodyRef*t)
{
 MarvelStage01CollisionDomain*d=u;MarvelSourceBodyContactState other;
 if(!contact_read(u,t,&other))return false;
 /* Actual original all Character/Pickup classes inherit GameObject2d
  * HasCollidedWith empty method. Only source PushedAgainst setter writes. */
 MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_collision_actor(d->common,r);
 if(e){e->common->body_pushed_against=*t;e->character->pushedAgainst=t->object;return true;}
 MarvelStage01PickupCollisionEntry*v=from_ref(d,r);if(!v)return false;v->pushed_against=*t;return true;
}
static bool contact_contains(void*u,const MarvelSourceCollisionBodyRef*parent,const MarvelSourceCollisionBodyRef*child,bool*out)
{
 MarvelStage01CollisionDomain*d=u;MarvelSourceBodyContactState other;
 if(!out||!contact_read(u,child,&other))return false;
 MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_collision_actor(d->common,parent);
 MarvelStage01PickupCollisionEntry*v=e?NULL:from_ref(d,parent);
 if(!e&&!v)return false;
 if(!(e?e->linked_body_children_count:v->linked_children_count)){*out=false;return true;}
 return d->hooks&&d->hooks->body_contains_link&&d->hooks->body_contains_link(d->hooks->ctx,parent,child,out);
}
static bool contact_attach(void*u,const MarvelSourceCollisionBodyRef*parent,const MarvelSourceCollisionBodyRef*child)
{
 MarvelStage01CollisionDomain*d=u;MarvelSourceBodyContactState p,c;
 return contact_read(u,parent,&p)&&contact_read(u,child,&c)&&!c.link_parent&&
    d->hooks&&d->hooks->body_attach_link&&d->hooks->body_attach_link(d->hooks->ctx,parent,child);
}
static bool contact_fallthrough(void*u,const MarvelSourceCollisionBodyRef*r)
{
 MarvelStage01CollisionDomain*d=u;if(!live(d))return false;
 MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_collision_actor(d->common,r);
 if(e){e->common->body_fallthrough_link=true;return true;}
 MarvelStage01PickupCollisionEntry*v=from_ref(d,r);if(!v)return false;v->fallthrough_link=true;return true;
}
bool marvel_stage01_collision_domain_on_collision(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,bool*out)
{
 MarvelStage01CollisionDomain*d=u;MarvelSourceBodyContactState x,y;
 if(!out||!live(d)||s!=d->cache.active_scene||!contact_read(u,a,&x)||!contact_read(u,b,&y))return false;
 /* Original Trigger override performs virtual DoTrigger and returns
  * false. Character/Pickup inherit true; Projectile has its own later
  * unsupported original source body domain, never admitted here. */
 if(trigger_ref(d,a)){if(!d->triggers->on_collision(d->triggers->ctx,a,b))return false;*out=false;return true;}
 *out=true;return true;
}
bool marvel_stage01_collision_domain_solve_collision(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,
    Vec3*prior,Vec3 delta,bool y,bool*solved,Vec3*correction,uint32_t*contacts)
{
 MarvelStage01CollisionDomain*d=u;
 if(!live(d)||s!=d->cache.active_scene)return false;
 const MarvelSourceBodyContactOps o={d,contact_read,contact_correction,contact_fell,contact_push,contact_contains,contact_attach,contact_fallthrough};
 return marvel_source_body_contact_solve(&o,a,b,prior,delta,y,solved,correction,contacts);
}
static Vec3 multiply(Vec3 a,Vec3 b,float f){return(Vec3){a.x*f*b.x,a.y*f*b.y,a.z*f*b.z};}
static bool displace(MarvelStage01PickupCollisionEntry*v,float dt){
 MarvelStage01PickupEagerEntry*b=v->body;MarvelStage01LivePickup*a=v->pickup;Pickup*p=&a->native;
 if(!finite3(a->body_position)||!finite3(p->speed)||!finite3(p->accel)||!finite3(p->maxSpeed)||
  !finite3(b->accel_factor)||!finite3(b->max_factor)||!isfinite(b->displacement_factor)||b->override_decel||v->gravity_modified)return false;
 if(b->body_moved_by_tick){b->previous=b->intermediate=a->body_position;p->previousPos=a->body_position;}
 p->col.type=0;p->col.correction=zero;v->pushed_against=(MarvelSourceCollisionBodyRef){0};v->was_inside_pit=p->col.insidePit;p->col.insidePit=false;
 if(v->displacement_enabled){
  Vec3 acc=multiply(p->accel,b->accel_factor,b->displacement_factor);
  p->speed=(Vec3){marvel_source_displacement_update_speed(dt,p->speed.x,acc.x,acc.x,p->maxSpeed.x),
   marvel_source_displacement_update_speed(dt,p->speed.y,acc.y,acc.y,p->maxSpeed.y),marvel_source_displacement_update_speed(dt,p->speed.z,acc.z,acc.z,p->maxSpeed.z)};
  if(p->speed.x||p->speed.y||p->speed.z){Vec3 step=multiply((Vec3){p->speed.x*dt,p->speed.y*dt,p->speed.z*dt},b->max_factor,b->displacement_factor);
   if(!set_body(v,(Vec3){a->body_position.x+step.x,a->body_position.y+step.y,a->body_position.z+step.z}))return false;
   b->body_invalid=true;}
 }
 if(b->body_affected_by_passive&&(p->passiveSpeed.x||p->passiveSpeed.y||p->passiveSpeed.z)){
  if(!finite3(p->passiveSpeed)||!set_body(v,(Vec3){a->body_position.x+p->passiveSpeed.x*dt,a->body_position.y+p->passiveSpeed.y*dt,a->body_position.z+p->passiveSpeed.z*dt}))return false;
  b->body_invalid=true;p->passiveSpeed=zero;
 }
 return true;
}
bool marvel_stage01_collision_domain_pickup_phase(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyFramePhase phase,float dt,const Rect*camera){
 MarvelStage01CollisionDomain*d=u;MarvelStage01PickupCollisionEntry*v=from_ref(d,r);MarvelCommonContext c;
 if(!context(d,&c)||s!=c.active_scene||!isfinite(dt)||dt<0)return false;
 if(!v)return trigger_ref(d,r)&&d->triggers->phase(d->triggers->ctx,r,phase,dt,camera);
 if(!v->pickup->reset_done)return false;
 MarvelStage01LivePickup*a=v->pickup;MarvelStage01PickupEagerEntry*b=v->body;Pickup*p=&a->native;
 if(!p->bodyEnabled)return false; /* active cache must have real enabled source body */
 switch(phase){
 case MARVEL_SOURCE_BODY_DISPLACE:return displace(v,dt);
 case MARVEL_SOURCE_BODY_CAMERA:{
   if(!camera)return false;Vec3 pos,correction;
   p->col.camera=zero; /* original DoCameraCollision always clears */
   if((a->collision_mask&1024u)!=1024u)return true; /* original guard, Pickup.Reset removes camera bit */
   /* Actual initial Pickup source inherits Actor2d body camera bounds,
    * source null CameraFollowPosition uses actual GameObject.Position,
    * not predicted RigidBody position. */
   if(!marvel_source_camera_collision(box(v),a->body_position,p->obj.pos,p->floorHeight,*camera,a->camera_x,a->camera_y,b->camera_top,b->camera_bottom,&pos,&correction))return false;
   p->col.camera=correction;return set_body(v,pos);}
 case MARVEL_SOURCE_BODY_PLAYFIELD:{
   if(!(a->collision_mask&1u))return true;
   if(!s->map||d->common->room->prepared.floor.map!=s->map)return false;
   Vec3 result;CollisionResult col=p->col;
   MarvelSourceAxisResult solved=marvel_source_axis_playfield_step(&d->common->room->prepared.floor,box(v),b->intermediate,a->body_position,p->speed.z,
       v->was_inside_pit,v->ignore_walls,v->can_treat_pit_like_floor,a->collide_with_tiles,b->boundary_x,b->boundary_y,&result,&col,NULL);
   if(solved==MARVEL_SOURCE_AXIS_INVALID)return false;
   if(solved!=MARVEL_SOURCE_AXIS_ACCEPTED)return d->hooks&&d->hooks->pickup_full_playfield&&d->hooks->pickup_full_playfield(d->hooks->ctx,s,v,dt);
   p->col=col;if(!set_body(v,result))return false;b->intermediate=result;return set_owner(v,result);}
 case MARVEL_SOURCE_BODY_LINKS:
   return !v->linked_children_count||(d->hooks&&d->hooks->pickup_link_phase&&d->hooks->pickup_link_phase(d->hooks->ctx,v,dt));
 case MARVEL_SOURCE_BODY_FALLTHRU:b->fall_thru=b->fell_thru=false;return true;
 case MARVEL_SOURCE_BODY_LINK_OWNER_POSITION:
   return (a->collision_mask&1u)||!v->linked_parent.actual_body||set_owner(v,a->body_position);
 case MARVEL_SOURCE_BODY_POST:{
   if(!b->body_moved_by_tick){b->previous=b->intermediate=a->body_position;p->previousPos=a->body_position;}
   if(c.scene_is3d){BodyBox inner=box(v);inner.x++;inner.y++;inner.w-=2;inner.h-=2;
    if(!s->map||inner.w<=0||inner.h<=0)return false;
    int16_t floor;
    if(!marvel_source_exact_rectangle_floor(&d->common->room->prepared.floor,inner,a->body_position.x,a->body_position.y,&floor))return false;
    p->floorHeight=fminf((float)floor,a->body_position.z);
    v->floor_ignoring_pits=fmaxf(p->floorHeight,0);}
   return true;}
 default:return false;
 }
}
bool marvel_stage01_collision_domain_release_retired(MarvelStage01CollisionDomain*d){
 if(!d||!d->prepared||!d->common||d->common->collision_cache!=&d->cache||d->common->gameobject_collision_cache||!d->common->room||
  d->common->room->phase!=MARVEL_STAGE01_ROOM_RETIRED||d->common->room->scene)return false;
 d->common->collision_cache=NULL;marvel_source_collision_cache_release(&d->cache);d->prepared=false;return true;
}
