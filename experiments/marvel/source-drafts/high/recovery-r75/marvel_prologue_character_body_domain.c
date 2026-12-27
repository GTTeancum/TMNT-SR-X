#include "marvel_prologue_character_body_domain.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <math.h>
#include <float.h>
#ifndef FLT_TRUE_MIN
#define FLT_TRUE_MIN 0x1p-149f
#endif
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static bool equal3(Vec3 a,Vec3 b){return a.x==b.x&&a.y==b.y&&a.z==b.z;}
static bool live(const MarvelPrologueCharacterBodyDomain*d){
 if(!d||!d->prepared||!d->factory||!d->factory->prepared||d->factory->failed||!d->manager||!d->ops)return false;
 const MarvelProductPrologueLayer*l=d->factory->layer;const MarvelPrologueCollisionManager*m=d->manager;
 /* Domain may be prepared before source CollisionManager.Init. No
    fake active scene or map while the source is constructing. */
 return l&&l->prepared&&!l->failed&&(!m->prepared||(!m->failed&&l->scene==m->scene&&l->stage_owner==m->stage_owner&&l->context==m->context&&l->stage_ticket==m->ticket&&l->scene_id==m->scene_id));
}
static bool active(MarvelPrologueCharacterBodyDomain*d){
 if(!live(d)||!d->manager->prepared||!d->manager->reset_live||!d->ops->owns_visit(d->ops->ctx,d,MPCB_TEST))return false;
 const MarvelPrologueCollisionManager*m=d->manager;const MarvelProloguePlayfieldRuntime*p=m->playfield;
 return p&&p->prepared&&p->initialized&&!p->failed&&p->scene==m->scene&&p->actual_registry==m->registry&&p->stage_owner==m->stage_owner&&p->context==m->context&&p->ticket==m->ticket&&p->scene_id==m->scene_id&&
   p->native.map&&p->native.map==m->scene->map&&p->ops->owns_actual_native_map(p->ops->ctx,p,&p->native);
}
bool marvel_prologue_character_body_domain_prepare(MarvelPrologueCharacterBodyDomain*d,const MarvelPrologueCharacterBodyDomainOps*o,MarvelPrologueCharacterFactory*f,MarvelPrologueCollisionManager*m){
 if(!d||d->prepared||!o||!f||!m||m->prepared||!o->owns_visit||!o->read_actual_body_identity||!o->read_actual_owner_component||!o->virtual_set_owner_position||!o->virtual_on_collision||!o->virtual_has_collided||!o->contains_actual_link||!o->attach_actual_link)return false;
 *d=(MarvelPrologueCharacterBodyDomain){.ops=o,.factory=f,.manager=m,.cache_ops={d,marvel_prologue_character_body_read_cache,marvel_prologue_character_body_cleanup},.prepared=true};
 if(live(d))return true;d->prepared=false;return false;
}
/* No cast from untrusted SceneObject/BodyRef. Locate the actual R88 wrapper
   first and verify its typed physical membership. Body creation can precede
   Actor.Init completion: require body_present, not fabricated initialized. */
