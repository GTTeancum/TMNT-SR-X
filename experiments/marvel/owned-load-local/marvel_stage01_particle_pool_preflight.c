#include "marvel_stage01_particle_pool_preflight.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool original(const char *name,uint8_t *storage,size_t capacity,uint8_t *stream,size_t window,
    char *path,size_t path_capacity,MarvelCookedBytes *out)
{
    MarvelXboxOwnedFiles files={.compressed_limit=2u*1024u*1024u};
    const MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&files);
    return marvel_cooked_open_typed(key(name),&ops,path,path_capacity,storage,capacity,stream,window,out)==MARVEL_COOKED_CONTENT_OK;
}
bool marvel_stage01_particle_pool_preflight(MarvelStage01ParticlePoolPreflight *p,
    const MarvelStage01SourceAdmission *source,uint64_t *serial,uint8_t *stream,size_t window,
    char *path,size_t path_capacity)
{
    static const char *const projects[]={"Particles/CarDebris","Particles/SpawnBrickDebrisHorizontal","Particles/SpawnBin"};
    static const char *const project_keys[]={"Particles\\CarDebris","Particles\\SpawnBrickDebrisHorizontal","Particles\\SpawnBin"};
    static const char *const animators[]={"Animations/Particles/CarDebris/CarDebris",
        "Animations/Particles/Garbage/Garbage","Animations/Particles/BrickDebris/BrickDebris"};
    if(!p||p->owner||!source||!source->admitted||!serial||*serial==UINT64_MAX)return false;
    p->step=1;
    size_t n=0;const void *receipt=dataReadFile("manifest/ParticleAssets.mpab",&n);
    if(!receipt||!n)return false;
    p->receipt=(MarvelCookedBytes){receipt,n};
    for(unsigned i=0;i<3;++i){
        p->step=2+i;
        if(!original(projects[i],p->project_storage[i],sizeof p->project_storage[i],stream,window,path,path_capacity,p->projects+i)||
           !original(animators[i],p->animator_storage[i],sizeof p->animator_storage[i],stream,window,path,path_capacity,p->animators+i))return false;
    }
    p->step=5;
    if(!original("Actor2d/FX/SpawnBin",p->spawn_storage,sizeof p->spawn_storage,stream,window,path,path_capacity,&p->spawn_bin))return false;
    p->source_generation=++*serial;
    p->owner=calloc(1,sizeof *p->owner);
    if(!p->owner||!marvel_particle_runtime_prepare(p->owner,p->receipt,p->source_generation,p->scene_authority,p->owns_scene_source))return false;
    for(unsigned i=0;i<3;++i){
        p->step=6+i;
        if(!marvel_particle_runtime_load_animator(p->owner,key(animators[i]),p->animators[i]))return false;
        dataDecodeFinish();++p->loaded_animators;
        if(!marvel_particle_runtime_load_project(p->owner,key(project_keys[i]),p->projects[i]))return false;
        ++p->decoded_projects;
    }
    p->step=9;
    if(!marvel_particle_runtime_load_spawnbin(p->owner,p->spawn_bin)||
        !marvel_particle_runtime_add_spawnbin(p->owner,key("FX\\SpawnBin"),5,true))return false;
    const uint64_t generation=p->owner->pool_generation;
    SceneObject *first=p->owner->members[0];
    if(!generation||!first||!marvel_particle_runtime_add_spawnbin(p->owner,key("FX\\SpawnBin"),5,true)||
        !marvel_particle_runtime_owns_spawnbin(p->owner,key("FX\\SpawnBin"),5,true)||
        p->owner->pool_generation!=generation||p->owner->members[0]!=first||p->owner->direct_count)return false;
    p->add_visits=(uint32_t)p->owner->add_visits;
    p->step=10;
    for(unsigned i=0;i<5;++i){
        const MarvelParticleFXNative *b=&p->owner->pool[i];
        const ParticleFX *fx=&b->native;
        if(!marvel_particle_fx_native_is_live(b)||!fx->obj.pooled||fx->obj.active||!fx->obj.disposed||
            fx->systemCount||!b->instances_released||b->instance_incarnation!=1||b->uninit_visits!=1||
            b->recreate_visits||b->reset_visits||p->owner->members[i]!=&fx->obj)
            return false;
        for(unsigned j=0;j<i;++j)if(p->owner->members[i]==p->owner->members[j])return false;
        ++p->detached_bodies;++p->disposed_instances;
    }
    p->step=11;
    /* Genuine independent project/native pattern-resource qualification;
     * direct Scene ParticleFX class Init belongs to actual room owner. */
    for(unsigned i=0;i<3;++i){
        MarvelParticleNativeProject *pr=&p->owner->projects[i].native;
        if(!pr->resources_bound&&!marvel_particle_native_project_bind(pr,&p->owner->project_ops))return false;
        if(!marvel_particle_native_project_still_live(pr,&p->owner->project_ops))return false;
        ++p->bound_projects;p->typed_fields+=(uint32_t)pr->field_count;
        p->patterns+=(uint32_t)pr->project.particlePatternCount;
        for(size_t j=0;j<(size_t)pr->project.particlePatternCount;++j)
            if(pr->pattern_source[j].animation_path.size&&pr->pattern_sets[j])++p->bound_pattern_resources;
    }
    p->pool_live=p->detached_bodies==5&&p->disposed_instances==5&&p->add_visits==2&&
        marvel_particle_runtime_owns_spawnbin(p->owner,key("FX\\SpawnBin"),5,true);
    if(p->pool_live)p->step=12;
    return p->pool_live;
}
