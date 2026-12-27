#include "marvel_stage01_native_common_actor.h"
#include <math.h>
#include <limits.h>
#include <string.h>

static const Vec3 zero={0,0,0},one={1,1,1};
static bool finite3(Vec3 x)
{ return isfinite(x.x)&&isfinite(x.y)&&isfinite(x.z); }
static Vec3 add(Vec3 a,Vec3 b)
{ return (Vec3){a.x+b.x,a.y+b.y,a.z+b.z}; }
bool marvel_stage01_common_actor_is_live(const MarvelStage01NativeCommonActor *a)
{
    return a && a->bound && !a->failed && a->character && a->input && a->ops &&
        a->input->class_owner && a->character->cls==a->input->effective_class &&
        a->ops->owns_actual_actor && a->ops->owns_actual_actor(a->ops->ctx,a) &&
        marvel_stage01_native_animated_is_live(&a->animated);
}
static bool fail(MarvelStage01NativeCommonActor *a,const char *why)
{
    if (a&&!a->failed) {a->failed=true;if(a->ops&&a->ops->fault)a->ops->fault(a->ops->ctx,a,why);}
    return false;
}
static bool visit(MarvelStage01NativeCommonActor *a,MarvelStage01CommonVisit v,float dt,bool flag)
{
    return marvel_stage01_common_actor_is_live(a)&&a->ops->visit&&
        a->ops->visit(a->ops->ctx,a,v,dt,flag)&&marvel_stage01_common_actor_is_live(a);
}
static bool read_bool(MarvelStage01NativeCommonActor *a,MarvelStage01CommonBool which,bool *v)
{
    return marvel_stage01_common_actor_is_live(a)&&a->ops->read_bool&&
        a->ops->read_bool(a->ops->ctx,a,which,v);
}
static const MarvelCookedRoleField *field(const MarvelStage01NativeCommonActor *a,const char *owner,const char *name)
{
    const MarvelStage01CommonCharacterFields *s=a->input->fields;
    const MarvelCookedRoleField *f=NULL;
    if (!s || !s->read) return NULL;
    for (size_t i=0;i<s->count;++i) {
        const MarvelCookedRoleField *p=s->read(s->ctx,i);
        if (!p) return NULL;
        if (!p->depth&&!strcmp(p->owner,owner)&&!strcmp(p->name,name)) {
            if (f) return NULL;
            f=p;
        }
    }
    return f;
}
static bool text(const MarvelStage01NativeCommonActor *a,const char *owner,const char *name,MarvelCookedBytes *out)
{
    const MarvelCookedRoleField *f=field(a,owner,name);
    if (!f || f->kind!=MARVEL_ROLE_STRING || f->width!=1) return false;
    *out=f->value.text[0];return true;
}
static bool text_key(MarvelCookedBytes b,char *out,size_t cap)
{
    if (b.size>=cap || (b.size&&(!b.data||memchr(b.data,0,b.size)))) return false;
    if (b.size)memcpy(out,b.data,b.size);
    out[b.size]=0;return true;
}
static bool scalar(const MarvelStage01NativeCommonActor *a,const char *name,float *out)
{
    const MarvelCookedRoleField *f=field(a,"Character",name);
    if (!f || f->kind!=MARVEL_ROLE_F32 || f->width!=1 || !isfinite(f->value.floatv[0]))return false;
    *out=f->value.floatv[0];return true;
}
static bool integer(const MarvelStage01NativeCommonActor *a,const char *name,int32_t *out)
{
    const MarvelCookedRoleField *f=field(a,"Character",name);
    if (!f || f->kind!=MARVEL_ROLE_I32 || f->width!=1)return false;
    *out=f->value.intv[0];return true;
}
static bool flag(const MarvelStage01NativeCommonActor *a,const char *name,bool *out)
{
    const MarvelCookedRoleField *f=field(a,"Character",name);
    if (!f || f->kind!=MARVEL_ROLE_BOOL)return false;
    *out=f->value.flag;return true;
}
bool marvel_stage01_common_actor_bind(MarvelStage01NativeCommonActor *a,Character *c,
    const MarvelStage01NativeCommonActorInput *i,const MarvelStage01NativeCommonActorOps *o)
{
    if (!a||a->bound||!c||!c->cvt||!i||!i->animated||!i->fields||!i->class_owner||
        c->cls!=i->effective_class||!o||!o->animated||!o->owns_actual_actor||!o->read_bool||
        !o->visit||!o->add_original_states||!o->fault||c->obj.initialized)return false;
    *a=(MarvelStage01NativeCommonActor){.character=c,.input=i,.ops=o,.bound=true,
        .displacement_factor=1.f,.accel_factor=one,.max_speed_factor=one};
    if (!marvel_stage01_native_animated_bind(&a->animated,&c->obj,&c->anim,i->animated,o->animated) ||
        !marvel_stage01_common_actor_is_live(a)) return fail(a,"original Actor2d binding");
    MarvelCookedBytes equip;
    if (!text(a,"Character","EquipmentAnimationSet",&equip) || (!!equip.size!=!!i->equipment))return fail(a,"original equipment source binding");
    a->equip_present=!!i->equipment;
    c->hasEquip=a->equip_present;
    c->faceRightOnStart=i->animated->face_right_on_start;
    return true;
}
static bool body_set_position(MarvelStage01NativeCommonActor *a,Vec3 p)
{
    if (!a->body_present||!finite3(p))return false;
    Character *c=a->character;
    if (p.x!=a->body_position.x||p.y!=a->body_position.y)a->body_invalid_quadrant=true;
    a->body_position=p;
    /* Same actual native displacement carrier, not independent stand-in. */
    c->pendingBodyPos=p;c->hasPendingBodyPos=false;c->colIsStill=false;return true;
}
bool marvel_stage01_common_actor_set_body_position(MarvelStage01NativeCommonActor*a,Vec3 p)
{
    if(!marvel_stage01_common_actor_is_live(a)||!a->body_present||!body_set_position(a,p))return false;
    Character*c=a->character;
    /* RigidBody.SetPosition invalidates its quadrant as necessary, but
     * does not set GameObject2d.Position. Native original frame owner
     * consumes actual retained body position, not stock charCollide. */
    c->stalePos=c->obj.pos;
    c->hasPendingBodyPos=p.x!=c->obj.pos.x||p.y!=c->obj.pos.y||p.z!=c->obj.pos.z;
    return true;
}
bool marvel_stage01_common_actor_set_collision_mask(MarvelStage01NativeCommonActor*a,uint16_t mask)
{
    if(!marvel_stage01_common_actor_is_live(a)||!a->body_present)return false;
    a->character->collisionMask=mask;return true; /* actual plain setter */
}
bool marvel_stage01_common_actor_set_can_treat_pit_like_floor(MarvelStage01NativeCommonActor*a,bool value)
{
    if(!marvel_stage01_common_actor_is_live(a)||!a->body_present)return false;
    a->can_treat_pit_like_floor=value;return true; /* actual plain setter */
}
bool marvel_stage01_common_actor_set_body_moved_by_tick(MarvelStage01NativeCommonActor*a,bool v)
{if(!marvel_stage01_common_actor_is_live(a)||!a->body_present)return false;a->body_is_moved_by_tick=v;return true;}
bool marvel_stage01_common_actor_set_link_with_collided_objects(MarvelStage01NativeCommonActor*a,bool v)
{if(!marvel_stage01_common_actor_is_live(a)||!a->body_present)return false;a->body_link_with_collided_objects=v;return true;}
bool marvel_stage01_common_actor_set_disable_repulse(MarvelStage01NativeCommonActor*a,bool x,bool y)
{if(!marvel_stage01_common_actor_is_live(a)||!a->body_present)return false;a->body_disable_repulse_x=x;a->body_disable_repulse_y=y;return true;}
bool marvel_stage01_common_actor_body_fallthrough_tick(MarvelStage01NativeCommonActor*a)
{if(!marvel_stage01_common_actor_is_live(a)||!a->body_present)return false;a->fall_thru=a->fell_thru=false;return true;}
bool marvel_stage01_common_actor_body_post_tick(MarvelStage01NativeCommonActor*a,const CollisionMap*m)
{
    if(!marvel_stage01_common_actor_is_live(a)||!a->body_present)return false;
    Character*c=a->character;bool is3d;
    if(!a->body_is_moved_by_tick){c->previousPos=a->body_position;a->body_intermediate=a->body_position;}
    if(!read_bool(a,MARVEL_COMMON_IS_3D,&is3d))return false;
    if(is3d){
        if(!m||!c->scene||c->scene->map!=m)return false;
        /* Original collision rectangle Inflate(-1,-1), exact native
         * point/rectangle floor parity was verified on real Playfield. */
        BodyBox inner={c->box.x+1,c->box.y+1,c->box.w-2,c->box.h-2};
        if(inner.w<=0||inner.h<=0||!a->ops->read_active_point_floor)return false;
        float best=0.f,point;Vec3 p=a->body_position;
        if(inner.w>m->tileSize||inner.h>m->tileSize){
            Vec3 center={p.x+(float)(inner.x+inner.w/2),p.y+(float)(inner.y+inner.h/2),p.z};
            if(!a->ops->read_active_point_floor(a->ops->ctx,a,center,&best)||!isfinite(best))return false;
        }
        const float dx[]={(float)inner.x,(float)((int64_t)inner.x+inner.w-1),(float)inner.x,(float)((int64_t)inner.x+inner.w-1)};
        const float dy[]={(float)inner.y,(float)inner.y,(float)((int64_t)inner.y+inner.h-1),(float)((int64_t)inner.y+inner.h-1)};
        for(int i=0;i<4;i++){
            Vec3 corner={p.x+dx[i],p.y+dy[i],p.z};
            if(!a->ops->read_active_point_floor(a->ops->ctx,a,corner,&point)||!isfinite(point))return false;
            if(point>best)best=point;
        }
        c->floorHeight=fminf(best,p.z);
        a->floor_height_ignoring_pits=fmaxf(c->floorHeight,0);}
    return true;
}
bool marvel_stage01_common_actor_stop(MarvelStage01NativeCommonActor*a)
{
    if(!marvel_stage01_common_actor_is_live(a)||!a->initialized)return false;
    Character*c=a->character;
    /* Source Character.StopAnimation -> primary Animator2d.Stop,
     * then ordinary and equipment OverlayComponent.Stop(false).
     * The false branch preserves CanResume. */
    animatorStop(&c->anim);
    if(a->overlay_present)animatorStop(&c->overlay);
    if(a->equip_present)animatorStop(&c->equip);
    return true;
}
float marvel_source_displacement_update_speed(float dt,float speed,float acceleration,float deceleration,float maximum)
{
    /* Original ParisEngine Vector3Displacement.UpdateSpeed source. */
    bool over=fabsf(speed)>fabsf(maximum);
    float delta=speed>=maximum?(over?-fabsf(deceleration):acceleration):(over?fabsf(deceleration):acceleration);
    if(delta==0)return maximum;
    speed+=delta*dt;
    if((delta>0&&speed>maximum)||(delta<0&&speed<maximum))speed=maximum;
    return speed;
}
static Vec3 multiply3(Vec3 a,Vec3 b,float factor)
{return (Vec3){(a.x*factor)*b.x,(a.y*factor)*b.y,(a.z*factor)*b.z};}
bool marvel_stage01_common_actor_tick_body_displacement(MarvelStage01NativeCommonActor*a,float dt,bool moved_by_tick)
{
    if(!marvel_stage01_common_actor_is_live(a)||!a->body_present||!isfinite(dt)||dt<0)return false;
    Character*c=a->character;
    if(!c->bodyEnabled)return true;
    bool replicate;
    if(!read_bool(a,MARVEL_COMMON_CAN_REPLICATE,&replicate)||replicate)return false; /* exact local source scope */
    if(!finite3(a->body_position)||!finite3(c->speed)||!finite3(c->accel)||!finite3(c->maxSpeed)||
       !finite3(a->accel_factor)||!finite3(a->max_speed_factor)||!isfinite(a->displacement_factor))return false;
    if(moved_by_tick){c->previousPos=a->body_position;a->body_intermediate=a->body_position;}
    c->col.type=0;c->col.correction=zero;c->pushedAgainst=NULL;a->body_pushed_against=(MarvelSourceCollisionBodyRef){0};
    a->body_was_inside_pit=c->col.insidePit;c->col.insidePit=false;
    if(c->displacementEnabled){
        Vec3 acc=multiply3(c->accel,a->accel_factor,a->displacement_factor);
        Vec3 dec=multiply3(c->hasOverrideDecel?c->overrideDecel:c->accel,a->accel_factor,a->displacement_factor);
        c->speed=(Vec3){
            marvel_source_displacement_update_speed(dt,c->speed.x,acc.x,dec.x,c->maxSpeed.x),
            marvel_source_displacement_update_speed(dt,c->speed.y,acc.y,dec.y,c->maxSpeed.y),
            marvel_source_displacement_update_speed(dt,c->speed.z,acc.z,dec.z,c->maxSpeed.z)};
        if(c->speed.x||c->speed.y||c->speed.z){
            Vec3 step={c->speed.x*dt,c->speed.y*dt,c->speed.z*dt};
            Vec3 d=multiply3(step,a->max_speed_factor,a->displacement_factor);
            Vec3 p={a->body_position.x+d.x,a->body_position.y+d.y,a->body_position.z+d.z};
            if(!marvel_stage01_common_actor_set_body_position(a,p))return false;
            a->body_invalid_quadrant=true;
        }
    }
    if(c->affectedByPassiveSpeed&&(c->passiveSpeed.x||c->passiveSpeed.y||c->passiveSpeed.z)){
        Vec3 p={a->body_position.x+c->passiveSpeed.x*dt,a->body_position.y+c->passiveSpeed.y*dt,
            a->body_position.z+c->passiveSpeed.z*dt};
        if(!marvel_stage01_common_actor_set_body_position(a,p))return false;
        a->body_invalid_quadrant=true;c->passiveSpeed=zero;
    }
    if(a->gravity_modified){a->accel_factor=a->previous_gravity_accel_factor;a->max_speed_factor=a->previous_gravity_max_factor;a->gravity_modified=false;}
    c->colIsStill=false;return true;
}
bool marvel_stage01_common_actor_set_camera_follow_position(MarvelStage01NativeCommonActor*a,const Vec3*p)
{
    if(!marvel_stage01_common_actor_is_live(a)||(p&&!finite3(*p)))return false;
    a->camera_follow_position_present=p!=NULL;
    a->camera_follow_position=p?*p:zero;return true;
}
bool marvel_source_camera_collision(BodyBox box,Vec3 body,Vec3 follow,float floor_height,Rect bounds,
    int32_t mx,int32_t my,bool top_enabled,bool bottom_enabled,Vec3*out,Vec3*correction)
{
    if(!out||!correction||!finite3(body)||!finite3(follow)||!isfinite(floor_height)||
       fabsf(body.x)>INT_MAX/8.f||fabsf(body.y)>INT_MAX/8.f||fabsf(body.z)>INT_MAX/8.f||
       fabsf(follow.z)>INT_MAX/8.f)return false;
    float floor_z=fmaxf(0,floor_height);
    if(floor_z>=32767)floor_z=body.z;
    float y=body.y-floor_z-(follow.z-body.z);
    if(!isfinite(y)||fabsf(y)>INT_MAX/4.f)return false;
    int64_t left=(int64_t)bounds.x+mx,right=(int64_t)bounds.x+bounds.w-mx;
    int64_t top=(int64_t)bounds.y+my,bottom=(int64_t)bounds.y+bounds.h-my;
    int64_t box_left=(int64_t)(int)body.x+box.x,box_right=box_left+box.w,box_top=(int64_t)(int)y+box.y;
    if(left<INT_MIN||right>INT_MAX||top<INT_MIN||bottom>INT_MAX||
       box_left<INT_MIN||box_right>INT_MAX||box_top<INT_MIN||box_top>INT_MAX)return false;
    Vec3 moved={0,0,0};
    if(box_left<left){moved.x=(float)(left-box_left);body.x=floorf(body.x+moved.x);}
    else if(box_right>right){moved.x=(float)(right-box_right);body.x=floorf(body.x+moved.x);}
    if(box_top<top&&top_enabled){moved.y=(float)(top-box_top);body.y=floorf(body.y+moved.y);}
    else if(box_top>bottom&&bottom_enabled){moved.y=(float)(bottom-box_top);body.y=floorf(body.y+moved.y);}
    if(!finite3(body)||!finite3(moved))return false;
    *out=body;*correction=moved;return true;
}
bool marvel_stage01_common_actor_camera_collide(MarvelStage01NativeCommonActor*a,Rect bounds)
{
    if(!marvel_stage01_common_actor_is_live(a)||!a->body_present)return false;
    Character*c=a->character;c->col.camera=zero;
    if((c->collisionMask&1024u)!=1024u)return true;
    Vec3 follow=a->camera_follow_position_present?a->camera_follow_position:c->obj.pos,p,delta;
    int32_t mx=c->cameraMarginOverrideX>=0?c->cameraMarginOverrideX:c->cls->cameraMarginX;
    if(!marvel_source_camera_collision(c->box,a->body_position,follow,c->floorHeight,bounds,mx,a->body_camera_margin_y,
        c->collideWithCameraTop,c->collideWithCameraBottom,&p,&delta))return false;
    c->col.camera=delta;return marvel_stage01_common_actor_set_body_position(a,p);
}
static bool body_reset(MarvelStage01NativeCommonActor *a)
{
    Character *c=a->character;
    if (!a->body_present)return false;
    a->body_invalid_quadrant=true;
    c->previousPos=a->body_position;a->body_intermediate=a->body_position;
    a->fall_thru=a->fell_thru=false;c->col=(CollisionResult){0};c->colIsStill=false;
    a->body_is_moved_by_tick=true;a->body_link_with_collided_objects=false;a->body_link_parent=NULL;
    a->body_disable_repulse_x=a->body_disable_repulse_y=false;
    a->body_link_ignore=a->body_fallthrough_link=false;a->body_link_displacement=zero;
    if (!visit(a,MARVEL_COMMON_BODY_LINK_CLEANUP,0,false))return false;
    c->accel=c->speed=c->maxSpeed=zero;c->hasOverrideDecel=false;
    a->displacement_factor=1.f;a->accel_factor=a->max_speed_factor=one;a->gravity_modified=false;
    c->collideWithBoundaryX=c->collideWithBoundaryY=true;
    c->collideWithCameraTop=c->collideWithCameraBottom=true;
    c->pushedAgainst=NULL;a->body_pushed_against=(MarvelSourceCollisionBodyRef){0};c->affectedByPassiveSpeed=true;c->ignoreWalls=false;c->passiveSpeed=zero;
    return visit(a,MARVEL_COMMON_BODY_RESET_PREDICTION,0,false);
}
static bool create_body(MarvelStage01NativeCommonActor *a)
{
    Character *c=a->character;
    BodyBox box=c->cls->collisionBox;
    /* XNA Rectangle.IsEmpty iff all fields zero; do not manufacture a body
     * for source non-actors or silently drop a nonempty degenerate rect. */
    if (!(box.x||box.y||box.w||box.h) || a->body_present)return true;
    a->body_present=true;c->box=box;c->bodyEnabled=true;
    c->collisionMask=65535u;c->collisionType=0;a->collide_with_tiles=65535u;
    a->body_playfield_type=0;a->body_can_go_up_through_fallthrough=true;
    c->collideWithNoTiles=false;
    c->collideWithBoundaryX=c->collideWithBoundaryY=true;
    c->collideWithCameraTop=c->collideWithCameraBottom=true;
    c->pushedAgainst=NULL;a->body_pushed_against=(MarvelSourceCollisionBodyRef){0};
    a->body_position=zero;
    a->previous_gravity_accel_factor=a->previous_gravity_max_factor=one;
    /* #9062 after actual #13574 ctor and BodyComponent assignment,
       before original camera offset setters, Position and Reset. */
    if(a->ops->register_original_body_constructor&&!a->ops->register_original_body_constructor(a->ops->ctx,a))return false;
    c->cameraMarginOverrideX=c->cls->cameraMarginX;a->body_camera_margin_y=c->cls->cameraMarginY;
    /* Actor2d.CreateBody passes actual current Position then Reset. */
    return body_set_position(a,c->obj.pos)&&body_reset(a);
}
bool marvel_stage01_common_actor_set_body_playfield_type(MarvelStage01NativeCommonActor*a,uint16_t value)
{
    if(!marvel_stage01_common_actor_is_live(a)||!a->body_present)return false;
    a->body_playfield_type=value;return true; /* source setter simple field store */
}
bool marvel_stage01_common_actor_set_body_enabled(MarvelStage01NativeCommonActor *a,bool enabled)
{
    if (!marvel_stage01_common_actor_is_live(a)||!a->body_present)return false;
    const MarvelStage01NativeAnimatedOps *o=a->ops->animated;
    bool active;
    if (!o->active_collision_manager||!o->active_collision_manager(o->ctx,&active))return false;
    if (active&&(!a->ops->invalidate_rigid_body||!a->ops->invalidate_rigid_body(a->ops->ctx,a)||
        !o->invalidate_game_object||!o->invalidate_game_object(o->ctx,&a->character->obj)))return false;
    if (!enabled) {
        a->character->col.correction=zero;a->character->colIsStill=false;
        if (!visit(a,MARVEL_COMMON_BODY_LINK_CLEANUP,0,false))return false;
    }
    a->character->bodyEnabled=enabled;
    return true;
}
bool marvel_stage01_common_actor_set_active(MarvelStage01NativeCommonActor *a,bool active)
{
    if (!marvel_stage01_common_actor_is_live(a))return false;
    if (a->body_present) {
        if (active&&!a->character->obj.active&&!visit(a,MARVEL_COMMON_BODY_RESET_PREDICTION,0,true))return false;
        if (!marvel_stage01_common_actor_set_body_enabled(a,active))return false;
    }
    return marvel_stage01_native_animated_set_active(&a->animated,active);
}
bool marvel_stage01_common_actor_set_position(MarvelStage01NativeCommonActor *a,Vec3 p)
{
    if (!marvel_stage01_common_actor_is_live(a)||!finite3(p))return false;
    Character *c=a->character;
    a->animated.animation_offset=c->animOffset;
    if (!marvel_stage01_native_animated_set_position(&a->animated,p) ||
        (a->body_present&&!body_set_position(a,c->obj.pos)))return false;
    a->shadow_position=p; /* source ShadowRenderer object constructed by Character ctor */
    if (!a->body_present)a->shadow_floor=0.f;
    else if (c->bodyEnabled)a->shadow_floor=c->floorHeight;
    else if (!a->ops->read_active_point_floor ||
        !a->ops->read_active_point_floor(a->ops->ctx,a,p,&a->shadow_floor))return false;
    if (!isfinite(a->shadow_floor))return false;
    if (a->overlay_present)a->overlay_position=add(add(c->obj.pos,c->animOffset),c->overlayOffset);
    if (a->equip_present)a->equipment_position=add(c->obj.pos,c->animOffset);
    return true;
}
bool marvel_stage01_common_actor_set_initial_position(MarvelStage01NativeCommonActor *a,Vec3 p)
{
    if (!marvel_stage01_common_actor_is_live(a)||!finite3(p))return false;
    a->character->obj.initialPos=p;return true;
}
bool marvel_stage01_common_actor_set_visible(MarvelStage01NativeCommonActor *a,bool value)
{
    if (!marvel_stage01_common_actor_is_live(a))return false;
    Character *c=a->character;
    c->visible=c->anim.visible=value;
    if(!visit(a,MARVEL_COMMON_SHADOW_TOGGLE,0,value))return false;
    if (a->overlay_present)c->overlay.visible=!c->overlay.paused&&value;
    if (a->equip_present)c->equip.visible=!c->equip.paused&&value;
    return true;
}
bool marvel_stage01_common_actor_play(MarvelStage01NativeCommonActor *a,const char *name,bool keep,float speed)
{
    if (!marvel_stage01_common_actor_is_live(a)||!name)return false;
    Character *c=a->character;char flip[256];const char *use=name;
    size_t n=strlen(name);
    if (c->obj.flipped&&n+4<sizeof flip) {
        memcpy(flip,name,n);memcpy(flip+n,"flip",5);
        if (animFind(c->anim.set,flip)>=0)use=flip;
    }
    if (!marvel_stage01_native_animated_play(&a->animated,use,keep,speed))return false;
    return !a->equip_present||(a->ops->equipment_play&&a->ops->equipment_play(a->ops->ctx,a,use,keep,speed));
}
bool marvel_stage01_common_actor_set_flipped(MarvelStage01NativeCommonActor *a,bool flipped)
{
    if (!marvel_stage01_common_actor_is_live(a))return false;
    Character *c=a->character;
    if (c->anim.set&&c->obj.flipped!=flipped) {
        const char *name=animatorName(&c->anim);char candidate[256];size_t n=strlen(name);
        if (flipped) {
            if (n+4>=sizeof candidate)return false;
            memcpy(candidate,name,n);memcpy(candidate+n,"flip",5);
            if (animFind(c->anim.set,candidate)>=0 &&
                !marvel_stage01_common_actor_play(a,candidate,true,c->anim.playSpeed))return false;
        } else if (n>4&&!strcmp(name+n-4,"flip")) {
            if (n>=sizeof candidate)return false;
            memcpy(candidate,name,n-4);candidate[n-4]=0;
            if (animFind(c->anim.set,candidate)>=0 &&
                !marvel_stage01_common_actor_play(a,candidate,true,c->anim.playSpeed))return false;
        }
    }
    if (!marvel_stage01_native_animated_set_flipped(&a->animated,flipped))return false;
    a->overlay_flipped=flipped;
    return true;
}

