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