static MarvelProloguePhysicalCharacter*find(MarvelPrologueCharacterBodyDomain*d,const void*body,const SceneObject*object,uint64_t allocation,const Scene**owner,uint64_t*actual_allocation){
 if(!live(d)||!body||!object||!d->manager->prepared)return NULL;
 MarvelProloguePhysicalCharacter*c=NULL;MarvelPrologueLayerItem i;
 for(size_t k=0;k<d->factory->wrapper_capacity;k++){
  MarvelProloguePhysicalData*w=d->factory->wrappers[k];
  if(!w||!w->character||&w->character->base!=body||&w->character->native.common.obj!=object)continue;
  if(c||!marvel_product_prologue_factory_read_item(d->factory,k,&i)||i.data!=w||i.body!=object||i.typed!=w->typed)return NULL;
  c=w->character;
 }
 if(!c||!c->base.body_present||!marvel_stage01_common_actor_is_live(&c->base))return NULL;
 const MarvelStage01NativeCommonActor*a=NULL;const Scene*s=NULL;uint64_t generation=0;
 if(!d->ops->read_actual_body_identity(d->ops->ctx,d,c,&a,&generation,&s)||a!=&c->base||!generation||(allocation&&generation!=allocation))return NULL;
 if(owner)*owner=s;if(actual_allocation)*actual_allocation=generation;return c;
}
static MarvelProloguePhysicalCharacter*ref(MarvelPrologueCharacterBodyDomain*d,const MarvelSourceCollisionBodyRef*r,const Scene**s){
 return r&&r->allocation?find(d,r->actual_body,r->object,r->allocation,s,NULL):NULL;
}
bool marvel_prologue_character_body_ref(MarvelPrologueCharacterBodyDomain*d,const MarvelProloguePhysicalCharacter*c,MarvelSourceCollisionBodyRef*out){
 uint64_t a=0;
 if(!out||!c||!live(d)||!d->ops->owns_visit(d->ops->ctx,d,MPCB_INVALIDATE)||find(d,&c->base,&c->native.common.obj,0,NULL,&a)!=c)return false;
 *out=(MarvelSourceCollisionBodyRef){(void*)&c->base,(SceneObject*)&c->native.common.obj,a};return true;
}
bool marvel_prologue_character_body_owns(void*u,const MarvelPrologueCollisionManager*m,const MarvelSourceCollisionBodyRef*r){
 MarvelPrologueCharacterBodyDomain*d=u;
 return live(d)&&d->manager==m&&ref(d,r,NULL);
}
bool marvel_prologue_character_body_read_cache(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceCollisionBodyState*out){
 MarvelPrologueCharacterBodyDomain*d=u;const Scene*s=NULL;
 if(!out||!live(d)||!d->ops->owns_visit(d->ops->ctx,d,MPCB_CACHE))return false;
 MarvelProloguePhysicalCharacter*c=ref(d,r,&s);if(!c)return false;
 Character*b=&c->native.common;
 *out=(MarvelSourceCollisionBodyState){.owner_scene=s,.mask=b->collisionMask,.type=b->collisionType,.enabled=b->bodyEnabled,.link_with_collided_objects=c->base.body_link_with_collided_objects};return true;
}
bool marvel_prologue_character_body_cleanup(void*u,const MarvelSourceCollisionBodyRef*r){
 MarvelPrologueCharacterBodyDomain*d=u;MarvelProloguePhysicalCharacter*c=ref(d,r,NULL);
 return c&&d->ops->owns_visit(d->ops->ctx,d,MPCB_CACHE)&&c->base.ops->visit(c->base.ops->ctx,&c->base,MARVEL_COMMON_BODY_LINK_CLEANUP,0,false)&&ref(d,r,NULL)==c;
}
static MarvelProloguePhysicalCharacter*test(void*u,const MarvelSourceCollisionBodyRef*r){
 MarvelPrologueCharacterBodyDomain*d=u;const Scene*s=NULL;
 if(!active(d))return NULL;
 MarvelProloguePhysicalCharacter*c=ref(d,r,&s);
 return c&&s==d->manager->scene&&c->native.common.scene==s?c:NULL;
}
bool marvel_prologue_character_body_read_pose(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyCollisionPose*out){
 MarvelProloguePhysicalCharacter*c=test(u,r);if(!c||!out)return false;
 MarvelStage01NativeCommonActor*a=&c->base;Character*b=&c->native.common;
 if(a->body_invalid_quadrant){
  if(!marvel_source_body_collision_quadrant(b->box,a->body_position,&a->body_quadrant_x,&a->body_quadrant_y))return false;
  a->body_invalid_quadrant=false;
 }
 *out=(MarvelSourceBodyCollisionPose){b->box,a->body_position,b->previousPos,a->body_quadrant_x,a->body_quadrant_y};
 return finite3(out->position)&&finite3(out->previous);
}
bool marvel_prologue_character_body_read_displacement(void*u,const MarvelSourceCollisionBodyRef*r,Vec3*out){
 MarvelProloguePhysicalCharacter*c=test(u,r);
 if(!out||!c||!finite3(c->base.body_position))return false;*out=c->base.body_position;return true;
}
/* Exact #13576: invalidQuadrant || Abs(old.X-new.X)>Single.Epsilon
   || Abs(old.Y-new.Y)>Single.Epsilon, then #17533 writes same backing.
   pendingBodyPos/stalePos/colIsStill are existing native carrier mirrors,
   not extra original coordinates. Do not invoke virtual owner setter here. */
static bool body_position_store(MarvelStage01NativeCommonActor*a,Vec3 p){
 if(!a||!a->character||!a->body_present||!finite3(p)||!finite3(a->body_position))return false;
 Character*b=a->character;
 if(fabsf(a->body_position.x-p.x)>FLT_TRUE_MIN||fabsf(a->body_position.y-p.y)>FLT_TRUE_MIN)a->body_invalid_quadrant=true;
 a->body_position=p;b->pendingBodyPos=p;b->stalePos=b->obj.pos;b->colIsStill=false;
 b->hasPendingBodyPos=!equal3(p,b->obj.pos);
 return true;
}
/* #13576 already writes the SAME original #17533 backing. The second
   direct #17533 store in #13540 is not a second motion/quad invalidation. */
