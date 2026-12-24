#include "marvel_stage01_product_room_resources.h"
#include <string.h>
static bool fail(MarvelStage01ProductRoomResources*o){if(o)o->failed=true;return false;}
static bool actual(MarvelStage01ProductRoomResources*o,const MarvelStage01RoomOwner*r)
{return o&&o->configured&&!o->failed&&o->session&&r==&o->session->room&&!r->failed&&
    r->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF&&o->authority&&o->authority->prepared&&!o->authority->failed&&o->authority->room==r;}
static bool identity(void*u,MarvelStage01RoomOwner*r,MarvelStage01Id*out)
{MarvelStage01ProductRoomResources*o=u;return actual(o,r)&&o->read_scene_identity(o->context_ctx,r,out)&&out&&*out;}
static bool overlay(void*u,const SceneObject*b,uint64_t life)
{MarvelStage01ProductRoomResources*o=u;return o&&o->prepared&&!o->failed&&o->owns_overlay(o->overlay_ctx,b,life);}
bool marvel_stage01_product_room_resources_dynamic_particle(void*u,const SceneObject*b,const MarvelParticleFXNative**out)
{
    MarvelStage01ProductRoomResources*o=u;if(!o||!o->prepared||o->failed||!b||!out)return false;
    /* Real Newspaper and additional source Particle owners, not kind-only cast. */
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!marvel_stage01_source_registry_find_body(o->registry,b,&r)||!r||!r->external||r->pending)return false;
    if(r->external_owner==&o->newspaper->spawn){
       for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;++i){
           const MarvelParticleFXNative*p=o->newspaper->spawn.particles.pool+i;
           if(b==&p->native.obj&&marvel_newspaper_particle_owns_member(&o->newspaper->spawn.particles,p)){*out=p;return true;}
       }
       return false;
    }
    return marvel_stage01_actor_particle_sources_read_body(o->actor_particles,b,out);
}
static bool source_sequence(void*u,MarvelCookedBytes key,MarvelCookedBytes raw,uint64_t gen)
{
    MarvelStage01ProductRoomResources*o=u;
    const MarvelStage01SpawnSequencePreflight*p=o&&o->authority?o->authority->sequences:NULL;
    return p&&p->accepted&&p->generation==gen&&raw.data==p->decoded.data&&raw.size==p->decoded.size&&
      marvel_native_spawn_sequence_live(&p->source)&&p->source.ops==&p->ops&&p->ops.owns_source(p->ops.ctx,key,raw,gen);
}
static bool prepare(void*u,MarvelStage01ProductRoomSession*s,MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRoomResources*o=u;
    if(!actual(o,r)||o->prepared||s!=o->session||!s->collision||s->room.phase!=MARVEL_STAGE01_ROOM_STAGED||
       !r->scene_id||!r->room_generation||r->scene->objectCount||s->common->common.capacity<384||
       s->common->common.animations!=o->authority->animations||s->common->common.particles!=o->authority->particles||
       s->launch->global!=o->authority->global||s->launch->attack!=o->authority->attack||o->cinematics->room!=r||
       o->cinematics->bus!=o->cinematic_bus||o->cinematic_bus->room!=r||o->draw->source_registry!=o->registry||o->draw->source_common!=s->common)return fail(o);
    MarvelStage01ProductCommonOwner*c=s->common;
    MarvelOriginalGlobalPoolRuntime*g=o->authority->pools;
    MarvelSourcePlayerManager*p=&o->authority->global->players;
    const uint64_t gen=o->authority->generation;
    if(!marvel_stage01_product_common_attach_room(c,r,o->cinematic_bus)||
       !o->attach_actual_source_rng(o->context_ctx,r)||!r->scene->randomCtx||
       !marvel_stage01_source_registry_prepare(o->registry,r,o->registry_rows,o->registry_capacity,o->serial,o->textures,marvel_level01_product_texture_owns)||
       !marvel_stage01_product_remaining_prepare(o->remaining,c,o->registry,p,o->remaining_hooks,o->serial)||
       !marvel_stage01_instance_pool_runtime_prepare_services(o->instances,g,c,o->registry,&o->eager->instances,o->instance_rows,6,o->instance_hooks,o->serial)||
       *o->serial==UINT64_MAX||
       !marvel_stage01_eager_session_prepare(o->eager,c,o->registry,o->authority->attack,o->authority->particles,gen,++*o->serial,
         o->authority->sequences->decoded,o,source_sequence,o->enemy_reset,o->class_context,&o->remaining->spawner.ops,&o->remaining->pickup.ops,
         &o->instances->services,&o->remaining->remaining,NULL,0,o->serial)||
       !marvel_stage01_product_remaining_bind(o->remaining,o->eager)||
       !marvel_stage01_instance_pool_runtime_bind_prepared(o->instances,&o->eager->instance_registry)||
       !marvel_stage01_product_camera_runtime_prepare(o->camera,r,o->registry,c,o->eager,o->cinematics,p,o->camera_base,o->camera_hooks,o->serial)||
       !marvel_level01_prepare_live_draw_bridge(o->draw,r)||!marvel_level01_product_texture_prepare(o->textures,o->draw,o->texture_ops)||
       !marvel_stage01_newspaper_product_prepare(o->newspaper,o->registry,c,g,o->guid,o->authority->animations,o->newspaper_actor,o->newspaper_project,gen,
          o->serial,o->asset_ctx,o->owns_asset,o->camera,marvel_stage01_product_camera_runtime_visible)||
       !marvel_stage01_actor_particle_sources_prepare_product(o->actor_particles,o->dumpster,o->cube,r,o->registry,c,o->camera,
          marvel_stage01_product_camera_runtime_visible,g,o->guid,o->authority->particles,o->authority->animations,o->dumpster_actor,o->dumpster_project,
          o->cube_actor,o->cube_project,o->serial,o->asset_ctx,o->owns_asset)||
       !marvel_stage01_product_room_visuals_prepare(o->visuals,r,o->registry,c,o->camera,o->eager,o->draw,o->textures,o,marvel_stage01_product_room_resources_dynamic_particle,overlay)||
       !marvel_stage01_product_room_actors_prepare(s->actors,r,o->registry,c,o->eager,o->camera,o->cinematics,&o->visuals->ops)||
       !marvel_stage01_product_collision_prepare(s->collision,r,o->registry,c,&o->remaining->pickup,o->camera,(MarvelStage01SoundOps*)r->storage.sound_ops,
          o->collision_source,o->collision_hooks,o->serial)||
       !marvel_stage01_original_wave_owner_prepare(s->wave,r,&o->eager->factory,&o->eager->subtypes,&o->eager->instances,o->registry,o->wave_source)||
       !marvel_stage01_product_actor_frame_router_prepare(s->frame_router,r,s->frame,o->frame_source)||
       !marvel_stage01_original_frame_owner_prepare(s->frame,r,s->wave,marvel_stage01_product_actor_frame_router_ops(s->frame_router),o->frame_rows,o->frame_capacity))return fail(o);
    o->prepared=true;return true;
}
static bool visual(void*u,MarvelStage01RoomOwner*r,size_t i,const LvlObject*row,SceneObject*b)
{MarvelStage01ProductRoomResources*o=u;return actual(o,r)&&o->prepared&&marvel_level01_bind_live_actor_visual(o->draw,r,i,row,b);}
static bool draw(void*u,MarvelStage01RoomOwner*r)
{MarvelStage01ProductRoomResources*o=u;return actual(o,r)&&o->prepared&&marvel_level01_finish_live_draw(o->draw,r);}
static bool cinematic(void*u,MarvelStage01ProductCinematicOwner*c,MarvelStage01RoomOwner*r)
{MarvelStage01ProductRoomResources*o=u;return actual(o,r)&&o->prepared&&c==o->cinematics&&marvel_stage01_product_stage_attach_room(o->stage_context,r)&&o->prepare_cinematic_backing(o->context_ctx,c,r);}
static bool finish_stage(void*u,MarvelStage01RoomOwner*r)
{MarvelStage01ProductRoomResources*o=u;return actual(o,r)&&o->prepared&&marvel_stage01_product_stage_finish_scene(o->stage_context,r);}
static bool publish(void*u,MarvelStage01RoomOwner*r)
{MarvelStage01ProductRoomResources*o=u;return actual(o,r)&&o->prepared&&o->stage_context->focused&&o->publish_context(o->context_ctx,r);}
static void revoke(void*u,MarvelStage01RoomOwner*r)
{MarvelStage01ProductRoomResources*o=u;if(o&&o->session&&r==&o->session->room)o->revoke_context(o->context_ctx,r);}
bool marvel_stage01_product_room_resources_configure(MarvelStage01ProductRoomResources*o)
{
    if(!o||o->configured||!o->session||!o->stage_context||!o->stage_context->prepared||o->stage_context->session!=o->session||!o->authority||!o->registry||!o->registry_rows||o->registry_capacity<432||
       !o->eager||!o->remaining||!o->camera||!o->cinematics||!o->cinematic_bus||!o->visuals||!o->draw||!o->textures||
       !o->actor_particles||!o->dumpster||!o->cube||!o->newspaper||!o->guid||!o->instances||!o->instance_rows||!o->frame_rows||
       o->frame_capacity<432||!o->remaining_hooks||!o->enemy_reset||!o->class_context||!o->instance_hooks||!o->camera_base||!o->camera_hooks||
       !o->collision_source||!o->collision_hooks||!o->wave_source||!o->frame_source||!o->asset_ctx||!o->owns_asset||!o->overlay_ctx||!o->owns_overlay||
       !o->context_ctx||!o->read_scene_identity||!o->attach_actual_source_rng||!o->prepare_cinematic_backing||!o->publish_context||!o->revoke_context||!o->serial)return false;
    o->services=(MarvelStage01ProductRoomSessionServices){.ctx=o,.read_scene_identity=identity,.prepare_original_resources=prepare,
       .bind_visual=visual,.finish_draw=draw,.prepare_cinematic_backing=cinematic,.finish_original_stage=finish_stage,.publish_original_context=publish,.revoke_original_context=revoke};
    o->configured=true;return true;
}

bool marvel_stage01_product_room_resources_dynamic_allocation(void*u,const SceneObject*b,uint64_t*out)
{
    MarvelStage01ProductRoomResources*o=u;
    if(!o||!o->prepared||o->failed||!b||!out)return false;
    bool found=false;*out=0;
    for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;++i){
        const MarvelStage01NewspaperMember*m=&o->newspaper->spawn.members[i];
        if(!m->identity||!m->particle||&m->particle->native.obj!=b)continue;
        if(found||!marvel_stage01_newspaper_read_allocation(&o->newspaper->spawn,m,out))return false;found=true;
    }
    return marvel_stage01_actor_particle_sources_allocation(o->actor_particles,b,out,&found)&&found&&*out;
}
