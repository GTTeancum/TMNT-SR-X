#include "marvel_stage01_source_hero_pool.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static bool live(const MarvelSourceHeroPoolOwner*o){return o&&o->prepared&&!o->failed&&o->runtime&&!o->runtime->failed;}
static MarvelSourceHeroPoolSlot*row(MarvelSourceHeroPoolOwner*o,uint64_t id)
{
    if(!live(o)||!id)return NULL;
    for(size_t i=0;i<o->slot_capacity;i++)if(o->slots[i].plan.configured&&o->slots[i].plan.slot->input.source.template_id==id)return o->slots+i;
    return NULL;
}
static bool same_pool_template(const MarvelStage01PoolTemplateRow*a,const MarvelStage01PoolTemplateRow*b)
{
    return a&&b&&a->template_id==b->template_id&&a->template_lease==b->template_lease&&
        a->typed_input==b->typed_input&&a->actor_template_key.data==b->actor_template_key.data&&
        a->actor_template_key.size==b->actor_template_key.size&&a->native_pool==b->native_pool;
}
static bool owns_template(void*u,const MarvelStage01PoolTemplateRow*t)
{
    MarvelSourceHeroPoolOwner*o=u;MarvelSourceHeroPoolSlot*s=t?row(o,t->template_id):NULL;
    const MarvelNativeBodyPoolReadBatch*q=o?o->publish_batch:NULL;
    if(!s)return false;
    bool current=q?o->publish_body&&o->publish_generation&&(s->growing||o->qualified_pool==&s->pool)&&q->plan==&s->plan.body&&
        same_pool_template(t,q->row)&&q->resources.registry==&s->plan.slot->registry&&
        q->resources.lease==&s->plan.slot->lease&&marvel_stage01_body_native_batch_live(&q->resources):
        marvel_stage01_body_owner_owns(o->assets,s->plan.slot);
    return current&&s->plan.slot->owner==o->assets&&s->plan.slot->live&&
        t->typed_input==&s->plan.slot->input&&t->template_lease==s->plan.slot->lease.template_lease&&
        t->actor_template_key.data==s->plan.slot->input.source.actor_template_key.data&&
        t->actor_template_key.size==s->plan.slot->input.source.actor_template_key.size;
}
static bool same_pool_shape(const ScenePool*a,const ScenePool*b)
{
    return a&&b&&a->key==b->key&&a->objects==b->objects&&a->count==b->count&&
        a->sceneObject==b->sceneObject&&a->ownsObjects==b->ownsObjects;
}
static bool qualified_dictionary_row(const MarvelSourceHeroPoolOwner*o,const MarvelSourceHeroPoolSlot*s)
{
    const MarvelOriginalGlobalPoolRuntime*g=o->global;
    if(!g||!g->prepared||!g->dictionary.initialized||g->dictionary.failed||
       !s->registered||s->growing||!s->persistent||s->registered_max!=s->pool.count||
       o->qualified_pool!=&s->pool||o->qualified_pool_generation!=s->global_generation||
       !same_pool_shape(&s->pool,&o->qualified_pool_shape))return false;
    size_t matches=0;
    for(size_t i=0;i<g->dictionary.count;i++){
        const MarvelOriginalGlobalPoolEntry*e=g->dictionary.entries+i;
        if(e->actual_pool==&s->pool||(e->exact_key&&s->pool.key&&!strcmp(e->exact_key,s->pool.key))){
            if(e->actual_pool!=&s->pool||e->exact_key!=s->pool.key||e->generation!=s->global_generation||!e->persistent)return false;
            ++matches;
        }
    }
    return matches==1;
}
static bool pool_read(void*u,uint64_t id,const ScenePool**out)
{
    MarvelSourceHeroPoolSlot*s=row(u,id);if(!s||!out)return false;
    MarvelSourceHeroPoolOwner*o=u;
    if(s->registered&&o->global&&!s->growing){
        if(o->qualified_pool){
            if(!o->publish_batch||!qualified_dictionary_row(o,s))return false;
        }else if(!s->global_generation||!marvel_original_global_pool_runtime_owns(o->global,&s->pool,s->global_generation))return false;
    }
    *out=s->registered?&s->pool:NULL;return true;
}
static bool alloc_read(void*u,const Player*p,uint64_t*out)
{MarvelSourceHeroPoolOwner*o=u;return live(o)&&marvel_stage01_native_body_allocation_generation(o->runtime->bodies,p,out);}
static bool material(void*u,const MarvelStage01PoolTemplateRow*t,const Player*p,uint64_t id)
{
    MarvelSourceHeroPoolOwner*o=u;if(!live(o))return false;
    if(o->publish_batch)return p==o->publish_body&&id==o->publish_generation&&
        same_pool_template(t,o->publish_batch->row)&&
        marvel_stage01_native_body_pool_batch_member(o->publish_batch,o->runtime->bodies,p,id);
    return marvel_stage01_native_body_owns_materialization(o->runtime->bodies,t,p,id);
}
static bool time_read(void*u,const Player*p,int64_t*out)
{MarvelSourceHeroPoolOwner*o=u;return live(o)&&marvel_stage01_native_body_recorded_disposed_time(o->runtime->bodies,p,out);}
static bool selected(void*u,uint64_t character,MarvelCookedBytes key,bool beyond,const MarvelStage01PoolTemplateRow*t)
{
    MarvelSourceHeroPoolOwner*o=u;MarvelSourceHeroPoolSlot*s=t?row(o,t->template_id):NULL;
    const MarvelStage01CharacterInfo*c=s?s->plan.slot->character:NULL;
    /* First-room selected fixed HeroInfo slots only; actual beyond-list
     * original default route not reached for two-hero scope. */
    return !beyond&&s&&c&&character==c->character_info&&key.size==c->actor_template.size&&
        !memcmp(key.data,c->actor_template.data,key.size)&&owns_template(o,t);
}
static bool publish(MarvelSourceHeroPoolOwner*o,MarvelSourceHeroPoolSlot*s)
{
    const MarvelStage01BodyOwnerSlot*a=s->plan.slot;
    MarvelStage01PoolTemplateRow t={a->input.source.template_id,a->lease.template_lease,a->input.source.actor_template_key,
        &a->input,s->registered?&s->pool:NULL};
    return marvel_stage01_native_pool_publish_template(&o->registry,&t);
}
bool marvel_source_hero_pool_prepare(MarvelSourceHeroPoolOwner*o,MarvelSourceHeroRuntime*r,MarvelStage01BodyOwner*a,
    MarvelStage01PoolTemplateRow*t,size_t tn,MarvelStage01PoolBodyRow*b,size_t bn,void*ctx,bool(*thread)(void*))
{
    if(!o||o->prepared||!r||!r->prepared||!a||!a->prepared||!t||tn<2||tn>MARVEL_NATIVE_HERO_CLASS_COUNT||!b||!bn||!thread)return false;
    MarvelSourceHeroPoolSlot*slots=calloc(tn,sizeof *slots);if(!slots)return false;
    memset(t,0,tn*sizeof *t);memset(b,0,bn*sizeof *b);*o=(MarvelSourceHeroPoolOwner){.runtime=r,.assets=a,.slots=slots,.slot_capacity=tn,.thread_ctx=ctx,.owns_source_game_thread=thread,.prepared=true};
    o->proof=(MarvelStage01NativePoolProofOps){.ctx=o,.owns_template_input=owns_template,.read_original_pool=pool_read,
        .read_native_allocation_generation=alloc_read,.owns_materialized_body=material,.read_original_disposed_time=time_read,
        .owns_selected_template_key=selected};
    o->registry=(MarvelStage01NativePoolRegistry){&o->proof,t,tn,b,bn};
    return true;
}
bool marvel_source_hero_pool_owns_global(void*u,const ScenePool*p,uint64_t gen)
{
    MarvelSourceHeroPoolOwner*o=u;
    if(!live(o)||!o->global||!p||!gen)return false;
    MarvelSourceHeroPoolSlot*s=NULL;
    for(size_t i=0;i<o->slot_capacity;i++)if(&o->slots[i].pool==p){if(s)return false;s=o->slots+i;}
    if(!s||!s->registered||!s->persistent||s->global_generation!=gen||!s->plan.configured||p->key!=s->key||
       !p->objects||p->count<1||(size_t)p->count>s->capacity||p->sceneObject!=-1||(!s->growing&&s->registered_max!=p->count))return false;
    /* Nonrecursive class proof. The actual native registry source owner
     * can ask the global dictionary after publication; this callback
     * instead validates exact template/body rows and native allocation. */
    const MarvelStage01PoolTemplateRow*t=NULL;
    const uint64_t id=s->plan.slot->input.source.template_id;
    for(size_t i=0;i<o->registry.template_capacity;i++)if(o->registry.templates[i].template_id==id){if(t)return false;t=o->registry.templates+i;}
    if(!t||t->native_pool!=p||s->plan.slot->owner!=o->assets||!s->plan.slot->live||
       t->typed_input!=&s->plan.slot->input||t->template_lease!=s->plan.slot->lease.template_lease||
       t->actor_template_key.data!=s->plan.slot->input.source.actor_template_key.data||
       t->actor_template_key.size!=s->plan.slot->input.source.actor_template_key.size)return false;
    /* Same exact source typed plan across actual five independently
     * initialized native bodies. Authenticate whole current resource
     * lease at both boundaries and exact source dispatch at entry,
     * verify each actual native allocation/row without repeated deep
     * resource graph proof. No batch survives this dictionary lookup. */
    MarvelNativeBodyPoolReadBatch batch={0};
    if(!marvel_stage01_native_body_pool_batch_begin(&batch,&s->plan.body,t))return false;
    bool ok=true;
    for(int i=0;i<p->count&&ok;i++){
        const SceneObject*obj=p->objects[i];const MarvelStage01PoolBodyRow*b=NULL;
        if(!obj||obj->kind!=OBJ_PLAYER||!obj->pooled||!obj->initialized){ok=false;break;}
        for(size_t j=0;j<o->registry.body_capacity;j++)if(o->registry.bodies[j].body&&(const SceneObject*)&o->registry.bodies[j].body->c.obj==obj){if(b){ok=false;break;}b=o->registry.bodies+j;}
        uint64_t allocation=0;
        if(!ok||!b||b->template_id!=id||b->template_lease!=t->template_lease||b->typed_input!=t->typed_input||
           !alloc_read(o,b->body,&allocation)||allocation!=b->allocation_generation||
           !marvel_stage01_native_body_pool_batch_member(&batch,o->runtime->bodies,b->body,allocation))ok=false;
    }
    bool retained=marvel_stage01_native_body_pool_batch_end(&batch);return ok&&retained;
}
bool marvel_source_hero_pool_bind_global(MarvelSourceHeroPoolOwner*o,MarvelOriginalGlobalPoolRuntime*g,uint64_t*serial)
{
    if(!live(o)||o->global||o->lock_depth||!g||!g->prepared||g->dictionary.source_generation!=o->runtime->product->source_generation||!serial||g->hero_ctx)return false;
    for(size_t i=0;i<o->slot_capacity;i++)if(o->slots[i].registered||o->slots[i].plan.configured)return false;
    if(!marvel_original_global_pool_runtime_attach_heroes(g,o,marvel_source_hero_pool_owns_global))return false;
    o->global=g;o->global_serial=serial;return true;
}
bool marvel_source_hero_pool_own_guid_exists(void*u,MarvelCookedGuid id,bool*out)
{
    MarvelSourceHeroPoolOwner*o=u;
    if(!live(o)||!out)return false;
    bool found=false;
    for(size_t i=0;i<o->runtime->capacity;i++){
        const MarvelSourceHeroRuntimeEntry*e=o->runtime->entries+i;
        if(!e->allocated)continue;
        if(!e->body||!e->body->allocation_generation)return false;
        found|=!memcmp(e->source_guid.identity,id.identity,16);
    }
    *out=found;return true;
}
bool marvel_source_hero_pool_add_template(MarvelSourceHeroPoolOwner*o,uint64_t character,uint64_t id)
{
    if(o&&o->diagnostic_stage)*o->diagnostic_stage=101;
    if(!live(o)||row(o,id)||!o->owns_source_game_thread(o->thread_ctx))return false;
    for(size_t i=0;i<o->slot_capacity;i++)if(!o->slots[i].plan.configured){
        MarvelSourceHeroPoolSlot*s=o->slots+i;
        s->plan.diagnostic_stage=o->diagnostic_stage;
        if(o->diagnostic_stage)*o->diagnostic_stage=102;
        if(!marvel_stage01_source_hero_plan_prepare(&s->plan,o->runtime,o->assets,character,id))return false;
        MarvelCookedBytes k=s->plan.slot->input.source.actor_template_key;
        if(k.size>=sizeof s->key||!k.size)return false;
        memcpy(s->key,k.data,k.size);s->key[k.size]=0;
        s->pool=(ScenePool){.key=s->key,.sceneObject=-1};
        if(o->diagnostic_stage)*o->diagnostic_stage=109;
        bool ok=publish(o,s);if(ok&&o->diagnostic_stage)*o->diagnostic_stage=110;
        return ok;
    }return false;
}
bool marvel_source_hero_pool_max(void*u,uint64_t id,bool*known,int32_t*out)
{MarvelSourceHeroPoolSlot*s=row(u,id);if(!s||!known||!out)return false;*known=s->registered_max>0;*out=s->registered_max;return true;}
bool marvel_source_hero_pool_count(void*u,uint64_t id,size_t*out)
{MarvelSourceHeroPoolSlot*s=row(u,id);if(!s||!out||s->pool.count<0)return false;*out=(size_t)s->pool.count;return true;}
bool marvel_source_hero_pool_enter(void*u)
{
    MarvelSourceHeroPoolOwner*o=u;
    if(!live(o)||!o->owns_source_game_thread(o->thread_ctx)||o->lock_depth==UINT_MAX)return false;
    if(o->global&&!marvel_original_global_pool_runtime_begin(o->global))return false;
    ++o->lock_depth;return true; /* same actual serialized source game thread, recursive original lock */
}
bool marvel_source_hero_pool_leave(void*u)
{MarvelSourceHeroPoolOwner*o=u;if(!o||!o->lock_depth)return false;
 /* Actual source global dictionary owns its concrete game-thread lock,
  * including finally-release after a class/source fault. */
 if(o->global){if(!marvel_original_global_pool_runtime_end(o->global))return false;}
 else if(!o->owns_source_game_thread(o->thread_ctx))return false;
 --o->lock_depth;return true;}
