#include "marvel_stage01_plain_class_preflight.h"
#include <stdlib.h>
#include <string.h>
typedef struct {
    MarvelStage01ClassAdmissionProof *p;
    MarvelStage01ParticlePoolPreflight *resource;
    MarvelStage01DirectParticlePreflight *source;
    MarvelParticleFXNative particles[3];
    const MarvelOriginalAudioCatalog *audio;
    bool unexpected_contact;
} Scope;
static int index_for(const Scope*s,const SceneObject*body)
{
    for(unsigned i=0;i<3;++i)if(body==&s->particles[i].native.obj)return (int)i;return -1;
}
static bool sound_play(void*ctx,const MarvelStage01SoundTriggerSource*source,int channel)
{
    Scope*s=ctx;int32_t handle=-1;(void)channel;
    /* Contact never occurs in this class-only Init/Reset scope. The
     * actual source named audio catalog can identify it; no fake
     * AudioManager play success before the real route exists. */
    if(s&&source)marvel_original_audio_find_event(s->audio,source->sound,false,&handle);
    if(s)s->unexpected_contact=true;return false;
}
static bool construct(void*ctx,MarvelStage01ClassAdmissionProof*p,size_t emitted,const LvlObject*row,SceneObject**out)
{
    Scope*s=ctx;if(!s||s->p!=p||!row||!out)return false;
    for(unsigned i=0;i<3;++i)if(s->source->emitted[i]==emitted){
        if(!marvel_particle_runtime_prepare_direct_shell(s->resource->owner,s->source->rows+i,row->name,s->particles+i))return false;
        *out=&s->particles[i].native.obj;sceneAdd(p->room.scene,*out);return true;
    }
    return false;
}
static bool owns_shell(void*ctx,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,
    const MarvelStage01TypedActor*a,const LvlObject*row,const SceneObject*body)
{
    Scope*s=ctx;int i=index_for(s,body);
    return s&&s->p==p&&i>=0&&j->emitted_index==s->source->emitted[i]&&j->source_ordinal==s->source->ordinal[i]&&
        a==p->plan.catalog->objects+j->source_ordinal&&a->type==MARVEL_COOKED_STAGE_PARTICLE_FX&&
        body->name&&!strcmp(body->name,row->name)&&s->particles[i].source==s->source->rows+i&&
        marvel_stage01_direct_particle_owns(s->source,s->source->rows+i)&&
        !body->initialized&&body->index>=0&&body->index<p->room.scene->objectCount&&p->room.scene->objects[body->index]==body;
}
static bool live(void*ctx,const MarvelStage01ClassAdmissionProof*p,const SceneObject*body)
{
    Scope*s=ctx;int i=index_for(s,body);SceneObject*actual=NULL;
    return s&&s->p==p&&i>=0&&p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
        marvel_scene_identity_resolve(&p->room.identities,p->receipts[s->source->emitted[i]].actor_id,&actual)&&actual==body&&
        marvel_stage01_direct_particle_owns(s->source,s->source->rows+i);
}
static bool init(void*ctx,const MarvelStage01ClassAdmissionProof*p,SceneObject*body)
{
    Scope*s=ctx;int i=index_for(s,body);
    return i>=0&&live(ctx,p,body)&&marvel_particle_runtime_init_direct(s->resource->owner,s->source->rows+i,body->name,p->room.scene,s->particles+i);
}
static bool verify(void*ctx,const MarvelStage01ClassAdmissionProof*p,const SceneObject*body)
{
    Scope*s=ctx;int i=index_for(s,body);if(i<0||!live(ctx,p,body)||!marvel_particle_fx_native_is_live(s->particles+i))return false;
    ParticleFX *fx=&s->particles[i].native;
    return fx->systemCount==1&&fx->systems[0].scene==p->room.scene&&!fx->systems[0].emitterCount&&
        !fx->systems[0].particleCount&&fx->systems[0].marvelStartPending;
}
static bool reset(void*ctx,const MarvelStage01ClassAdmissionProof*p,SceneObject*body)
{
    if(!live(ctx,p,body)||!body->vt||!body->vt->reset)return false;
    body->vt->reset(body,p->room.scene);return verify(ctx,p,body);
}
bool marvel_stage01_plain_class_preflight(MarvelStage01PlainClassPreflight*out,
    const MarvelStage01NativeStagePreflight*stage,const MarvelStage01TypedCatalog*c,const MarvelNativeAttackOwner*attack,
    MarvelStage01ParticlePoolPreflight*pool,MarvelStage01DirectParticlePreflight*particle,
    const void*level,size_t extent,const MarvelOriginalAudioCatalog*audio,uint64_t*serial)
{
    if(!out||out->step||!stage||!stage->loaded||!stage->source||!c||!attack||!pool||!pool->pool_live||
        !particle||!particle->accepted||particle->qualifies||!audio||!audio->accepted||!serial||*serial==UINT64_MAX)return false;
    Scene*s=calloc(1,sizeof *s);StageCamera*camera=calloc(1,sizeof *camera);
    CollisionMap*map=calloc(1,sizeof *map);MarvelStage01ClassAdmissionProof*p=calloc(1,sizeof *p);
    MarvelStage01NativeClassBatch*b=calloc(1,sizeof *b);Scope*scope=calloc(1,sizeof *scope);
    uint64_t native_serial=0,member_serial=0;bool ready=false;
    if(!s||!camera||!map||!p||!b||!scope)goto retire;
    out->step=1;
    const Stage*st=&stage->stage;const MarvelStage01TypedActor*seed=NULL;
    for(size_t i=0;i<c->object_count;++i)if(c->objects[i].type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA){if(seed)goto retire;seed=c->objects+i;}
    if(!seed||!seed->common.starts_active)goto retire;
    *map=stageCollisionMap(st);
    cameraInit(camera,st->path,st->hdr->pathCount,(float)(st->hdr->hmWidth*st->hdr->hmTileSize),
        (float)(st->hdr->hmHeight*st->hdr->hmTileSize),seed->common.x,seed->common.y);
    sceneInit(s,camera,map,&attack->list);
    if(!marvel_stage01_class_proof_prepare(p,c,&stage->source->original,level,extent,st,stage->adopted_bytes,
        stage->static_sheets,s,attack,serial,&native_serial,&member_serial))goto retire;
    ready=true;out->step=2;
    /* Reuse the actual independently matched authored ParticleFX source
     * occurrence authority with a new real scoped class owner serial. */
    if(pool->owner->direct_count||pool->owner->scene_source_owner!=particle||
        particle->source!=stage->source||particle->catalog!=c||*serial==UINT64_MAX)goto retire;
    particle->source_owner=++*serial;particle->profile=&p->profile;particle->qualifies=true;
    for(unsigned i=0;i<3;++i){
        const MarvelStage01TypedActor*a=c->objects+particle->ordinal[i];
        if(!marvel_particle_fx_source_read(&a->common,a->accepted_tail,pool->source_generation,particle->source_owner,particle->rows+i))goto retire;
    }
    scope->p=p;scope->resource=pool;scope->source=particle;scope->audio=audio;
    /* Source exact named SoundIDs independently observed before real class Init.
     * A source contact/PlaySound visit would fail closed in this scope. */
    for(size_t i=0;i<c->object_count;++i)if(c->objects[i].type==MARVEL_COOKED_STAGE_SOUND_TRIGGER){
        MarvelStage01SoundTriggerSource snd={0};int32_t handle=-1;
        if(!marvel_stage01_sound_trigger_source(c,i,&snd)||
            !marvel_original_audio_find_event(audio,snd.sound,false,&handle)||handle<0)goto retire;
        ++out->sound_ids;
    }
    MarvelStage01SoundOps sounds={.ctx=scope,.play_original_sound=sound_play};
    MarvelStage01ClassBatchExtra extra={.ctx=scope,.include_particle=true,.construct=construct,.owns_shell=owns_shell,
        .owns_init_context=live,.original_init=init,.verify_init=verify,.original_reset=reset,.verify_reset=verify};
    out->step=3;
    bool completed=marvel_stage01_native_class_batch_run(b,p,&sounds,&extra);
    out->plain_count=(uint32_t)b->plain_count;out->particles=(uint32_t)b->particles;
    out->constructed=(uint32_t)b->constructed;out->initialized=(uint32_t)b->initialized;out->reset=(uint32_t)b->reset;
    for(size_t i=0;i<412;++i)if(b->actors[i]){
        SceneObject*actual=NULL;
        if(!marvel_scene_identity_resolve(&p->room.identities,p->receipts[i].actor_id,&actual)||actual!=b->actors[i])goto retire;
        ++out->identities;
        if(actual->kind==OBJ_MARVEL_PLAYER_SPAWN_POINT)++out->spawn_points;
        else if(actual->kind==OBJ_MARVEL_CURVE_OBJECT)++out->curves;
        else if(actual->kind==OBJ_MARVEL_CUTSCENE_NODE)++out->nodes;
    }
    if(completed&&!scope->unexpected_contact&&out->plain_count==58&&out->particles==3&&out->constructed==61&&
        out->initialized==61&&out->reset==61&&out->identities==61&&out->spawn_points==4&&out->nodes==46&&out->curves==4)out->step=4;
retire:
    if(ready){
        while(s->objectCount>0)sceneRemoveObject(s,s->objects[s->objectCount-1]);
        for(unsigned i=0;i<3;++i)if(scope->particles[i].initialized&&
            !marvel_particle_runtime_release_direct_detached(pool->owner,scope->particles+i))out->step=3;
        if(!marvel_stage01_class_proof_revoke(p))out->step=3;
    }
    particle->qualifies=false;particle->profile=NULL;
    out->accepted=out->step==4&&!pool->owner->direct_count;if(out->accepted)out->step=5;
    free(scope);free(b);free(p);free(map);free(camera);free(s);return out->accepted;
}
