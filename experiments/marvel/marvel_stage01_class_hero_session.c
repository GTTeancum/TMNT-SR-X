#include "marvel_stage01_class_hero_session.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
static bool scope(const MarvelStage01ClassHeroSession*s)
{
    const MarvelStage01ClassLocalScope*q=s?s->scope:NULL;
    return q&&q->prepared&&!q->failed&&q->init_active&&q->reset_active&&q->common&&q->proof&&
        q->common->active==q->proof->room.scene&&marvel_stage01_product_common_class_scene_live(q->common)&&
        marvel_stage01_source_registry_active_scene(&q->registry,q->proof->room.scene)&&
        s->assets&&s->assets->prepared&&s->assets->players&&!s->assets->players->count&&
        s->assets->animations==q->common->common.animations&&s->assets->attack_fx==q->common->common.fx&&
        (!s->peer_guids||(s->peer_guids->actual_players==s->assets->players&&s->peer_guids->global_pools&&
           s->peer_guids->global_pools->prepared&&s->peer_guids->global_pools->dictionary.source_generation==q->common->source_generation&&
           s->peer_guids->owns_actual_global_pools&&s->peer_guids->owns_actual_global_pools(s->peer_guids->ctx,q,s->peer_guids->global_pools)&&s->peer_guids->owns_actual_empty_players&&
           s->peer_guids->owns_actual_empty_players(s->peer_guids->ctx,q,s->assets->players)));
}
static bool thread(void*u){MarvelStage01ClassHeroSession*s=u;return s&&s->running&&!s->failed&&scope(s);}
static bool count(void*u,uint64_t id,size_t*out)
{return thread(u)&&marvel_source_hero_pool_count(&((MarvelStage01ClassHeroSession*)u)->pool,id,out);}
static bool guid(void*u,MarvelCookedGuid id,bool*out)
{
    MarvelStage01ClassHeroSession*s=u;
    if(!thread(s)||!marvel_stage01_source_registry_guid_exists(&s->scope->registry,id,out))return false;
    if(s->peer_guids){bool peer=false;if(!s->peer_guids->ctx||!s->peer_guids->guid_exists||!s->peer_guids->guid_exists(s->peer_guids->ctx,id,&peer))return false;*out|=peer;}
    for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;++i)if(s->assets->slots[i].live&&
       !memcmp(s->assets->slots[i].input.prefix.id.identity,id.identity,16))*out=true;
    return true;
}
static bool query(void*u,MarvelStage01DetachedBody*b)
{MarvelStage01ClassHeroSession*s=u;return scope(s)&&!s->failed&&
  (!s->peer_guids||(s->peer_guids->verify_actual_cutscene_scope&&s->peer_guids->verify_actual_cutscene_scope(s->peer_guids->ctx,s->scope)))&&
  marvel_stage01_class_scope_cutscene_query(&s->query,b);}