/* One exact original native list append -> registry publication. The
 * generic registry's duplicate source_template/material callbacks remain
 * in order; each authenticates this exact same native body, current source
 * row, resource lease/revision and dispatch. Full independent lease and
 * original slot proof bracket the one operation; no authority escapes to
 * the next body or later source game phase. */
static bool publish_one_body(MarvelSourceHeroPoolOwner*o,MarvelSourceHeroPoolSlot*s,Player*p,uint64_t generation)
{
    if(!live(o)||!s||!s->growing||!p||!generation||o->publish_batch||o->publish_body||o->publish_generation)return false;
    const uint64_t id=s->plan.slot->input.source.template_id;
    const MarvelStage01PoolTemplateRow*t=NULL;
    for(size_t i=0;i<o->registry.template_capacity;i++)if(o->registry.templates[i].template_id==id){
        if(t)return false;t=o->registry.templates+i;
    }
    if(!t||t->native_pool!=&s->pool||!owns_template(o,t))return false;
    const MarvelStage01PoolTemplateRow captured=*t;
    MarvelNativeBodyPoolReadBatch q={0};
    if(!marvel_stage01_native_body_pool_batch_begin(&q,&s->plan.body,&captured))return false;
    o->publish_batch=&q;o->publish_body=p;o->publish_generation=generation;
    bool ok=marvel_stage01_native_pool_publish_body(&o->registry,id,p,generation);
    o->publish_batch=NULL;o->publish_body=NULL;o->publish_generation=0;
    bool retained=marvel_stage01_native_body_pool_batch_end(&q)&&same_pool_template(t,&captured)&&owns_template(o,t);
    /* No usable row may survive a rejected final source lease. */
    if(ok&&!retained)(void)marvel_stage01_native_pool_retire_body(&o->registry,p,generation);
    return ok&&retained;
}
/* Read one actual current body at a time. Original generic registry
 * still resolves exact source row and disposal repeatedly in its
 * established order, but identical full global class graph checks are
 * bracketed around this read-only operation. Other current native body
 * IDs remain checked by the full global owner at both boundaries. */
