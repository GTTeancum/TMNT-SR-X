#include "marvel_stage01_class_collision_session.h"
#include <string.h>
static bool fail(MarvelStage01ClassCollisionSession*o){if(o)o->failed=true;return false;}
static void progress(MarvelStage01ClassCollisionSession*o,uint32_t stage,const SceneObject*b,const MarvelStage01TypedActor*a)
{
    if(!o)return;
    o->diagnostic_stage=stage;o->diagnostic_kind=b?(uint32_t)b->kind:UINT32_MAX;
    o->diagnostic_source_ordinal=UINT32_MAX;
    const MarvelStage01TypedCatalog*c=o->scope&&o->scope->proof?o->scope->proof->plan.catalog:NULL;
    if(a&&c&&c->objects)for(size_t i=0;i<c->object_count;i++)if(c->objects+i==a){o->diagnostic_source_ordinal=(uint32_t)i+1u;break;}
    if(b&&o->diagnostic_source_ordinal==UINT32_MAX&&b->marvelSourceOrdinalPlusOne)o->diagnostic_source_ordinal=b->marvelSourceOrdinalPlusOne;
    if(o->progress){o->progress[0]=stage;o->progress[1]=o->diagnostic_source_ordinal;o->progress[2]=o->diagnostic_kind;
        o->progress[3]=(uint32_t)o->logical.cache.invalidated.count;o->progress[4]=(uint32_t)o->source_bodies;
        o->progress[5]=(uint32_t)o->source_active;o->progress[6]=o->stats.tests;o->progress[7]=o->stats.contacts;}
}
static bool scope_live(const MarvelStage01ClassCollisionSession*o)
{
    const MarvelStage01ClassLocalScope*s=o?o->scope:NULL;MarvelCommonContext c;
    return o&&o->prepared&&!o->failed&&o->joint&&o->joint->prepared&&o->joint->complete_authored&&
        s&&s->prepared&&!s->failed&&s->proof&&s->proof->prepared&&s->proof->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
        s->common&&s->common->class_only&&s->common->class_local_scene&&s->common->room==&s->proof->room&&
        s==o->joint->camera.boss.scope&&s==o->joint->remaining.scope&&s->expected_class_count==412&&
        marvel_stage01_product_common_read_context(s->common,&c)&&c.active_scene==s->proof->room.scene&&c.room_generation==s->proof->room.room_generation&&
        !c.editor&&!c.network_connected&&marvel_stage01_source_registry_active_scene(&s->registry,c.active_scene);
}
static bool same_ref(MarvelSourceCollisionBodyRef a,MarvelSourceCollisionBodyRef b)
{return a.actual_body==b.actual_body&&a.object==b.object&&a.allocation==b.allocation;}
static size_t ref_count(const MarvelSourceCollisionList*l,MarvelSourceCollisionBodyRef r)
{size_t n=0;for(size_t i=0;i<l->count;i++)if(same_ref(l->rows[i],r))++n;return n;}
static bool candidate_lifetime(const MarvelStage01DumpsterSceneOwner*d,const SceneObject*b,uint64_t*out,bool*found)
{
    if(!d||!d->prepared||d->failed||!out||!found)return false;
    for(size_t i=0;i<MARVEL_LOOSE_PARTICLE_POOL_SIZE;i++){
        const MarvelStage01DumpsterMember*m=d->members+i;
        if(!m->identity||!m->particle||&m->particle->native.obj!=b)continue;
        if(*found||!m->allocation||!marvel_loose_particle_pool_owns_member(&d->pool,m->particle))return false;
        *out=m->allocation;*found=true;
    }
    return true;
}
static bool dynamic_lifetime(void*u,const SceneObject*b,uint64_t*out)
{
    MarvelStage01ClassCollisionSession*o=u;
    if(!scope_live(o)||!b||!out)return false;
    bool found=false;uint64_t id=0;
    MarvelStage01CommonRuntime*r=&o->scope->common->common;
    if(b->kind==OBJ_PLAYER||b->kind==OBJ_ENEMY||b->kind==OBJ_BREAKABLE){
        MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r,(const Character*)b);
        if(!e||!e->common||!e->allocation_generation||!marvel_stage01_common_actor_is_live(e->common))return false;
        /* Actual source allocation sidecar remains same for detached/
         * reattached pool member; native incarnation may legitimately change. */
        if(!(e->hero||(e->eager&&e->eager->pool_allocated)))return false;
        *out=e->allocation_generation;return true;
    }
    if(b->kind!=OBJ_PARTICLEFX||!o->newspaper||!o->newspaper->prepared||o->newspaper->failed)return false;
    MarvelStage01NewspaperSpawnOwner*n=&o->newspaper->spawn;
    for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++){
        const MarvelStage01NewspaperMember*m=n->members+i;
        if(!m->identity||!m->particle||&m->particle->native.obj!=b)continue;
        if(found||!marvel_stage01_newspaper_read_allocation(n,m,&id))return false;
        found=true;
    }
    if(!candidate_lifetime(&o->joint->dumpsters,b,&id,&found)||!candidate_lifetime(&o->joint->cube_sparks,b,&id,&found)||!found||!id)return false;
    *out=id;return true;
}
/* Source non-network direct SendMessageTo(target,11,NULL): target actual
 * Initialized then virtual ProcessMessage. Original Nova/Spiderman class
 * chain has no 11 handler (WebUsingPlayer only 133/134, Player/Character
 * others, GameObject2d18, ParisObject empty). Exact no-op class visit,
 * never broadcast or fake receiver. Initial pre-hero source Reset has none. */
