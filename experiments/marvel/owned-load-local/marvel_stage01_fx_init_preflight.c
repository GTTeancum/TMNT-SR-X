#include "marvel_stage01_fx_init_preflight.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>

static bool original(const char *key,uint8_t *storage,size_t capacity,
    uint8_t *stream,size_t window,char *path,size_t path_capacity,MarvelCookedBytes *out)
{
    MarvelXboxOwnedFiles files={.compressed_limit=2u*1024u*1024u};
    const MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&files);
    return marvel_cooked_open_typed((MarvelCookedBytes){(const uint8_t*)key,strlen(key)},
        &ops,path,path_capacity,storage,capacity,stream,window,out)==MARVEL_COOKED_CONTENT_OK;
}
#ifdef MARVEL_IMMUTABLE_ORIGINAL_FX_SOURCE_BUILD
static bool same_key(const char*a,const char*b){
 if(!a||!b)return false;while(*a&&*b){char x=*a++,y=*b++;if(x=='\\')x='/';if(y=='\\')y='/';if(x!=y)return false;}return !*a&&!*b;
}
static bool same_span(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool owns_immutable_decoded(void*ctx,const char*logical,MarvelCookedBytes decoded,uint64_t generation){
 const MarvelStage01FXInitPreflight*p=ctx;
 if(!p||!p->source_authority||!p->source_authority->admitted||generation!=p->source_generation)return false;
 if(same_key(logical,"Attacks/Attacks"))return same_span(decoded,p->actual_attack_source);
 if(same_key(logical,"Global/GameSettings"))return p->source_authority->visits[MARVEL_SOURCE_GAME].typed&&same_span(decoded,p->actual_settings_source)&&same_span(decoded,p->source_authority->visits[MARVEL_SOURCE_GAME].decoded);
 static const char*const actors[]={"Actor2d/FX/SlowFX","Actor2d/FX/Webbed","Actor2d/FX/CosmicHold","Actor2d/FX/HealthRegen"};
 static const char*const animators[]={"Animations/FX/Status/Slowed/Slowed","Animations/FX/Status/Webbed/Webbed","Animations/FX/Status/Cosmic/Cosmic","Animations/FX/Status/Regen/Regen"};
 for(unsigned i=0;i<4;i++){
  if(same_key(logical,actors[i]))return p->actor[i].data==p->actor_storage[i]&&same_span(decoded,p->actor[i]);
  if(same_key(logical,animators[i]))return p->animator[i].data==p->animator_storage[i]&&same_span(decoded,p->animator[i]);
 }
 return false;
}
#endif
bool marvel_stage01_fx_init_preflight(MarvelStage01FXInitPreflight *p,
    MarvelStage01AttackPreflight *old,const MarvelStage01SourceAdmission *source,
    uint64_t *serial,uint8_t *stream,size_t window,char *path,size_t path_capacity)
{
    static const char *const keys[]={"FX\\SlowFX","FX\\Webbed","FX\\CosmicHold"};
    static const char *const actors[]={"Actor2d/FX/SlowFX","Actor2d/FX/Webbed","Actor2d/FX/CosmicHold"};
    static const char *const animators[]={"Animations/FX/Status/Slowed/Slowed",
        "Animations/FX/Status/Webbed/Webbed","Animations/FX/Status/Cosmic/Cosmic"};
    if(!p || p->runtime || !old || !old->mounted || !source || !source->admitted ||
        !old->original.mounted_exact || old->original.init_complete || !serial || *serial==UINT64_MAX)
        return false;
    const MarvelCookedBytes attacks=old->original.catalog.source;
    const MarvelCookedBytes settings=source->visits[MARVEL_SOURCE_GAME].decoded;
    if (!attacks.data || !attacks.size || old->original.settings_source.data!=settings.data ||
        old->original.settings_source.size!=settings.size)
        return false;
    p->step=1;
    size_t bundle_size=0;
#ifdef MARVEL_CHARACTER_FX_GATE_BUILD
    const void *bundle=dataReadFile("manifest/CommonFX.mfxb",&bundle_size);
#else
    const void *bundle=dataReadFile("manifest/AttackFX.mfxb",&bundle_size);
#endif
    if(!bundle || !bundle_size) return false;
    p->receipt=(MarvelCookedBytes){bundle,bundle_size};
    for(unsigned i=0;i<3;++i) {
        p->step=2+i;
        if(!original(actors[i],p->actor_storage[i],sizeof p->actor_storage[i],stream,window,path,path_capacity,p->actor+i) ||
            !original(animators[i],p->animator_storage[i],sizeof p->animator_storage[i],stream,window,path,path_capacity,p->animator+i))
            return false;
    }
    /* Exact diagnostic source generation follows the actual retained
     * original global read, independent of any Story context or selected
     * StageData. Preserve same decoded pointers; no second source read. */
    p->source_generation=++*serial;
#ifdef MARVEL_IMMUTABLE_ORIGINAL_FX_SOURCE_BUILD
    /* Source spans came from actual read-only mounted XISO and strict typed
     * source readers, retained unchanged in this owner. Runtime bind does
     * initial independent hashes; subsequent proof uses exact ownership. */
    p->source_authority=source;p->actual_attack_source=attacks;p->actual_settings_source=settings;
    p->immutable_ops=(MarvelAttackFXImmutableSourceOps){p,owns_immutable_decoded};
#endif
    p->step=5;
    marvel_native_attack_owner_release(&old->original);
    p->runtime=calloc(1,sizeof *p->runtime);
    if(!p->runtime || !marvel_attack_fx_runtime_prepare(p->runtime,attacks,settings,p->receipt,p->source_generation,NULL))
        return false;
#ifdef MARVEL_IMMUTABLE_ORIGINAL_FX_SOURCE_BUILD
    if(!marvel_attack_fx_runtime_bind_immutable_source(p->runtime,&p->immutable_ops))return false;
#endif
    for(unsigned i=0;i<3;++i) {
        p->step=6+i;
        if(!marvel_attack_fx_runtime_load(p->runtime,(MarvelCookedBytes){(const uint8_t*)keys[i],strlen(keys[i])},
                p->actor[i],p->animator[i]))
            return false;
        dataDecodeFinish();
        ++p->loaded_resources;
    }
    p->step=9;
    const bool init=marvel_attack_fx_runtime_init(p->runtime);
    p->registered_pools=(uint32_t)p->runtime->registered_count;
    p->add_visits=(uint32_t)p->runtime->add_visits;
    if(!init || p->registered_pools!=3 || p->add_visits!=43 ||
        !marvel_attack_fx_runtime_still_live(p->runtime))
        return false;
    const MarvelNativeAttackOwner *mounted=marvel_attack_fx_runtime_attack_owner(p->runtime);
    if(!mounted || mounted->catalog.source.data!=attacks.data || mounted->catalog.source.size!=attacks.size ||
        mounted->settings_source.data!=settings.data || mounted->settings_source.size!=settings.size ||
        mounted->list.count!=(int)old->exact_lineage_rows)
        return false;
    p->step=10;
    for(unsigned k=0;k<3;++k) {
        const MarvelStage01AttackFXPool *pool=p->runtime->registered[k];
        if(!pool || !pool->persistent || !pool->pool_generation || !pool->members || !pool->bodies)
            return false;
        for(unsigned i=0;i<16;++i) {
            const SceneObject *obj=pool->members[i];
            const MarvelAttackFXRuntimeBody *body=&p->runtime->body[k][i];
            if(!obj || obj!=&pool->bodies[i].obj || obj->kind!=OBJ_FX || !obj->pooled ||
                !obj->initialized || obj->active || !obj->disposed ||
                body->fx!=pool->bodies+i || !body->source_bound || !body->base.initialized ||
                body->base.object!=obj || !body->base.typed_messages.gate)
                return false;
            for(unsigned a=0;a<=k;++a)for(unsigned b=0;b<(a==k?i:16u);++b)
                if(p->runtime->registered[a]->members[b]==obj) return false;
            ++p->detached_bodies;
        }
    }
    p->init_live=p->detached_bodies==48;
    if(p->init_live)p->step=11;
#ifdef MARVEL_CHARACTER_FX_GATE_BUILD
    /* Exact independent original Character.Init HealthRegen pool leaf.
     * No selected Character/Player body or gameplay context is created. */
    static const uint8_t heal_key[]="FX\\HealthRegen";
    const MarvelCookedBytes key={heal_key,sizeof heal_key-1u};
    if(!p->init_live)return false;
    p->character_step=1;
    if(!original("Actor2d/FX/HealthRegen",p->actor_storage[3],sizeof p->actor_storage[3],stream,window,path,path_capacity,p->actor+3)||
       !original("Animations/FX/Status/Regen/Regen",p->animator_storage[3],sizeof p->animator_storage[3],stream,window,path,path_capacity,p->animator+3))
        return false;
    p->character_step=2;
    if(!marvel_attack_fx_runtime_load(p->runtime,key,p->actor[3],p->animator[3]))return false;
    dataDecodeFinish();
    p->character_step=3;
    if(!marvel_attack_fx_runtime_add_character_pool(p->runtime,key,5,true))return false;
    const MarvelStage01AttackFXPool *pool=p->runtime->registered[3];
    if(!pool||!pool->members||!pool->bodies||!pool->pool_generation||!pool->persistent)return false;
    const uint64_t before=pool->pool_generation;
    /* Repeat actual original AddPool semantics, verify identical retained
     * pool generation and native body addresses. Not a second hero Init. */
    SceneObject *first=pool->members[0];
    if(!marvel_attack_fx_runtime_add_character_pool(p->runtime,key,5,true)||
       !marvel_attack_fx_runtime_owns_character_pool(p->runtime,key,5,true)||
       p->runtime->registered_count!=4||p->runtime->registered[3]!=pool||
       pool->pool_generation!=before||pool->members[0]!=first||
       p->runtime->add_visits!=43||p->runtime->character_add_visits!=2)
        return false;
    p->character_registered=(uint32_t)p->runtime->registered_count;
    p->character_add_visits=(uint32_t)p->runtime->character_add_visits;
    for(unsigned i=0;i<5;++i) {
        const SceneObject *obj=pool->members[i];
        const MarvelAttackFXRuntimeBody *body=&p->runtime->body[3][i];
        if(!obj||obj!=&pool->bodies[i].obj||!obj->initialized||!obj->pooled||
           obj->active||!obj->disposed||body->fx!=pool->bodies+i||
           !body->source_bound||!body->base.initialized) return false;
        for(unsigned a=0;a<4;++a)for(unsigned b=0;b<(a==3?i:16u);++b)
            if(p->runtime->registered[a]->members[b]==obj)return false;
        ++p->character_bodies;
    }
    p->character_pool_live=marvel_attack_fx_runtime_still_live(p->runtime)&&p->character_bodies==5;
    if(p->character_pool_live)p->character_step=4;
    return p->character_pool_live;
#else
    return p->init_live;
#endif
}
