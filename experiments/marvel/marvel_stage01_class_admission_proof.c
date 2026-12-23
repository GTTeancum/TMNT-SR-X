#include "marvel_stage01_class_admission_proof.h"
#include <string.h>
static bool fail(MarvelStage01ClassAdmissionProof*p){if(p)p->failed=true;return false;}
static bool live(const MarvelStage01ClassAdmissionProof*p)
{
    return p&&p->prepared&&!p->failed&&p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
        p->room.scene&&p->room.scene->nativeMembership==&p->room.membership&&!p->room.scene->started&&
        !p->room.membership.fault&&p->room.scene->attacks==&p->attacks->list&&marvel_native_attack_owner_still_live(p->attacks);
}
bool marvel_stage01_class_proof_prepare(MarvelStage01ClassAdmissionProof*p,const MarvelStage01TypedCatalog*c,
    const MarvelStage01NativeContent*content,const void*level,size_t level_bytes,const Stage*stage,size_t stage_bytes,
    size_t sheets,Scene*s,const MarvelNativeAttackOwner*attacks,uint64_t*generation,uint64_t*native_serial,uint64_t*member_serial)
{
    if(!p||p->prepared||!c||c->object_count!=417||!content||!level||!stage||!s||s->started||s->objectCount||
       !s->map||!attacks||s->attacks!=&attacks->list||!marvel_native_attack_owner_still_live(attacks)||
       !generation||!native_serial||!member_serial||generation==native_serial||generation==member_serial||
       native_serial==member_serial||*generation==UINT64_MAX||
       c->accepted_scene.data!=content->scene_bytes.data||c->accepted_scene.size!=content->scene_bytes.size||
       !marvel_product_level_profile_parse(level,level_bytes,&p->profile)||p->profile.trailer->join_count!=412||
       !marvel_product_level_match_source_stamp(&p->profile,MARVEL_PRODUCT_SOURCE_SCENE,content->scene_bytes.data,content->scene_bytes.size)||
       !marvel_product_level_match_source_stamp(&p->profile,MARVEL_PRODUCT_SOURCE_PLAYFIELD,content->playfield_bytes.data,content->playfield_bytes.size)||
       !marvel_product_level_match_source_stamp(&p->profile,MARVEL_PRODUCT_SOURCE_NATIVE_STAGE,stage->blob,stage_bytes)||
       !marvel_product_level_match_source_stamp(&p->profile,MARVEL_PRODUCT_SOURCE_ATTACK_LIST,attacks->catalog.source.data,attacks->catalog.source.size)||
       !marvel_product_level_match_source_stamp(&p->profile,MARVEL_PRODUCT_SOURCE_GAME_SETTINGS,attacks->settings_source.data,attacks->settings_source.size)||
       !marvel_stage01_prepare_live_room(content,0,"stage/Level/Scene2d/Level01/Level01.stg",stage,stage_bytes,s,s->map,sheets,&p->room.prepared))return fail(p);
    const LvlObject*rows=(const LvlObject*)((const uint8_t*)level+p->profile.header->objectsOffset);
    bool seen[417]={0};
    for(size_t i=0;i<412;++i){
        const MarvelProductActorJoin*v=p->profile.joins+i;
        if(v->emitted_index!=i||v->source_ordinal>=417||seen[v->source_ordinal])return fail(p);
        seen[v->source_ordinal]=true;const MarvelStage01TypedActor*a=c->objects+v->source_ordinal;
        if(a->is_texture||memcmp(a->common.id.identity,v->guid,16)||a->field_count!=v->field_count||
           a->type!=(MarvelCookedStageType)v->source_type||rows[i].kind!=(int32_t)v->packed_kind||rows[i].data!=v->packed_data||
           !marvel_cooked_string_equals(a->common.name,rows[i].name)||
           a->common.x!=rows[i].pos[0]||a->common.y!=rows[i].pos[1]||a->common.z!=rows[i].pos[2]||
           a->common.starts_active!=!!rows[i].startActive)return fail(p);
        p->joins[i]=(MarvelStage01ActorJoin){.source_ordinal=v->source_ordinal,.source_guid=a->common.id,
            .emitted_index=(uint32_t)i,.packed_kind=(int32_t)v->packed_kind,.packed_data=v->packed_data,.native_kind=v->native_kind};
    }
    for(size_t i=0;i<417;++i)if(seen[i]==c->objects[i].is_texture)return fail(p);
    p->plan=(MarvelStage01RoomPlan){.original=content,.catalog=c,.stage_path="stage/Level/Scene2d/Level01/Level01.stg",
        .independent_sheet_count=sheets,.joins=p->joins,.join_count=412};
    p->room.plan=&p->plan;p->room.scene=s;p->room.stage=stage;p->room.stage_extent=stage_bytes;
    p->room.room_generation=++*generation;p->room.phase=MARVEL_STAGE01_ROOM_CLASS_PROOF;
    p->room.storage.receipts=p->receipts;p->room.storage.receipt_capacity=412;
    if(!marvel_stage01_install_native_membership(s,&p->room.membership,&p->room.identities,p->slots,412,
        native_serial,member_serial))return fail(p);
    p->stage=stage;p->stage_extent=stage_bytes;p->generation_serial=generation;p->attacks=attacks;p->prepared=true;
    /* No actual Story selection, package admission, active source scene ID,
     * normal RoomOps or source startup phase is minted here. */
    return live(p);
}
bool marvel_stage01_class_proof_construct(MarvelStage01ClassAdmissionProof*p,MarvelStage01LiveFactoryOwner*f,
    size_t index,SceneObject**out,MarvelSceneIdentity*id)
{
    if(!live(p)||!f||f->room!=&p->room||index>=412||!out||!id||p->receipts[index].actor_id)return fail(p);
    const MarvelStage01ActorJoin*j=p->joins+index;
    const MarvelStage01TypedActor*a=p->plan.catalog->objects+j->source_ordinal;
    const LvlObject*rows=(const LvlObject*)((const uint8_t*)p->profile.header+p->profile.header->objectsOffset);
    SceneObject*m=NULL;MarvelSceneIdentity actual=0;SceneObject*read=NULL;
    if(!marvel_stage01_live_factory_construct(f,&p->room,j,a,rows+index,&m)||
       !m||m->initialized||!marvel_stage01_live_factory_qualify(f,&p->room,j,a,m)||
       !marvel_scene_identity_bind(&p->room.identities,m,&actual)||!marvel_scene_identity_resolve(&p->room.identities,actual,&read)||read!=m)
        return fail(p);
    p->receipts[index]=(MarvelStage01ActorReceipt){actual,rows+index};
    ++p->constructed;*out=m;*id=actual;
    return true;
}
bool marvel_stage01_class_proof_admit_existing(MarvelStage01ClassAdmissionProof*p,size_t index,const LvlObject*row,SceneObject*m,
    void*ctx,bool(*owns)(void*,const MarvelStage01ClassAdmissionProof*,const MarvelStage01ActorJoin*,
      const MarvelStage01TypedActor*,const LvlObject*,const SceneObject*),MarvelSceneIdentity*out)
{
    if(!live(p)||index>=412||!row||!m||!owns||!out||p->receipts[index].actor_id||m->pooled||m->transient||!m->vt)return fail(p);
    const LvlObject*rows=(const LvlObject*)((const uint8_t*)p->profile.header+p->profile.header->objectsOffset);
    const MarvelStage01ActorJoin*j=p->joins+index;
    const MarvelStage01TypedActor*a=p->plan.catalog->objects+j->source_ordinal;
    if(row!=rows+index||m->kind!=j->native_kind||a->is_texture||m->startActive!=a->common.starts_active||
       m->initialPos.x!=a->common.x||m->initialPos.y!=a->common.y||m->initialPos.z!=a->common.z||
       !m->name||!marvel_cooked_string_equals(a->common.name,m->name)||
       !owns(ctx,p,j,a,row,m))return fail(p);
    if((a->type==MARVEL_COOKED_STAGE_BASIC_ANIMATED||a->type==MARVEL_COOKED_STAGE_BASIC_SHADOW)&&m->initialized)return fail(p);
    for(size_t i=0;i<412;++i)if(p->receipts[i].actor_id){
        SceneObject*old=NULL;
        if(!marvel_scene_identity_resolve(&p->room.identities,p->receipts[i].actor_id,&old)||old==m)return fail(p);
    }
    MarvelSceneIdentity id=0;SceneObject*read=NULL;
    if(!marvel_scene_identity_bind(&p->room.identities,m,&id)||!marvel_scene_identity_resolve(&p->room.identities,id,&read)||read!=m)return fail(p);
    p->receipts[index]=(MarvelStage01ActorReceipt){id,row};++p->constructed;*out=id;
    return true;
}
bool marvel_stage01_class_proof_init_existing(MarvelStage01ClassAdmissionProof*p,size_t index,void*ctx,
    bool(*owns_context)(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*),
    bool(*complete)(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*),
    bool(*verify)(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*))
{
    if(!live(p)||index>=412||!owns_context||!complete||!verify)return fail(p);
    const MarvelStage01ActorReceipt*r=p->receipts+index;SceneObject*m=NULL,*again=NULL;
    if(!r->actor_id||!marvel_scene_identity_resolve(&p->room.identities,r->actor_id,&m)||!m||m->initialized||
       !owns_context(ctx,p,m)||!complete(ctx,p,m)||!m->initialized||!verify(ctx,p,m)||
       !marvel_scene_identity_resolve(&p->room.identities,r->actor_id,&again)||again!=m)return fail(p);
    ++p->initialized;return true;
}
bool marvel_stage01_class_proof_init(MarvelStage01ClassAdmissionProof*p,MarvelStage01LiveFactoryOwner*f,size_t index,
    void*ctx,bool(*owns_context)(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*))
{
    if(!live(p)||!f||f->room!=&p->room||index>=412||!owns_context)return fail(p);
    const MarvelStage01ActorReceipt*r=p->receipts+index;SceneObject*m=NULL;
    if(!r->actor_id||!marvel_scene_identity_resolve(&p->room.identities,r->actor_id,&m)||!m||m->initialized||!owns_context(ctx,p,m))return fail(p);
    MarvelStage01LiveFactorySlot *slot=f->slots+index;bool ok=false;
    size_t n=slot->index;
    switch(slot->cls){
    case MARVEL_FACTORY_CHARACTER:ok=marvel_stage01_live_character_init(f->characters+n);break;
    case MARVEL_FACTORY_PICKUP:ok=marvel_stage01_live_pickup_init(f->pickups+n);break;
    case MARVEL_FACTORY_SPAWNER:ok=marvel_stage01_live_spawner_init(f->spawners+n);break;
    case MARVEL_FACTORY_PARTICLE:{
        MarvelStage01LiveParticle*v=f->particles+n;
        ok=marvel_particle_runtime_init_direct(f->particle_owner,&v->source,v->row->name,p->room.scene,&v->native);
        break;
    }
    default:return fail(p);
    }
    const MarvelStage01ActorJoin*j=p->joins+index;
    if(!ok||!m->initialized||!marvel_stage01_live_factory_qualify(f,&p->room,j,p->plan.catalog->objects+j->source_ordinal,m))return fail(p);
    slot->source_init=true;++p->initialized;return true;
}
bool marvel_stage01_class_proof_revoke(MarvelStage01ClassAdmissionProof*p)
{
    if(!p||!p->prepared||p->room.phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF||!p->room.scene)return false;
    if(!marvel_stage01_revoke_native_membership(p->room.scene,&p->room.membership,&p->room.identities))return fail(p);
    p->room.phase=MARVEL_STAGE01_ROOM_RETIRED;p->room.scene=NULL;p->prepared=false;
    return true; /* caller still owns actual source allocation cleanup */
}
