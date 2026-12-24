#include "marvel_stage01_ordinary_fx_scene_owner.h"
#include "marvel_original_animated_visibility.h"
#include "marvel_level01_source_class_rng.h"
#include <math.h>
#include <string.h>
#define KEY "FX\\CosmicCubePickupSparks"
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool path(MarvelAnimationText t){return t.data&&t.size==sizeof(KEY)-1&&!memcmp(t.data,KEY,t.size);}
static bool fail(MarvelStage01OrdinaryFXSceneOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01OrdinaryFXSceneOwner*o)
{return o&&o->prepared&&!o->failed&&o->scope&&o->scope->prepared&&!o->scope->failed&&o->global&&o->global->prepared&&
    o->scope->common->source_generation==o->global->dictionary.source_generation;}
static MarvelStage01OrdinaryFXMember*member(const MarvelStage01OrdinaryFXSceneOwner*o,const SceneObject*b)
{
    if(!o||!b)return NULL;
    for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;++i){MarvelStage01OrdinaryFXMember*m=(MarvelStage01OrdinaryFXMember*)o->members+i;
      if(m->identity&&m->fx&&b==&m->fx->native.obj)return m;}
    return NULL;
}
static bool asset(void*u,MarvelCookedBytes k,MarvelCookedBytes b,uint64_t g)
{MarvelStage01OrdinaryFXSceneOwner*o=u;return o&&!o->failed&&o->owns_asset(o->asset_ctx,k,b,g);}
static bool prepare_id(void*u,MarvelLooseFXPoolOwner*p,MarvelLooseFXBody*b,size_t i)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelCookedGuid constructor_guid;
    if(!live(o)||p!=&o->pool||i>=MARVEL_LOOSE_FX_POOL_SIZE||b!=p->body+i||b->native.obj.initialized||
       b->native.obj.kind!=OBJ_FX||!b->native.obj.pooled||o->members[i].identity||
       eq(p->source.prefix.id,(MarvelCookedGuid){0})||!marvel_source_new_guid(o->guid_owner,&constructor_guid))return fail(o);
    /* Source constructor Guid overwritten by actual serialized source
     * ID; the Asset native AnimatedInput assigns durable allocation
     * immediately before actual base.Bind. */
    b->native.obj.index=-1; /* true detached native membership */
    o->members[i]=(MarvelStage01OrdinaryFXMember){.fx=b,.guid=p->source.prefix.id,.identity=true};return true;
}
bool marvel_stage01_ordinary_fx_allocation(void*u,const MarvelLooseFXBody*b,bool attached,uint64_t gen)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=b?member(o,&b->native.obj):NULL;
    if(!live(o)||!m||!gen||b->input.allocation_generation!=gen||m->fx!=b||b->native.obj.kind!=OBJ_FX||
       !b->native.obj.pooled||b->native.data!=&o->pool.carrier||b->input.source_descriptor!=&o->pool.source||
       !!m->source_scene!=attached)return false;
    if(!m->allocation)m->allocation=gen;if(m->allocation!=gen)return false;
    if(!attached)return !m->member&&!m->pending&&b->native.obj.index<0;
    Scene*s=o->scope->proof->room.scene;if(m->source_scene!=s)return false;
    if(!m->member){
        /* Actual source set_Scene precedes native append; pending row
         * unregister after append still has no committed source identity. */
        int i=b->native.obj.index;
        if(i<0)return true;
        uint64_t inc=0;return i<s->objectCount&&s->objects[i]==&b->native.obj&&
           sceneNativeMembershipRead(s->nativeMembership,s,&b->native.obj,&inc)&&inc;
    }
    SceneObject*actual=NULL;
    /* Independent native member proof; cannot call registry.find_body
     * from ownership callback reached while validating source registry. */
    return !m->pending&&b->native.obj.transient&&
       marvel_scene_identity_resolve(&o->scope->proof->room.identities,m->member,&actual)&&actual==&b->native.obj;
}
bool marvel_stage01_ordinary_fx_read_scene(void*u,const MarvelLooseFXBody*b,const Scene**out)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=b?member(o,&b->native.obj):NULL;if(!live(o)||!m||!out)return false;*out=m->source_scene;return true;}
bool marvel_stage01_ordinary_fx_read_guid(void*u,const MarvelLooseFXBody*b,MarvelCookedGuid*out)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=b?member(o,&b->native.obj):NULL;if(!live(o)||!m||!out)return false;*out=m->guid;return true;}
static bool disposed_time(void*u,MarvelLooseFXPoolOwner*p,SceneObject*b)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);int64_t t;
    if(!live(o)||p!=&o->pool||!m||!m->allocation||!b->disposed||!marvel_source_local_datetime_ticks(NULL,&t)||t<0)return fail(o);
    m->disposed_time=(uint64_t)t;m->disposed_time_valid=true;return true;
}
bool marvel_stage01_ordinary_fx_pool_class(void*u,const ScenePool*p,uint64_t g)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;
    if(!live(o)||p!=&o->pool.native_pool||g!=o->pool.pool_generation||!g||p->key!=o->pool.key||
       strcmp(p->key,KEY)||p->count!=MARVEL_LOOSE_FX_POOL_SIZE||p->objects!=o->pool.members||p->sceneObject!=-1||p->ownsObjects)return false;
    for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;++i){
      const MarvelStage01OrdinaryFXMember*m=o->members+i;const MarvelLooseFXBody*n=o->pool.body+i;
      if(!m->identity||!m->allocation||!m->disposed_time_valid||m->fx!=n||p->objects[i]!=&n->native.obj||!marvel_loose_fx_pool_owns_member(&o->pool,n))return false;
      for(size_t j=0;j<i;++j)if(m->allocation==o->members[j].allocation||m->fx==o->members[j].fx)return false;
    }
    return true;
}
static bool register_pool(void*u,MarvelLooseFXPoolOwner*p,ScenePool*n,uint64_t g,bool persistent)
{MarvelStage01OrdinaryFXSceneOwner*o=u;return live(o)&&p==&o->pool&&persistent&&marvel_stage01_ordinary_fx_pool_class(o,n,g)&&marvel_original_global_pool_runtime_register_mode(o->global,n,g,true);}
static bool owns_pool(void*u,const MarvelLooseFXPoolOwner*p,const ScenePool*n,uint64_t g,bool persistent)
{MarvelStage01OrdinaryFXSceneOwner*o=u;return live(o)&&p==&o->pool&&persistent&&marvel_stage01_ordinary_fx_pool_class(o,n,g)&&marvel_original_global_pool_runtime_owns(o->global,n,g);}
static bool read_time(void*u,const MarvelLooseFXPoolOwner*p,const SceneObject*b,uint64_t*t)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);
    if(!live(o)||p!=&o->pool||!m||!t||!b->disposed||!m->disposed_time_valid)return false;*t=m->disposed_time;return true;
}
bool marvel_stage01_ordinary_fx_guid_exists(void*u,MarvelCookedGuid id,bool*out)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;if(!live(o)||!out)return false;*out=false;
    for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;++i){const MarvelStage01OrdinaryFXMember*m=o->members+i;
      if(!m->identity){if(m->fx||m->allocation||m->member||m->pending)return false;continue;}
      if(m->fx!=o->pool.body+i||m->fx->native.obj.kind!=OBJ_FX)return false;
      if(eq(m->guid,id))*out=true;
    }
    return true;
}
static bool detached(const void*u,const SceneObject*b,MarvelCookedGuid id,uint64_t alloc)
{
    const MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);
    return live(o)&&m&&m->allocation==alloc&&eq(m->guid,id)&&!m->source_scene&&!m->member&&!m->pending&&b->disposed&&!b->active&&marvel_loose_fx_pool_owns_member(&o->pool,m->fx);
}
static bool pending(const void*u,const SceneObject*b,MarvelCookedGuid id)
{const MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);return live(o)&&m&&m->pending&&!m->member&&eq(m->guid,id)&&marvel_loose_fx_pool_owns_member(&o->pool,m->fx);}
static bool owns_member(const void*u,const SceneObject*b,MarvelCookedGuid id,MarvelSceneIdentity incarnation)
{const MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);return live(o)&&m&&!m->pending&&m->member==incarnation&&eq(m->guid,id)&&b->transient&&marvel_loose_fx_pool_owns_member(&o->pool,m->fx);}
static bool read_scene(const void*u,const SceneObject*b,const Scene**out)
{const MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);if(!live(o)||!m||!out)return false;*out=m->source_scene;return true;}
static bool set_scene(void*u,SceneObject*b,Scene*s)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);if(!live(o)||!m||(s&&s!=o->scope->proof->room.scene))return false;m->source_scene=s;return true;}
static bool owns_admitted(void*u,const MarvelLooseFXPoolOwner*p,const MarvelLooseFXBody*b,const Scene*s)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=b?member(o,&b->native.obj):NULL;return live(o)&&m&&p==&o->pool&&s==m->source_scene&&m->attachment.refreshed&&marvel_stage01_loose_scene_live(&m->attachment);}
static bool rng(void*u,float min,float max,float*out)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;Scene*s=o&&o->scope?o->scope->proof->room.scene:NULL;
    if(!live(o)||!out||!isfinite(min)||!isfinite(max)||!s||!s->randomCtx||
       !marvel_level01_source_class_rng_owns(s->randomCtx,s))return false;
    /* Original ParisMath.GetRandom(float,float) always samples NextDouble
     * even actual source min=max0. Preserve genuine consumed draw. */
    *out=sceneRandomFloat(s,"FX.Reset.TimeLimit",min,max);return isfinite(*out);
}
static bool receiver_owns(void*u,const SceneObject*b,MarvelSceneIdentity id,uint64_t alloc)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);return live(o)&&m&&m->member==id&&m->allocation==alloc&&m->attachment.refreshed&&marvel_stage01_loose_scene_live(&m->attachment);}
static bool receiver_focus(void*u,const SceneObject*b,bool*out)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);if(!out||!m||!receiver_owns(o,b,m->member,m->allocation))return false;*out=m->fx->base.has_focus;return true;}
static bool receiver_process(void*u,SceneObject*b,SceneObject*sender,int32_t id,const void*payload)
{
    (void)sender;(void)payload;MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);
    /* Original ordinary FX inherits GameObject2d.RemoteRole0; original
     * ProcessMessage18 inherited no-effect unless RemoteRole1. */
    return id==18&&m&&m->linked18&&!b->disposed&&receiver_owns(o,b,m->member,m->allocation);
}
bool marvel_stage01_ordinary_fx_link18(void*u,MarvelLooseFXBody*fx)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;SceneObject*b=fx?&fx->native.obj:NULL;MarvelStage01OrdinaryFXMember*m=member(o,b);
    if(!live(o)||!m||m->linked18||b->disposed||!fx->base.has_focus||!receiver_owns(o,b,m->member,m->allocation))return false;
    m->receiver=(MarvelProductExternalReceiver){.ctx=o,.body=b,.member=m->member,.allocation=m->allocation,.room_generation=o->scope->proof->room.room_generation,
       .owns=receiver_owns,.has_focus=receiver_focus,.process=receiver_process};
    m->linked18=marvel_stage01_product_common_link_external(o->scope->common,&m->receiver,18);return m->linked18;
}
static bool validate_player_active(void*u,MarvelLooseFXPoolOwner*p,MarvelLooseFXBody*b,Scene*s)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;
    /* Actual source CubePickupSparks is linked=false. Original FX
     * ValidatePlayerActive checks only when Link is IPlayer; null is
     * exact no-op. A different linked source route remains guarded. */
    return owns_admitted(o,p,b,s)&&!b->native.link&&!b->native.obj.link;
}
static bool update_visibility(void*u,MarvelLooseFXPoolOwner*p,MarvelLooseFXBody*b,Scene*s)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;bool visible,audible;
    return owns_admitted(o,p,b,s)&&marvel_original_animated_visibility(o->scope,&b->base,1.f,0.f,false,&visible,&audible);
}
static bool process_source_message(void*u,MarvelLooseFXPoolOwner*p,MarvelLooseFXBody*b,Scene*s,SceneObject*sender,int id,const void*payload)
{
    (void)sender;(void)id;(void)payload;MarvelStage01OrdinaryFXSceneOwner*o=u;
    /* Original FX has no ProcessMessage override; inherited ParisObject
     * empty and GameObject2d checks message18 & RemoteRole1 only.
     * Source actual ordinary FX Role/RemoteRole literal0. No stock call. */
    return owns_admitted(o,p,b,s)&&!b->native.obj.disposed;
}
static bool subject(void*u,const MarvelOriginalActorSpawnSubject*s,const Animator*a,const AnimSet*origin)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;
    return live(o)&&s&&s->scope==o->scope&&s->source==o->scope->proof->plan.catalog->objects+356&&s->source->type==MARVEL_COOKED_STAGE_CUBE_PICKUP&&
       s->creator&&s->creator->kind==OBJ_PICKUP&&s->animated&&s->animated->animator==a&&a->set==origin&&s->source_generation==o->pool.generation;
}
static bool qualify(void*u,const MarvelOriginalActorSpawnSubject*s,MarvelAnimationText key)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;
    return live(o)&&s&&s->scope==o->scope&&s->source==o->scope->proof->plan.catalog->objects+356&&path(key)&&o->pool.prepared&&!o->pool.failed&&
       o->pool.asset&&marvel_retained_anim_owns(o->pool.animations,o->pool.asset)&&o->pool.asset->base.hdr->msgCount==0;
}
static bool request(MarvelStage01OrdinaryFXSceneOwner*o,const MarvelOriginalActorSpawnRequest*r)
{
    const MarvelStage01SourceRegistryRow*v=NULL;
    return live(o)&&r&&r->scene==o->scope->proof->room.scene&&path(r->path)&&r->source==o->scope->proof->plan.catalog->objects+356&&
       r->source->type==MARVEL_COOKED_STAGE_CUBE_PICKUP&&r->source_generation==o->pool.generation&&r->creator&&r->creator->kind==OBJ_PICKUP&&
       marvel_stage01_source_registry_find_body(&o->scope->registry,r->creator,&v)&&v&&v->source==r->source&&v->member_id==r->creator_member&&
       !r->linked&&!r->send_network&&!r->reliable&&r->persistent&&r->player_partition==-1&&r->animation.size==6&&!memcmp(r->animation.data,"Active",6)&&
       r->requested_anchor.size==6&&!memcmp(r->requested_anchor.data,"Sparks",6)&&r->flip_setting==MARVEL_SPAWN_PARENT&&r->animator&&
       r->origin==r->animator->set&&r->current_frame==animatorFrame(r->animator);
}
static bool spawn_locked(MarvelStage01OrdinaryFXSceneOwner*o,const MarvelOriginalActorSpawnRequest*r,SceneObject**out)
{
    if(!out||!request(o,r))return fail(o);
    if(!o->pool.registered){
      if(!marvel_stage01_product_common_pool_begin(o->scope->common,true,&o->add_scope))return fail(o);
      bool add=marvel_loose_fx_pool_add(&o->pool,(MarvelCookedBytes){(const uint8_t*)r->path.data,r->path.size},5,true);
      bool restore=marvel_stage01_product_common_pool_end(o->scope->common,&o->add_scope);if(!add||!restore)return fail(o);
    }
    MarvelLooseFXBody*fx=marvel_loose_fx_pool_pick_disposed(&o->pool);MarvelStage01OrdinaryFXMember*m=fx?member(o,&fx->native.obj):NULL;
    if(!m||m->member||m->pending||m->source_scene||m->lifecycle||m->attachment.registry)return fail(o);
    SceneObject*b=&fx->native.obj;
    m->attach_body=(MarvelStage01LooseSceneBody){o,b,&m->guid,&m->member,&m->pending,m->allocation,detached,pending,owns_member,set_scene,read_scene};
    if(!marvel_stage01_loose_scene_attach(&m->attachment,&o->scope->registry,o->guid_owner,&m->attach_body))return fail(o);
    b->disposed=false;b->initialPos=r->position;b->startActive=true;m->creator=NULL;m->creator_member=0;
    if(!marvel_stage01_loose_scene_refresh(&m->attachment)||!marvel_loose_fx_pool_reset_admitted(&o->pool,fx,r->scene)||!m->linked18)return fail(o);
    /* Actual inherited FX.PostReset and Load have no override. Source
     * JustSpawned calls actual AnimatedGameObject visibility/audibility. */
    bool visible,audible;
    if(!marvel_original_animated_visibility(o->scope,&fx->base,1.f,0.f,false,&visible,&audible))return fail(o);
    m->lifecycle=true;*out=b;return true;
}
static bool spawn(void*u,const MarvelOriginalActorSpawnRequest*r,SceneObject**out)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;if(!live(o)||!marvel_original_global_pool_runtime_begin(o->global))return fail(o);
    bool ok=spawn_locked(o,r,out),end=marvel_original_global_pool_runtime_end(o->global);return (ok&&end)||fail(o);
}
static bool spawned(void*u,const MarvelOriginalActorSpawnRequest*r,const SceneObject*b)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);return m&&m->lifecycle&&!b->disposed&&request(o,r)&&marvel_stage01_loose_scene_live(&m->attachment);}
static bool creator(void*u,const MarvelOriginalActorSpawnRequest*r,SceneObject*b)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);if(!spawned(o,r,b)||m->creator_set)return fail(o);m->creator=r->creator;m->creator_member=r->creator_member;m->creator_set=true;return true;}
static bool is_animated(void*u,const SceneObject*b,bool*out)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);if(!m||!out||!m->lifecycle||!marvel_stage01_loose_scene_live(&m->attachment))return false;*out=true;return true;}
static bool set_animation(void*u,SceneObject*b,MarvelAnimationText name)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);
    if(!m||!m->creator_set||m->animation_set||name.size!=6||memcmp(name.data,"Active",6)||
       !marvel_stage01_native_animated_play(&m->fx->base,"Active",false,1.f))return fail(o);
    m->animation_set=true;return true;
}
static bool flip(void*u,SceneObject*b,bool value)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);if(!m||!m->animation_set||m->flip_set||!marvel_stage01_native_animated_set_flipped(&m->fx->base,value))return fail(o);m->flip_set=true;return true;}
static bool on_spawned(void*u,const MarvelOriginalActorSpawnRequest*r,SceneObject*b)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);
    if(!spawned(o,r,b)||!m->creator_set||!m->animation_set||!m->flip_set||m->complete||m->creator!=r->creator||b->flipped!=r->flipped)return fail(o);
    m->complete=true;++o->delivered;return true;
}
bool marvel_stage01_ordinary_fx_scene_prepare(MarvelStage01OrdinaryFXSceneOwner*o,MarvelStage01ClassLocalScope*s,
    MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,MarvelRetainedAnimOwner*extra,const MarvelStage01NativeAnimatedOps*ops,
    MarvelCookedBytes actor,uint64_t*serial,void*assets,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{
    if(!o||o->prepared||!s||!s->prepared||!g||!g->prepared||!guid||!extra||!ops||!serial||!assets||!owns_asset)return false;
    o->scope=s;o->global=g;o->guid_owner=guid;o->asset_ctx=assets;o->owns_asset=owns_asset;
    o->pool_ops=(MarvelLooseFXSourceOps){.ctx=o,.owns_asset=asset,.prepare_member_identity=prepare_id,
       .record_disposed_transition=disposed_time,.register_pool=register_pool,.owns_pool=owns_pool,.read_disposed_time=read_time,
       .owns_admitted=owns_admitted,.random_range=rng,.validate_player_active=validate_player_active,
       .update_visibility=update_visibility,.process_message=process_source_message};
    if(!marvel_loose_fx_pool_prepare(&o->pool,extra,&o->pool_ops,ops,(MarvelCookedBytes){(const uint8_t*)KEY,sizeof(KEY)-1},
       actor,s->common->source_generation,serial))return fail(o);
    o->spawn_ops=(MarvelOriginalActorSpawnOps){.ctx=o,.owns_subject=subject,.qualify_source_pool=qualify,.spawn_actual=spawn,.owns_spawned=spawned,
       .set_creator=creator,.is_animated=is_animated,.set_animation=set_animation,.set_flip=flip,.on_spawned=on_spawned};
    o->prepared=true;return true;
}
bool marvel_stage01_ordinary_fx_pickup_can(void*u,const MarvelStage01LivePickup*p,uint64_t alloc,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*msg)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelOriginalActorSpawnSubject subject;return live(o)&&marvel_original_actor_spawn_pickup_subject(o->scope,p,alloc,&subject)&&marvel_original_actor_spawn_qualify(&o->spawn_ops,&subject,a,s,k,t,msg);}
bool marvel_stage01_ordinary_fx_pickup_deliver(void*u,MarvelStage01LivePickup*p,uint64_t alloc,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*msg)
{MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelOriginalActorSpawnSubject subject;SceneObject*b=NULL;return (live(o)&&marvel_original_actor_spawn_pickup_subject(o->scope,p,alloc,&subject)&&marvel_original_actor_spawn_deliver(&o->spawn_ops,&subject,a,s,k,t,msg,&b)&&b)||fail(o);}

