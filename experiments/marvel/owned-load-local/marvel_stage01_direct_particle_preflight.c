#include "marvel_stage01_direct_particle_preflight.h"
#include <stdlib.h>
#include <string.h>
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data==b.data&&a.size==b.size;}
bool marvel_stage01_direct_particle_owns(const void *ctx,const MarvelParticleFXSource *s)
{
    const MarvelStage01DirectParticlePreflight *p=ctx;
    if(!p||!p->qualifies||!p->profile||!p->catalog||!s||s->complete_source.data||
        s->source_generation!=p->generation||s->source_owner!=p->source_owner||
        !same(p->catalog->accepted_scene,p->source->original.scene_bytes))return false;
    for(size_t i=0;i<p->matched_rows;++i){
        if(s!=p->rows+i)continue;
        const MarvelStage01TypedActor *a=p->catalog->objects+p->ordinal[i];
        const MarvelProductActorJoin *j=p->profile->joins+p->emitted[i];
        return a->type==MARVEL_COOKED_STAGE_PARTICLE_FX&&j->source_ordinal==p->ordinal[i]&&
            j->emitted_index==p->emitted[i]&&j->source_type==(uint32_t)a->type&&
            !memcmp(j->guid,a->common.id.identity,16)&&!memcmp(s->prefix.id.identity,a->common.id.identity,16)&&
            same(s->prefix.reader_name,a->common.reader_name)&&same(s->prefix.name,a->common.name)&&
            same(s->prefix.instance_properties,a->common.instance_properties)&&
            same(s->prefix.render_priority,a->common.render_priority)&&s->prefix.starts_active==a->common.starts_active&&
            s->prefix.x==a->common.x&&s->prefix.y==a->common.y&&s->prefix.z==a->common.z&&
            same(s->tail.bytes,a->accepted_tail.bytes)&&s->tail.at==a->accepted_tail.at;
    }
    return false;
}
bool marvel_stage01_direct_particle_preflight(MarvelStage01DirectParticlePreflight *p,
    MarvelStage01ParticlePoolPreflight *pool,const MarvelStage01SourceAdmission *source,
    const MarvelStage01TypedCatalog *c,const MarvelProductLevelView *v,
    const void *level,size_t extent,uint64_t *serial)
{
    if(!p||p->step||!pool||!pool->pool_live||!pool->owner||!source||!source->admitted||
        !c||!v||!level||!serial||*serial==UINT64_MAX||
        pool->owner->scene_source_owner!=p||pool->owner->owns_scene_source!=marvel_stage01_direct_particle_owns||
        !same(c->accepted_scene,source->original.scene_bytes)||v->trailer->join_count!=412||
        !marvel_product_level_match_source_stamp(v,MARVEL_PRODUCT_SOURCE_SCENE,c->accepted_scene.data,c->accepted_scene.size)||
        v->header!=(const LvlHeader*)level||v->header->objectsOffset>extent||
        412u*sizeof(LvlObject)>extent-v->header->objectsOffset)return false;
    p->step=1;p->source=source;p->catalog=c;p->profile=v;p->generation=pool->source_generation;p->source_owner=++*serial;
    const LvlObject *objects=(const LvlObject *)((const uint8_t*)level+v->header->objectsOffset);
    for(size_t i=0;i<v->trailer->join_count;++i){
        const MarvelProductActorJoin *j=v->joins+i;
        if(j->source_ordinal>=c->object_count||j->emitted_index!=i)return false;
        const MarvelStage01TypedActor *a=c->objects+j->source_ordinal;
        if(a->type!=MARVEL_COOKED_STAGE_PARTICLE_FX)continue;
        size_t n=p->matched_rows;
        const LvlObject *row=objects+i;
        if(n>=3||j->native_kind!=OBJ_PARTICLEFX||j->packed_kind!=LVL_OBJ_OTHER||j->packed_data!=-1||
            row->kind!=LVL_OBJ_OTHER||row->data!=-1||memcmp(j->guid,a->common.id.identity,16)||
            row->pos[0]!=a->common.x||row->pos[1]!=a->common.y||row->pos[2]!=a->common.z||
            !memchr(row->name,0,sizeof row->name)||!marvel_cooked_string_equals(a->common.name,row->name)||
            !marvel_particle_fx_source_read(&a->common,a->accepted_tail,p->generation,p->source_owner,p->rows+n))return false;
        p->ordinal[n]=j->source_ordinal;p->emitted[n]=i;++p->matched_rows;
    }
    if(p->matched_rows!=3)return false;
    p->step=2;p->qualifies=true;
    Scene *scene=calloc(1,sizeof *scene);
    SceneNativeMembership *membership=calloc(1,sizeof *membership);
    MarvelParticleFXNative *native=calloc(3,sizeof *native);
    MarvelSceneIdentityOwner ids={0};MarvelSceneIdentitySlot slots[3]={0};MarvelSceneIdentity keys[3]={0};
    uint64_t native_serial=0,id_serial=0;
    bool attached=false;
    if(!scene||!membership||!native||
       !marvel_stage01_install_native_membership(scene,membership,&ids,slots,3,&native_serial,&id_serial))goto retire;
    attached=true;p->step=3;
    /* Actual source class shells physically admitted before their class Init.
     * This isolated Scene storage is not the original full Scene lifecycle. */
    for(size_t i=0;i<3;++i){
        if(!marvel_particle_runtime_prepare_direct_shell(pool->owner,p->rows+i,objects[p->emitted[i]].name,native+i))goto retire;
        SceneObject *o=&native[i].native.obj;
        if(!o->vt||o->initialized||o->kind!=OBJ_PARTICLEFX||native[i].native.systemCount)goto retire;
        sceneAdd(scene,o);
        if(scene->objectCount!=(int)i+1||scene->levelCount!=(int)i+1||scene->objects[i]!=o||scene->level[i]!=o)goto retire;
        ++p->shells;
        SceneObject *found=NULL;
        if(!marvel_scene_identity_bind(&ids,o,keys+i)||!marvel_scene_identity_resolve(&ids,keys[i],&found)||found!=o)goto retire;
        ++p->identities;
    }
    p->step=4;
    for(size_t i=0;i<3;++i){
        if(!marvel_particle_runtime_init_direct(pool->owner,p->rows+i,objects[p->emitted[i]].name,scene,native+i)||
            !marvel_particle_fx_native_is_live(native+i))goto retire;
        ++p->inited;
        ParticleFX *fx=&native[i].native;SceneObject *found=NULL;
        if(fx->systemCount!=1||fx->systems[0].scene!=scene||fx->systems[0].emitterCount||
            fx->systems[0].particleCount||!fx->systems[0].marvelStartPending||
            !marvel_scene_identity_resolve(&ids,keys[i],&found)||found!=&fx->obj)goto retire;
        ++p->pending_start;
    }
    if(pool->owner->direct_count!=3||scene->objectCount!=3||native_serial!=3||id_serial!=3)goto retire;
    p->step=5;
retire:
    if(attached){
        for(size_t i=p->shells;i>0;--i){
            MarvelParticleFXNative *b=native+i-1u;SceneObject *o=&b->native.obj,*found=NULL;
            sceneRemoveObject(scene,o);
            bool released=!b->initialized||marvel_particle_runtime_release_direct_detached(pool->owner,b);
            if(released&&keys[i-1u]&&!marvel_scene_identity_resolve(&ids,keys[i-1u],&found))++p->retired;
        }
        if(!marvel_stage01_revoke_native_membership(scene,membership,&ids))p->retired=0;
    }
    p->accepted=p->step==5&&p->shells==3&&p->identities==3&&p->inited==3&&p->pending_start==3&&
        p->retired==3&&!pool->owner->direct_count;
    if(p->accepted)p->step=6;
    p->qualifies=false;p->profile=NULL;
    free(native);free(membership);free(scene);
    return p->accepted;
}