static bool add_target(void*u,MarvelStage01DetachedBody*b)
{MarvelStage01ClassHeroSession*s=u;return thread(s)&&s->camera->add_actual_target(s->camera->ctx,s->scope,b);}
static bool visible(void*u,MarvelStage01DetachedBody*b,Rect box,bool*out)
{
    MarvelStage01ClassHeroSession*s=u;
    return scope(s)&&b&&b->player.c.scene==s->scope->proof->room.scene&&s->camera->actual_visible_rect(s->camera->ctx,b->player.c.scene,box,out);
}
/* Original nonvirtual GetValue/IsActive methods always return 0. */
static bool cheat_value(void*u,int32_t id,int32_t*out){(void)id;if(!scope(u)||!out)return false;*out=0;return true;}
static bool cheat_active(void*u,int32_t id,bool*out){(void)id;if(!scope(u)||!out)return false;*out=false;return true;}
static bool source_message(void*u,MarvelStage01DetachedBody*b,Scene*scene,MarvelStage01BodyActorVisit visit,float dt,
    SceneObject*sender,int msg,const void*payload)
{
    (void)dt;MarvelStage01ClassHeroSession*s=u;
    if(visit!=MARVEL_NATIVE_BODY_MESSAGE||!scope(s)||s->failed||!b||scene!=s->scope->proof->room.scene||
       b->player.c.scene!=scene||b->player_info||b->fixed_health.installed)return false;
    const MarvelStage01CinematicMessageValue*m=payload;
    if(msg==16){
        if(m&&(m->kind!=MARVEL_SOURCE_CINEMATIC_UNLOCK||m->sender!=sender))return false;
        /* Source Player.ProcessMessage unlock clears current, restores
         * actual Character.Visible only if source previously hid it. */
        b->source_current_cutscene=0;b->player.currentCutscene=NULL;
        if(b->source_hidden_by_cinematic){
            if(!marvel_stage01_common_actor_set_visible(&b->common,true))return false;
            b->source_hidden_by_cinematic=false;
        }
        return true;
    }
    if(msg==15||msg==30){
        MarvelCommonContext cx;
        if(!marvel_stage01_product_common_read_context(s->scope->common,&cx)||cx.network_connected||
           !query(s,b))return false; /* actual local authority */
        if(!m)return true; /* source null message extra info */
        if(m->kind!=(msg==15?MARVEL_SOURCE_CINEMATIC_LOCK:MARVEL_SOURCE_CINEMATIC_BOSS_LOCK)||m->sender!=sender)return false;
        if(!m->has_int)return true; /* typed representation of actual null extra info */
        /* Original AnimatedGameObject.get_Visible is primary Animator
         * visible; Character.IsDead -> DamageTaker.HP <=0. No selected
         * fixed HeroInfo exists in this explicit local class scope. */
        b->source_hidden_by_cinematic=b->player.c.anim.visible&&b->player.c.hp<=0&&m->int_value>0;
        return !b->source_hidden_by_cinematic||marvel_stage01_common_actor_set_visible(&b->common,false);
    }
    return false;
}
static void fault(void*u,MarvelStage01DetachedBody*b,const char*why)
{(void)b;MarvelStage01ClassHeroSession*s=u;if(s&&why&&!s->failure[0])snprintf(s->failure,sizeof s->failure,"%s",why);}
static bool fail(MarvelStage01ClassHeroSession*s,const char*why){fault(s,NULL,why);s->failed=true;s->running=false;return false;}
static void mark(MarvelStage01ClassHeroSession*s,uint32_t value){if(s->progress)s->progress[0]=value;}
bool marvel_stage01_class_hero_session_run_with_peers(MarvelStage01ClassHeroSession*s,MarvelStage01ClassLocalScope*q,
    MarvelStage01BodyOwner*a,uint64_t character,uint64_t templ,MarvelOriginalDamageCounter*damage,uint64_t process,
    const MarvelClassHeroActualCameraOps*camera,const MarvelClassHeroPeerGuidOps*peers,uint64_t*alloc,uint64_t*guids)
{
    if(!s||s->prepared||s->running||s->failed||!q||!a||!character||!templ||!damage||!process||
       !camera||!camera->ctx||!camera->add_actual_target||!camera->actual_visible_rect||!alloc||!guids||
       (peers&&(!peers->ctx||!peers->guid_exists||!peers->actual_players||!peers->global_pools||!peers->owns_actual_global_pools||!peers->owns_actual_empty_players||!peers->verify_actual_cutscene_scope||!peers->cinematic_runtime||!peers->cinematic_batch||
         !peers->owns_actual_global_pools(peers->ctx,q,peers->global_pools)||peers->actual_players!=a->players||!peers->owns_actual_empty_players(peers->ctx,q,a->players))))return false;
#ifndef TMNX_MARVEL_CLASS_COMPLETE_CUTSCENE_QUERY
    /* Old isolated compile has no explicit readonly source controller
     * owner. Any combined scope waits for actual Max full query patch. */
    if(peers)return false;
#endif
    s->scope=q;s->assets=a;s->camera=camera;s->peer_guids=peers;s->allocations=alloc;s->guids=guids;s->running=true;
    MarvelStage01NativeCutsceneNode*marker=NULL;MarvelSceneIdentity marker_id=0;
    if(!scope(s)||!marvel_stage01_source_registry_class_ready(&q->registry)||
       !marvel_stage01_class_player0spawn(q,&marker,&marker_id)||
       !marvel_stage01_body_owner_find(a,character,templ))return fail(s,"actual class-local source prerequisites");
    size_t available=0;for(size_t i=0;i<q->common->common.capacity;++i)if(!q->common->common.actors[i].registered)++available;
    if(available<MARVEL_CLASS_HERO_POOL_COUNT)return fail(s,"real shared common actor storage");
    mark(s,1);
    s->bodies=(MarvelStage01NativeBodyOwner){.allocations=s->body_rows,.capacity=MARVEL_CLASS_HERO_POOL_COUNT,
        .allocation_serial=alloc,.diagnostic_progress=s->progress?s->progress+1:NULL};
    s->query=(MarvelStage01ClassScopeCutsceneQuery){.scope=q,.bodies=&s->bodies};
#ifdef TMNX_MARVEL_CLASS_COMPLETE_CUTSCENE_QUERY
    if(peers){s->query.cinematic_runtime=peers->cinematic_runtime;s->query.cinematic_batch=peers->cinematic_batch;s->query.require_complete_room_controllers=true;}
#endif
    s->hooks=(MarvelSourceHeroRuntimeHooks){.ctx=s,.read_pool_count=count,.guid_exists_elsewhere=guid,
        .add_camera_target=add_target,.detect_local_cutscene_lock=query,.scene_visible_rect=visible,
        .cheat_value=cheat_value,.cheat_active=cheat_active,.source_actor_visit=source_message,.fault=fault};
    if(!marvel_source_hero_runtime_prepare(&s->runtime,q->common,&s->bodies,&q->registry,a->players,&s->hooks,s->runtime_rows,MARVEL_CLASS_HERO_POOL_COUNT,guids)||
       !marvel_source_hero_runtime_bind_damage_counter(&s->runtime,damage,process)||
       !marvel_source_hero_pool_prepare(&s->pool,&s->runtime,a,s->template_rows,2,s->pool_rows,MARVEL_CLASS_HERO_POOL_COUNT,s,thread)||
       (peers&&!marvel_source_hero_pool_bind_global(&s->pool,peers->global_pools,alloc)))
        return fail(s,"actual same local source HeroPool runtime");
    s->prepared=true;mark(s,2);s->pool.diagnostic_stage=s->progress?s->progress+1:NULL;
    if(!marvel_source_hero_pool_add_template(&s->pool,character,templ)||!marvel_source_hero_pool_enter(&s->pool))
        return fail(s,"actual source HeroPool template");
    mark(s,3);bool ok=marvel_source_hero_pool_grow(&s->pool,templ,MARVEL_CLASS_HERO_POOL_COUNT,true,false);
    if(!marvel_source_hero_pool_leave(&s->pool)||!ok)return fail(s,"actual source HeroPool Init");
    for(size_t i=0;i<MARVEL_CLASS_HERO_POOL_COUNT;++i){
        MarvelStage01DetachedBody*b=s->body_rows[i];
        if(!b||b->phase!=MARVEL_NATIVE_BODY_READY||!b->player.c.obj.initialized||!b->player.c.obj.disposed||
           b->player.c.obj.active||b->player.c.scene||b->player_info)return fail(s,"actual class native pool readback");
        ++s->actual_initialized;
    }
    mark(s,4);s->spawn.diagnostic_progress=s->progress?s->progress+1:NULL;
    if(!marvel_stage01_class_hero_spawn(&s->spawn,&s->pool,&q->registry,templ,marker,marker_id)||
       !s->query.queried||!marvel_stage01_source_registry_class_ready(&q->registry)){
       if(!s->failure[0])snprintf(s->failure,sizeof s->failure,"actual local original SpawnObject/Reset stage%u",s->spawn.stage);
       return fail(s,"actual local original SpawnObject/Reset");
    }
    mark(s,5);s->passed=true;s->running=false;return true;
}


