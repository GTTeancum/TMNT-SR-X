#include "marvel_stage01_spawner_eager_runtime.h"
#include <string.h>
static bool fail(MarvelStage01SpawnerEagerRuntime*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01SpawnerEagerRuntime*o)
{return o&&o->prepared&&!o->failed&&o->scope&&o->scope->prepared&&!o->scope->failed&&o->scope->proof->prepared&&
       o->scope->proof->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF;}
static MarvelStage01SpawnerEagerEntry*entry(const MarvelStage01SpawnerEagerRuntime*o,const MarvelStage01LiveSpawner*s)
{
    if(!live(o)||!s||s->room!=&o->scope->proof->room||!s->join||s->join->source_ordinal>=417)return NULL;
    for(size_t i=0;i<o->count;++i){MarvelStage01SpawnerEagerEntry*v=(MarvelStage01SpawnerEagerEntry*)o->entries+i;
        if(v->spawner==s)return v->source==o->scope->proof->plan.catalog->objects+s->join->source_ordinal?v:NULL;}
    return NULL;
}
static bool member(const MarvelStage01SpawnerEagerRuntime*o,const MarvelStage01LiveSpawner*s)
{
    MarvelStage01SpawnerEagerEntry*v=entry(o,s);const MarvelStage01SourceRegistryRow*r=NULL;
    if(!v||!s->admitted||s->obj.kind!=OBJ_MARVEL_ENEMY_SPAWNER||!o->hooks->owns_animated(o->hooks->ctx,s))return false;
    if(!o->scope->init_active)return s->obj.index>=0&&s->obj.index<s->room->scene->objectCount&&s->room->scene->objects[s->obj.index]==&s->obj;
    if(!marvel_stage01_source_registry_find_body(&o->scope->registry,&s->obj,&r)||!r||r->source!=v->source||
       r->native_row!=s->native_row||!r->member_id||r->external||r->pooled||r->pending)return false;
    if(v->member&&v->member!=r->member_id)return false;v->member=r->member_id;return true;
}
static bool prepare_actual(void*u,MarvelStage01LiveSpawner*s)
{
    MarvelStage01SpawnerEagerRuntime*o=u;
    if(!live(o)||!s||entry(o,s)||o->count>=11||!*o->serial||*o->serial==UINT64_MAX||
       s->room!=&o->scope->proof->room||s->join->source_ordinal>=417)return false;
    MarvelStage01SpawnerEagerEntry*v=o->entries+o->count++;
    v->spawner=s;v->source=o->scope->proof->plan.catalog->objects+s->join->source_ordinal;v->allocation=++*o->serial;
    if(v->source->type!=MARVEL_COOKED_STAGE_ANIMATED_SPAWNER||s->source.overlay.size)return false;
    return o->hooks->bind_animated(o->hooks->ctx,s)||fail(o);
}
static bool owns_actual(void*u,const MarvelStage01LiveSpawner*s){return member(u,s);}
static bool add_states(void*u,MarvelStage01LiveSpawner*s)
{
    MarvelStage01SpawnerEagerRuntime*o=u;MarvelStage01SpawnerEagerEntry*v=entry(o,s);
    if(!v||!member(o,s)||v->state_count)return false;
    v->states[0]="StateIdle";v->states[1]="StateSpawning";v->states[2]="StatePostSpawning";v->states[3]="StateDone";v->state_count=4;
    return true;
}
static bool overlay_init(void*u,MarvelStage01LiveSpawner*s)
{
    MarvelStage01SpawnerEagerRuntime*o=u;MarvelStage01SpawnerEagerEntry*v=entry(o,s);
    MarvelRetainedAnimOwner*r=o&&o->scope?o->scope->common->common.animations:NULL;
    if(!v||!member(o,s)||v->overlay_initialized||!r||!s->base.initialized||!s->animated.anim_data)return false;
    v->primary=marvel_retained_anim_read(r,s->source.animator);
    if(!v->primary||!marvel_retained_anim_owns(r,v->primary)||s->animated.anim_data->anims!=v->primary->base.anims||
       s->animated.anim_data->frames!=v->primary->base.frames)return false;
    const TanmAnim*a=v->primary->base.anims;
    if(!v->primary->base.hdr->animCount||a->firstFrame>=v->primary->base.hdr->frameCount)return false;
    /* Original Animator2d.set_AnimationSetPath #16842 sets audio false
     * while SetAnimationData #16901 assigns its first source clip/frame.
     * The actual setter marks HasJustChangedFrame; it does not dispatch.
     * First clip0 for Dumpster and DailyBugle has sole sound event.
     * Reject any non-audio event for this bounded source admission. */
    const TanmFrame*f=v->primary->base.frames+a->firstFrame;
    if(f->msgFirst>v->primary->base.hdr->msgCount||
       f->msgCount>v->primary->base.hdr->msgCount-f->msgFirst)return false;
    for(size_t k=0;k<f->msgCount;++k)
      if(v->primary->base.msgs[f->msgFirst+k].kind!=TANM_MSG_SOUND)return false;
    v->overlay_initialized=true;return true;
}
static bool fsm_init(void*u,MarvelStage01LiveSpawner*s)
{
    MarvelStage01SpawnerEagerRuntime*o=u;MarvelStage01SpawnerEagerEntry*v=entry(o,s);
    if(!v||!member(o,s)||v->fsm_initialized||v->state_count!=4||!v->overlay_initialized)return false;
    s->state=255;v->fsm_initialized=true;return true;
}
static MarvelStage01CommonRuntimeActor*owner(MarvelStage01SpawnerEagerRuntime*o,MarvelStage01LiveCharacter*a)
{
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!live(o)||!a||a->room!=&o->scope->proof->room||!a->admitted||a->failed||
       !marvel_stage01_live_character_matches(a,&a->native.common.obj)||
       !marvel_stage01_source_registry_find_body(&o->scope->registry,&a->native.common.obj,&r)||!r||r->source!=a->source)return NULL;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(&o->scope->common->common,&a->native.common);
    return e&&e->eager==a&&e->common==&a->base?e:NULL;
}
static bool palette(void*u,MarvelStage01LiveSpawner*s,const MarvelStage01LiveCharacter*character)
{
    MarvelStage01SpawnerEagerRuntime*o=u;MarvelStage01SpawnerEagerEntry*v=entry(o,s);
    MarvelStage01CommonRuntimeActor*a=owner(o,(MarvelStage01LiveCharacter*)character);
    if(!v||!member(o,s)||!a||!v->overlay_initialized||s->enemy!=character||!s->overlay_animator.set||!a->character->anim.set)return false;
    MarvelRetainedAnimOwner*r=o->scope->common->common.animations;
    const int row=a->character->anim.set->paletteRow;
    if(row<0||!marvel_retained_anim_owns(r,v->primary))return false;
    if(v->overlay_view.live){s->overlay_animator.set=&v->primary->base;marvel_retained_anim_release_view(&v->overlay_view);}
    /* Actual source ShaderPaletteIndex setter clamps native view when
     * no palette or source request out of actual bounds. */
    if(v->primary->source_palette_rows){
        if(!marvel_retained_anim_create_view(r,v->primary,row,0,&v->overlay_view)||!marvel_retained_anim_owns_view(r,&v->overlay_view))return false;
        s->overlay_animator.set=&v->overlay_view.native_view;
    }else s->overlay_animator.set=&v->primary->base;
    v->overlay_source_palette=row;return true;
}
static bool position(void*u,MarvelStage01LiveCharacter*a,Vec3*out)
{MarvelStage01SpawnerEagerRuntime*o=u;if(!out||!owner(o,a))return false;*out=a->native.common.obj.pos;return true;}
static bool active(void*u,MarvelStage01LiveCharacter*a,bool flag)
{MarvelStage01SpawnerEagerRuntime*o=u;return owner(o,a)&&marvel_stage01_common_actor_set_active(&a->base,flag);}
static bool stop(void*u,MarvelStage01LiveCharacter*a)
{MarvelStage01SpawnerEagerRuntime*o=u;return owner(o,a)&&marvel_stage01_common_actor_stop(&a->base);}
static bool authority(void*u,MarvelStage01LiveSpawner*s,bool*out)
{
    MarvelStage01SpawnerEagerRuntime*o=u;MarvelCommonContext c;
    if(!out||!member(o,s)||!marvel_stage01_product_common_read_context(o->scope->common,&c)||c.active_scene!=s->room->scene||c.network_connected)return false;
    *out=true;return true; /* actual source GameObject2d.Role0 */
}
static bool message(void*u,MarvelStage01LiveSpawner*s,SceneObject*sender,int id,const void*p)
{
    (void)p;MarvelStage01SpawnerEagerRuntime*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!member(o,s)||!s->initialized||!sender||(id!=10&&id!=35)||!marvel_stage01_source_registry_find_body(&o->scope->registry,sender,&r)||!r)return false;
    /* No concrete ProcessMessage override; base GameObject2d only
     * handles source18 on remote pooled despawn. */
    return true;
}
static bool refuse_anchor(void*u,MarvelStage01LiveCharacter*a,const char*key){(void)u;(void)a;(void)key;return false;}
static bool refuse_resume(void*u,MarvelStage01LiveCharacter*a){(void)u;(void)a;return false;}
static bool refuse_shake(void*u,MarvelStage01LiveSpawner*s,float x,float y,float dt){(void)u;(void)s;(void)x;(void)y;(void)dt;return false;}
static bool refuse_freeze(void*u,MarvelStage01LiveCharacter*a,float dt){(void)u;(void)a;(void)dt;return false;}
static bool refuse_sync(void*u,MarvelStage01LiveSpawner*s,bool flag){(void)u;(void)s;(void)flag;return false;}
static void fault(void*u,MarvelStage01LiveSpawner*s){(void)s;fail(u);}
bool marvel_stage01_spawner_eager_prepare(MarvelStage01SpawnerEagerRuntime*o,MarvelStage01ClassLocalScope*s,const MarvelStage01SpawnerEagerHooks*h,uint64_t*serial)
{
    if(!o||o->prepared||!s||!s->prepared||!h||!h->bind_animated||!h->owns_animated||!serial)return false;
    o->scope=s;o->hooks=h;o->serial=serial;
    o->ops=(MarvelStage01LiveSpawnerOps){.ctx=o,.prepare_actual=prepare_actual,.owns_actual=owns_actual,.add_states=add_states,.fsm_init=fsm_init,
      .overlay_init=overlay_init,.set_overlay_owner_palette=palette,.owner_position=position,.owner_active=active,
      .owner_anchor_teleport=refuse_anchor,.owner_stop=stop,.owner_resume=refuse_resume,.authority=authority,.shake=refuse_shake,
      .start_freeze=refuse_freeze,.sync=refuse_sync,.message=message,.fault=fault};
    o->prepared=true;return true;
}