static bool read_one_body(MarvelSourceHeroPoolOwner*o,const Player*p,
    const MarvelStage01PlacementPool*requested,int64_t*time)
{
    if(!live(o)||!p||(!requested&&!time)||(requested&&time)||o->publish_batch||o->publish_body||
       o->publish_generation||o->qualified_pool||!o->owns_source_game_thread(o->thread_ctx))return false;
    const MarvelStage01PoolBodyRow*b=NULL;
    for(size_t i=0;i<o->registry.body_capacity;i++)if(o->registry.bodies[i].body==p){
        if(b)return false;b=o->registry.bodies+i;
    }
    if(!b||!b->allocation_generation)return false;
    MarvelSourceHeroPoolSlot*s=row(o,b->template_id);
    if(!s||s->growing||!s->registered)return false;
    /* Actual global dictionary not present in standalone detached source
     * tests: retain their unchanged fully independent generic path. */
    if(!o->global)return time?marvel_stage01_native_pool_disposed_time(&o->registry,p,time):
        marvel_stage01_native_pool_owns_body(&o->registry,requested,p);
    const MarvelStage01PoolTemplateRow*t=NULL;
    for(size_t i=0;i<o->registry.template_capacity;i++)if(o->registry.templates[i].template_id==b->template_id){
        if(t)return false;t=o->registry.templates+i;
    }
    if(!t||t->native_pool!=&s->pool||!owns_template(o,t)||
        !marvel_original_global_pool_runtime_owns(o->global,&s->pool,s->global_generation))return false;
    const MarvelStage01PoolTemplateRow captured=*t;
    const MarvelStage01PoolBodyRow body=*b;
    MarvelNativeBodyPoolReadBatch q={0};
    if(!marvel_stage01_native_body_pool_batch_begin(&q,&s->plan.body,&captured))return false;
    o->publish_batch=&q;o->publish_body=p;o->publish_generation=body.allocation_generation;
    o->qualified_pool=&s->pool;o->qualified_pool_shape=s->pool;o->qualified_pool_generation=s->global_generation;
    int64_t value=0;
    bool ok=qualified_dictionary_row(o,s)&&(time?marvel_stage01_native_pool_disposed_time(&o->registry,p,&value):
        marvel_stage01_native_pool_owns_body(&o->registry,requested,p))&&qualified_dictionary_row(o,s);
    o->qualified_pool=NULL;o->qualified_pool_shape=(ScenePool){0};o->qualified_pool_generation=0;
    o->publish_batch=NULL;o->publish_body=NULL;o->publish_generation=0;
    bool retained=marvel_stage01_native_body_pool_batch_end(&q)&&same_pool_template(t,&captured)&&owns_template(o,t)&&
        marvel_original_global_pool_runtime_owns(o->global,&s->pool,s->global_generation)&&
        b->body==body.body&&b->allocation_generation==body.allocation_generation&&b->template_id==body.template_id&&
        b->template_lease==body.template_lease&&b->typed_input==body.typed_input&&b->disposed_time==body.disposed_time;
    if(ok&&retained&&time)*time=value;
    return ok&&retained;
}
bool marvel_source_hero_pool_disposed_time(void*u,const Player*p,int64_t*out)
{return read_one_body(u,p,NULL,out);}
bool marvel_source_hero_pool_owns_body(MarvelSourceHeroPoolOwner*o,const MarvelStage01PlacementPool*pool,const Player*p)
{return read_one_body(o,p,pool,NULL);}
static bool grow(void*u,uint64_t id,int32_t number,bool persistent,bool existing,bool preload)
{
    MarvelSourceHeroPoolOwner*o=u;MarvelSourceHeroPoolSlot*s=row(o,id);
    if(!s||!number||number<0||!persistent||existing!=s->registered||!o->lock_depth||
        !o->owns_source_game_thread(o->thread_ctx)||s->pool.count>INT_MAX-number)return false;
    if(preload){if(existing||!o->global||!o->runtime->product->pre_context||number!=o->runtime->product->common.settings.engine_typed.max_players)return false;}
    else if(!existing&&number!=5)return false; /* actual original SpawnObject first missing pool size */
    if(s->growing)return false;
    if(o->global){
        size_t matches=0;const MarvelOriginalGlobalPoolEntry*e=NULL;
        for(size_t i=0;i<o->global->dictionary.count;i++)if(!strcmp(o->global->dictionary.entries[i].exact_key,s->key)){e=o->global->dictionary.entries+i;matches++;}
        if(existing?(matches!=1||!e||!e->persistent||e->actual_pool!=&s->pool||e->generation!=s->global_generation||
             !marvel_original_global_pool_runtime_owns(o->global,&s->pool,s->global_generation)):matches!=0)return false;
    }
    size_t total=(size_t)s->pool.count+(size_t)number;
    SceneObject**v=realloc(s->pool.objects,total*sizeof *v);
    if(!v)return false;
    s->pool.objects=v;s->capacity=total;s->persistent=persistent;s->registered=true;s->growing=true;
    /* Actual grow source list now exists; typed materializer uses exact
     * current count for original source POOLED_*_D3 name. Per-body Init
     * -> Disposed true/Active false then append, actual generation proof. */
    MarvelProductPoolScope scope={0};
    MarvelProductPoolScope*actual_scope=preload&&o->preload_source_scope?o->preload_source_scope:&scope;
    bool borrowed=actual_scope!=&scope;
    if(!publish(o,s)||(borrowed?(!actual_scope->entered||actual_scope->global_restored):!marvel_stage01_product_common_pool_begin(o->runtime->product,true,actual_scope))){
        o->failed=true;return false;}
    /* Original AddPoolInternal releases its inner source dictionary lock
     * around original detached virtual Init. Production worker may retain
     * an independent outer source lock; don't release that lock. */
    bool inner_released=preload&&marvel_original_global_pool_runtime_end(o->global);
    bool ok=!preload||inner_released;
    for(int32_t i=0;i<number&&ok;i++){
        Player*p=NULL;uint64_t generation;
        if(!marvel_stage01_native_materialize_detached_player(o->runtime->bodies,&s->plan.body,&p)||
           !marvel_stage01_native_body_allocation_generation(o->runtime->bodies,p,&generation)){
            ok=false;break;}
        s->pool.objects[s->pool.count++]=&p->c.obj;
        if(!publish_one_body(o,s,p,generation)){ok=false;break;}
    }
    if(inner_released&&!marvel_original_global_pool_runtime_begin(o->global))ok=false;
    if(ok&&o->global){
        /* Original AddPoolInternal restores UseGlobalContentManager
         * before the real _poolMaxes write, DisableInvalidate after. */
        if(borrowed&&!marvel_stage01_product_common_pool_restore_global(o->runtime->product,actual_scope))ok=false;
        if(!s->global_generation&&*o->global_serial!=UINT64_MAX)s->global_generation=++*o->global_serial;
        ok=ok&&s->global_generation&&marvel_original_global_pool_runtime_register(o->global,&s->pool,s->global_generation);
    }
    bool ended=borrowed||marvel_stage01_product_common_pool_end(o->runtime->product,actual_scope);
    s->growing=false;
    if(!ended||!ok){o->failed=true;return false;}
    s->registered_max=s->pool.count;return true;
}

bool marvel_source_hero_pool_grow(void*u,uint64_t id,int32_t n,bool persistent,bool existing)
{return grow(u,id,n,persistent,existing,false);}
bool marvel_source_hero_pool_preload_character(MarvelSourceHeroPoolOwner*o,uint64_t character,uint64_t id,int32_t n,bool persistent,void*ctx,bool(*owns)(void*,uint64_t,uint64_t,int32_t,bool))
{
 if(!live(o)||!o->global||!o->runtime->product->pre_context||o->slot_capacity!=MARVEL_NATIVE_HERO_CLASS_COUNT||
    !character||!id||!persistent||n!=o->runtime->product->common.settings.engine_typed.max_players||n!=4||!owns||!ctx||!owns(ctx,character,id,n,persistent)||
    !marvel_source_hero_pool_add_template(o,character,id)||!marvel_source_hero_pool_enter(o))return false;
 bool ok=grow(o,id,n,persistent,false,true);bool released=marvel_source_hero_pool_leave(o);
 return ok&&released&&owns(ctx,character,id,n,persistent);
}
