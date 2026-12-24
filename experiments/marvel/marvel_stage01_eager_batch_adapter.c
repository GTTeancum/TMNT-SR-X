#include "marvel_stage01_eager_batch_adapter.h"
static bool live(const MarvelStage01EagerSession*e,const MarvelStage01ClassAdmissionProof*p)
{
    return e&&e->prepared&&!e->failed&&e->scoped&&e->registry&&e->registry->class_proof==p&&
      p&&p->prepared&&!p->failed&&e->factory.room==&p->room&&p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF;
}
static bool body_index(const MarvelStage01EagerSession*e,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b,size_t*out)
{
    if(!live(e,p)||!b||!out)return false;
    for(size_t i=0;i<412;++i)if(e->included[i]&&e->factory.slots[i].actor==b){
        const MarvelStage01SourceRegistryRow*r=NULL;
        if(!marvel_stage01_source_registry_find_body(e->registry,b,&r)||!r||r->external||r->pooled||
           r->source!=p->plan.catalog->objects+p->joins[i].source_ordinal||r->native_row!=p->receipts[i].admitted_row||
           r->member_id!=p->receipts[i].actor_id)return false;
        *out=i;return true;
    }
    return false;
}
bool marvel_stage01_eager_batch_construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*r,SceneObject**out)
{
    MarvelStage01EagerSession*e=u;
    if(!live(e,p)||i>=412||!e->included[i]||!r||!out)return false;
    const MarvelStage01ActorJoin*j=p->joins+i;
    return marvel_stage01_live_factory_construct(&e->factory,&p->room,j,p->plan.catalog->objects+j->source_ordinal,r,out)&&
       *out&&!(*out)->initialized;
}
bool marvel_stage01_eager_batch_owns_shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*r,const SceneObject*b)
{
    MarvelStage01EagerSession*e=u;
    if(!live(e,p)||!j||j->emitted_index>=412||j!=p->joins+j->emitted_index||!e->included[j->emitted_index]||
       a!=p->plan.catalog->objects+j->source_ordinal||!r||!b||b->initialized)return false;
    const LvlObject*rows=(const LvlObject*)((const uint8_t*)p->profile.header+p->profile.header->objectsOffset);
    return r==rows+j->emitted_index&&e->factory.slots[j->emitted_index].actor==b&&
       marvel_stage01_live_factory_qualify(&e->factory,(MarvelStage01RoomOwner*)&p->room,j,a,(SceneObject*)b);
}
bool marvel_stage01_eager_batch_owns_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{MarvelStage01EagerSession*e=u;size_t i;return live(e,p)&&!b->initialized&&body_index(e,p,b,&i)&&!e->factory.slots[i].source_init;}
bool marvel_stage01_eager_batch_init(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    MarvelStage01EagerSession*e=u;size_t i;
    if(!marvel_stage01_eager_batch_owns_init(e,p,b)||!body_index(e,p,b,&i))return false;
    MarvelStage01LiveFactorySlot*s=e->factory.slots+i;bool ok=false;
    size_t n=s->index;
    switch(s->cls){
    case MARVEL_FACTORY_CHARACTER:ok=marvel_stage01_live_character_init(e->factory.characters+n);break;
    case MARVEL_FACTORY_SPAWNER:ok=marvel_stage01_live_spawner_init(e->factory.spawners+n);break;
    case MARVEL_FACTORY_PICKUP:ok=marvel_stage01_live_pickup_init(e->factory.pickups+n);break;
    case MARVEL_FACTORY_PARTICLE:{MarvelStage01LiveParticle*v=e->factory.particles+n;
      ok=marvel_particle_runtime_init_direct(e->factory.particle_owner,&v->source,v->row->name,p->room.scene,&v->native);break;}
    default:return false;}
    if(!ok||!b->initialized)return false;
    s->source_init=true;return true;
}
bool marvel_stage01_eager_batch_verify_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{
    MarvelStage01EagerSession*e=u;size_t i;
    if(!body_index(e,p,b,&i)||!b->initialized||b->disposed||!e->factory.slots[i].source_init)return false;
    const MarvelStage01ActorJoin*j=p->joins+i;
    return marvel_stage01_live_factory_qualify(&e->factory,(MarvelStage01RoomOwner*)&p->room,j,p->plan.catalog->objects+j->source_ordinal,(SceneObject*)b);
}
bool marvel_stage01_eager_batch_reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    if(!marvel_stage01_eager_batch_verify_init(u,p,b)||!b->vt||!b->vt->reset)return false;
    b->vt->reset(b,p->room.scene);
    return marvel_stage01_eager_batch_verify_reset(u,p,b);
}
bool marvel_stage01_eager_batch_verify_reset(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{
    MarvelStage01EagerSession*e=u;size_t i;if(!marvel_stage01_eager_batch_verify_init(e,p,b)||!body_index(e,p,b,&i))return false;
    const MarvelStage01LiveFactorySlot*s=e->factory.slots+i;
    switch(s->cls){
    case MARVEL_FACTORY_CHARACTER:{const MarvelStage01LiveCharacter*a=e->factory.characters+s->index;return a->reset_done&&!a->failed&&!a->post_reset_done;}
    case MARVEL_FACTORY_SPAWNER:return e->factory.spawners[s->index].reset_done&&!e->factory.spawners[s->index].failed;
    case MARVEL_FACTORY_PICKUP:return e->factory.pickups[s->index].reset_done&&!e->factory.pickups[s->index].failed;
    case MARVEL_FACTORY_PARTICLE:{const MarvelParticleFXNative*a=&e->factory.particles[s->index].native;
      if(!marvel_particle_fx_native_is_live(a)||!a->native.systemCount)return false;
      for(int j=0;j<a->native.systemCount;++j)if(a->native.systems[j].scene!=p->room.scene||a->native.systems[j].emitterCount||a->native.systems[j].particleCount||!a->native.systems[j].marvelStartPending)return false;
      return true;}
    default:return false;}
}

static MarvelStage01LiveCharacter* source_enemy(MarvelStage01EagerSession*e,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{
    size_t i=0;if(!marvel_stage01_eager_batch_verify_init(e,p,b)||!body_index(e,p,b,&i))return NULL;
    MarvelStage01LiveFactorySlot*s=e->factory.slots+i;
    if(s->cls!=MARVEL_FACTORY_CHARACTER||s->index>=e->factory.character_count)return NULL;
    MarvelStage01LiveCharacter*a=e->factory.characters+s->index;
    return (a->source->type==MARVEL_COOKED_STAGE_ENEMY||a->source->type==MARVEL_COOKED_STAGE_ENEMY_RUSHER||
       a->source->type==MARVEL_COOKED_STAGE_TROOPER_SHIELD)&&b==&a->native.common.obj&&a->reset_done&&!a->failed?a:NULL;
}
bool marvel_stage01_eager_batch_verify_post_reset(MarvelStage01EagerSession*e,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{
    MarvelStage01LiveCharacter*a=source_enemy(e,p,b);if(!a||!a->post_reset_done)return false;
    for(size_t i=0;i<e->post_reset.capacity;++i){
      const MarvelStage01EnemyPostResetEntry*v=e->post_reset.entries+i;
      if(v->actor==a)return v->allocation_generation!=0&&v->set_state_complete&&
         a->native.common.state==v->source.source_initial_state;
    }
    return false;
}
bool marvel_stage01_eager_batch_post_reset(MarvelStage01EagerSession*e,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    MarvelStage01LiveCharacter*a=source_enemy(e,p,b);
    if(!a||a->post_reset_done||!b->vt||!b->vt->postReset||
       !marvel_stage01_source_registry_active_scene(e->registry,p->room.scene))return false;
    /* Actual 211-row original source census: all six initial Idle
     * rows are ordinary Boss summon template flying Enemy. Rusher
     * overrides StateIdle (different body/anim behavior); do not
     * substitute Enemy Idle if an unexpected row reaches that state.
     * Rusher/Shield inherit actual initial waiting states and PostReset. */
    if(a->source->type==MARVEL_COOKED_STAGE_ENEMY_RUSHER){
       MarvelStage01EnemyInitialState v;
       if(!marvel_stage01_enemy_initial_state_source(p->plan.catalog,a->join->source_ordinal,&v)||v.source_initial_state==7)return false;
    }
    /* Actual concrete native VT first calls original shared Character
     * PostReset then source Enemy.InitState via retained real subtype. */
    b->vt->postReset(b,p->room.scene);
    return marvel_stage01_eager_batch_verify_post_reset(e,p,b);
}
bool marvel_stage01_eager_wave_enemy_set_active(MarvelStage01EagerSession*e,const MarvelStage01ClassAdmissionProof*p,SceneObject*b,bool v)
{
    MarvelStage01LiveCharacter*a=source_enemy(e,p,b);
    return a&&marvel_stage01_common_actor_set_active(&a->base,v)&&b->active==v;
}
bool marvel_stage01_eager_wave_enemy_message35(MarvelStage01EagerSession*e,const MarvelStage01ClassAdmissionProof*p,SceneObject*sender,SceneObject*b)
{
    const MarvelStage01SourceRegistryRow*r=NULL;MarvelCommonContext ctx;
    MarvelStage01LiveCharacter*a=source_enemy(e,p,b);
    if(!a||!sender||sender->kind!=OBJ_CAMBLOCK||!sender->initialized||sender->disposed||
       !marvel_stage01_source_registry_find_body(e->registry,sender,&r)||!r||!r->source||
       r->source->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||
       !marvel_stage01_product_common_read_context(e->common,&ctx)||ctx.active_scene!=p->room.scene||ctx.network_connected)return false;
    /* Original MessageSystem.SendMessageTo checks Initialized and calls
     * virtual ProcessMessage directly (not linked/focus broadcast).
     * Source concrete Enemy and inherited handlers do not handle 35.
     * Original EnemyRusher override dispatches 58/114/130 only; Shield
     * has no ProcessMessage override. Network=false at actual wave call. */
    return true;
}