static bool overlay_gate(void *ctx,const Animator *n,bool *enabled)
{
    MarvelStage01NativeCommonActor *a=ctx;
    return marvel_stage01_common_actor_is_live(a)&&a->ops->overlay_gate&&
        (n==&a->character->overlay||n==&a->character->equip)&&a->ops->overlay_gate(a->ops->ctx,a,n,enabled);
}
static bool overlay_can_deliver(void *ctx,const Animator *n,const AnimSet *origin,uint32_t kind,int32_t type,const char *exact)
{
    MarvelStage01NativeCommonActor *a=ctx;
    return marvel_stage01_common_actor_is_live(a)&&a->ops->overlay_can_deliver&&
        (n==&a->character->overlay||n==&a->character->equip)&&
        a->ops->overlay_can_deliver(a->ops->ctx,a,n,origin,kind,type,exact);
}
#ifdef TMNX_MARVEL_STATIC_SOUND_ID
static bool overlay_qualify_sound(void *ctx,const Animator *n,const AnimSet *origin,const char *exact)
{
    MarvelStage01NativeCommonActor *a=ctx;
    return marvel_stage01_common_actor_is_live(a)&&a->ops->overlay_qualify_sound&&n&&origin&&exact&&*exact&&
        (n==&a->character->overlay||n==&a->character->equip)&&n->set==origin&&
        a->ops->overlay_qualify_sound(a->ops->ctx,a,n,origin,exact);
}
#endif
static bool overlay_deliver(void *ctx,const Animator *n,const AnimSet *origin,uint32_t kind,int32_t type,const char *exact)
{
    MarvelStage01NativeCommonActor *a=ctx;
    return overlay_can_deliver(ctx,n,origin,kind,type,exact)&&a->ops->overlay_deliver&&
        a->ops->overlay_deliver(a->ops->ctx,a,n,origin,kind,type,exact);
}
static bool overlay_event_fault(MarvelStage01NativeCommonActor *a)
{
    Character *c=a->character;
    return (a->overlay_present&&animatorMarvelMessageFault(&c->overlay))||
        (a->equip_present&&animatorMarvelMessageFault(&c->equip));
}
static bool component_list(MarvelStage01NativeCommonActor *a,MarvelStage01CommonComponentPhase phase,float dt)
{
    const MarvelStage01NativeCommonActorOps *o=a->ops;
    size_t count;
    if (!o->read_component_count||!o->read_component||!o->read_component_count(o->ctx,a,&count))return false;
    Character *c=a->character;
    unsigned overlay_seen=0;
    for (size_t i=0;i<count;++i) {
        const void *p=NULL;bool is_overlay=false;
        if (!o->read_component(o->ctx,a,i,&p,&is_overlay)||!p)return false;
        if (is_overlay) {
            if (!a->overlay_present||overlay_seen++||p!=&c->overlay)return false;
            /* Native embedded Animator is the actual overlay component's
             * renderer. Original OverlayComponent.Init calls Animator.Init
             * on same loaded source; shared AnimationData already initialized. */
            switch(phase) {
            case MARVEL_COMMON_COMPONENT_INIT:
                c->overlay.visible=true;c->overlay.reversed=false;c->overlay.audioOff=false;break;
            case MARVEL_COMMON_COMPONENT_RESET:
                animatorReset(&c->overlay);animatorStop(&c->overlay);
                a->overlay_can_resume=false;a->overlay_track_owner=true;a->overlay_priority=-.0001f;break;
            case MARVEL_COMMON_COMPONENT_TICK:
                if (c->anim.visible)animatorTick(&c->overlay,dt);
                break;
            case MARVEL_COMMON_COMPONENT_POSTTICK:
                if (a->overlay_track_owner) {
                    a->overlay_flipped=c->obj.flipped;
                    a->overlay_position=add(add(c->obj.pos,c->animOffset),c->overlayOffset);
                }
                break;
            case MARVEL_COMMON_COMPONENT_POSTRESET:case MARVEL_COMMON_COMPONENT_PRETICK:break; /* source inherited empty */
            default:return false;
            }
        } else if (!o->component_visit||!o->component_visit(o->ctx,a,p,phase,dt))return false;
        if (overlay_event_fault(a)||!marvel_stage01_common_actor_is_live(a))return false;
    }
    return overlay_seen==(unsigned)a->overlay_present;
}
static bool typed_clips(MarvelStage01NativeCommonActor *a)
{
    static const char *const names[]={"IdleAnim","RunAnim","TurnAnim","JumpApexAnim","JumpDownAnim","JumpUpAnim",
        "LandAnim","HitstunAnim","HitstunFlyingAnim","StaggerAnim","KnockdownAscendingAnim",
        "KnockdownDescendingAnim","KnockdownBounceAnim","GetUpAnim","DownAnim","KOAnim"};
    for (size_t i=0;i<sizeof names/sizeof names[0];++i) {
        MarvelCookedBytes b;char key[128];
        if (!text(a,"Character",names[i],&b)||!text_key(b,key,sizeof key))return false;
        /* Original AnimationID.set_Source binds even an empty/missing ID.
         * Never replay a clip at Init or use native index0 as fallback. */
        a->clips[i]=b.size?animFind(a->character->anim.set,key):-2;
    }
    return true;
}
static bool pool(MarvelStage01NativeCommonActor *a,const char *name)
{
    MarvelCookedBytes key;
    return text(a,"Character",name,&key)&&(!key.size||
        (a->ops->add_original_pool&&a->ops->add_original_pool(a->ops->ctx,a,key,5,true)));
}
bool marvel_stage01_common_actor_init(MarvelStage01NativeCommonActor *a)
{
    if (!marvel_stage01_common_actor_is_live(a)||a->initialized||a->character->obj.initialized)return false;
    Character *c=a->character;
    if (!create_body(a))return fail(a,"Actor2d.CreateBody");
    c->state=STATE_NONE;c->stateChanged=false;
    if (!a->ops->add_original_states(a->ops->ctx,a,&a->state_count)||a->state_count>255||
        !marvel_stage01_native_animated_init(&a->animated))return fail(a,"Actor2d.Init/AnimatedGameObject.Init");
    if (!read_bool(a,MARVEL_COMMON_HAS_OVERLAY,&a->overlay_present))return fail(a,"Character.HasOverlay");
    if (a->overlay_present) {
        animatorInit(&c->overlay,c->anim.set);
        if (!a->ops->add_overlay_component||!a->ops->add_overlay_component(a->ops->ctx,a,&c->overlay))
            return fail(a,"Character.AddComponent overlay");
    }
    if (a->equip_present)animatorInit(&c->equip,a->input->equipment);
    if (!visit(a,a->input->source_has_indexed_shader?MARVEL_COMMON_FLASH_CONSTRUCT_INDEXED:MARVEL_COMMON_FLASH_CONSTRUCT_STANDARD,0,false)||
        !visit(a,MARVEL_COMMON_FLASH_PULSE_SLOW,0,false)||
        !visit(a,MARVEL_COMMON_FLASH_PULSE_REGEN,0,false)||
        !visit(a,MARVEL_COMMON_FLASH_PULSE_STAGGER,0,false)||!typed_clips(a))return fail(a,"original Character.Init flash and clip binding");
    if (a->overlay_present||a->equip_present) {
        a->overlay_messages=(AnimMarvelMessageOps){.ctx=a,.gate=overlay_gate,.canDeliver=overlay_can_deliver,.deliver=overlay_deliver
#ifdef TMNX_MARVEL_STATIC_SOUND_ID
            ,.qualifySoundId=a->ops->overlay_qualify_sound?overlay_qualify_sound:NULL
#endif
        };
        /* Same actual source typed receiver on the real primary overlay and
         * equipment Animator. v3 is accepted only for actual source-proven
         * type with no custom messages; source owner still owns data. */
        if (a->overlay_present&&c->overlay.set->marvelClipMeta&&
            !animatorBindMarvelMessages(&c->overlay,&a->overlay_messages))return fail(a,"original overlay messages");
        if (a->equip_present&&c->equip.set->marvelClipMeta&&
            !animatorBindMarvelMessages(&c->equip,&a->overlay_messages))return fail(a,"original equipment messages");
    }
    /* DamageTaker.Setup and Freezable.Setup store this actual Character/body;
     * both native components already own the same explicit embedded fields.
     * ShakableSimple.Setup likewise. Source SetupPushback uses actual factor. */
    c->pbSpeedFactor=c->cls->pushbackSpeedFactor;
    if (!read_bool(a,MARVEL_COMMON_HAS_SHADOW,&a->shadow_present)||
        !a->ops->read_effective_shadow_type||!a->ops->read_effective_shadow_type(a->ops->ctx,a,&a->shadow_type)||
        !visit(a,MARVEL_COMMON_SHADOW_INIT,0,a->shadow_present)||
        !read_bool(a,MARVEL_COMMON_HAS_EQUIPMENT_SHADOW,&a->equip_shadow_present)||
        (a->equip_shadow_present&&!visit(a,MARVEL_COMMON_EQUIP_SHADOW_INIT,0,true)))return fail(a,"original ShadowRenderer.Init");
    bool editor;
    if (!a->ops->animated->read_editor||!a->ops->animated->read_editor(a->ops->animated->ctx,&editor)||
        !read_bool(a,MARVEL_COMMON_HAS_TRAIL,&a->trail_present))return fail(a,"source editor/trail");
    if (!editor) {
        if ((a->trail_present&&!visit(a,MARVEL_COMMON_TRAIL_INIT,0,a->input->source_has_indexed_shader))||
            !visit(a,MARVEL_COMMON_FLASH_INIT,0,false)||
            (a->equip_present&&(!a->ops->equipment_visit||
                !a->ops->equipment_visit(a->ops->ctx,a,MARVEL_COMMON_COMPONENT_INIT,0)))||
            !pool(a,"DeathFXPath")||!pool(a,"PreDeathFXPath")||!pool(a,"HealthRegenFXPath"))
            return fail(a,"original Character.Init global resources");
    }
    if (!component_list(a,MARVEL_COMMON_COMPONENT_INIT,0))return fail(a,"original Character.Components.Init");
    a->initialized=true;
    return true;
}