static bool direct11(void*u,Scene*s,SceneObject*from,SceneObject*to,int32_t id)
{
    MarvelStage01ClassCollisionSession*o=u;
    const MarvelStage01SourceRegistryRow*f=NULL,*t=NULL;
    if(!scope_live(o)||s!=o->scope->proof->room.scene||id!=11||!from||!to||from->kind!=OBJ_MARVEL_SOUND_TRIGGER||
       to->kind!=OBJ_PLAYER||!to->initialized||to->disposed||
       !marvel_stage01_source_registry_find_body(&o->scope->registry,from,&f)||!f||!f->source||
       f->source->type!=MARVEL_COOKED_STAGE_SOUND_TRIGGER||!f->member_id||
       !marvel_stage01_source_registry_find_body(&o->scope->registry,to,&t)||!t||!t->member_id)return false;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(&o->scope->common->common,(Character*)to);
    if(!e||!e->hero||!e->common||!e->hero->plan||!e->hero->plan->lease||!e->hero->plan->lease->input||
       !marvel_stage01_common_actor_is_live(e->common)||e->character->scene!=s||o->source_direct11_visits==SIZE_MAX)return false;
    MarvelStage01BodyClass type=e->hero->plan->lease->input->type;
    if(type!=MARVEL_BODY_TEMPLATE_NOVA&&type!=MARVEL_BODY_TEMPLATE_SPIDERMAN)return false;
    ++o->source_direct11_visits;return true;
}
bool marvel_stage01_class_collision_configure(MarvelStage01ClassCollisionSession*o,MarvelStage01JointRoomScope*j,uint64_t*serial)
{
    if(!o||o->configured||!j||!j->prepared||!j->complete_authored||!serial||*serial==UINT64_MAX)return false;
    o->joint=j;o->serial=serial;o->configured=true;return true;
}
bool marvel_stage01_class_collision_prepare(void*u,MarvelStage01ClassLocalScope*s,MarvelStage01SoundOps*sound,MarvelStage01NewspaperProductOwner*n)
{
    MarvelStage01ClassCollisionSession*o=u;
    if(!o||!o->configured||o->prepared||o->failed||!s||!s->prepared||s->failed||!s->proof||
       s->proof->constructed||s->proof->initialized||s->init_active||s->reset_active||
       s!=o->joint->camera.boss.scope||s!=o->joint->remaining.scope||s->expected_class_count!=412||
       !s->common||!s->common->class_only||!s->common->class_local_scene||!s->registry.prepared||s->registry.capacity<417||
       !sound||!sound->ctx||!sound->play_original_sound||sound->body_lifecycle||!n||!n->prepared||n->failed||
       n->common!=s->common||n->spawn.registry!=&s->registry||
       !o->joint->remaining.pickup.prepared||o->joint->remaining.pickup.scope!=s||
       !o->joint->dumpsters.prepared||o->joint->dumpsters.scope!=s||!o->joint->cube_sparks.prepared||o->joint->cube_sparks.scope!=s||
       s->common->common.capacity>SIZE_MAX-12)return fail(o);
    o->scope=s;o->sound=sound;o->newspaper=n;progress(o,10,NULL,NULL);
    o->logical_ops=(MarvelSourceGameObjectCacheOps){.ctx=o,.read_actual_allocation_lifetime=dynamic_lifetime};
    if(!marvel_stage01_logical_invalidation_prepare_reset_only(&o->logical,s->common,&s->registry,&o->logical_ops,s->registry.capacity))return fail(o);
    progress(o,11,NULL,NULL);
    if(!marvel_stage01_collision_domain_prepare(&o->bodies,&s->common->common,&o->joint->remaining.pickup,s->common->common.capacity+12,NULL)||
       !marvel_stage01_pickup_eager_bind_collision_domain(&o->joint->remaining.pickup,&o->bodies))return fail(o);
    progress(o,12,NULL,NULL);
    if(!marvel_stage01_sound_trigger_body_prepare(&o->triggers,s->common,&s->registry,&o->bodies,o->serial,o,direct11))return fail(o);
    progress(o,13,NULL,NULL);
    sound->body_lifecycle=&o->triggers.lifecycle;
    o->frame=(MarvelSourceCollisionFrameOps){.ctx=&o->bodies,
       .external_body_pose=marvel_stage01_collision_domain_pickup_pose,.external_body_commit=marvel_stage01_collision_domain_pickup_commit,
       .external_body_phase=marvel_stage01_collision_domain_pickup_phase,.source_on_collision=marvel_stage01_collision_domain_on_collision,
       .source_solve_collision=marvel_stage01_collision_domain_solve_collision,.body_stats=&o->stats};
    o->prepared=true;progress(o,14,NULL,NULL);return true;
}
bool marvel_stage01_class_collision_texture(void*u,const MarvelStage01ClassLocalScope*s,size_t i)
{
    MarvelStage01ClassCollisionSession*o=u;
    return scope_live(o)&&s==o->scope&&marvel_stage01_logical_invalidation_texture(&o->logical,s,i);
}
static bool pending_body(MarvelStage01ClassCollisionSession*o,MarvelSourceCollisionBodyRef ref)
{
    MarvelSourceCollisionBodyState state;
    if(ref_count(&o->bodies.cache.invalidated,ref)!=1||
       !marvel_source_collision_cache_read(&o->bodies.cache,&ref,&state)||state.owner_scene!=o->scope->proof->room.scene)return false;
    ++o->source_bodies;
    if(state.enabled){
        ++o->source_active;
        if(state.mask)++o->source_need_test;
        if(state.type&~2047u)return false;
        for(unsigned k=0;k<MARVEL_SOURCE_COLLISION_TYPE_BITS;k++)if(state.type&(1u<<k))++o->source_type[k];
    }
    return true;
}
static bool source_pending(MarvelStage01ClassCollisionSession*o)
{
    MarvelStage01SourceRegistry*r=&o->scope->registry;
    MarvelSourceGameObjectList*l=&o->logical.cache.invalidated;
    size_t textures=0,physical=0;
    for(size_t i=0;i<r->count;i++){
        const MarvelStage01SourceRegistryRow*v=r->rows+i;size_t matches=0;
        progress(o,110,v->body,v->source);
        if(v->pending)return false;
        if(v->texture){if(!v->source||v->body)return false;
            for(size_t j=0;j<l->count;j++)if(l->rows[j].texture==v->source&&!l->rows[j].physical&&l->rows[j].room_generation==r->room->room_generation)++matches;
            ++textures;
        }else if(v->body){
            for(size_t j=0;j<l->count;j++)if(l->rows[j].physical==v->body&&!l->rows[j].texture&&l->rows[j].room_generation==r->room->room_generation&&l->rows[j].lifetime)++matches;
            ++physical;
        }else return false;
        /* Original GameObject2d.Reset always invalidates with active
         * CollisionManager. Every actual authored and spawned source
         * body/texture had that Reset in this complete source scope. */
        if(matches!=1)return false;
    }
    o->logical_pending=l->count;o->physical_pending=physical;
    return textures==5&&physical==(size_t)r->room->scene->objectCount&&l->count==physical+textures&&o->logical.texture_visits==5;
}
bool marvel_stage01_class_collision_finish(void*u,MarvelStage01ClassLocalScope*s,const MarvelLevel01FullVisibilityRecord*v)
{
    MarvelStage01ClassCollisionSession*o=u;progress(o,100,NULL,NULL);
    if(!scope_live(o)||o->completed||s!=o->scope||!s->entered_loading||!s->reset_active||!gContextLoading||
       s->proof->constructed!=412||s->proof->initialized!=412||!v||!v->completed||v->authored_physical!=412||v->authored_textures!=5||
       v->actual_scene!=s->proof->room.scene||v->actual_proof!=s->proof||!s->camera_runtime||v->actual_camera_runtime!=s->camera_runtime||v->registry_generation!=s->registry.generation||
       o->bodies.pickup_count!=9||o->triggers.count!=3||o->sound->body_lifecycle!=&o->triggers.lifecycle||
       o->bodies.cache.update_visits||o->bodies.cache.reset_visits||o->bodies.cache.active.count||o->bodies.cache.need_test.count||
       !marvel_stage01_source_registry_class_ready(&s->registry))return fail(o);
    progress(o,101,NULL,NULL);
    if(!source_pending(o))return fail(o);
    MarvelStage01CommonRuntime*r=&s->common->common;
    for(size_t i=0;i<r->capacity;i++){
        MarvelStage01CommonRuntimeActor*e=r->actors+i;
        if(!e->registered||!e->character||!e->common||!e->common->body_present||e->character->scene!=s->proof->room.scene)continue;
        progress(o,120,&e->character->obj,e->eager?e->eager->source:NULL);
        if(!e->eager||!e->eager->admitted||e->hero||!pending_body(o,(MarvelSourceCollisionBodyRef){e->common,&e->character->obj,e->allocation_generation}))return fail(o);
    }
    for(size_t i=0;i<o->bodies.pickup_count;i++){
        MarvelStage01PickupCollisionEntry*p=o->bodies.pickup+i;
        progress(o,130,p->pickup?&p->pickup->native.obj:NULL,p->body?p->body->source:NULL);
        if(!p->prepared||!p->body||!p->pickup||!pending_body(o,(MarvelSourceCollisionBodyRef){p->body,&p->pickup->native.obj,p->allocation}))return fail(o);
    }
    for(size_t i=0;i<o->triggers.count;i++){
        MarvelStage01NativeSoundTrigger*t=o->triggers.rows[i];
        progress(o,140,t?&t->obj:NULL,NULL);
        if(!t||!t->rigid.constructed||!pending_body(o,(MarvelSourceCollisionBodyRef){&t->rigid,&t->obj,t->rigid.allocation}))return fail(o);
    }
    MarvelSourceCollisionCache*c=&o->bodies.cache;progress(o,150,NULL,NULL);
    if(!o->source_bodies||c->invalidated.count!=o->source_bodies||
       !marvel_source_collision_frame_reset(r,s->proof->room.scene,s->proof->room.room_generation,&o->frame))return fail(o);
    progress(o,160,NULL,NULL);
    if(c->reset_visits!=1||c->update_visits!=1||c->invalidated.count||
       c->active.count!=o->source_active||c->need_test.count!=o->source_need_test||
       c->body_collision_tests!=o->stats.tests||c->body_collision_count!=o->stats.contacts||
       o->logical.cache.reset_visits!=1||o->logical.cache.update_visits||
       o->logical.cache.invalidated.count!=o->logical_pending)return fail(o);
    for(unsigned k=0;k<MARVEL_SOURCE_COLLISION_TYPE_BITS;k++)if(c->type[k].count!=o->source_type[k])return fail(o);
    o->completed=true;progress(o,170,NULL,NULL);return true;
}
