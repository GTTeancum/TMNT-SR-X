#include "marvel_stage01_live_actor_dispatch.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static bool fail(MarvelStage01LiveFactoryOwner *f)
{ if(f)f->failed=true;return false; }
static MarvelStage01LiveFactoryClass cls(MarvelCookedStageType t)
{
    switch(t){
    case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:case MARVEL_COOKED_STAGE_TROOPER_SHIELD:
    case MARVEL_COOKED_STAGE_BEETLE:case MARVEL_COOKED_STAGE_BREAKABLE:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:
        return MARVEL_FACTORY_CHARACTER;
    case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:return MARVEL_FACTORY_SPAWNER;
    case MARVEL_COOKED_STAGE_HEALTH_PICKUP:case MARVEL_COOKED_STAGE_ENERGY_PICKUP:case MARVEL_COOKED_STAGE_CUBE_PICKUP:
        return MARVEL_FACTORY_PICKUP;
    case MARVEL_COOKED_STAGE_PARTICLE_FX:return MARVEL_FACTORY_PARTICLE;
    default:return MARVEL_FACTORY_OTHER;
    }
}
static bool bytes(MarvelCookedBytes a,MarvelCookedBytes b)
{ return a.data==b.data&&a.size==b.size; } /* same immutable source bytes, not a copied name */
static bool prefix(const MarvelCookedObjectPrefix *a,const MarvelCookedObjectPrefix *b)
{
    return bytes(a->reader_name,b->reader_name)&&bytes(a->instance_properties,b->instance_properties)&&
        bytes(a->name,b->name)&&bytes(a->render_priority,b->render_priority)&&!memcmp(a->id.identity,b->id.identity,16)&&
        a->x==b->x&&a->y==b->y&&a->z==b->z&&a->starts_active==b->starts_active;
}
static bool live(const MarvelStage01LiveFactoryOwner *f)
{
    return f&&f->configured&&!f->failed&&f->room&&f->room->plan&&f->room->plan->catalog&&
        f->slot_count==f->room->plan->join_count&&f->source_generation&&f->source_owner&&
        f->slots&&f->characters&&f->spawners&&f->pickups&&f->particles&&f->particle_owner;
}
static void release_alloc(MarvelStage01LiveFactoryOwner *f)
{
    free(f->slots);free(f->characters);free(f->spawners);free(f->pickups);free(f->particles);
    f->slots=NULL;f->characters=NULL;f->spawners=NULL;f->pickups=NULL;f->particles=NULL;
}
bool marvel_stage01_live_factory_configure(MarvelStage01LiveFactoryOwner *f,MarvelStage01RoomOwner *room,
    uint64_t generation,uint64_t owner,const MarvelStage01LiveCharacterOps *co,const MarvelStage01LiveSpawnerOps *so,
    const MarvelStage01LivePickupOps *po,MarvelParticleRuntimeOwner *particle)
{
    if(!f||f->configured||f->failed||!room||!room->plan||!room->plan->catalog||!room->plan->joins||
       !generation||!owner||!co||!so||!po||!particle||room->phase>MARVEL_STAGE01_ROOM_STAGED||
       (room->scene&&room->scene->objectCount)||
       room->plan->join_count!=412||room->plan->catalog->object_count!=417)return false;
    const MarvelStage01RoomPlan *p=room->plan;
    f->room=room;f->source_generation=generation;f->source_owner=owner;f->character_ops=co;
    f->spawner_ops=so;f->pickup_ops=po;f->particle_owner=particle;f->slot_count=p->join_count;
    f->slots=calloc(f->slot_count,sizeof *f->slots);
    if(!f->slots)return fail(f);
    bool source_seen[417]={0};
    for(size_t i=0;i<f->slot_count;++i){
        const MarvelStage01ActorJoin *j=p->joins+i;
        if(j->emitted_index!=i||j->source_ordinal>=p->catalog->object_count||source_seen[j->source_ordinal]){
            release_alloc(f);return fail(f);
        }
        source_seen[j->source_ordinal]=true;
        const MarvelStage01TypedActor *a=p->catalog->objects+j->source_ordinal;
        if(a->is_texture||memcmp(j->source_guid.identity,a->common.id.identity,16)){
            release_alloc(f);return fail(f);
        }
        MarvelStage01LiveFactorySlot *s=f->slots+i;s->cls=cls(a->type);
        switch(s->cls){
        case MARVEL_FACTORY_CHARACTER:s->index=f->character_count++;break;
        case MARVEL_FACTORY_SPAWNER:s->index=f->spawner_count++;break;
        case MARVEL_FACTORY_PICKUP:s->index=f->pickup_count++;break;
        case MARVEL_FACTORY_PARTICLE:s->index=f->particle_count++;break;
        default:break;
        }
    }
    /* All non-Texture original occurrences are accounted for once. */
    for(size_t i=0;i<p->catalog->object_count;++i)
        if(source_seen[i]==p->catalog->objects[i].is_texture){release_alloc(f);return fail(f);}
    if(f->character_count!=224||f->spawner_count!=11||f->pickup_count!=9||f->particle_count!=3){
        release_alloc(f);return fail(f);
    }
    f->characters=sceneObjectsAlloc(f->character_count,sizeof *f->characters);
    f->spawners=sceneObjectsAlloc(f->spawner_count,sizeof *f->spawners);
    f->pickups=sceneObjectsAlloc(f->pickup_count,sizeof *f->pickups);
    f->particles=sceneObjectsAlloc(f->particle_count,sizeof *f->particles);
    if(!f->characters||!f->spawners||!f->pickups||!f->particles){release_alloc(f);return fail(f);}
    f->configured=true;return live(f);
}
static MarvelStage01LiveFactorySlot *slot(const MarvelStage01LiveFactoryOwner *f,const MarvelStage01RoomOwner *room,
    const MarvelStage01ActorJoin *j,const MarvelStage01TypedActor *a)
{
    if(!live(f)||room!=f->room||!j||j->emitted_index>=f->slot_count||
       j!=room->plan->joins+j->emitted_index||j->source_ordinal>=room->plan->catalog->object_count||
       a!=room->plan->catalog->objects+j->source_ordinal||f->slots[j->emitted_index].cls!=cls(a->type))return NULL;
    return f->slots+j->emitted_index;
}
bool marvel_stage01_live_factory_owns_particle_source(const void *opaque,const MarvelParticleFXSource *source)
{
    const MarvelStage01LiveFactoryOwner *f=opaque;
    if(!live(f)||!source||source->source_owner!=f->source_owner||source->source_generation!=f->source_generation||
       source->complete_source.data)return false;
    for(size_t i=0;i<f->particle_count;++i){
        const MarvelStage01LiveParticle *p=f->particles+i;
        if(source!=&p->source||!p->join)continue;
        const MarvelStage01TypedActor *a=f->room->plan->catalog->objects+p->join->source_ordinal;
        return a->type==MARVEL_COOKED_STAGE_PARTICLE_FX&&prefix(&source->prefix,&a->common)&&
            bytes(source->tail.bytes,a->accepted_tail.bytes)&&source->tail.at==a->accepted_tail.at;
    }
    return false;
}
bool marvel_stage01_live_factory_construct(void *opaque,MarvelStage01RoomOwner *room,
    const MarvelStage01ActorJoin *j,const MarvelStage01TypedActor *a,const LvlObject *row,SceneObject **out)
{
    MarvelStage01LiveFactoryOwner *f=opaque;MarvelStage01LiveFactorySlot *s=slot(f,room,j,a);
    if(!s||!row||!out||s->actor||row->kind!=LVL_OBJ_OTHER||row->data!=-1||!room->scene||
       room->phase!=MARVEL_STAGE01_ROOM_STAGED)return fail(f);
    Scene *scene=room->scene;int n=scene->objectCount,l=scene->levelCount;
    if(n>=SCENE_MAX_OBJECTS||l>=SCENE_MAX_OBJECTS)return fail(f);
    size_t i=s->index;SceneObject *o=NULL;
    switch(s->cls){
    case MARVEL_FACTORY_CHARACTER:
        if(!marvel_stage01_live_character_construct(f->characters+i,room,j,row,f->character_ops,&o))return fail(f);
        break;
    case MARVEL_FACTORY_SPAWNER:
        if(!marvel_stage01_live_spawner_construct(f->spawners+i,room,j,row,f->spawner_ops,&o))return fail(f);
        break;
    case MARVEL_FACTORY_PICKUP:
        if(!marvel_stage01_live_pickup_construct(f->pickups+i,room,j,row,f->pickup_ops,&o))return fail(f);
        break;
    case MARVEL_FACTORY_PARTICLE:{
        MarvelStage01LiveParticle *p=f->particles+i;
        p->join=j;p->row=row;
        if(!marvel_particle_fx_source_read(&a->common,a->accepted_tail,f->source_generation,f->source_owner,&p->source)||
           !marvel_particle_runtime_prepare_direct_shell(f->particle_owner,&p->source,row->name,&p->native))return fail(f);
        o=&p->native.native.obj;sceneAdd(scene,o);
        p->admitted=scene->objectCount==n+1&&scene->levelCount==l+1;
        if(!p->admitted)return fail(f);
        break;
    }
    default:return fail(f); /* no fake class or generic native object */
    }
    if(!o||o->initialized||o->kind!=j->native_kind||scene->objectCount!=n+1||scene->levelCount!=l+1||
       scene->objects[n]!=o||scene->level[l]!=o)return fail(f);
    s->actor=o;*out=o;return true;
}
bool marvel_stage01_live_factory_qualify(void *opaque,const MarvelStage01RoomOwner *room,
    const MarvelStage01ActorJoin *j,const MarvelStage01TypedActor *a,const SceneObject *o)
{
    const MarvelStage01LiveFactoryOwner *f=opaque;
    const MarvelStage01LiveFactorySlot *s=slot(f,room,j,a);
    if(!s||!o||s->actor!=o||o->kind!=j->native_kind||o->index<0||o->index>=room->scene->objectCount||
       room->scene->objects[o->index]!=o)return false;
    size_t i=s->index;
    switch(s->cls){
    case MARVEL_FACTORY_CHARACTER:return marvel_stage01_live_character_matches(f->characters+i,o);
    case MARVEL_FACTORY_SPAWNER:return marvel_stage01_live_spawner_matches(f->spawners+i,o);
    case MARVEL_FACTORY_PICKUP:return marvel_stage01_live_pickup_matches(f->pickups+i,o);
    case MARVEL_FACTORY_PARTICLE:{
        const MarvelStage01LiveParticle *p=f->particles+i;
        return p->admitted&&p->join==j&&p->native.shell_prepared&&o==&p->native.native.obj&&
            marvel_stage01_live_factory_owns_particle_source(f,&p->source)&&
            (!o->initialized||marvel_particle_fx_native_is_live(&p->native));
    }
    default:return false;
    }
}
bool marvel_stage01_live_factory_init_actor(MarvelStage01LiveFactoryOwner *f,MarvelSceneIdentity id)
{
    if(!live(f)||!id||f->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED)return fail(f);
    SceneObject *o=NULL;
    if(!marvel_scene_identity_resolve(&f->room->identities,id,&o)||!o||o->initialized)return fail(f);
    for(size_t i=0;i<f->slot_count;++i){
        MarvelStage01LiveFactorySlot *s=f->slots+i;
        if(s->actor!=o)continue;
        const MarvelStage01ActorReceipt *r=f->room->storage.receipts+i;
        const MarvelStage01ActorJoin *j=f->room->plan->joins+i;
        const MarvelStage01TypedActor *a=f->room->plan->catalog->objects+j->source_ordinal;
        if(s->source_init||r->actor_id!=id||!marvel_stage01_live_factory_qualify(f,f->room,j,a,o))return fail(f);
        size_t n=s->index;bool ready=false;
        switch(s->cls){
        case MARVEL_FACTORY_CHARACTER:ready=marvel_stage01_live_character_init(f->characters+n);break;
        case MARVEL_FACTORY_SPAWNER:ready=marvel_stage01_live_spawner_init(f->spawners+n);break;
        case MARVEL_FACTORY_PICKUP:ready=marvel_stage01_live_pickup_init(f->pickups+n);break;
        case MARVEL_FACTORY_PARTICLE:{
            MarvelStage01LiveParticle *p=f->particles+n;
            ready=marvel_particle_runtime_init_direct(f->particle_owner,&p->source,p->row->name,f->room->scene,&p->native);
            break;
        }
        default:return fail(f);
        }
        if(!ready||!o->initialized||!marvel_stage01_live_factory_qualify(f,f->room,j,a,o))return fail(f);
        s->source_init=true;return true;
    }
    return fail(f);
}
bool marvel_stage01_live_factory_ready(const MarvelStage01LiveFactoryOwner *f)
{
    if(!live(f)||f->room->receipt_count!=f->slot_count)return false;
    for(size_t i=0;i<f->slot_count;++i){
        const MarvelStage01LiveFactorySlot *s=f->slots+i;
        if(s->cls==MARVEL_FACTORY_OTHER)continue;
        const MarvelStage01ActorJoin *j=f->room->plan->joins+i;
        if(!s->source_init||!s->actor||!s->actor->initialized||
           !marvel_stage01_live_factory_qualify((void *)f,f->room,j,f->room->plan->catalog->objects+j->source_ordinal,s->actor)||
           !marvel_stage01_room_verify_actor_join(f->room,f->room->scene,i,f->room->storage.receipts[i].admitted_row,s->actor))return false;
        switch(s->cls){
        case MARVEL_FACTORY_CHARACTER:
            if(!f->characters[s->index].post_reset_done)return false;
            break;
        case MARVEL_FACTORY_SPAWNER:
            if(!f->spawners[s->index].reset_done)return false;
            break;
        case MARVEL_FACTORY_PICKUP:
            if(!f->pickups[s->index].reset_done)return false;
            break;
        case MARVEL_FACTORY_PARTICLE:break;
        default:return false;
        }
    }
    return true;
}
bool marvel_stage01_live_factory_setup_enemy_spawner(MarvelStage01LiveFactoryOwner *f,MarvelStage01LiveCharacter *e)
{
    static const uint8_t zero[16]={0};
    if(!live(f)||!e||e->room!=f->room||!e->join||!marvel_stage01_live_character_matches(e,&e->native.common.obj))return fail(f);
    MarvelStage01EnemyCarrier source;
    if(!marvel_stage01_enemy_carrier_source(f->room->plan->catalog,e->join->source_ordinal,&source))return fail(f);
    if(!memcmp(source.spawner.identity,zero,16))return true; /* original empty handle is genuine no spawner */
    for(size_t i=0;i<f->spawner_count;++i)
        if(!memcmp(source.spawner.identity,f->spawners[i].source.guid.identity,16))
            return marvel_stage01_live_spawner_setup(f->spawners+i,e)||fail(f);
    return fail(f); /* a nonempty original handle must resolve real typed member */
}
bool marvel_stage01_live_factory_move_pickup(MarvelStage01LiveFactoryOwner *f,SceneObject *o,float dt)
{
    if(!live(f)||!o||o->kind!=OBJ_PICKUP)return fail(f);
    for(size_t i=0;i<f->pickup_count;++i)
        if(&f->pickups[i].native.obj==o)return marvel_stage01_live_pickup_move(f->pickups+i,dt)||fail(f);
    return fail(f);
}
bool marvel_stage01_live_factory_dispose(MarvelStage01LiveFactoryOwner *f,
    bool (*owns_completed_native_teardown)(void *,const MarvelStage01LiveFactoryOwner *),void *ctx)
{
    if(!f||!f->configured||!f->room||f->room->phase!=MARVEL_STAGE01_ROOM_RETIRED||
       !owns_completed_native_teardown||!owns_completed_native_teardown(ctx,f))return false;
    /* Native scene and Level free must already have consumed borrowed actor
     * pointers. Room caller owns resource-release ordering. */
    release_alloc(f);f->configured=false;return true;
}