static bool set_paused(MarvelStage01NativeCommonActor *a,bool paused)
{
    Character *c=a->character;c->anim.paused=paused;
    if (a->overlay_present&&c->overlay.visible)c->overlay.paused=paused;
    if (a->equip_present&&c->equip.visible)c->equip.paused=paused;
    /* Character.set_Paused additionally enumerates all actual additional
     * OverlayComponent subclasses, regardless of visibility. */
    if (a->overlay_present)c->overlay.paused=paused;
    return visit(a,MARVEL_COMMON_SOURCE_PAUSED_OVERLAYS,0,paused);
}
static bool stop_freeze(MarvelStage01NativeCommonActor *a)
{
    Character *c=a->character;
    c->freezeTimer=0.f;c->waitingForFreezableFrame=false;
    if (!set_paused(a,false))return false;
    if (a->body_present)c->displacementEnabled=true;
    return read_bool(a,MARVEL_COMMON_CAN_REPLICATE,&a->freezable_wants_replication);
}
static bool damage_reset(MarvelStage01NativeCommonActor *a)
{
    Character *c=a->character;bool reset,external;
    if (!read_bool(a,MARVEL_COMMON_RESET_HP,&reset)||!a->ops->has_external_health_stat||
        !a->ops->has_external_health_stat(a->ops->ctx,a,&external))return false;
    if (external) {
        /* Source HealthStat reference may outlive current PlayerInfo.
         * Reset operates the actual retained old fixed HeroInfo stat,
         * not a guessed initial HP or new participant. */
        if (!visit(a,MARVEL_COMMON_SOURCE_HEALTH_STAT_RESET,0,reset))return false;
    } else {
        /* Source HealthStat.set_MinHP(0) clamps actual HP, then optional
         * HP=MaxHP. Native Character stores exactly this basic stat. */
        if (c->maxHP<0)return false;
        c->minHP=0;
        if(c->hp<0)c->hp=0;
        if(c->hp>c->maxHP)c->hp=c->maxHP;
        if(reset)c->hp=c->maxHP;
    }
    c->canBeHurt=true;c->isInvulnerable=false;c->blinkAccumulatedTime=0.f;
    return true;
}
static bool body_gravity(MarvelStage01NativeCommonActor *a)
{
    if (!a->body_present)return true;
    float accel,max;
    if (!a->ops->read_gravity||!a->ops->read_gravity(a->ops->ctx,a,&accel,&max)||
        !isfinite(accel)||!isfinite(max))return false;
    a->character->speed=zero;a->character->accel=(Vec3){0,0,accel};a->character->maxSpeed=(Vec3){0,0,max};
    return true;
}
bool marvel_stage01_common_actor_reset(MarvelStage01NativeCommonActor *a)
{
    if (!marvel_stage01_common_actor_is_live(a)||!a->initialized)return false;
    Character *c=a->character;
    /* Actor2d.Reset calls source AnimatedGameObject.Reset, then separate
     * second facing setter and real RigidBody.Reset/Enabled/Position. */
    if (!marvel_stage01_native_animated_reset(&a->animated))return fail(a,"original AnimatedGameObject.Reset");
    c->visible=a->animated.master_visibility;c->invisibleFromBlinking=a->animated.invisible_from_blinking;
    c->timeOffGround=0.f;
    if (!marvel_stage01_common_actor_set_flipped(a,!a->input->animated->face_right_on_start))
        return fail(a,"original Actor2d.Reset facing");
    if (a->body_present) {
        if (!body_reset(a)||!marvel_stage01_common_actor_set_body_enabled(a,c->obj.startActive))
            return fail(a,"original Actor2d.Reset body");
        a->fall_thru=false;
        if (!body_set_position(a,c->obj.pos))return false;
        c->displacementEnabled=true;
    }
    if (!component_list(a,MARVEL_COMMON_COMPONENT_RESET,0))return fail(a,"original Character component Reset");
    c->cameraCollisionsEnabledBeforeHit=-1; /* original nullable bool absent */
    if (!visit(a,MARVEL_COMMON_STATUS_RESET,0,false)||
        (a->trail_present&&!visit(a,MARVEL_COMMON_TRAIL_RESET,0,false)))return fail(a,"original status/trail Reset");
    if (a->overlay_present)animatorStop(&c->overlay); /* original Stop(false), retain CanResume state */
    if (a->equip_present&&(!a->ops->equipment_visit||
        !a->ops->equipment_visit(a->ops->ctx,a,MARVEL_COMMON_COMPONENT_RESET,0)))return false;
    if (a->equip_present)animatorStop(&c->equip);
    c->equipmentVulnerable=true;c->canCurrentlyBeFrozen=true;
    if (!a->ops->read_effective_shadow_type||!a->ops->read_effective_shadow_type(a->ops->ctx,a,&a->shadow_type)||
        !visit(a,MARVEL_COMMON_SHADOW_RESET,0,false)||
        !read_bool(a,MARVEL_COMMON_HAS_SHADOW,&a->shadow_present))return false;
    c->shadowVisible=a->shadow_present;
    if (a->equip_shadow_present&&!visit(a,MARVEL_COMMON_EQUIP_SHADOW_RESET,0,c->shadowVisible))return false;
    c->currentAttack=NULL;c->currentAttackDamage.valid=false;c->currentBodyAttack=NULL;
    c->currentBodyAttackDamage.valid=false;
    /* Source current grab detection DamageInfo has its own actual retained
     * common state, separate from native TMNT PokeAttack/Trigger fields. */
    a->source_grab_detection_damage=NULL;
    if (!damage_reset(a)||!stop_freeze(a))return fail(a,"original DamageTaker/Freezable.Reset");
    c->freezeIgnoreTimer=0.f;a->freezable_just_started=false;
    c->pbDir=c->pbInitialSpeed=c->pbLastPosition=zero;
    c->pbImpulse=(Impulse){0,0};c->pbInstigator=NULL;
    c->pbIsMirrored=c->pbCheckForMirror=c->pbWaitFrameForMirror=false;c->pbDecelOverrideTimer=0.f;
    /* Source ShakableSimple.StopShake clears actual owner animation offset. */
    c->shakeTimer=0.f;c->animOffset=zero;c->shakeDir=0.f;
    a->animated.animation_offset=zero;
    c->attackState=ATTACK_STATE_NONE;
    c->pendingHit.valid=c->currentHit.valid=c->instantaneousHit.valid=false;
    c->hasStartedHitReaction=false;c->isKnockdownHitPaused=false;
    c->customKnockdownHorizontal=c->customKnockdownVertical=(Impulse){0,0};
    c->hasCustomKnockdownImpulses=false;c->knockdownPostRecoveryIgnoreTimer=0.f;c->hasBounced=false;
    c->canDoDamage=true;c->hasArmor=false;
    a->reinforced_max_hp=a->reinforced_hp=0;
    a->reinforced_repair_threshold=a->reinforced_repair_count=0;
    a->reinforced_repair_limit=a->reinforced_repair_timer=0.f;
    c->isArmorActive=true;c->turningAround=false;a->attack_alternate_counter=0;c->lastAttacker=NULL;
    c->thrownHorizontalImpulse=c->thrownVerticalImpulse=c->thrownDepthImpulse=(Impulse){0,0};
    c->grabInstigator=NULL;a->last_grab_instigator=a->stagger_instigator=NULL;
    if (!visit(a,MARVEL_COMMON_SOURCE_GRAB_TARGET_CLEAR,0,false)||
        !visit(a,MARVEL_COMMON_SOURCE_SYNC_TARGET_CLEAR,0,false))return false;
    c->grabTarget=NULL;c->syncedReactionInstigator=c->syncedReactionTarget=NULL;
    c->isThrownByOpponent=false;a->source_can_friendly_fire=false;c->reactionDamage.valid=false;
    c->canBeMovedByClientAttack=true;c->wasStateInterrupted=false;
    a->slow_fx=a->cosmic_hold_fx=a->burn_fx=NULL;
    if (!body_gravity(a))return false;
    bool editor,is_player,regen;
    if (!a->ops->animated->read_editor||!a->ops->animated->read_editor(a->ops->animated->ctx,&editor))return false;
    if (!editor) {
        if (!visit(a,MARVEL_COMMON_FLASH_RESET,0,false))return false;
        if (a->equip_present&&!a->ops->equipment_visit(a->ops->ctx,a,MARVEL_COMMON_COMPONENT_RESET,0))return false;
    }
    /* Original second editor getter and IPlayer test. */
    if (!a->ops->animated->read_editor(a->ops->animated->ctx,&editor)||
        !read_bool(a,MARVEL_COMMON_IS_PLAYER,&is_player)||!flag(a,"EnableHealthRegen",&regen))return false;
    if (!editor&&!is_player&&regen) {
        int32_t amount;float interval;MarvelCookedBytes key;
        if (!integer(a,"HealthRegenAmount",&amount))return false;
        if (amount>0) {
            if (!scalar(a,"HealthRegenInterval",&interval))return false;
            if (interval>0.f) {
                if (!text(a,"Character","HealthRegenFXPath",&key))return false;
                if (key.size) {a->regen_timer=0.f;if(!visit(a,MARVEL_COMMON_STATUS_REGEN_ADD,0,false))return false;}
            }
        }
    }
    a->cosmic_damage_timer=0.f;a->cosmic_damage_hits=0;
    a->residual_cosmic_damage=a->burn_instigator=a->residual_burn_damage=NULL;
    if (c->anim.set&&a->input->source_has_indexed_shader) {
        int32_t palette;
        if (!integer(a,"ShaderPaletteIndex",&palette)||!a->ops->apply_palette||
            !a->ops->apply_palette(a->ops->ctx,a,palette))return false;
    }
    a->last_packet_attack_id=0;return marvel_stage01_common_actor_is_live(a);
}
bool marvel_stage01_common_actor_post_reset(MarvelStage01NativeCommonActor *a)
{
    if (!marvel_stage01_common_actor_is_live(a)||!a->initialized)return false;
    /* Original GameObject2d.PostReset is an exact empty method. Actual
     * Character.PostReset then visits original ordered components. */
    return component_list(a,MARVEL_COMMON_COMPONENT_POSTRESET,0);
}

