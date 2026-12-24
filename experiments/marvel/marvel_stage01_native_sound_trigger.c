#include "marvel_stage01_native_sound_trigger.h"
#include "character.h"
#include <math.h>
#include <string.h>
#include <stddef.h>
_Static_assert(offsetof(MarvelStage01NativeSoundTrigger,obj)==0,"native base first");
_Static_assert(COL_TRIGGER==16 && COL_PLAYER==2,"original collision bits");
static const MarvelCookedRoleField *field(const MarvelStage01TypedCatalog *c,const MarvelStage01TypedActor *a,
    const char *o,const char *n,MarvelCookedRoleValueKind k,size_t width)
{
    const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(c,a,o,n);
    return f&&f->kind==k&&f->width==width?f:NULL;
}
bool marvel_stage01_sound_trigger_source(const MarvelStage01TypedCatalog *c,size_t i,
    MarvelStage01SoundTriggerSource *out)
{
    if(!c||!out||c->staged||!c->objects||!c->fields||!c->accepted_scene.data||i>=c->object_count)return false;
    const MarvelStage01TypedActor *a=c->objects+i;
    if(a->is_texture||a->type!=MARVEL_COOKED_STAGE_SOUND_TRIGGER||a->field_count!=5||
       !marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.SoundTriggerReadWriter"))return false;
    const MarvelCookedRoleField *targets=field(c,a,"Trigger","Targets",MARVEL_ROLE_LIST_COUNT,0);
    const MarvelCookedRoleField *once=field(c,a,"Trigger","TriggerOnce",MARVEL_ROLE_BOOL,1);
    const MarvelCookedRoleField *zone=field(c,a,"Trigger","Zone",MARVEL_ROLE_I32,4);
    const MarvelCookedRoleField *sound=field(c,a,"SoundTrigger","PlaySound",MARVEL_ROLE_STRING,1);
    const MarvelCookedRoleField *by=field(c,a,"SoundTrigger","TriggeredBy",MARVEL_ROLE_STRING,1);
    if(!targets||targets->value.count||!once||once->value.flag||!zone||zone->value.intv[2]<=0||
       zone->value.intv[3]<=0||!sound||!sound->value.text[0].data||!sound->value.text[0].size||
       !by||by->value.text[0].size)return false;
    *out=(MarvelStage01SoundTriggerSource){.source_ordinal=i,.guid=a->common.id,
          .zone={zone->value.intv[0],zone->value.intv[1],zone->value.intv[2],zone->value.intv[3]},
          .sound=sound->value.text[0]};
    return true;
}
static bool qualify(void *ctx,uint64_t tx,const MarvelStage01TypedActor *a,const MarvelStage01PlacedRoleEmission *r)
{
    const MarvelStage01PlacedWriter *w=ctx;
    MarvelStage01SoundTriggerSource s;
    return w&&w->conversion==tx&&a&&r&&marvel_stage01_sound_trigger_source(w->catalog,
        (size_t)(a-w->catalog->objects),&s)&&!strcmp(r->carrier_type,"SoundTrigger")&&
        r->packed_kind==LVL_OBJ_OTHER&&r->packed_data==-1&&r->native_kind==OBJ_MARVEL_SOUND_TRIGGER&&
        !r->flags&&r->box.x==s.zone.x&&r->box.y==s.zone.y&&r->box.w==s.zone.w&&r->box.h==s.zone.h;
}
bool marvel_stage01_emit_native_sound_trigger(MarvelStage01PlacedWriter *w,size_t i)
{
    MarvelStage01SoundTriggerSource s;
    if(!w||!marvel_stage01_sound_trigger_source(w->catalog,i,&s))return false;
    const MarvelStage01PlacedRoleEmission r={.carrier_type="SoundTrigger",.packed_kind=LVL_OBJ_OTHER,
        .packed_data=-1,.native_kind=OBJ_MARVEL_SOUND_TRIGGER,.box=s.zone};
    return marvel_stage01_emit_placed_row(w,i,&r,qualify,w);
}
static bool row_matches(const MarvelStage01TypedCatalog *c,size_t i,const LvlObject *r,
                         MarvelStage01SoundTriggerSource *s)
{
    if(!r||!marvel_stage01_sound_trigger_source(c,i,s))return false;
    const MarvelCookedObjectPrefix *a=&c->objects[i].common;
    return memchr(r->type,0,sizeof r->type)&&!strcmp(r->type,"SoundTrigger")&&
        memchr(r->name,0,sizeof r->name)&&marvel_cooked_string_equals(a->name,r->name)&&
        r->kind==LVL_OBJ_OTHER&&r->data==-1&&!r->flags&&
        (r->startActive==0||r->startActive==1)&&a->starts_active==(r->startActive!=0)&&
        r->box.x==s->zone.x&&r->box.y==s->zone.y&&r->box.w==s->zone.w&&r->box.h==s->zone.h&&
        r->pos[0]==a->x&&r->pos[1]==a->y&&r->pos[2]==a->z;
}
static bool member_now(const MarvelStage01NativeSoundTrigger *t,const Scene *s)
{
    return t&&s&&t->scene==s&&t->admitted&&!t->failed&&!t->obj.disposed&&
        !t->obj.pooled&&!t->obj.transient&&t->obj.index>=0&&t->obj.index<s->objectCount&&
        s->objects[t->obj.index]==&t->obj;
}
bool marvel_stage01_native_sound_trigger_set_position(MarvelStage01NativeSoundTrigger*t,Vec3 p)
{
    if(!t||!t->rigid.constructed||!isfinite(p.x)||!isfinite(p.y)||!isfinite(p.z))return false;
    /* Original Trigger.set_Position calls base source setter, then
     * actual separate RigidBody.set_Position (lazy quadrant only XY). */
    if(t->obj.pos.x!=p.x||t->obj.pos.y!=p.y||t->obj.pos.z!=p.z){t->obj.pos=p;t->rigid.dirty=true;}
    if(!t->obj.initialized)t->obj.initialPos=p;
    if(fabsf(t->rigid.position.x-p.x)>0x1p-149f||fabsf(t->rigid.position.y-p.y)>0x1p-149f)t->rigid.invalid_quadrant=true;
    t->rigid.position=p;return true;
}
static bool enabled(MarvelStage01NativeSoundTrigger*t,bool value)
{
    const MarvelStage01SoundBodyLifecycleOps*o=t->ops->body_lifecycle;
    if(o&&(!o->invalidate_actual||!o->invalidate_actual(o->ctx,t)))return false;
    if(!value){
        t->rigid.correction=(Vec3){0};
        if(o){if(!o->cleanup_actual_links||!o->cleanup_actual_links(o->ctx,t))return false;}
        else if(t->rigid.linked_children)return false;
    }
    t->body_enabled=value;return true;
}
static void reset(SceneObject *o,Scene *s)
{
    MarvelStage01NativeSoundTrigger *t=(MarvelStage01NativeSoundTrigger *)o;
    if(!member_now(t,s)||!t->original_init_done||!t->rigid.constructed){t->failed=true;return;}
    /* Exact original Trigger.Reset: Enabled(true) setter before type/
     * mask/tile plain stores, then GameObject2d.Reset with derived
     * Trigger Active and Position virtuals. No RigidBody.Reset call. */
    if(!enabled(t,true)){t->failed=true;return;}
    t->body_type=COL_TRIGGER;t->body_mask=COL_PLAYER;t->collide_with_tiles=0;
    MarvelStage01PlainRoleBase*b=&t->original_base;
    b->has_focus=true;b->activate_by_visibility=false;
    sceneInvalidate(s,o);if(s->nativeMembership&&s->nativeMembership->fault){t->failed=true;return;}o->active=o->startActive;
    if(!enabled(t,o->active)){t->failed=true;return;}
    o->flipped=false;b->force_network_sync=false;o->link=NULL;b->link_type=0;b->render_override_count=0;b->hits_processed_count=0;
    b->hand_off_timer=0;b->hand_off_reason=0;
    if(!marvel_stage01_native_sound_trigger_set_position(t,o->initialPos))t->failed=true;
}
static void tick(SceneObject *o,Scene *s,float dt)
{
    MarvelStage01NativeSoundTrigger *t=(MarvelStage01NativeSoundTrigger *)o;
    if(!member_now(t,s)||!t->original_init_done){t->failed=true;return;}
    if(t->cooldown>0)t->cooldown-=dt;
}
static const ObjectVT vt={.reset=reset,.tick=tick};
bool marvel_stage01_native_sound_trigger_admit(MarvelStage01NativeSoundTrigger *t,Scene *s,
    const MarvelStage01TypedCatalog *c,size_t i,const LvlObject *row,const MarvelStage01SoundOps *ops)
{
    MarvelStage01SoundTriggerSource source;
    if(!t||!s||s->started||t->admitted||t->scene||t->failed||!ops||!ops->ctx||!ops->play_original_sound||
       s->objectCount<0||s->objectCount>=SCENE_MAX_OBJECTS||s->levelCount<0||s->levelCount>=SCENE_MAX_OBJECTS||
       !row_matches(c,i,row,&source))return false;
    int index=s->objectCount,level=s->levelCount;
    *t=(MarvelStage01NativeSoundTrigger){.obj={.vt=&vt,.kind=OBJ_MARVEL_SOUND_TRIGGER,.name=row->name,
        .active=row->startActive,.startActive=row->startActive,
        .pos={row->pos[0],row->pos[1],row->pos[2]},.initialPos={row->pos[0],row->pos[1],row->pos[2]}},
        .scene=s,.catalog=c,.native_row=row,.source=source,.ops=ops};
    sceneAdd(s,&t->obj);
    t->admitted=s->objectCount==index+1&&s->levelCount==level+1&&s->objects[index]==&t->obj&&
        s->level[level]==&t->obj&&t->obj.index==index;
    t->failed=!t->admitted;return t->admitted;
}
bool marvel_stage01_native_sound_trigger_base_init(void *ctx,SceneObject*o)
{
    if(!o||o->kind!=OBJ_MARVEL_SOUND_TRIGGER)return false;
    MarvelStage01NativeSoundTrigger*t=(MarvelStage01NativeSoundTrigger*)o;
    return member_now(t,ctx)&&marvel_stage01_plain_role_base_init(o,&t->original_base);
}
bool marvel_stage01_native_sound_trigger_init(MarvelStage01NativeSoundTrigger *t,
    bool (*base)(void *,SceneObject *),void *ctx)
{
    if(!t||!member_now(t,t->scene)||t->obj.initialized||t->original_init_done||!base||!ctx)return false;
    /* Actual RigidBody constructor before base Init: enabled, default
     * mask/tile=65535, type0. Empty target cleanup inert. */
    t->body_enabled=true;t->body_mask=UINT16_MAX;t->collide_with_tiles=UINT16_MAX;t->body_type=0;
    t->rigid=(MarvelStage01SoundRigidState){.constructed=true,.can_go_up=true};
    if(!marvel_stage01_native_sound_trigger_set_position(t,t->obj.pos)){t->failed=true;return false;}
    const MarvelStage01SoundBodyLifecycleOps*o=t->ops->body_lifecycle;
    if(o&&(!o->construct_actual||!o->construct_actual(o->ctx,t))){t->failed=true;return false;}
    if(!base(ctx,&t->obj)||!member_now(t,t->scene)||!t->obj.initialized||!t->original_base.has_focus){t->failed=true;return false;}
    t->original_init_done=true;return true;
}
bool marvel_stage01_native_sound_trigger_member(const MarvelStage01NativeSoundTrigger *t,const Scene *s,
    const MarvelSceneIdentityOwner *ids,MarvelSceneIdentity id)
{
    SceneObject *actual=NULL;MarvelStage01SoundTriggerSource src;
    return member_now(t,s)&&t->obj.vt==&vt&&ids&&ids->scene==s&&
        row_matches(t->catalog,t->source.source_ordinal,t->native_row,&src)&&
        !memcmp(src.guid.identity,t->source.guid.identity,sizeof src.guid.identity)&&
        src.zone.x==t->source.zone.x&&src.zone.y==t->source.zone.y&&
        src.zone.w==t->source.zone.w&&src.zone.h==t->source.zone.h&&
        src.sound.data==t->source.sound.data&&src.sound.size==t->source.sound.size&&
        marvel_scene_identity_resolve(ids,id,&actual)&&actual==&t->obj;
}
static bool overlap(float a,float wa,float b,float wb)
{
    const float half_a=wa/2.0f,half_b=wb/2.0f;
    return fabsf((a+half_a)-(b+half_b)) < fabsf(half_a)+fabsf(half_b);
}
bool marvel_stage01_sound_trigger_overlap(const MarvelStage01NativeSoundTrigger *t,
                                           const SceneObject *o,Rect b)
{
    if(!t||!o||b.w<=0||b.h<=0)return false;
    Rect z=t->source.zone;
    return overlap(t->obj.pos.x+(float)z.x,(float)z.w,o->pos.x+(float)b.x,(float)b.w)&&
        overlap(t->obj.pos.y+(float)z.y,(float)z.h,o->pos.y+(float)b.y,(float)b.h);
}
static bool identity(const MarvelSceneIdentityOwner *ids,SceneObject *o,MarvelSceneIdentity *out)
{
    if(!ids||!ids->slots||!o||!out)return false;
    for(size_t i=0;i<ids->capacity;++i)if(ids->slots[i].body==o) {
        SceneObject *actual=NULL;MarvelSceneIdentity id=ids->slots[i].id;
        if(!id||!marvel_scene_identity_resolve(ids,id,&actual)||actual!=o)return false;
        *out=id;return true;
    }
    return false;
}
/* Actual source TestBodyCollisions tests each body-mask twice (Y then X).
 * This stationary non-solid trigger has neither movement nor repulsion,
 * calls Trigger.OnCollision and returns false. Current native contact
 * phase is after actual character movement / before attack collision. */
static bool sound_contact_phase(void *opaque,Scene *s)
{
    MarvelStage01SoundScene *owner=opaque;
    if(!owner||owner->failed||owner->scene!=s||!owner->ops||!owner->ids)return false;
    for(int i=0;i<s->objectCount;++i) {
        SceneObject *o=s->objects[i];
        if(o->kind!=OBJ_MARVEL_SOUND_TRIGGER)continue;
        MarvelSceneIdentity id=0;
        MarvelStage01NativeSoundTrigger *t=(MarvelStage01NativeSoundTrigger *)o;
        if(!identity(owner->ids,o,&id)||!marvel_stage01_native_sound_trigger_member(t,s,owner->ids,id)||
           !t->original_init_done||t->ops!=owner->ops||t->body_type!=COL_TRIGGER||
           t->body_mask!=COL_PLAYER||t->collide_with_tiles!=0)goto fail;
        t->body_enabled=o->active; /* native active setter drives source override */
        if(!t->body_enabled)continue;
        for(int axis=0;axis<2;++axis)
            for(int k=0;k<s->objectCount;++k) {
                SceneObject *other=s->objects[k];
                if(!sceneHasBody(other))continue;
                const Character *c=(const Character *)other;
                if(!c->bodyEnabled||!(c->collisionType&t->body_mask))continue;
                Rect box={c->box.x,c->box.y,c->box.w,c->box.h};
                if(!marvel_stage01_sound_trigger_overlap(t,other,box))continue;
                /* Original Trigger.DoTrigger message 11 to colliding
                 * body owner. SoundTrigger.PlaySound(sound,-1). */
                sceneSendTo(s,o,other,11,NULL);
                if(!owner->ops->play_original_sound(owner->ops->ctx,&t->source,-1))goto fail;
            }
    }
    return true;
fail:
    owner->failed=true;return false;
}
bool marvel_stage01_bind_sound_scene(MarvelStage01SoundScene *owner,Scene *s,
    const MarvelSceneIdentityOwner *ids,const MarvelStage01SoundOps *ops)
{
    if(!owner||owner->scene||owner->failed||!s||s->started||s->productContactPhase||
       !ids||ids->scene!=s||!ops||!ops->ctx||!ops->play_original_sound)return false;
    size_t count=0;
    for(int i=0;i<s->objectCount;++i)if(s->objects[i]->kind==OBJ_MARVEL_SOUND_TRIGGER) {
        MarvelSceneIdentity id=0;
        MarvelStage01NativeSoundTrigger *t=(MarvelStage01NativeSoundTrigger *)s->objects[i];
        if(!identity(ids,&t->obj,&id)||!marvel_stage01_native_sound_trigger_member(t,s,ids,id)||t->ops!=ops)return false;
        ++count;
    }
    if(count!=3)return false;
    *owner=(MarvelStage01SoundScene){.scene=s,.ids=ids,.ops=ops};
    if(ops->body_lifecycle){
        /* Actual ordered original body collision owner services these
         * physical Trigger bodies. Never also install legacy separate
         * sound overlap loop on a genuine product source frame. */
        const MarvelStage01SoundBodyLifecycleOps*b=ops->body_lifecycle;
        if(!b->construct_actual||!b->invalidate_actual||!b->cleanup_actual_links||!s->nativeMembership){owner->failed=true;return false;}
    }else{s->productContactPhase=sound_contact_phase;s->productContactCtx=owner;}
    return true;
}
