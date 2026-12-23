#include "marvel_stage01_hero_class_proof.h"
#include <string.h>
#include <stdio.h>
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.size&&a.data==b.data&&a.size==b.size;}
static bool same(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool scope(const void*u,MarvelCookedBytes eng,MarvelCookedBytes game,uint64_t gen)
{
    const MarvelStage01HeroClassProof*p=u;
    if(!p||(!p->running&&!(p->passed&&p->phase==MARVEL_HERO_CLASS_PROOF_COMPLETE))||
        !p->original||!p->assets||!p->source_slot||
        !p->assets->players||p->assets->players->count||p->assets->players->failed||
        !p->assets->players->catalog||!p->assets->players->catalog->sealed||
        !p->original->admitted||p->original->status!=MARVEL_SOURCE_ADMITTED||
        !p->original->visits[MARVEL_SOURCE_ENGINE].typed||!p->original->visits[MARVEL_SOURCE_GAME].typed||
        !eq(eng,p->original->visits[MARVEL_SOURCE_ENGINE].decoded)||
        !eq(game,p->original->visits[MARVEL_SOURCE_GAME].decoded)||
        gen!=p->assets->generation||p->product.active||p->product.room||p->product.contexts||p->product.catalog||
        !marvel_stage01_body_owner_owns(p->assets,p->source_slot))return false;
    const MarvelNativeAttackOwner*a=marvel_attack_fx_runtime_attack_owner(p->assets->attack_fx);
    return a&&a->source_generation==gen&&eq(a->settings_source,game);
}
static bool thread(void*u)
{
    MarvelStage01HeroClassProof*p=u;
    return p&&p->running&&!p->passed&&p->phase>=MARVEL_HERO_CLASS_PROOF_SOURCE&&p->phase<=MARVEL_HERO_CLASS_PROOF_POOL;
}
static bool count(void*u,uint64_t id,size_t*out)
{
    MarvelStage01HeroClassProof*p=u;
    if(!thread(p)||!marvel_source_hero_pool_count(&p->pool,id,out))return false;
    if(p->diagnostic_progress)p->diagnostic_progress[1]=(uint32_t)*out;
    return true;
}
static void phase(MarvelStage01HeroClassProof*p,MarvelHeroClassProofPhase v)
{p->phase=v;if(p->diagnostic_progress)p->diagnostic_progress[0]=(uint32_t)v;}
static bool guid_elsewhere(void*u,MarvelCookedGuid id,bool*out)
{
    MarvelStage01HeroClassProof*p=u;
    if(!thread(p)||!out)return false;
    *out=false;
    /* Actual accepted authored template IDs plus all actual detached
     * source hero identities checked independently by HeroRuntime. No
     * invented active scene registry or user participant. */
    for(size_t i=0;i<MARVEL_BODY_OWNER_SLOTS;i++)if(p->assets->slots[i].live&&same(id,p->assets->slots[i].input.prefix.id))*out=true;
    return true;
}
static void reason(MarvelStage01HeroClassProof*p,const char*why)
{
    if(p&&!p->failure[0]&&why)snprintf(p->failure,sizeof p->failure,"%s",why);
}
static void actor_fault(void*u,MarvelStage01DetachedBody*b,const char*why)
{(void)b;reason(u,why);}
static void common_fault(void*u,const SceneObject*b,const char*why)
{(void)b;reason(u,why);}
static bool fail(MarvelStage01HeroClassProof*p,const char*why)
{reason(p,why);phase(p,MARVEL_HERO_CLASS_PROOF_FAILED);p->running=false;return false;}
bool marvel_stage01_hero_class_proof_run(MarvelStage01HeroClassProof*p,const MarvelStage01SourceAdmission*original,
    MarvelStage01BodyOwner*assets,MarvelParticleRuntimeOwner*particles,uint64_t character,uint64_t templ)
{
    if(!p||p->phase!=MARVEL_HERO_CLASS_PROOF_EMPTY||!original||!assets||!character||!templ||!assets->players||
       assets->players->count||gContextLoading)return false;
    const MarvelStage01BodyOwnerSlot*s=marvel_stage01_body_owner_find(assets,character,templ);
    if(!s)return false;
    p->original=original;p->assets=assets;p->source_slot=s;p->running=true;phase(p,MARVEL_HERO_CLASS_PROOF_SOURCE);
    MarvelCookedBytes eng=original->visits[MARVEL_SOURCE_ENGINE].decoded,game=original->visits[MARVEL_SOURCE_GAME].decoded;
    if(!scope(p,eng,game,assets->generation))return fail(p,"actual class-only global source scope");
    p->bodies=(MarvelStage01NativeBodyOwner){.allocations=p->body_storage,.capacity=MARVEL_HERO_CLASS_PROOF_CAPACITY,
        .allocation_serial=&p->allocations,.diagnostic_progress=p->diagnostic_progress?p->diagnostic_progress+2:NULL};
    p->context_hooks=(MarvelProductCommonHooks){.ctx=p,.fault=common_fault};
    if(!marvel_stage01_product_common_prepare_class_only(&p->product,eng,game,p,scope,&p->context_hooks,
        assets->attack_fx,particles,assets->animations,p->common_storage,MARVEL_HERO_CLASS_PROOF_CAPACITY,
        &p->allocations,p->message_links,256))return fail(p,"actual detached class common owner");
    phase(p,MARVEL_HERO_CLASS_PROOF_COMMON);
    p->hero_hooks=(MarvelSourceHeroRuntimeHooks){.ctx=p,.read_pool_count=count,.guid_exists_elsewhere=guid_elsewhere,.fault=actor_fault};
    if(!marvel_source_hero_runtime_prepare(&p->runtime,&p->product,&p->bodies,NULL,assets->players,
        &p->hero_hooks,p->runtime_storage,MARVEL_HERO_CLASS_PROOF_CAPACITY,&p->guids)||
       !marvel_source_hero_pool_prepare(&p->pool,&p->runtime,assets,p->pool_template_storage,2,
        p->pool_body_storage,MARVEL_HERO_CLASS_PROOF_CAPACITY,p,thread))return fail(p,"actual class-only hero runtime");
    phase(p,MARVEL_HERO_CLASS_PROOF_RUNTIME);
    if(!marvel_source_hero_pool_add_template(&p->pool,character,templ))return fail(p,"actual source retained hero template plan");
    phase(p,MARVEL_HERO_CLASS_PROOF_TEMPLATE);
    const uint64_t menu_start=assets->grab_menu->init_visits;
    const uint64_t regen_start=assets->attack_fx->character_add_visits;
    if(!marvel_source_hero_pool_enter(&p->pool))return fail(p,"actual original class pool lock");
    bool ok=marvel_source_hero_pool_grow(&p->pool,templ,MARVEL_HERO_CLASS_PROOF_CAPACITY,true,false);
    if(!marvel_source_hero_pool_leave(&p->pool)||!ok)return fail(p,"actual original detached hero AddPool/Init");
    phase(p,MARVEL_HERO_CLASS_PROOF_POOL);
    p->actual_menu_init_visits=assets->grab_menu->init_visits-menu_start;
    p->actual_character_pool_visits=assets->attack_fx->character_add_visits-regen_start;
    for(size_t i=0;i<MARVEL_HERO_CLASS_PROOF_CAPACITY;i++){
        MarvelStage01DetachedBody*b=p->body_storage[i],*actual=NULL;
        if(!b||!marvel_stage01_native_materialized_body(&p->bodies,&b->player,&actual)||actual!=b||
           b->phase!=MARVEL_NATIVE_BODY_READY||b->player.c.scene||b->player.c.obj.index!=-1||
           b->player_info||b->fixed_hero||b->alternate_hero||b->character_info||b->fixed_health.installed||
           b->player.c.obj.active||!b->player.c.obj.initialized||!b->player.c.obj.disposed||
           !b->player.c.obj.pooled||!b->disposed_time_observed||!b->common.initialized||!b->common.body_present||
           !b->hero_components||!b->hero_components->initialized||!b->hero_components->ring.initialized||
           b->hero_components->ring.owner!=&b->player)return fail(p,"native detached hero readback");
        MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(&p->runtime,b);
        if(!e||!e->reloadable||!e->subclass_initialized||e->registered||e->pending||!e->trail.initialized||
           b->common.state_count!=(s->input.type==MARVEL_BODY_TEMPLATE_NOVA?41u:46u))return fail(p,"actual source hero lifecycle readback");
        if(s->input.type==MARVEL_BODY_TEMPLATE_SPIDERMAN){
            if(!e->web.initialized||e->web.owner!=b||e->web.width!=(size_t)p->product.common.settings.engine_typed.logical_resolution[0]||
               e->web.rope.visible||b->web_tip.set!=e->web.rope.set)return fail(p,"actual hidden original WebUsingPlayer components");
            ++p->actual_rope_components;}
        for(size_t j=0;j<i;j++)if(b==p->body_storage[j]||same(b->source_instance_guid,p->body_storage[j]->source_instance_guid))
            return fail(p,"source clone identity collision");
        ++p->actual_bodies;++p->actual_initialized;++p->actual_disposed;++p->actual_trails;++p->actual_rings;
    }
    MarvelStage01PlacementPool pool;
    if(!marvel_stage01_native_pool_view(&p->pool.registry,templ,&pool)||!pool.native_pool||
       pool.native_pool->count!=MARVEL_HERO_CLASS_PROOF_CAPACITY||p->product.active||p->product.link_count||
       p->product.collision_invalidation_disabled||p->product.class_global_content||p->pool.lock_depth||assets->players->count||
       p->actual_menu_init_visits!=MARVEL_HERO_CLASS_PROOF_CAPACITY||p->actual_character_pool_visits!=MARVEL_HERO_CLASS_PROOF_CAPACITY)
        return fail(p,"actual detached pool completed original global visits");
    phase(p,MARVEL_HERO_CLASS_PROOF_COMPLETE);p->passed=true;p->running=false;return true;
}
