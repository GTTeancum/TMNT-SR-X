#include "marvel_stage01_pickup_eager_runtime.h"
#include <string.h>
#include <math.h>
static bool fail(MarvelStage01PickupEagerRuntime*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01PickupEagerRuntime*o)
{return o&&o->prepared&&!o->failed&&o->scope&&o->scope->prepared&&!o->scope->failed&&o->scope->proof->prepared&&
    o->scope->proof->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&o->scope->common&&o->scope->common->common.animations;}
static MarvelStage01PickupEagerEntry*entry(const MarvelStage01PickupEagerRuntime*o,const MarvelStage01LivePickup*p)
{
    if(!live(o)||!p||p->room!=&o->scope->proof->room||p->native.scene!=p->room->scene||!p->join||p->join->source_ordinal>=417)return NULL;
    for(size_t i=0;i<o->count;++i){MarvelStage01PickupEagerEntry*v=(MarvelStage01PickupEagerEntry*)o->entries+i;
        if(v->pickup==p)return v->source==o->scope->proof->plan.catalog->objects+p->join->source_ordinal?v:NULL;}
    return NULL;
}
static bool member(const MarvelStage01PickupEagerRuntime*o,const MarvelStage01LivePickup*p)
{
    MarvelStage01PickupEagerEntry*v=entry(o,p);const MarvelStage01SourceRegistryRow*r=NULL;
    if(!v||!p->admitted||p->native.obj.kind!=OBJ_PICKUP||!o->hooks->owns_animated(o->hooks->ctx,p))return false;
    if(!o->scope->init_active)return p->native.obj.index>=0&&p->native.obj.index<p->native.scene->objectCount&&p->native.scene->objects[p->native.obj.index]==&p->native.obj;
    if(!marvel_stage01_source_registry_find_body(&o->scope->registry,&p->native.obj,&r)||!r||r->source!=v->source||r->native_row!=p->native_row||
      !r->member_id||r->external||r->pooled||r->pending)return false;
    if(v->member&&v->member!=r->member_id)return false;v->member=r->member_id;return true;
}
static const MarvelCookedRoleField*field(const MarvelStage01PickupEagerRuntime*o,const MarvelStage01PickupEagerEntry*v,const char*name,MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(o->scope->proof->plan.catalog,v->source,"Pickup",name);
    return f&&f->kind==kind&&f->width==width?f:NULL;
}
static bool prepare_actual(void*u,MarvelStage01LivePickup*p)
{
    MarvelStage01PickupEagerRuntime*o=u;
    if(!live(o)||!p||entry(o,p)||o->count>=9||!*o->serial||*o->serial==UINT64_MAX||
       p->room!=&o->scope->proof->room||p->join->source_ordinal>=417)return false;
    MarvelStage01PickupEagerEntry*v=o->entries+o->count++;
    v->pickup=p;v->source=o->scope->proof->plan.catalog->objects+p->join->source_ordinal;v->allocation=++*o->serial;
    const MarvelCookedRoleField*f=field(o,v,"CanFlashDuringCollect",MARVEL_ROLE_BOOL,1),*i=field(o,v,"CanFlashDuringIdle",MARVEL_ROLE_BOOL,1),
       *palette=field(o,v,"FlashPalette",MARVEL_ROLE_I32,1);
    if(!f||!i||!palette||palette->value.intv[0]<0)return fail(o);
    v->flash_collect=f->value.flag;v->flash_idle=i->value.flag;v->flash_palette=palette->value.intv[0];
    return o->hooks->bind_animated(o->hooks->ctx,p)||fail(o);
}
static bool owns_actual(void*u,const MarvelStage01LivePickup*p){return member(u,p);}
static bool create_body(void*u,MarvelStage01LivePickup*p)
{
    MarvelStage01PickupEagerRuntime*o=u;MarvelStage01PickupEagerEntry*v=entry(o,p);
    if(!v||!member(o,p)||v->body_constructed||p->source.body_box.w<=0||p->source.body_box.h<=0||!p->body_present||
       p->collision_type||p->collision_mask!=65535u||p->collide_with_tiles!=65535u||!p->native.bodyEnabled)return false;
    v->collision_box=p->source.body_box;v->previous=v->intermediate=p->body_position;
    v->accel_factor=v->max_factor=(Vec3){1,1,1};v->displacement_factor=1.f;
    v->body_enabled=true;v->body_constructed=true;
    return true;
}
static bool body_reset(void*u,MarvelStage01LivePickup*p)
{
    MarvelStage01PickupEagerRuntime*o=u;MarvelStage01PickupEagerEntry*v=entry(o,p);
    if(!v||!member(o,p)||!v->body_constructed||!p->body_present)return false;
    /* Original RigidBody.Reset initial and original Actor2d.Reset repeated.
     * No actual source links at first authored class lifecycle. */
    v->previous=v->intermediate=p->body_position;v->body_invalid=true;
    v->fall_thru=v->fell_thru=v->override_decel=false;
    v->body_moved_by_tick=v->body_affected_by_passive=v->boundary_x=v->boundary_y=v->camera_top=v->camera_bottom=true;
    v->disable_repulse_x=v->disable_repulse_y=false;
    v->accel_factor=v->max_factor=(Vec3){1,1,1};v->displacement_factor=1.f;v->body_reset=true;
    return true;
}
bool marvel_stage01_pickup_eager_set_body_enabled(void*u,MarvelStage01LivePickup*p,bool enabled)
{
    MarvelStage01PickupEagerRuntime*o=u;MarvelStage01PickupEagerEntry*v=entry(o,p);
    if(!v||!member(o,p)||!v->body_constructed||!v->body_reset)return false;
    if(!o->hooks->invalidate_original_body(o->hooks->ctx,p))return false;
    if(!enabled)p->native.col.correction=(Vec3){0};
    p->native.bodyEnabled=enabled;v->body_enabled=enabled;v->body_invalid=true;
    return true;
}
static bool active_map(void*u,const MarvelStage01LivePickup*p,const CollisionMap**out)
{
    MarvelStage01PickupEagerRuntime*o=u;MarvelCommonContext c;
    if(!out||!member(o,p)||!marvel_stage01_product_common_read_context(o->scope->common,&c)||c.active_scene!=p->native.scene||
       !c.active_scene->map)return false;*out=c.active_scene->map;return true;
}
static bool fsm_init(void*u,MarvelStage01LivePickup*p)
{
    MarvelStage01PickupEagerRuntime*o=u;MarvelStage01PickupEagerEntry*v=entry(o,p);
    if(!v||!member(o,p)||v->fsm_initialized||!v->body_reset)return false;
    p->native.state=255;p->native.stateChanged=false;v->previous_state=v->next_state=255;v->fsm_initialized=true;return true;
}
static bool add_states(void*u,MarvelStage01LivePickup*p)
{
    MarvelStage01PickupEagerRuntime*o=u;MarvelStage01PickupEagerEntry*v=entry(o,p);
    if(!v||!member(o,p)||!v->fsm_initialized||v->fsm_count)return false;
    v->states[0]="StateIdle";v->states[1]="StateCollected";v->states[2]="StateHeldByNPC";v->fsm_count=3;
    return true;
}
static bool shadow_init(void*u,MarvelStage01LivePickup*p)
{
    MarvelStage01PickupEagerRuntime*o=u;MarvelStage01PickupEagerEntry*v=entry(o,p);
    if(!v||!member(o,p)||v->shadow_initialized||!p->has_shadow||!p->source.blob.size)return false;
    MarvelStage01CommonRuntime*r=&o->scope->common->common;
    const int type=p->shadow_type?p->shadow_type:r->settings.shadow_type;
    if(type!=2)return false; /* actual Stage01 source effective blob type */
    const char key[]="Animations\\Shadow\\Shadow";const MarvelRetainedAnimAsset*a=marvel_retained_anim_read(r->animations,(MarvelCookedBytes){(const uint8_t*)key,sizeof key-1});
    if(!a||!marvel_retained_anim_owns(r->animations,a)||a->base.hdr->msgCount||p->source.blob.size>=128)return false;
    char blob[128];memcpy(blob,p->source.blob.data,p->source.blob.size);blob[p->source.blob.size]=0;
    v->blob_clip=animFind(&a->base,blob);if(v->blob_clip<0)return false;
    v->shadow_asset=a;v->effective_shadow_type=type;
    animatorInit(&v->shadow,&a->base);animatorReset(&v->shadow);animatorSetAnim(&v->shadow,v->blob_clip);
    v->shadow_initialized=true;v->shadow_visible=true;return true;
}
static bool shadow_reset(void*u,MarvelStage01LivePickup*p)
{
    MarvelStage01PickupEagerRuntime*o=u;MarvelStage01PickupEagerEntry*v=entry(o,p);
    if(!v||!member(o,p)||!v->shadow_initialized||!p->has_shadow)return false;
    v->shadow_force_from_pit=false;v->shadow_visible=p->has_shadow;return true;
}
static bool read_gravity(void*u,float*a,float*m)
{
    MarvelStage01PickupEagerRuntime*o=u;MarvelCommonContext c;
    if(!a||!m||!live(o)||!marvel_stage01_product_common_read_context(o->scope->common,&c)||c.active_scene!=o->scope->proof->room.scene)return false;
    *a=o->scope->common->common.settings.common.gravity_acceleration;
    *m=o->scope->common->common.settings.common.gravity_max_speed;
    return isfinite(*a)&&isfinite(*m);
}
static bool cube_unlocked(void*u,const MarvelStage01LivePickup*p,bool*out)
{
    MarvelStage01PickupEagerRuntime*o=u;
    /* Original CosmicCubePickup.Reset starts allUnlocked=true and walks
     * actual PlayerManager source rows. Genuine class-only empty manager
     * vacuously true. No fake selected or saved participant. */
    return member(o,p)&&out&&p->source.type==MARVEL_COOKED_STAGE_CUBE_PICKUP&&
       o->hooks->read_actual_empty_players(o->hooks->ctx,out)&&*out;
}
static bool editor(void*u,bool*out)
{MarvelStage01PickupEagerRuntime*o=u;MarvelCommonContext c;if(!out||!live(o)||!marvel_stage01_product_common_read_context(o->scope->common,&c))return false;*out=c.editor;return true;}
bool marvel_stage01_pickup_eager_message(void*u,MarvelStage01LivePickup*p,SceneObject*sender,int id,const void*payload)
{
    MarvelStage01PickupEagerRuntime*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!member(o,p)||!p->initialized||id!=10||payload||!sender||
       !marvel_stage01_source_registry_find_body(&o->scope->registry,sender,&r)||!r||!r->source||
       (sender->kind!=OBJ_ENEMY&&sender->kind!=OBJ_BREAKABLE))return false;
    /* Actual original Pickup.ProcessMessage10: set_StartActive(false)
     * only (not current Active, not BodyEnabled). Direct SendMessageTo. */
    return marvel_stage01_source_registry_set_start_active(&o->scope->registry,&p->native.obj,false);
}
static bool refuse_pre(void*u,MarvelStage01LivePickup*p){(void)u;(void)p;return false;}
static bool refuse_tick(void*u,MarvelStage01LivePickup*p,float dt){(void)u;(void)p;(void)dt;return false;}
static void fault(void*u,MarvelStage01LivePickup*p){(void)p;fail(u);}
bool marvel_stage01_pickup_eager_prepare(MarvelStage01PickupEagerRuntime*o,MarvelStage01ClassLocalScope*s,const MarvelStage01PickupEagerHooks*h,uint64_t*serial)
{
    if(!o||o->prepared||!s||!s->prepared||!h||!h->bind_animated||!h->owns_animated||!h->invalidate_original_body||
       !h->read_actual_empty_players||!serial)return false;
    o->scope=s;o->hooks=h;o->serial=serial;
    o->ops=(MarvelStage01LivePickupOps){.ctx=o,.prepare_actual=prepare_actual,.owns_actual=owns_actual,.create_body=create_body,
      .reset_body=body_reset,.set_body_enabled=marvel_stage01_pickup_eager_set_body_enabled,.active_map=active_map,.fsm_init=fsm_init,.add_states=add_states,
      .fsm_pre_tick=refuse_pre,.fsm_tick=refuse_tick,.fsm_post_tick=refuse_tick,.shadow_init=shadow_init,.shadow_reset=shadow_reset,
      .shadow_tick=refuse_tick,.shadow_post_tick=refuse_tick,.read_gravity=read_gravity,.cube_all_unlocked=cube_unlocked,.editor=editor,.message=marvel_stage01_pickup_eager_message,.fault=fault};
    o->prepared=true;return true;
}
