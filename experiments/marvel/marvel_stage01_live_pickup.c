#include "marvel_stage01_live_pickup.h"
#include "character.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
_Static_assert(offsetof(MarvelStage01LivePickup,native)==0&&offsetof(Pickup,obj)==0,"real native Pickup");
static const Vec3 zero={0,0,0};
static bool fail(MarvelStage01LivePickup *p)
{ if(p){p->failed=true;if(p->ops&&p->ops->fault)p->ops->fault(p->ops->ctx,p);}return false; }
static bool live(const MarvelStage01LivePickup *p)
{
    return p&&!p->failed&&p->admitted&&p->room&&p->room->scene==p->native.scene&&p->ops&&
        p->native.obj.index>=0&&p->native.obj.index<p->native.scene->objectCount&&
        p->native.scene->objects[p->native.obj.index]==&p->native.obj&&p->native.obj.kind==OBJ_PICKUP&&
        p->ops->owns_actual(p->ops->ctx,p);
}
bool marvel_stage01_live_pickup_matches(const MarvelStage01LivePickup *p,const SceneObject *o)
{ return live(p)&&o==&p->native.obj&&p->base.bound&&p->base.object==o&&p->base.animator==&p->native.anim; }
static const MarvelCookedRoleField *field(const MarvelStage01LivePickup *p,const char *owner,const char *name,
    MarvelCookedRoleValueKind kind)
{
    const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(p->room->plan->catalog,
        p->room->plan->catalog->objects+p->join->source_ordinal,owner,name);
    return f&&f->kind==kind&&f->width==1?f:NULL;
}
static bool exact_clip(const AnimSet *set,MarvelCookedBytes key,int *out)
{
    if(!key.size){*out=-1;return true;}
    if(!set||!set->hdr||!set->anims)return false;
    for(size_t i=0;i<set->hdr->animCount;++i){
        const char *name=animString(set,set->anims[i].name);
        if(name&&strlen(name)==key.size&&!memcmp(name,key.data,key.size)){*out=(int)i;return true;}
    }
    return false;
}
static bool body_reset(MarvelStage01LivePickup *p)
{
    Pickup *n=&p->native;
    n->previousPos=p->body_position;n->col=(CollisionResult){0};n->speed=n->accel=n->maxSpeed=n->passiveSpeed=zero;
    return p->ops->reset_body(p->ops->ctx,p);
}
static void reset(SceneObject *o,Scene *scene)
{
    MarvelStage01LivePickup *p=(MarvelStage01LivePickup *)o;Pickup *n=&p->native;
    if(!live(p)||n->scene!=scene||!p->initialized||!marvel_stage01_native_animated_reset(&p->base)){fail(p);return;}
    p->time_off_ground=0;
    if(!p->base.ops->set_flipped||!p->base.ops->set_flipped(p->base.ops->ctx,&p->base,!p->animated.face_right_on_start)){
        fail(p);return;
    }
    if(p->body_present){
        if(!body_reset(p)||!p->ops->set_body_enabled(p->ops->ctx,p,n->obj.startActive)){fail(p);return;}
        n->bodyEnabled=n->obj.startActive;p->body_position=n->obj.pos;
    }
    /* Actual Pickup.Reset fields (disable-until-landing is not assigned). */
    n->pickupDisabled=false;n->isAnonymous=false;n->flashIdleTimer=0;n->shook=false;
    n->shakeTimer=n->shakeDirection=0;n->targetPlayer=NULL;p->secondary_target=NULL;n->hasApplied=false;
    if(p->body_present){
        float accel=0,max=0;
        if(p->use_gravity&&(!p->ops->read_gravity(p->ops->ctx,&accel,&max)||!isfinite(accel)||!isfinite(max))){
            fail(p);return;
        }
        n->accel=(Vec3){0,0,accel};n->maxSpeed=(Vec3){0,0,max};
        p->collide_with_tiles=129u;p->collision_mask&=~1024u;
    }
    if(p->has_shadow&&!p->ops->shadow_reset(p->ops->ctx,p)){fail(p);return;}
    /* Original FSM.SetState(Idle) chooses authored Idle ID, not PlayAnimation. */
    n->state=0;n->stateChanged=true;
    if(p->idle_clip>=0)animatorSetAnim(&n->anim,p->idle_clip);
    if(animatorMarvelMessageFault(&n->anim)){fail(p);return;}
    if(p->source.type==MARVEL_COOKED_STAGE_CUBE_PICKUP){
        bool all=false,editor=false;p->cube_force_timer=0;
        if(!p->ops->cube_all_unlocked(p->ops->ctx,p,&all)||
           (all&&!p->ops->editor(p->ops->ctx,&editor))||
           (all&&!editor&&(!p->base.ops->set_active||!p->base.ops->set_active(p->base.ops->ctx,&p->base,false)))){
            fail(p);return;
        }
    }
    p->reset_done=true;
}
static void pre(SceneObject *o,Scene *scene)
{
    MarvelStage01LivePickup *p=(MarvelStage01LivePickup *)o;
    if(!live(p)||scene!=p->native.scene||!p->reset_done||!p->ops->fsm_pre_tick(p->ops->ctx,p))fail(p);
}
static void tick(SceneObject *o,Scene *scene,float dt)
{
    MarvelStage01LivePickup *p=(MarvelStage01LivePickup *)o;
    if(!live(p)||scene!=p->native.scene||!p->reset_done||!isfinite(dt)||dt<0||
       !marvel_stage01_native_animated_tick(&p->base,dt)||!p->ops->fsm_tick(p->ops->ctx,p,dt)||
       (p->has_shadow&&!p->ops->shadow_tick(p->ops->ctx,p,dt)))fail(p);
}
static void post(SceneObject *o,Scene *scene,float dt)
{
    MarvelStage01LivePickup *p=(MarvelStage01LivePickup *)o;Pickup *n=&p->native;
    if(!live(p)||scene!=n->scene||!p->reset_done||
       !marvel_stage01_native_animated_post_tick(&p->base)||!p->ops->fsm_post_tick(p->ops->ctx,p,dt)||
       (p->body_present&&n->bodyEnabled&&(!p->base.ops->set_position||!p->base.ops->set_position(p->base.ops->ctx,&p->base,p->body_position)))){
        fail(p);return;
    }
    if(p->body_present&&n->col.correction.z<0&&n->speed.z<0)n->speed.z=0;
    if(p->has_shadow&&!p->ops->shadow_post_tick(p->ops->ctx,p,dt))fail(p);
}
static void message(SceneObject *o,Scene *scene,SceneObject *sender,int type,const void *param)
{
    MarvelStage01LivePickup *p=(MarvelStage01LivePickup *)o;
    if(!live(p)||scene!=p->native.scene||!p->initialized||!p->ops->message(p->ops->ctx,p,sender,type,param))fail(p);
}
static const ObjectVT vt={.reset=reset,.preTick=pre,.tick=tick,.postTick=post,.message=message};
bool marvel_stage01_live_pickup_construct(MarvelStage01LivePickup *p,MarvelStage01RoomOwner *room,
    const MarvelStage01ActorJoin *j,const LvlObject *row,const MarvelStage01LivePickupOps *ops,SceneObject **out)
{
    if(!p||p->admitted||p->failed||!room||!room->scene||room->scene->started||!j||!row||!out||
       j->native_kind!=OBJ_PICKUP||row->kind!=LVL_OBJ_OTHER||row->data!=-1||!ops||!ops->ctx||
       !ops->prepare_actual||!ops->owns_actual||!ops->create_body||!ops->reset_body||!ops->set_body_enabled||
       !ops->active_map||!ops->fsm_init||!ops->add_states||!ops->fsm_pre_tick||!ops->fsm_tick||!ops->fsm_post_tick||
       !ops->shadow_init||!ops->shadow_reset||!ops->shadow_tick||!ops->shadow_post_tick||!ops->read_gravity||
       !ops->cube_all_unlocked||!ops->editor||!ops->message||!ops->fault)return false;
    if(!marvel_stage01_gameplay_role_source(room->plan->catalog,j->source_ordinal,&p->source)||
       memcmp(j->source_guid.identity,p->source.guid.identity,16)||
       (p->source.type!=MARVEL_COOKED_STAGE_HEALTH_PICKUP&&p->source.type!=MARVEL_COOKED_STAGE_ENERGY_PICKUP&&
        p->source.type!=MARVEL_COOKED_STAGE_CUBE_PICKUP))return false;
    p->room=room;p->join=j;p->native_row=row;p->ops=ops;
    const MarvelCookedRoleField *grav=field(p,"Pickup","UseGravity",MARVEL_ROLE_BOOL);
    const MarvelCookedRoleField *shadow=field(p,"Pickup","HasShadow",MARVEL_ROLE_BOOL);
    const MarvelCookedRoleField *stype=field(p,"Pickup","ShadowType",MARVEL_ROLE_I32);
    const MarvelCookedRoleField *cx=field(p,"Actor2d","CollisionCameraBoundsOffsetHorizontal",MARVEL_ROLE_I32);
    const MarvelCookedRoleField *cy=field(p,"Actor2d","CollisionCameraBoundsOffsetVertical",MARVEL_ROLE_I32);
    if(!grav||!shadow||!stype||!cx||!cy)return fail(p);
    p->use_gravity=grav->value.flag;p->has_shadow=shadow->value.flag;p->shadow_type=stype->value.intv[0];
    p->camera_x=cx->value.intv[0];p->camera_y=cy->value.intv[0];
    Pickup *n=&p->native;n->scene=room->scene;
    n->obj=(SceneObject){.vt=&vt,.kind=OBJ_PICKUP,.name=row->name,.startActive=row->startActive,
       .active=row->startActive,.pos={row->pos[0],row->pos[1],row->pos[2]},.initialPos={row->pos[0],row->pos[1],row->pos[2]}};
    if(!ops->prepare_actual(ops->ctx,p)||!p->animated_ops||
       memcmp(p->animated.prefix.id.identity,p->source.guid.identity,16)||
       p->animated.animator_key.size!=p->source.animator.size||
       memcmp(p->animated.animator_key.data,p->source.animator.data,p->source.animator.size)||
       n->obj.vt!=&vt||n->obj.initialized||n->obj.kind!=OBJ_PICKUP||n->data)return fail(p);
    Scene *s=n->scene;
    if(s->objectCount>=SCENE_MAX_OBJECTS||s->levelCount>=SCENE_MAX_OBJECTS)return fail(p);
    const int count=s->objectCount,level=s->levelCount;sceneAdd(s,&n->obj);
    p->admitted=s->objectCount==count+1&&s->levelCount==level+1&&s->objects[count]==&n->obj&&s->level[level]==&n->obj;
    if(!p->admitted||!marvel_stage01_native_animated_bind(&p->base,&n->obj,&n->anim,&p->animated,p->animated_ops)||!live(p))return fail(p);
    *out=&n->obj;return true;
}
bool marvel_stage01_live_pickup_init(MarvelStage01LivePickup *p)
{
    if(!live(p)||p->initialized||p->native.obj.initialized)return fail(p);
    Pickup *n=&p->native;
    /* Actor2d.CreateBody before FSM.Init and virtual AddStates. */
    p->body_present=true;p->body_position=n->obj.pos;p->collision_type=0;
    p->collision_mask=p->collide_with_tiles=65535u;n->bodyEnabled=true;
    if(!p->ops->create_body(p->ops->ctx,p)||!body_reset(p)||!p->ops->fsm_init(p->ops->ctx,p)||
       !p->ops->add_states(p->ops->ctx,p)||!marvel_stage01_native_animated_init(&p->base)||
       !exact_clip(p->animated.anim_data,p->source.idle,&p->idle_clip)||
       !exact_clip(p->animated.anim_data,p->source.collect,&p->collect_clip)||
       (p->has_shadow&&!p->ops->shadow_init(p->ops->ctx,p))||!n->obj.initialized)return fail(p);
    p->initialized=true;return live(p);
}
bool marvel_stage01_live_pickup_move(MarvelStage01LivePickup *p,float dt)
{
    if(!live(p)||!p->reset_done||!isfinite(dt)||dt<0)return fail(p);
    Pickup *n=&p->native;const CollisionMap *map=NULL;
    if(!p->ops->active_map(p->ops->ctx,p,&map)||!map||map!=n->scene->map||
       p->collision_type!=0||p->collide_with_tiles!=129u||(p->collision_mask&1024u))return fail(p);
    if(!n->bodyEnabled)return true;
    bool displaced=n->speed.x||n->speed.y||n->speed.z||n->accel.x||n->accel.y||n->accel.z||
        n->maxSpeed.x||n->maxSpeed.y||n->maxSpeed.z;
    Vec3 moved=p->body_position;n->previousPos=p->body_position;
    if(displaced){
        n->speed.x=charUpdateSpeed(dt,n->speed.x,n->accel.x,n->accel.x,n->maxSpeed.x);
        n->speed.y=charUpdateSpeed(dt,n->speed.y,n->accel.y,n->accel.y,n->maxSpeed.y);
        n->speed.z=charUpdateSpeed(dt,n->speed.z,n->accel.z,n->accel.z,n->maxSpeed.z);
        moved.x+=n->speed.x*dt;moved.y+=n->speed.y*dt;moved.z+=n->speed.z*dt;
    }
    moved.x+=n->passiveSpeed.x*dt;moved.y+=n->passiveSpeed.y*dt;moved.z+=n->passiveSpeed.z*dt;n->passiveSpeed=zero;
    if(displaced){
        BodyBox box={(int)p->source.body_box.x,(int)p->source.body_box.y,(int)p->source.body_box.w,(int)p->source.body_box.h};
        n->col=(CollisionResult){0};physicsSetBodySpeed(n->speed);
        Vec3 r=physicsCollideEx(map,box,p->body_position,moved,true,true,&n->col);
        p->body_position=physicsCollideEx(map,box,r,r,true,true,&n->col);
        physicsSetBodySpeed(zero);
        n->floorHeight=physicsBodyFloorHeight(map,box,p->body_position);
        if(n->col.hasPassiveSpeed)n->passiveSpeed=n->col.passiveSpeed;
    }else p->body_position=moved;
    return (isfinite(p->body_position.x)&&isfinite(p->body_position.y)&&isfinite(p->body_position.z))||fail(p);
}
