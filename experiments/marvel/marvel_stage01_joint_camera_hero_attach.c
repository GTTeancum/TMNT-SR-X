#include "marvel_stage01_joint_camera_hero_attach.h"
#include "marvel_stage01_class_scope_cutscene_query.h"
#include <stddef.h>
_Static_assert(offsetof(MarvelStage01JointCameraHeroAttach,scope)==0,"same actual Mission source callback receiver");
static void stage(MarvelStage01JointHeroResolver*o,uint32_t v){if(o&&o->actual_camera_scope&&o->actual_camera_scope->joint.hero_progress)*o->actual_camera_scope->joint.hero_progress=v;}
static bool fail(MarvelStage01JointHeroResolver*o){if(o)o->failed=true;return false;}
static bool actual_empty(void*u,const MarvelStage01ClassLocalScope*s,const MarvelSourcePlayerManager*m)
{
    MarvelStage01JointHeroResolver*o=u;const MarvelStage01JointBossScope*b=o&&o->actual_camera_scope?&o->actual_camera_scope->boss:NULL;
    return o&&o->enabled&&!o->failed&&b&&b->scope==s&&b->prepared&&b->finished&&b->players.prepared&&
       b->players.scope==s&&m==&b->players.manager&&m->catalog==&o->hero_inputs->catalog&&
       m->serial==o->hero_inputs->assets.serial&&s->common&&marvel_stage01_product_common_class_scene_live(s->common)&&
       s->common->class_scene_scope==s&&s->common->class_scene_token==s->token&&
       marvel_source_players_class_empty(m,s->token,&b->players)&&!m->count&&!m->last_join;
}
static bool actual_global_pools(void*u,const MarvelStage01ClassLocalScope*s,const MarvelOriginalGlobalPoolRuntime*g)
{
    MarvelStage01JointHeroResolver*o=u;const MarvelStage01JointBossScope*b=o&&o->actual_camera_scope?&o->actual_camera_scope->boss:NULL;
    return o&&o->rebound&&b&&b->scope==s&&g&&g==b->pools&&g==b->instances.global&&
       b->instances.prepared&&b->instances.bound&&!b->instances.failed&&b->instances.common==s->common&&
       b->instances.registry==&s->registry&&b->clone_verified==100&&g->prepared&&g->dictionary.initialized&&!g->dictionary.failed&&
       g->dictionary.source_generation==s->common->source_generation&&g->instance_ctx==&b->instances&&g->owns_instance_source_pool;
}
static bool actual_cinematic_scope(void*u,const MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointHeroResolver*o=u;stage(o,0xa060);
    if(!o||!o->rebound||!o->actual_camera_scope->finished||o->actual_camera_scope->boss.scope!=s||o->actual_camera_scope->controllers_verified!=30||
       o->actual_camera_scope->cinematics.scope!=s||o->actual_camera_scope->runtime.scope!=s||o->actual_camera_scope->cinematics.explicit_subset||
       o->actual_camera_scope->cinematics.expected!=30||!marvel_stage01_class_cinematics_verify(&o->actual_camera_scope->cinematics))return false;
    size_t casts=0;
    for(size_t i=0;i<30;i++){
        stage(o,0xa100+(uint32_t)i);const MarvelStage01ClassCinematicEntry*e=o->actual_camera_scope->cinematics.entries+i;
        const MarvelStage01ClassCinematicRunState*r=o->actual_camera_scope->runtime.states+i;
        if(!e->initialized||!e->reset||!e->bridge.reset_done||e->bridge.failed||e->controller.state!=MARVEL_NY_CUT_PLAYER_IDLE||
           !e->program||!e->program->initialized||e->program->begun||e->program->exhausted||e->program->owner!=e->member||
           e->controller.running||e->controller.authoredDriverFailed||r->entry!=e||r->failed||!r->bound||
           r->cast_count!=e->program->cast_count||r->fade.state||r->fade.force_intensity||
           r->fade.timer||r->fade.duration||casts>SIZE_MAX-r->cast_count)return false;
        casts+=r->cast_count;
    }
    stage(o,0xa061);if(casts!=140)return false;
#ifdef TMNX_MARVEL_CLASS_COMPLETE_CUTSCENE_QUERY
    stage(o,0xa062);MarvelStage01ClassCinematicCompleteReceipt receipt={0};
    return marvel_stage01_class_cinematic_runtime_verify_complete(&o->actual_camera_scope->runtime,&o->actual_camera_scope->cinematics,&receipt)&&
      receipt.exact_source_complete&&receipt.controllers==30&&receipt.casts==140&&receipt.player_empty==12&&
      receipt.game_object_resolved==127&&receipt.source_absent==1;
#else
    return false; /* no complete readonly original CP owner */
#endif
}
static bool peer(void*u,MarvelCookedGuid id,bool*out)
{
    MarvelStage01JointHeroResolver*o=u;
    return o&&o->enabled&&!o->failed&&o->rebound&&o->actual_camera_scope->boss.scope&&o->actual_camera_scope->boss.clone_verified==100&&
      marvel_stage01_instance_pool_runtime_peer_guid_exists(&o->actual_camera_scope->boss.instances,id,out);
}
static bool owns_transition(void*u,const MarvelStage01BodyOwner*a,const MarvelSourcePlayerManager*old,const MarvelSourcePlayerManager*replacement)
{
    MarvelStage01JointHeroResolver*o=u;stage(o,0xa021);MarvelStage01ClassLocalScope*s=o?o->actual_camera_scope->boss.scope:NULL;
    if(!o||!s||!o->enabled||o->resolved||o->rebound||a!=o->prerequisite_owner||a!=&o->hero_inputs->assets||
       a->players!=old||old!=o->old_manager||old!=&o->hero_inputs->players||
       old->count||old->last_join||!actual_empty(o,s,replacement)||
       a->animations!=s->common->common.animations||a->generation!=s->common->source_generation||
       !o->owns_unused_prerequisites(o->prerequisite_ctx,o->hero_inputs))return false;
    /* Actual same CommonRuntime source storage has no previously
     * materialized Hero, and old prerequisite source owner independently
     * proves no other native body/pool/batch/draw consumer. */
    stage(o,0xa022);for(size_t i=0;i<s->common->common.capacity;i++)if(s->common->common.actors[i].hero)return false;
    return true;
}
static bool resolve(void*u,MarvelStage01ClassLocalScope*s,MarvelLevel01JointHeroAttachReceipt*out)
{
    MarvelStage01JointHeroResolver*o=u;stage(o,0xa001);
    if(!o||!o->enabled||o->failed||o->resolved||!s||!out||!o->actual_camera_scope->finished||o->actual_camera_scope->boss.scope!=s||
       o->actual_camera_scope->boss.clone_verified!=100||o->actual_camera_scope->controllers_verified!=30||o->actual_camera_scope->blocks_verified!=16||
       !o->actual_camera_scope->camera.reset||!o->actual_camera_scope->boss.pools||!o->actual_camera_scope->boss.pools->prepared)return fail(o);
    MarvelStage01BodyOwner*a=&o->hero_inputs->assets;MarvelSourcePlayerManager*m=&o->actual_camera_scope->boss.players.manager;
    stage(o,0xa010);if(!actual_empty(o,s,m))return fail(o);
    stage(o,0xa020);if(!marvel_stage01_body_owner_rebind_empty_manager(a,m,o,owns_transition))return fail(o);
    o->rebound=true;stage(o,0xa030);
    const MarvelStage01BodyOwnerSlot*slot=marvel_stage01_body_owner_find(a,o->hero_inputs->character_id,o->hero_inputs->template_id);
    stage(o,0xa040);const MarvelClassHeroActualCameraOps*cam=marvel_stage01_class_camera_runtime_hero_ops(&o->actual_camera_scope->camera);
    if(!slot||!marvel_stage01_body_owner_owns(a,slot)||!cam||o->actual_camera_scope->cast_owners.players!=m||o->actual_camera_scope->cast_owners.body_assets)return fail(o);
    /* Bind same actual source BodyOwner to the already admitted CP30
     * original empty Manager. No CP source player selected by this. */
    o->actual_camera_scope->cast_owners.body_assets=a;
    o->peers=(MarvelClassHeroPeerGuidOps){.ctx=o,.guid_exists=peer,.actual_players=m,
         .global_pools=o->actual_camera_scope->boss.pools,.owns_actual_global_pools=actual_global_pools,
        .owns_actual_empty_players=actual_empty,.verify_actual_cutscene_scope=actual_cinematic_scope
#ifdef TMNX_MARVEL_CLASS_COMPLETE_CUTSCENE_QUERY
        ,.cinematic_runtime=&o->actual_camera_scope->runtime,.cinematic_batch=&o->actual_camera_scope->cinematics
#endif
    };
    *out=(MarvelLevel01JointHeroAttachReceipt){.assets=a,.canonical_character=o->hero_inputs->character_id,.actual_template=o->hero_inputs->template_id,
        .damage=o->damage,.process_generation=o->process_generation,.durable_allocation=o->allocation_serial,.durable_guid=o->guid_serial,
        .camera=cam,.peer_guids=&o->peers};
    stage(o,0xa050);if(!actual_global_pools(o,s,o->peers.global_pools)||!actual_cinematic_scope(o,s))return fail(o);
    stage(o,0xa070);o->resolved=true;return true;
}
bool marvel_stage01_joint_camera_hero_attach_external(MarvelStage01JointHeroResolver*o,MarvelStage01JointCameraCinematicScope*c,MarvelHeroClassInputs*h,
    const void*ctx,bool(*owns)(const void*,const MarvelHeroClassInputs*),MarvelOriginalDamageCounter*damage,uint64_t process,
    uint64_t*alloc,uint64_t*guid)
{
    if(!o||o->enabled||o->failed||!c||!c->prepared||c->failed||c->finished||c->boss.scope||
       !c->joint.ctx||c->joint.attach_hero||c->joint.resolve_actual_hero||c->joint.hero_attach_ctx||
       (!c->joint.lifecycle_only&&!c->joint.draw_actual_camera_world)||
       !h||!h->prepared||h->failed||!h->assets.prepared||h->assets.players!=&h->players||
       !h->serial||h->serial!=h->assets.serial||h->serial!=c->boss.serial||
       c->boss.characters!=&h->catalog||c->boss.player_ops!=&h->player_ops||
       !h->character_id||!h->template_id||!owns||!owns(ctx,h)||!damage||!process||!alloc||!guid)return false;
    o->actual_camera_scope=c;o->hero_inputs=h;o->prerequisite_owner=&h->assets;o->old_manager=&h->players;
    o->prerequisite_ctx=ctx;o->owns_unused_prerequisites=owns;o->damage=damage;o->process_generation=process;
    o->allocation_serial=alloc;o->guid_serial=guid;o->enabled=true;
    c->joint.attach_hero=true;c->joint.hero_attach_ctx=o;c->joint.resolve_actual_hero=resolve;
    return true;
}
bool marvel_stage01_joint_camera_hero_attach_enable(MarvelStage01JointCameraHeroAttach*o,MarvelHeroClassInputs*h,
    const void*ctx,bool(*owns)(const void*,const MarvelHeroClassInputs*),MarvelOriginalDamageCounter*damage,uint64_t process,
    uint64_t*alloc,uint64_t*guid)
{
    if(!o||o->scope.joint.ctx!=&o->scope)return false;
    return marvel_stage01_joint_camera_hero_attach_external(&o->resolver,&o->scope,h,ctx,owns,damage,process,alloc,guid);
}
