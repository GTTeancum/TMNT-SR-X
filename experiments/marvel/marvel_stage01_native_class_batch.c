#include "marvel_stage01_native_class_batch.h"
#include <string.h>
static bool fail(MarvelStage01NativeClassBatch*b){if(b)b->failed=true;return false;}
static bool plain_type(MarvelCookedStageType t)
{
    switch(t){
    case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:case MARVEL_COOKED_STAGE_WAYPOINTS:
    case MARVEL_COOKED_STAGE_CUTSCENE_NODE:case MARVEL_COOKED_STAGE_CURVE:case MARVEL_COOKED_STAGE_SOUND_TRIGGER:return true;
    default:return false;
    }
}
static bool basic_type(MarvelCookedStageType t)
{return t==MARVEL_COOKED_STAGE_BASIC_ANIMATED||t==MARVEL_COOKED_STAGE_BASIC_SHADOW;}
static MarvelStage01PlainBatchEntry* plain(const MarvelStage01NativeClassBatch*b,const SceneObject*a)
{
    for(size_t i=0;i<b->plain_count;++i)if(b->plains[i].actor==a)return (MarvelStage01PlainBatchEntry*)b->plains+i;
    return NULL;
}
static bool no_visibility_group(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a)
{
    for(size_t i=0;i<c->group_count;++i)if(c->groups[i].type==3)
        for(size_t j=0;j<c->groups[i].member_count;++j)
            if(!memcmp(c->members[c->groups[i].first_member+j].identity,a->common.id.identity,16))return false;
    return true;
}
static bool construct_plain(MarvelStage01NativeClassBatch*b,size_t e,const LvlObject*r,SceneObject**out)
{
    if(b->plain_count>=MARVEL_STAGE01_PLAIN_COUNT)return false;
    MarvelStage01ClassAdmissionProof*p=b->proof;const MarvelStage01TypedCatalog*c=p->plan.catalog;Scene*s=p->room.scene;
    size_t ordinal=p->joins[e].source_ordinal;const MarvelStage01TypedActor*a=c->objects+ordinal;
    MarvelStage01PlainBatchEntry*v=b->plains+b->plain_count;SceneObject*m=NULL;
    if(!no_visibility_group(c,a))return false;
    switch(a->type){
    case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:case MARVEL_COOKED_STAGE_WAYPOINTS:
        if(!marvel_stage01_native_scene_role_admit(&v->object.role,s,c,ordinal,r))return false;
        m=&v->object.role.obj;break;
    case MARVEL_COOKED_STAGE_CUTSCENE_NODE:
        if(!marvel_stage01_native_cutscene_node_admit(&v->object.node,s,c,ordinal,r))return false;
        m=&v->object.node.obj;break;
    case MARVEL_COOKED_STAGE_CURVE:
        if(!marvel_stage01_native_curve_admit(&v->object.curve,s,c,ordinal,r,v->keys,4))return false;
        m=&v->object.curve.obj;break;
    case MARVEL_COOKED_STAGE_SOUND_TRIGGER:
        if(!marvel_stage01_native_sound_trigger_admit(&v->object.sound,s,c,ordinal,r,b->sound))return false;
        m=&v->object.sound.obj;break;
    default:return false;
    }
    if(!m||m->initialized)return false;
    v->actor=m;v->emitted=e;++b->plain_count;*out=m;return true;
}
static bool owns_plain_shell(void*ctx,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,
    const MarvelStage01TypedActor*a,const LvlObject*r,const SceneObject*m)
{
    MarvelStage01NativeClassBatch*b=ctx;MarvelStage01PlainBatchEntry*v=plain(b,m);
    return b&&p==b->proof&&v&&j==p->joins+v->emitted&&a==p->plan.catalog->objects+j->source_ordinal&&plain_type(a->type)&&
        r==(const LvlObject*)((const uint8_t*)p->profile.header+p->profile.header->objectsOffset)+v->emitted&&
        m->index>=0&&m->index<p->room.scene->objectCount&&p->room.scene->objects[m->index]==m&&!m->initialized;
}
static bool owns_init(void*ctx,const MarvelStage01ClassAdmissionProof*p,const SceneObject*m)
{
    MarvelStage01NativeClassBatch*b=ctx;MarvelStage01PlainBatchEntry*v=plain(b,m);
    SceneObject*again=NULL;
    return b&&p==b->proof&&v&&v->id&&marvel_scene_identity_resolve(&p->room.identities,v->id,&again)&&again==m&&
        p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&!m->pooled&&!m->transient;
}
static bool plain_member(const MarvelStage01NativeClassBatch*b,const MarvelStage01PlainBatchEntry*v)
{
    MarvelStage01ClassAdmissionProof*p=b->proof;Scene*s=p->room.scene;
    switch(v->actor->kind){
    case OBJ_MARVEL_PLAYER_SPAWN_POINT:case OBJ_MARVEL_ROOM_ENTRANCE:case OBJ_MARVEL_WAYPOINT_CONTAINER:
        return marvel_stage01_native_scene_role_member(&v->object.role,s,&p->room.identities,v->id);
    case OBJ_MARVEL_CUTSCENE_NODE:return marvel_stage01_native_cutscene_node_member(&v->object.node,s,&p->room.identities,v->id);
    case OBJ_MARVEL_CURVE_OBJECT:return marvel_stage01_native_curve_member(&v->object.curve,s,&p->room.identities,v->id);
    case OBJ_MARVEL_SOUND_TRIGGER:return marvel_stage01_native_sound_trigger_member(&v->object.sound,s,&p->room.identities,v->id);
    default:return false;
    }
}
static bool init_plain(void*ctx,const MarvelStage01ClassAdmissionProof*p,SceneObject*m)
{
    MarvelStage01NativeClassBatch*b=ctx;MarvelStage01PlainBatchEntry*v=plain(b,m);
    if(!v||!plain_member(b,v))return false;
    Scene*s=p->room.scene;
    switch(m->kind){
    case OBJ_MARVEL_PLAYER_SPAWN_POINT:case OBJ_MARVEL_ROOM_ENTRANCE:case OBJ_MARVEL_WAYPOINT_CONTAINER:
        return marvel_stage01_native_scene_role_init(&v->object.role,s,marvel_stage01_native_scene_role_base_init,s);
    case OBJ_MARVEL_CUTSCENE_NODE:return marvel_stage01_native_cutscene_node_init(&v->object.node);
    case OBJ_MARVEL_CURVE_OBJECT:return marvel_stage01_native_curve_init(&v->object.curve);
    case OBJ_MARVEL_SOUND_TRIGGER:return marvel_stage01_native_sound_trigger_init(&v->object.sound,marvel_stage01_native_sound_trigger_base_init,s);
    default:return false;
    }
}
static bool verify_init(void*ctx,const MarvelStage01ClassAdmissionProof*p,const SceneObject*m)
{
    MarvelStage01NativeClassBatch*b=ctx;MarvelStage01PlainBatchEntry*v=plain(b,m);
    if(!owns_init(ctx,p,m)||!v||!plain_member(b,v)||!m->initialized||m->disposed)return false;
    switch(m->kind){
    case OBJ_MARVEL_PLAYER_SPAWN_POINT:case OBJ_MARVEL_ROOM_ENTRANCE:case OBJ_MARVEL_WAYPOINT_CONTAINER:
        return v->object.role.original_base.has_focus;
    case OBJ_MARVEL_CUTSCENE_NODE:return v->object.node.original_base.has_focus;
    case OBJ_MARVEL_CURVE_OBJECT:return v->object.curve.original_base.has_focus;
    case OBJ_MARVEL_SOUND_TRIGGER:return v->object.sound.original_base.has_focus;
    default:return false;
    }
}
static bool verify_reset_plain(MarvelStage01NativeClassBatch*b,SceneObject*m)
{
    MarvelStage01PlainBatchEntry*v=plain(b,m);
    return v&&verify_init(b,b->proof,m)&&!m->flipped&&m->active==m->startActive&&
        m->pos.x==m->initialPos.x&&m->pos.y==m->initialPos.y&&m->pos.z==m->initialPos.z&&
        (m->kind!=OBJ_MARVEL_SOUND_TRIGGER||(v->object.sound.body_type==COL_TRIGGER&&
           v->object.sound.body_mask==COL_PLAYER&&v->object.sound.collide_with_tiles==0));
}
static void progress(MarvelStage01NativeClassBatch*b,MarvelStage01ClassBatchPhase ph,size_t i,bool done)
{
    size_t ordinal=i==SIZE_MAX?SIZE_MAX:b->proof->joins[i].source_ordinal;
    b->last_phase=ph;b->last_emitted=i;b->last_source_ordinal=ordinal;b->last_completed=done;
    if(b->extra&&b->extra->progress)b->extra->progress(b->extra->ctx,ph,i,ordinal,done);
}
bool marvel_stage01_native_class_batch_run(MarvelStage01NativeClassBatch*b,MarvelStage01ClassAdmissionProof*p,
    const MarvelStage01SoundOps*sound,const MarvelStage01ClassBatchExtra*x)
{
    if(!b||b->proof||b->failed||!p||!p->prepared||p->failed||p->constructed||p->initialized||!sound||!sound->play_original_sound||
       (x&&(!x->construct||!x->owns_shell||!x->owns_init_context||!x->original_init||!x->verify_init||!x->original_reset||!x->verify_reset)))return false;
    if(x&&((!!x->include_emitted!=!!x->included_count)||x->included_count>412))return false;
    b->proof=p;b->sound=sound;b->extra=x;
    const LvlObject*rows=(const LvlObject*)((const uint8_t*)p->profile.header+p->profile.header->objectsOffset);
    uint32_t prev=0;
    for(size_t i=0;i<412;++i){
        const MarvelStage01ActorJoin*j=p->joins+i;
        if(i&&j->source_ordinal<=prev)return fail(b);
        prev=j->source_ordinal;MarvelCookedStageType t=p->plan.catalog->objects[j->source_ordinal].type;
        SceneObject*m=NULL;MarvelSceneIdentity id=0;
        const bool picked=x&&x->include_emitted&&x->include_emitted[i];
        const bool named=x&&((x->include_basic&&basic_type(t))||(x->include_particle&&t==MARVEL_COOKED_STAGE_PARTICLE_FX)||
            (x->include_camera&&t==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA)||(x->include_camblocks&&t==MARVEL_COOKED_STAGE_CAMERA_BLOCK));
        if(picked&&(plain_type(t)||named))return fail(b);
        if(plain_type(t)){
            progress(b,MARVEL_CLASS_BATCH_CONSTRUCT,i,false);
            if(!construct_plain(b,i,rows+i,&m)||!marvel_stage01_class_proof_admit_existing(p,i,rows+i,m,b,owns_plain_shell,&id))return fail(b);
            b->plains[b->plain_count-1].id=id;
        }else if(named||picked){
            progress(b,MARVEL_CLASS_BATCH_CONSTRUCT,i,false);
            if(!x->construct(x->ctx,p,i,rows+i,&m)||!m||m->initialized||
               !marvel_stage01_class_proof_admit_existing(p,i,rows+i,m,x->ctx,x->owns_shell,&id))return fail(b);
            if(picked)++b->selected_extra;
            else if(basic_type(t))++b->basics;
            else if(t==MARVEL_COOKED_STAGE_PARTICLE_FX)++b->particles;
            else if(t==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA)++b->cameras;
            else if(t==MARVEL_COOKED_STAGE_CAMERA_BLOCK)++b->camblocks;
        }else continue;
        b->actors[i]=m;++b->constructed;
        progress(b,MARVEL_CLASS_BATCH_CONSTRUCT,i,true);
    }
    if(b->plain_count!=58||b->basics!=(x&&x->include_basic?60u:0u)||b->particles!=(x&&x->include_particle?3u:0u)||
       b->cameras!=(x&&x->include_camera?1u:0u)||b->selected_extra!=(x?x->included_count:0))return fail(b);
    if(x&&x->include_camblocks){
        size_t authored=0;
        for(size_t i=0;i<p->plan.catalog->object_count;++i)if(p->plan.catalog->objects[i].type==MARVEL_COOKED_STAGE_CAMERA_BLOCK)++authored;
        if(authored!=b->camblocks)return fail(b);
    }
    progress(b,MARVEL_CLASS_BATCH_BEGIN_INIT,SIZE_MAX,false);
    if(x&&x->begin_init&&!x->begin_init(x->ctx,p))return fail(b);
    progress(b,MARVEL_CLASS_BATCH_BEGIN_INIT,SIZE_MAX,true);
    for(size_t i=0;i<412;++i)if(b->actors[i]){
        progress(b,MARVEL_CLASS_BATCH_INIT,i,false);
        if(x&&x->before_original_init&&!x->before_original_init(x->ctx,p,b->actors[i]))return fail(b);
        bool ok=plain(b,b->actors[i])?marvel_stage01_class_proof_init_existing(p,i,b,owns_init,init_plain,verify_init):
           marvel_stage01_class_proof_init_existing(p,i,x->ctx,x->owns_init_context,x->original_init,x->verify_init);
        if(!ok)return fail(b);
        ++b->initialized;
        progress(b,MARVEL_CLASS_BATCH_INIT,i,true);
    }
    if(x&&x->after_original_init&&!x->after_original_init(x->ctx,p))return fail(b);
    progress(b,MARVEL_CLASS_BATCH_BEGIN_RESET,SIZE_MAX,false);
    if(x&&x->begin_reset&&!x->begin_reset(x->ctx,p))return fail(b);
    progress(b,MARVEL_CLASS_BATCH_BEGIN_RESET,SIZE_MAX,true);
    for(size_t i=412;i>0;--i)if(b->actors[i-1]){
        progress(b,MARVEL_CLASS_BATCH_RESET,i-1,false);
        SceneObject*m=b->actors[i-1];
        if(x&&x->before_original_reset&&!x->before_original_reset(x->ctx,p,m))return fail(b);
        if(plain(b,m)){if(!m->vt||!m->vt->reset)return fail(b);m->vt->reset(m,p->room.scene);if(!verify_reset_plain(b,m))return fail(b);}
        else if(!x->original_reset(x->ctx,p,m)||!x->verify_reset(x->ctx,p,m))return fail(b);
        ++b->reset;
        progress(b,MARVEL_CLASS_BATCH_RESET,i-1,true);
    }
    if(x&&x->after_original_reset&&!x->after_original_reset(x->ctx,p))return fail(b);
    progress(b,MARVEL_CLASS_BATCH_VERIFY_DYNAMIC,SIZE_MAX,false);
    if(x&&x->verify_dynamic&&!x->verify_dynamic(x->ctx,p,&b->dynamic))return fail(b);
    progress(b,MARVEL_CLASS_BATCH_VERIFY_DYNAMIC,SIZE_MAX,true);
    progress(b,MARVEL_CLASS_BATCH_VERIFY,SIZE_MAX,false);
    b->completed=true;
    if(!marvel_stage01_native_class_batch_verify(b))return fail(b);
    progress(b,MARVEL_CLASS_BATCH_VERIFY,SIZE_MAX,true);
    return true;
}
bool marvel_stage01_native_class_batch_verify(const MarvelStage01NativeClassBatch*b)
{
    if(!b||!b->completed||b->failed||!b->proof||b->proof->failed||!b->proof->prepared||
       b->constructed!=b->initialized||b->constructed!=b->reset||b->constructed!=b->proof->constructed||
       b->initialized!=b->proof->initialized||!b->proof->room.scene||
       b->constructed+b->dynamic!=(size_t)b->proof->room.scene->objectCount)return false;
    if(b->dynamic){
        size_t actual=0;
        if(!b->extra||!b->extra->verify_dynamic||!b->extra->verify_dynamic(b->extra->ctx,b->proof,&actual)||actual!=b->dynamic)return false;
    }
    for(size_t i=0;i<412;++i)if(b->actors[i]){
        SceneObject*m=NULL;
        if(!marvel_scene_identity_resolve(&b->proof->room.identities,b->proof->receipts[i].actor_id,&m)||m!=b->actors[i]||
           !m->initialized||m->disposed)return false;
    }
    return true;
}

bool marvel_stage01_native_class_batch_repeat_reset(MarvelStage01NativeClassBatch*b,size_t i,void*ctx,
    bool(*owns_repeat)(void*,const MarvelStage01ClassAdmissionProof*,size_t,const SceneObject*))
{
    if(!b||!b->completed||b->failed||!b->proof||!b->extra||b->constructed!=412||i>=412||
       !ctx||!owns_repeat||b->proof->room.phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF)return false;
    SceneObject*m=b->actors[i],*actual=NULL;
    if(!m||!m->initialized||!marvel_scene_identity_resolve(&b->proof->room.identities,b->proof->receipts[i].actor_id,&actual)||
       actual!=m||!owns_repeat(ctx,b->proof,i,m))return fail(b);
    if(plain(b,m)){
        if(!m->vt||!m->vt->reset)return fail(b);m->vt->reset(m,b->proof->room.scene);
        if(!verify_reset_plain(b,m))return fail(b);
    }else if(!b->extra->original_reset(b->extra->ctx,b->proof,m)||!b->extra->verify_reset(b->extra->ctx,b->proof,m))return fail(b);
    return owns_repeat(ctx,b->proof,i,m)||fail(b);
}
