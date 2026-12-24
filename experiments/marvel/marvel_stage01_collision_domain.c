#include "marvel_stage01_collision_domain.h"
#include "marvel_source_axis_playfield.h"
#include <math.h>
#include <float.h>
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
static bool read(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceCollisionBodyState*out){
 MarvelStage01CollisionDomain*d=u;if(!live(d)||!r||!out)return false;
 if(marvel_stage01_common_runtime_collision_actor(d->common,r))return marvel_stage01_common_runtime_read_collision_body(d->common,r,out);
 MarvelStage01PickupCollisionEntry*v=from_ref(d,r);if(!v)return false;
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
 return cleanup_pickup(d,from_ref(d,r));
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
bool marvel_stage01_collision_domain_pickup_reset(MarvelStage01CollisionDomain*d,MarvelStage01LivePickup*p){
 MarvelCommonContext c;if(!context(d,&c))return fail(d);
 MarvelStage01PickupEagerEntry*body=physical(d,p);if(!body||!body->body_reset||!body->body_invalid||!body->body_moved_by_tick||
  body->fall_thru||body->fell_thru||body->override_decel||!body->body_affected_by_passive||!finite3(p->body_position))return fail(d);
 MarvelStage01PickupCollisionEntry*v=entry(d,p);
 if(!v){if(d->pickup_count>=9)return fail(d);v=d->pickup+d->pickup_count++;
  *v=(MarvelStage01PickupCollisionEntry){.body=body,.pickup=p,.allocation=body->allocation,.room_generation=c.room_generation,.prepared=true};
 }else if(!cleanup_pickup(d,v))return fail(d);
 /* Actual source RigidBody.Reset clears LinkWithCollidedObjects,
  * LinkParent/flags, hit/fallthrough and displacement prediction. No
  * InvalidateRigidBody call here: only original set_Enabled below. */
 v->link_with_collided_objects=false;v->linked_parent=(MarvelSourceCollisionBodyRef){0};v->linked_children_count=0;
 v->gravity_modified=false;v->was_inside_pit=false;v->displacement_enabled=true;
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
 if(!out||!v||s!=d->cache.active_scene||v->pickup->native.scene!=s)return false;
 BodyBox b=box(v);if(v->body->body_invalid){
  if(!marvel_source_body_collision_quadrant(b,v->pickup->body_position,&v->quadrant_x,&v->quadrant_y))return false;
  v->body->body_invalid=false;
 }
 *out=(MarvelSourceBodyCollisionPose){b,v->pickup->body_position,v->body->previous,v->quadrant_x,v->quadrant_y};return true;
}
bool marvel_stage01_collision_domain_pickup_commit(void*u,const Scene*s,const MarvelSourceCollisionBodyRef*r,Vec3 p){
 MarvelStage01CollisionDomain*d=u;MarvelStage01PickupCollisionEntry*v=from_ref(d,r);
 return v&&s==d->cache.active_scene&&set_body(v,p)&&set_owner(v,p);
}
static Vec3 multiply(Vec3 a,Vec3 b,float f){return(Vec3){a.x*f*b.x,a.y*f*b.y,a.z*f*b.z};}
static bool displace(MarvelStage01PickupCollisionEntry*v,float dt){
 MarvelStage01PickupEagerEntry*b=v->body;MarvelStage01LivePickup*a=v->pickup;Pickup*p=&a->native;
 if(!finite3(a->body_position)||!finite3(p->speed)||!finite3(p->accel)||!finite3(p->maxSpeed)||
  !finite3(b->accel_factor)||!finite3(b->max_factor)||!isfinite(b->displacement_factor)||b->override_decel||v->gravity_modified)return false;
 if(b->body_moved_by_tick){b->previous=b->intermediate=a->body_position;p->previousPos=a->body_position;}
 p->col.type=0;p->col.correction=zero;v->was_inside_pit=p->col.insidePit;p->col.insidePit=false;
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
 if(!v||!context(d,&c)||s!=c.active_scene||!isfinite(dt)||dt<0||!v->pickup->reset_done)return false;
 MarvelStage01LivePickup*a=v->pickup;MarvelStage01PickupEagerEntry*b=v->body;Pickup*p=&a->native;
 if(!p->bodyEnabled)return false; /* active cache must have real enabled source body */
 switch(phase){
 case MARVEL_SOURCE_BODY_DISPLACE:return displace(v,dt);
 case MARVEL_SOURCE_BODY_CAMERA:{
   if(!camera)return false;Vec3 pos,correction;
   /* Actual initial Pickup source inherits Actor2d body camera bounds,
    * no independent camera-follow target has been assigned. */
   if(!marvel_source_camera_collision(box(v),a->body_position,a->body_position,p->floorHeight,*camera,a->camera_x,a->camera_y,b->camera_top,b->camera_bottom,&pos,&correction))return false;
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
 if(!d||!d->prepared||!d->common||d->common->collision_cache!=&d->cache||!d->common->room||
  d->common->room->phase!=MARVEL_STAGE01_ROOM_RETIRED||d->common->room->scene)return false;
 d->common->collision_cache=NULL;marvel_source_collision_cache_release(&d->cache);d->prepared=false;return true;
}