static bool displacement_store_after_body(MarvelStage01NativeCommonActor*a,Vec3 p){
 if(!a||!a->character||!a->body_present||!finite3(p)||!equal3(a->body_position,p)||!equal3(a->character->pendingBodyPos,p))return false;
 a->body_position=p;a->character->pendingBodyPos=p;return true;
}
bool marvel_prologue_character_body_set_position(void*u,const MarvelSourceCollisionBodyRef*r,Vec3 p){
 MarvelProloguePhysicalCharacter*c=test(u,r);
 return c&&body_position_store(&c->base,p);
}
bool marvel_prologue_character_body_set_displacement(void*u,const MarvelSourceCollisionBodyRef*r,Vec3 p){
 MarvelProloguePhysicalCharacter*c=test(u,r);
 return c&&displacement_store_after_body(&c->base,p);
}
bool marvel_prologue_character_body_same_component(void*u,const MarvelSourceCollisionBodyRef*r,bool*out){
 MarvelPrologueCharacterBodyDomain*d=u;MarvelProloguePhysicalCharacter*c=test(u,r);const MarvelStage01NativeCommonActor*a=NULL;
 if(!out||!c||!d->ops->read_actual_owner_component(d->ops->ctx,d,c,&a))return false;
 *out=a==&c->base;return true;
}
bool marvel_prologue_character_body_set_owner_position(void*u,const MarvelSourceCollisionBodyRef*r,Vec3 p){
 MarvelPrologueCharacterBodyDomain*d=u;MarvelProloguePhysicalCharacter*c=test(u,r);
 return c&&finite3(p)&&d->ops->virtual_set_owner_position(d->ops->ctx,c,p)&&test(u,r)==c;
}
bool marvel_prologue_character_body_on_collision(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,bool*out){
 MarvelPrologueCharacterBodyDomain*d=u;MarvelProloguePhysicalCharacter*x=test(u,a),*y=test(u,b);
 return out&&x&&y&&d->ops->virtual_on_collision(d->ops->ctx,x,y,out);
}
static bool contact_read(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyContactState*out){
 MarvelProloguePhysicalCharacter*c=test(u,r);MarvelSourceBodyCollisionPose p;
 if(!out||!c||!marvel_prologue_character_body_read_pose(u,r,&p))return false;
 MarvelStage01NativeCommonActor*a=&c->base;Character*b=&c->native.common;if(a->collide_with_tiles>UINT16_MAX)return false;
 *out=(MarvelSourceBodyContactState){.pose=p,.correction=b->col.correction,.link_displacement=a->body_link_displacement,.type=b->collisionType,.playfield_type=a->body_playfield_type,.collide_with_tiles=(uint16_t)a->collide_with_tiles,.fell_thru=a->fell_thru,.fall_thru=a->fall_thru,.fallthrough_link=a->body_fallthrough_link,.can_go_up=a->body_can_go_up_through_fallthrough,.disable_x=a->body_disable_repulse_x,.disable_y=a->body_disable_repulse_y,.link_parent=a->body_link_parent!=NULL,.link_ignore=a->body_link_ignore,.link_with_collided_objects=a->body_link_with_collided_objects};return true;
}
static bool correction(void*u,const MarvelSourceCollisionBodyRef*r,Vec3 p){
 MarvelProloguePhysicalCharacter*c=test(u,r);if(!c||!finite3(p))return false;
 c->native.common.col.correction=p;c->native.common.colIsStill=false;return true;
}
static bool fell(void*u,const MarvelSourceCollisionBodyRef*r){MarvelProloguePhysicalCharacter*c=test(u,r);if(!c)return false;c->base.fell_thru=true;return true;}
static bool push(void*u,const MarvelSourceCollisionBodyRef*r,const MarvelSourceCollisionBodyRef*t){
 MarvelPrologueCharacterBodyDomain*d=u;MarvelProloguePhysicalCharacter*c=test(u,r),*other=test(u,t);
 if(!c||!other||!d->ops->virtual_has_collided(d->ops->ctx,c,other)||test(u,r)!=c||test(u,t)!=other)return false;
 c->base.body_pushed_against=*t;c->native.common.pushedAgainst=t->object;return true;
}
static bool contains(void*u,const MarvelSourceCollisionBodyRef*r,const MarvelSourceCollisionBodyRef*t,bool*out){
 MarvelPrologueCharacterBodyDomain*d=u;MarvelProloguePhysicalCharacter*c=test(u,r),*other=test(u,t);
 return out&&c&&other&&d->ops->contains_actual_link(d->ops->ctx,c,other,out);
}
static bool attach(void*u,const MarvelSourceCollisionBodyRef*r,const MarvelSourceCollisionBodyRef*t){
 MarvelPrologueCharacterBodyDomain*d=u;MarvelProloguePhysicalCharacter*c=test(u,r),*other=test(u,t);
 return c&&other&&!other->base.body_link_parent&&d->ops->attach_actual_link(d->ops->ctx,c,other)&&other->base.body_link_parent==&c->base;
}
static bool fallthrough(void*u,const MarvelSourceCollisionBodyRef*r){MarvelProloguePhysicalCharacter*c=test(u,r);if(!c)return false;c->base.body_fallthrough_link=true;return true;}
bool marvel_prologue_character_body_solve(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,Vec3*p,Vec3 d,bool y,bool*s,Vec3*cor,uint32_t*n){
 if(!test(u,a)||!test(u,b))return false;
 const MarvelSourceBodyContactOps ops={u,contact_read,correction,fell,push,contains,attach,fallthrough};
 return marvel_source_body_contact_solve(&ops,a,b,p,d,y,s,cor,n);
}
#endif
