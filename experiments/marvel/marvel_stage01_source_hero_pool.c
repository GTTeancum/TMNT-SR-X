#include "marvel_stage01_source_hero_pool.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static bool live(const MarvelSourceHeroPoolOwner*o){return o&&o->prepared&&!o->failed&&o->runtime&&!o->runtime->failed;}
static MarvelSourceHeroPoolSlot*row(MarvelSourceHeroPoolOwner*o,uint64_t id)
{
    if(!live(o)||!id)return NULL;
    for(size_t i=0;i<2;i++)if(o->slots[i].plan.configured&&o->slots[i].plan.slot->input.source.template_id==id)return o->slots+i;
    return NULL;
}
static bool owns_template(void*u,const MarvelStage01PoolTemplateRow*t)
{
    MarvelSourceHeroPoolOwner*o=u;MarvelSourceHeroPoolSlot*s=t?row(o,t->template_id):NULL;
    return s&&marvel_stage01_body_owner_owns(o->assets,s->plan.slot)&&
        t->typed_input==&s->plan.slot->input&&t->template_lease==s->plan.slot->lease.template_lease&&
        t->actor_template_key.data==s->plan.slot->input.source.actor_template_key.data&&
        t->actor_template_key.size==s->plan.slot->input.source.actor_template_key.size;
}
static bool pool_read(void*u,uint64_t id,const ScenePool**out)
{
    MarvelSourceHeroPoolSlot*s=row(u,id);if(!s||!out)return false;
    *out=s->registered?&s->pool:NULL;return true;
}
static bool alloc_read(void*u,const Player*p,uint64_t*out)
{MarvelSourceHeroPoolOwner*o=u;return live(o)&&marvel_stage01_native_body_allocation_generation(o->runtime->bodies,p,out);}
static bool material(void*u,const MarvelStage01PoolTemplateRow*t,const Player*p,uint64_t id)
{MarvelSourceHeroPoolOwner*o=u;return live(o)&&marvel_stage01_native_body_owns_materialization(o->runtime->bodies,t,p,id);}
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
    if(!o||o->prepared||!r||!r->prepared||!a||!a->prepared||!t||tn<2||!b||!bn||!thread)return false;
    memset(t,0,tn*sizeof *t);memset(b,0,bn*sizeof *b);*o=(MarvelSourceHeroPoolOwner){.runtime=r,.assets=a,.thread_ctx=ctx,.owns_source_game_thread=thread,.prepared=true};
    o->proof=(MarvelStage01NativePoolProofOps){.ctx=o,.owns_template_input=owns_template,.read_original_pool=pool_read,
        .read_native_allocation_generation=alloc_read,.owns_materialized_body=material,.read_original_disposed_time=time_read,
        .owns_selected_template_key=selected};
    o->registry=(MarvelStage01NativePoolRegistry){&o->proof,t,tn,b,bn};
    return true;
}
bool marvel_source_hero_pool_add_template(MarvelSourceHeroPoolOwner*o,uint64_t character,uint64_t id)
{
    if(o&&o->diagnostic_stage)*o->diagnostic_stage=101;
    if(!live(o)||row(o,id)||!o->owns_source_game_thread(o->thread_ctx))return false;
    for(size_t i=0;i<2;i++)if(!o->slots[i].plan.configured){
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
    ++o->lock_depth;return true; /* single actual serialized source game thread, recursive original lock */
}
bool marvel_source_hero_pool_leave(void*u)
{MarvelSourceHeroPoolOwner*o=u;if(!o||!o->lock_depth||!o->owns_source_game_thread(o->thread_ctx))return false;--o->lock_depth;return true;}
bool marvel_source_hero_pool_grow(void*u,uint64_t id,int32_t number,bool persistent,bool existing)
{
    MarvelSourceHeroPoolOwner*o=u;MarvelSourceHeroPoolSlot*s=row(o,id);
    if(!s||!number||number<0||!persistent||existing!=s->registered||!o->lock_depth||
        !o->owns_source_game_thread(o->thread_ctx)||s->pool.count>INT_MAX-number)return false;
    if(!existing&&number!=5)return false; /* actual original SpawnObject first missing pool size */
    size_t total=(size_t)s->pool.count+(size_t)number;
    SceneObject**v=realloc(s->pool.objects,total*sizeof *v);
    if(!v)return false;
    s->pool.objects=v;s->capacity=total;s->persistent=persistent;s->registered=true;
    /* Actual grow source list now exists; typed materializer uses exact
     * current count for original source POOLED_*_D3 name. Per-body Init
     * -> Disposed true/Active false then append, actual generation proof. */
    MarvelProductPoolScope scope={0};
    if(!publish(o,s)||!marvel_stage01_product_common_pool_begin(o->runtime->product,true,&scope)){
        o->failed=true;return false;}
    bool ok=true;
    for(int32_t i=0;i<number;i++){
        Player*p=NULL;uint64_t generation;
        if(!marvel_stage01_native_materialize_detached_player(o->runtime->bodies,&s->plan.body,&p)||
           !marvel_stage01_native_body_allocation_generation(o->runtime->bodies,p,&generation)){
            ok=false;break;}
        s->pool.objects[s->pool.count++]=&p->c.obj;
        if(!marvel_stage01_native_pool_publish_body(&o->registry,id,p,generation)){ok=false;break;}
    }
    if(!marvel_stage01_product_common_pool_end(o->runtime->product,&scope)||!ok){o->failed=true;return false;}
    s->registered_max=s->pool.count;return true;
}