bool marvel_stage01_class_hero_session_run(MarvelStage01ClassHeroSession*s,MarvelStage01ClassLocalScope*q,
    MarvelStage01BodyOwner*a,uint64_t character,uint64_t templ,MarvelOriginalDamageCounter*damage,uint64_t process,
    const MarvelClassHeroActualCameraOps*camera,uint64_t*alloc,uint64_t*guids)
{
    /* Earlier isolated diagnostic API only with no actual SceneInstance
     * pool present. Never infer its detached GUID domain from Scene members. */
    if(!q||!q->proof||!q->proof->room.scene)return false;
    const Scene*scene=q->proof->room.scene;
    for(int i=0;i<scene->poolCount;i++)if(scene->pools[i].key&&!strncmp(scene->pools[i].key,"SceneInstance:",14))return false;
    for(int i=0;i<scene->objectCount;i++)if(scene->objects[i]&&scene->objects[i]->kind==OBJ_CUTSCENE)return false;
    return marvel_stage01_class_hero_session_run_with_peers(s,q,a,character,templ,damage,process,camera,NULL,alloc,guids);
}
bool marvel_stage01_class_hero_session_posttick(MarvelStage01ClassHeroSession*s,Scene*scene,float dt)
{
    if(!s||!s->passed||s->failed||!s->spawn.complete||s->spawn.failed||
       !scope(s)||!scene||scene!=s->scope->proof->room.scene||!isfinite(dt)||dt<0||
       s->actual_hero_posttick_visits==UINT64_MAX)return false;
    MarvelStage01DetachedBody*b=s->spawn.body,*actual=NULL;
    if(!b||!marvel_stage01_native_materialized_body(&s->bodies,&b->player,&actual)||actual!=b||
       b->phase!=MARVEL_NATIVE_BODY_READY||b->player.c.scene!=scene||b->player_info||
       b->player.c.state!=MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO||b->player.c.bodyEnabled||
       !b->player.c.obj.vt||!b->player.c.obj.vt->postTick)return false;
    SceneObject*o=&b->player.c.obj;uint64_t life;
    if(!sceneNativeMembershipRead(scene->nativeMembership,scene,o,&life)||life!=s->spawn.incarnation||
       !marvel_stage01_source_registry_class_ready(&s->scope->registry))return false;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(&s->scope->common->common,&b->player.c);
    if(!e||e->hero!=b||e->source_shadow_posttick_visits==UINT64_MAX)return false;
    uint64_t before=e->source_shadow_posttick_visits;
    o->vt->postTick(o,scene,dt); /* actual original common + Player source PostTick */
    if(s->bodies.failed||s->runtime.failed||s->scope->common->failed||b->phase!=MARVEL_NATIVE_BODY_READY||
       s->scope->common->common.failed||e->source_shadow_posttick_visits!=before+1||
       !sceneNativeMembershipRead(scene->nativeMembership,scene,o,&life)||life!=s->spawn.incarnation||
       b->player_info||b->player.c.state!=MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO||b->player.c.bodyEnabled)
        return fail(s,"actual source Player.PostTick");
    ++s->actual_hero_posttick_visits;return true;
}


bool marvel_stage01_class_hero_session_message(void*u,MarvelStage01CommonRuntimeActor*e,SceneObject*sender,int32_t msg,const void*payload)
{
    MarvelStage01ClassHeroSession*s=u;
    if(!s||!s->passed||s->failed||!scope(s)||!s->spawn.complete||!e||!e->hero||e->hero!=s->spawn.body||
       (msg!=15&&msg!=16&&msg!=30))return false;
    MarvelStage01DetachedBody*b=e->hero;SceneObject*o=&b->player.c.obj;
    if(e!=marvel_stage01_common_runtime_actor(&s->scope->common->common,&b->player.c)||
       !o->vt||!o->vt->message||b->player_info||b->phase!=MARVEL_NATIVE_BODY_READY)return false;
    o->vt->message(o,b->player.c.scene,sender,msg,payload);
    return !s->failed&&!s->bodies.failed&&!s->runtime.failed&&!s->scope->common->failed&&b->phase==MARVEL_NATIVE_BODY_READY;
}