static bool same_room(const MarvelStage01NativeCommonActor *a)
{
    uint64_t life;
    if (!marvel_stage01_common_actor_is_live(a)||!a->initialized)return false;
    const Character *c=a->character;
    return c->scene&&!c->obj.disposed&&c->scene->nativeMembership&&
        sceneNativeMembershipRead(c->scene->nativeMembership,c->scene,&c->obj,&life);
}
static bool towards_floor(MarvelStage01NativeCommonActor *a,bool *towards)
{
    Character *c=a->character;
    if (!c->scene||!a->body_present||!c->displacementEnabled){*towards=true;return true;}
    bool is3d;
    if (!read_bool(a,MARVEL_COMMON_IS_3D,&is3d))return false;
    *towards=is3d?c->speed.z<=0.f:-c->speed.y<=0.f;return true;
}
bool marvel_stage01_common_actor_is_on_ground(MarvelStage01NativeCommonActor *a,bool *ground)
{
    bool towards;
    if (!ground||!marvel_stage01_common_actor_is_live(a)||!towards_floor(a,&towards))return false;
    *ground=a->character->timeOffGround<=.03f&&towards;return true;
}
static bool update_ground(MarvelStage01NativeCommonActor *a,float dt)
{
    Character *c=a->character;
    if (!a->body_present||!c->displacementEnabled||!c->scene)return true;
    bool is3d,towards;
    if (!read_bool(a,MARVEL_COMMON_IS_3D,&is3d))return false;
    float correction=is3d?c->col.correction.z:c->col.correction.y;
    if (correction<0.f&&!a->fall_thru) {
        if (!towards_floor(a,&towards))return false;
        if (towards){c->timeOffGround=0.f;return true;}
    }
    c->timeOffGround+=dt;return true;
}
static bool tick_damage(MarvelStage01NativeCommonActor *a,float dt)
{
    Character *c=a->character;
    if (c->isInvulnerable&&c->invulnerabilityTimer>0.f) {
        c->invulnerabilityTimer-=dt;
        if (c->invulnerabilityTimer<=0.f) {
            c->isInvulnerable=false;
            c->invisibleFromBlinking=a->animated.invisible_from_blinking=false;
        } else if (c->blinkWhenInvulnerable) {
            c->blinkAccumulatedTime+=dt;
            float frequency;
            if (!a->ops->read_blink_frequency||!a->ops->read_blink_frequency(a->ops->ctx,&frequency)||
                !isfinite(frequency)||frequency<=0.f)return false;
            if (c->blinkAccumulatedTime>frequency) {
                c->blinkAccumulatedTime-=frequency;
                c->invisibleFromBlinking=!c->invisibleFromBlinking;
                a->animated.invisible_from_blinking=c->invisibleFromBlinking;
            }
        }
    }
    return true;
}
static bool tick_freezable(MarvelStage01NativeCommonActor *a,float dt)
{
    Character *c=a->character;
    a->freezable_just_started=false;
    if(c->freezeTimer>0.f) {
        c->freezeTimer-=dt;
        if(c->freezeTimer<=0.f&&!stop_freeze(a))return false;
    }
    if(c->freezeIgnoreTimer>0.f)c->freezeIgnoreTimer-=dt;
    if(c->waitingForFreezableFrame) {
        const AnimSet *set=c->anim.set;
        if (!set||!set->hdr||c->anim.anim<0||c->anim.anim>=set->hdr->animCount)return false;
        uint32_t frame=animatorFrame(&c->anim);
        if(frame>=set->hdr->frameCount)return false;
        if ((set->frames[frame].flags&TANM_FRAME_FREEZABLE)||
            !(set->anims[c->anim.anim].flags&TANM_ANIM_FREEZE_ON_ALLOWED)) {
            if(!set_paused(a,true))return false;
            c->waitingForFreezableFrame=false;
        }
    }
    return true;
}
static bool update_turn(MarvelStage01NativeCommonActor *a)
{
    Character *c=a->character;
    const char *turn=c->cls->turnAnim;
    if (!*turn)return true;
    bool is_turn=!strcmp(animatorName(&c->anim),turn);
    if(c->turningAround&&!is_turn) {c->turningAround=false;return true;}
    if(c->anim.finished&&is_turn) {
        if(c->turningAround) {
            if(!marvel_stage01_common_actor_set_flipped(a,!c->obj.flipped))return false;
            c->turningAround=false;
        }
        return marvel_stage01_common_actor_play(a,c->cvt->idleAnim(c),false,1.f);
    }
    return true;
}
static bool source_state(MarvelStage01NativeCommonActor *a,int phase,float dt)
{
    uint8_t state=a->character->state;
    if (state==STATE_NONE)return true;
    return state<a->state_count&&a->ops->run_state&&a->ops->run_state(a->ops->ctx,a,state,phase,dt);
}
bool marvel_stage01_common_actor_pre_tick(MarvelStage01NativeCommonActor *a)
{
    if(!same_room(a))return false;
    /* GameObject2d.PreTick actual empty, FSM.PreTick resets change only
     * without CanChangeBetweenTicks, then original component order. */
    if(!a->character->canChangeBetweenTicks)a->character->stateChanged=false;
    return component_list(a,MARVEL_COMMON_COMPONENT_PRETICK,0);
}
bool marvel_stage01_common_actor_tick(MarvelStage01NativeCommonActor *a,float dt)
{
    if(!same_room(a)||!isfinite(dt)||dt<0.f)return false;
    Character *c=a->character;
    bool shadow,toggle;
    if(!read_bool(a,MARVEL_COMMON_HAS_SHADOW,&shadow))return false;
    if(shadow&&c->anim.visible!=c->shadowVisible) {
        if(!read_bool(a,MARVEL_COMMON_CAN_TOGGLE_SHADOW,&toggle))return false;
        if(toggle&&!visit(a,MARVEL_COMMON_SHADOW_TOGGLE,0,c->anim.visible))return false; /* exact ToggleShadow(false spawn flag) */
    }
    if(!visit(a,MARVEL_COMMON_DELAYED_MESSAGES,0,false)||
        !marvel_stage01_common_actor_is_on_ground(a,&c->previouslyOnGround)||
        (a->trail_present&&c->freezeTimer<=0.f&&!visit(a,MARVEL_COMMON_TRAIL_TICK,dt,false))||
        !visit(a,MARVEL_COMMON_FLASH_TICK,dt,false)||
        (a->equip_present&&(!a->ops->equipment_visit||
            !a->ops->equipment_visit(a->ops->ctx,a,MARVEL_COMMON_COMPONENT_TICK,dt))))return fail(a,"original Character.Tick prefix");
    if(c->knockdownPostRecoveryIgnoreTimer>0.f)c->knockdownPostRecoveryIgnoreTimer-=dt;
    if(a->quick_hit_timer>0.f)a->quick_hit_timer-=dt;
    if(!update_ground(a,dt)||!component_list(a,MARVEL_COMMON_COMPONENT_TICK,dt)||
        !marvel_stage01_native_animated_tick(&a->animated,dt)||!source_state(a,STEP_TICK,dt))
        return fail(a,"original Actor2d/FSM.Tick");
    if(a->body_present&&!read_bool(a,MARVEL_COMMON_IS_DESPAWNING,&a->body_ignore_replicated_enable))return false;
    if(!tick_damage(a,dt)||!tick_freezable(a,dt))return fail(a,"original DamageTaker/Freezable.Tick");
    float old=c->pbDecelOverrideTimer;c->pbDecelOverrideTimer-=dt;
    if(old>0.f&&c->pbDecelOverrideTimer<=0.f)c->hasOverrideDecel=false;
    if(c->pbCheckForMirror&&c->pbInstigator&&c->canBePushedBack&&
        !visit(a,MARVEL_COMMON_PUSHBACK_MIRROR_TICK,dt,false))return false;
    if(c->shakeTimer>0.f&&!visit(a,MARVEL_COMMON_SHAKE_TICK,dt,false))return false;
    if(!visit(a,MARVEL_COMMON_SHADOW_TICK,dt,false)||
        (a->equip_shadow_present&&!visit(a,MARVEL_COMMON_EQUIP_SHADOW_TICK,dt,false))||
        !visit(a,MARVEL_COMMON_STATUS_TICK,dt,false)||!update_turn(a)||
        !visit(a,MARVEL_COMMON_UPDATE_REINFORCED_ARMOR,dt,false))return fail(a,"original Character.Tick suffix");
    return same_room(a);
}
bool marvel_stage01_common_actor_post_tick(MarvelStage01NativeCommonActor *a,float dt)
{
    if(!same_room(a)||!isfinite(dt)||dt<0.f)return false;
    Character *c=a->character;
    if(!marvel_stage01_native_animated_post_tick(&a->animated)||
        !source_state(a,STEP_POSTTICK,dt))return false;
    c->canChangeBetweenTicks=false;
    if(a->body_present&&c->bodyEnabled) {
        /* Native physics may leave its actual physical result pending;
         * apply source virtual Position setter once after FSM.PostTick. */
        Vec3 v=c->obj.pos;
        if (c->hasPendingBodyPos&&v.x==c->stalePos.x&&v.y==c->stalePos.y&&v.z==c->stalePos.z)v=c->pendingBodyPos;
        if(!a->ops->animated->set_position||
            !a->ops->animated->set_position(a->ops->animated->ctx,&a->animated,v))return false;
    }
    a->overlay_flipped=c->obj.flipped;
    if(a->body_present&&c->col.correction.z<0.f&&c->speed.z<0.f)c->speed.z=0.f;
    if(!visit(a,MARVEL_COMMON_VALIDATE_GRAB,dt,false))return false;
    bool hop;
    if(!read_bool(a,MARVEL_COMMON_CAN_STEP_HOP,&hop))return false;
    if(hop&&a->body_present) {
        float step,max;
        if(!c->scene->map)return false;
        /* Native existing Character.DetectStep matches actual source
         * PlayfieldCollisionType, Y-first edge scan and point floor. */
        if(charDetectStep(c,c->scene,&step)) {
            if(!a->ops->read_hop_max||!a->ops->read_hop_max(a->ops->ctx,&max)||!isfinite(max))return false;
            if(c->obj.pos.z+max>=step) {
                Vec3 p=c->obj.pos;p.z=step;
                if(!a->ops->animated->set_position(a->ops->animated->ctx,&a->animated,p))return false;
            }
        }
    }
    bool thrown;
    if(!read_bool(a,MARVEL_COMMON_IS_IN_STATE_THROWN,&thrown))return false;
    if(!thrown)c->syncedReactionInstigator=NULL;
    return component_list(a,MARVEL_COMMON_COMPONENT_POSTTICK,dt)&&
        visit(a,MARVEL_COMMON_SHADOW_POSTTICK,dt,false)&&same_room(a);
}