static bool unspawn_inactive(void*u,SceneObject*b)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);
    return m&&m->complete&&marvel_stage01_native_animated_set_active(&m->fx->base,false);
}
static bool unspawn_unlink(void*u,SceneObject*b)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);
    if(!m||!m->linked18||!b->disposed||!marvel_stage01_product_common_unlink_external(o->scope->common,&m->receiver))return false;
    m->linked18=false;memset(&m->receiver,0,sizeof m->receiver);return true;
}
static bool unspawn_creator(void*u,SceneObject*b)
{
    MarvelStage01OrdinaryFXSceneOwner*o=u;MarvelStage01OrdinaryFXMember*m=member(o,b);
    if(!m||!b->disposed||m->source_scene)return false;
    m->creator=NULL;m->creator_member=0;m->creator_set=false;return true;
}
static bool unspawn_time(void*u,SceneObject*b)
{MarvelStage01OrdinaryFXSceneOwner*o=u;return disposed_time(o,&o->pool,b);}
bool marvel_stage01_ordinary_fx_unspawn(MarvelStage01OrdinaryFXSceneOwner*o,SceneObject*b)
{
    MarvelStage01OrdinaryFXMember*m=member(o,b);
    /* Original source frame owner calls on actual reached inactive
     * ordinary FX removal, not before an effect stops. No fake linked
     * cleanup (original source Unspawn does not call set_Link(null)). */
    if(!live(o)||!m||!m->complete||b->active||b->disposed||b->keepFromPoolRemoval||m->fx->native.link||b->link)return false;
    const MarvelStage01LooseSceneUnspawnOps ops={o,unspawn_inactive,unspawn_unlink,unspawn_creator,unspawn_time};
    if(!marvel_stage01_loose_scene_unspawn(&m->attachment,&ops))return fail(o);
    m->lifecycle=m->animation_set=m->flip_set=m->complete=false;
    return marvel_loose_fx_pool_owns_member(&o->pool,m->fx);
}
