#include "marvel_stage01_eager_session.h"
#include <stdlib.h>
#include <string.h>
static bool fail(MarvelStage01EagerSession*o){if(o)o->failed=true;return false;}
bool marvel_stage01_eager_session_prepare(MarvelStage01EagerSession*o,MarvelStage01ProductCommonOwner*c,MarvelStage01SourceRegistry*r,
    MarvelNativeAttackOwner*a,MarvelParticleRuntimeOwner*p,uint64_t gen,uint64_t owner,
    MarvelCookedBytes sequence,void*source_ctx,bool(*owns_source)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),
    const MarvelStage01EnemyResetOps*reset_ops,const MarvelSourceClassContextOps*context_ops,
    const MarvelStage01LiveSpawnerOps*spawners,const MarvelStage01LivePickupOps*pickups,const MarvelStage01InstancedPoolServices*pool_ops,
    const MarvelStage01EagerRemainingServices*remaining,const bool included[412],size_t count,uint64_t*serial)
{
    if(!o||o->prepared||o->failed||!c||!c->prepared||c->failed||!r||!r->prepared||!r->room||r->room!=c->room||
       !a||!marvel_native_attack_owner_still_live(a)||!p||!gen||gen!=a->source_generation||gen!=c->source_generation||
       !owner||!serial||!source_ctx||!owns_source||!reset_ops||!sequence.data||!sequence.size||
       (!!included!=!!r->class_proof)||(included&&(!count||r->room->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF)))return false;
    o->common=c;o->registry=r;o->scoped=included!=NULL;
    if(included)memcpy(o->included,included,sizeof o->included);
    MarvelStage01RoomOwner*room=r->room;
    bool cfg=included?marvel_stage01_live_factory_configure_scope(&o->factory,room,gen,owner,&o->subtypes.live_ops,
           spawners,pickups,p,included,count):
       marvel_stage01_live_factory_configure(&o->factory,room,gen,owner,&o->subtypes.live_ops,spawners,pickups,p);
    if(!cfg||!o->factory.character_count)return fail(o);
    /* Actual 100 source boss instance members are needed only if real
     * Boss occurrence in selected scope. Full product reserves all 324
     * possible physical Character+clone mutable owners. */
    bool boss=!included;
    if(included)for(size_t i=0;i<412;++i)if(included[i]&&room->plan->catalog->objects[room->plan->joins[i].source_ordinal].type==MARVEL_COOKED_STAGE_BEETLE)boss=true;
    size_t capacity=o->factory.character_count+(boss?100:0);
    if(!capacity||capacity>324||c->common.capacity<capacity||(boss&&!pool_ops))return fail(o);
    o->capacity=capacity;
    o->subtype_rows=calloc(capacity,sizeof *o->subtype_rows);
    o->enemy_rows=calloc(capacity,sizeof *o->enemy_rows);
    o->effective_rows=calloc(capacity,sizeof *o->effective_rows);
    o->sequence_rows=calloc(capacity,sizeof *o->sequence_rows);
    o->reset_rows=calloc(capacity,sizeof *o->reset_rows);
    o->post_rows=calloc(capacity,sizeof *o->post_rows);
    if(!o->subtype_rows||!o->enemy_rows||!o->effective_rows||!o->sequence_rows||!o->reset_rows||!o->post_rows)return fail(o);
    o->source_actor_bytes=capacity*(sizeof *o->subtype_rows+sizeof *o->enemy_rows+sizeof *o->effective_rows+
       sizeof *o->sequence_rows+sizeof *o->reset_rows+sizeof *o->post_rows)+
       o->factory.character_count*sizeof *o->factory.characters+o->factory.spawner_count*sizeof *o->factory.spawners+
       o->factory.pickup_count*sizeof *o->factory.pickups+o->factory.particle_count*sizeof *o->factory.particles+
       o->factory.slot_count*sizeof *o->factory.slots;
    if(!marvel_stage01_eager_enemy_prepare(&o->enemies,&c->common,a,o->enemy_rows,capacity)||
       !marvel_stage01_eager_class_effectivity_prepare(&o->effectivity,&c->common,&o->enemies,room,o->effective_rows,capacity,serial)||
       !marvel_stage01_enemy_sequence_prepare(&o->sequences,&c->common,&o->enemies,sequence,gen,serial,o->sequence_rows,capacity,NULL,source_ctx,owns_source)||
       !marvel_stage01_enemy_reset_owner_prepare(&o->reset,&o->enemies,reset_ops,o->reset_rows,capacity)||
       !marvel_stage01_enemy_post_reset_prepare(&o->post_reset,&o->enemies,&o->reset,&o->sequences,&o->factory,r,o->post_rows,capacity)||
       !marvel_source_class_context_prepare(&o->context,c,context_ops))return fail(o);
    if(boss&&(!marvel_stage01_instanced_pool_registry_bridge_prepare(&o->instance_registry,r,&o->instances,pool_ops,gen,serial)||
       !marvel_stage01_instanced_pool_prepare(&o->instances,room,&o->factory,&o->instance_registry.ops,o->instance_rows,6,serial)))return fail(o);
    if(!marvel_stage01_eager_subtype_bridge_prepare(&o->bridge,&o->effectivity,&o->enemies,&o->sequences,&o->reset,&o->post_reset,
       &o->context,r,boss?&o->instances:NULL,remaining)||
       !marvel_stage01_source_class_owner_prepare(&o->classes,&o->subtypes,&o->bridge.class_services)||
       !marvel_stage01_subtype_runtime_configure(&o->subtypes,&c->common,&o->classes.common_class,&o->factory,a,
           &o->bridge.subtype_ops,o->subtype_rows,capacity))return fail(o);
    o->prepared=true;return true;
}
static bool zero_guid(const MarvelCookedRoleField*f)
{return f&&f->kind==MARVEL_ROLE_GUID&&f->width==1&&!memcmp(f->value.guid[0].identity,(MarvelCookedGuid){0}.identity,16);}
bool marvel_stage01_eager_class_first_enemy_mask(const MarvelStage01ClassAdmissionProof*p,bool included[412],size_t*count)
{
    if(!p||!p->prepared||p->failed||!included||!count||p->room.phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF)return false;
    const MarvelStage01TypedCatalog*c=p->plan.catalog;
    if(c->object_count!=417)return false;
    const MarvelStage01TypedActor*a=c->objects+30;
    const MarvelCookedRoleField*sp=marvel_stage01_typed_scalar(c,a,"Enemy","SpawnerHandle"),
        *pickup=marvel_stage01_typed_scalar(c,a,"NonPlayerCharacter","PickupToDropHandle"),
        *trigger=marvel_stage01_typed_scalar(c,a,"NonPlayerCharacter","TriggerHandle"),
        *fly=marvel_stage01_typed_scalar(c,a,"Enemy","IsFlyingType"),
        *anim=marvel_stage01_typed_scalar(c,a,"AnimatedGameObject","AnimationSet");
    if(a->type!=MARVEL_COOKED_STAGE_ENEMY||!a->common.starts_active||
       !marvel_cooked_string_equals(a->common.name,"BugTrooperMelee_C2_01")||
       !zero_guid(sp)||!zero_guid(pickup)||!zero_guid(trigger)||!fly||fly->kind!=MARVEL_ROLE_BOOL||fly->value.flag||
       !anim||!marvel_cooked_string_equals(anim->value.text[0],"Animations\\Enemies\\Bug\\BugRank01"))return false;
    size_t index=SIZE_MAX;
    for(size_t i=0;i<412;++i)if(p->joins[i].source_ordinal==30){if(index!=SIZE_MAX)return false;index=i;}
    if(index==SIZE_MAX)return false;
    memset(included,0,412*sizeof *included);included[index]=true;*count=1;return true;
}
bool marvel_stage01_eager_multi_mask(const MarvelStage01ClassAdmissionProof*p,bool included[412],size_t*out)
{
    if(!p||!p->prepared||p->failed||!included||!out||p->room.phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF)return false;
    const MarvelStage01TypedCatalog*c=p->plan.catalog;
    if(c->object_count!=417)return false;
    size_t n=0;bool first=false;memset(included,0,412*sizeof *included);
    for(size_t i=0;i<412;++i){
        const MarvelStage01ActorJoin*j=p->joins+i;
        if(j->source_ordinal>=417)return false;
        const MarvelStage01TypedActor*a=c->objects+j->source_ordinal;
        if(a->type!=MARVEL_COOKED_STAGE_ENEMY)continue;
        const MarvelCookedRoleField*sp=marvel_stage01_typed_scalar(c,a,"Enemy","SpawnerHandle"),
            *pu=marvel_stage01_typed_scalar(c,a,"NonPlayerCharacter","PickupToDropHandle"),
            *tr=marvel_stage01_typed_scalar(c,a,"NonPlayerCharacter","TriggerHandle"),
            *fly=marvel_stage01_typed_scalar(c,a,"Enemy","IsFlyingType"),
            *anim=marvel_stage01_typed_scalar(c,a,"AnimatedGameObject","AnimationSet");
        if(!sp||!pu||!tr||!fly||fly->kind!=MARVEL_ROLE_BOOL||!anim||anim->kind!=MARVEL_ROLE_STRING)return false;
        if(!zero_guid(sp)||!zero_guid(pu)||!zero_guid(tr)||fly->value.flag||
           !marvel_cooked_string_equals(anim->value.text[0],"Animations\\Enemies\\Bug\\BugRank01"))continue;
        included[i]=true;++n;if(j->source_ordinal==30)first=true;
    }
    if(n!=56||!first)return false;*out=n;return true;
}
static bool owns_context(void*ctx,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{
    MarvelStage01EagerSession*o=ctx;
    const MarvelStage01SourceRegistryRow*v=NULL;
    return o&&o->prepared&&!o->failed&&o->registry->class_proof==p&&
        marvel_stage01_source_registry_active_scene(o->registry,p->room.scene)&&
        marvel_stage01_source_registry_find_body(o->registry,b,&v)&&v&&v->source;
}
static bool owns_rng_scene(void*ctx,const Scene*scene)
{
    MarvelStage01ClassLocalScope*s=ctx;MarvelCommonContext c;
    return s&&s->prepared&&s->init_active&&s->proof->room.scene==scene&&
       marvel_stage01_product_common_read_context(s->common,&c)&&c.active_scene==scene&&
       c.room_generation==s->proof->room.room_generation&&marvel_stage01_source_registry_class_ready(&s->registry);
}
bool marvel_stage01_eager_session_run_local(MarvelStage01EagerLocalProof*out,MarvelStage01EagerSession*o,MarvelStage01ClassLocalScope*s,
    MarvelLevel01SourceClassRng*rng,MarvelSourceNewGuidOwner*guid)
{
    if(!out||out->step||!rng||rng->attached||!guid||!o||!o->prepared||o->failed||!o->scoped||!s||!s->prepared||s->failed||
       o->registry!=&s->registry||s->expected_class_count!=o->factory.character_count)return false;
    MarvelStage01ClassAdmissionProof*p=s->proof;bool included[412];size_t count=0;
    if(!(s->expected_class_count==1?marvel_stage01_eager_class_first_enemy_mask(p,included,&count):marvel_stage01_eager_multi_mask(p,included,&count))||
       count!=s->expected_class_count||memcmp(included,o->included,sizeof included))return false;
    for(size_t e=0;e<412;++e)if(included[e]){
        out->source_ordinal=p->joins[e].source_ordinal;out->emitted=e;out->step=1;
        SceneObject*body=NULL;MarvelSceneIdentity id=0;
        if(!marvel_stage01_class_proof_construct(p,&o->factory,e,&body,&id)||!body||body->initialized||!id)return fail(o);
        ++out->constructed;out->identity=id;
    }
    out->step=2;if(!marvel_stage01_class_local_scope_begin_init(s,p))return fail(o);
    out->step=21;
    if(!marvel_level01_source_class_rng_prepare(rng,p->room.scene,guid,s,owns_rng_scene))return fail(o);
    for(size_t e=0;e<412;++e)if(included[e]){
        out->step=22;out->source_ordinal=p->joins[e].source_ordinal;out->emitted=e;
        if(!marvel_stage01_class_proof_init(p,&o->factory,e,o,owns_context))return fail(o);
        MarvelStage01LiveCharacter*actor=o->factory.characters+o->factory.slots[e].index;
        const MarvelStage01EnemySequenceEntry*seq=marvel_stage01_enemy_sequence_member(&o->sequences,actor);
        if(!seq||!actor->initialized||!actor->base.initialized||!actor->base.body_present)return fail(o);
        ++out->initialized;out->sequence_actions+=seq->player.action_count;
        out->attack_rows+=seq->local_attacks->melee_count+seq->local_attacks->ranged_count;
    }
    out->step=3;if(!marvel_stage01_class_local_scope_begin_reset(s,p))return fail(o);
    for(size_t e=412;e-->0;)if(included[e]){
        out->source_ordinal=p->joins[e].source_ordinal;out->emitted=e;out->identity=p->receipts[e].actor_id;
        SceneObject*body=NULL,*again=NULL;
        MarvelStage01LiveCharacter*actor=o->factory.characters+o->factory.slots[e].index;
        if(!marvel_scene_identity_resolve(&p->room.identities,out->identity,&body)||body!=&actor->native.common.obj||!body->vt||!body->vt->reset)return fail(o);
        body->vt->reset(body,p->room.scene);
        if(actor->failed||!actor->reset_done||actor->post_reset_done||!body->initialized||body->disposed||
           !marvel_stage01_live_character_matches(actor,body)||!marvel_stage01_enemy_sequence_member(&o->sequences,actor)||
           !marvel_scene_identity_resolve(&p->room.identities,out->identity,&again)||again!=body)return fail(o);
        ++out->reset;
    }
    for(size_t e=0;e<412;++e)if(included[e]){
        SceneObject*body=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
        if(!marvel_scene_identity_resolve(&p->room.identities,p->receipts[e].actor_id,&body)||!body||
           !marvel_stage01_source_registry_find_body(&s->registry,body,&r)||!r||r->source!=p->plan.catalog->objects+p->joins[e].source_ordinal)return fail(o);
        ++out->verified;
    }
    if(out->constructed!=count||out->initialized!=count||out->reset!=count||out->verified!=count||
       p->room.scene->objectCount!=(int)count||!marvel_stage01_source_registry_class_ready(&s->registry))return fail(o);
    out->accepted=true;out->step=4;return true; /* no PostReset */

}

bool marvel_stage01_eager_offline_authority(MarvelStage01ProductCommonOwner*c,const MarvelStage01LiveCharacter*a,bool*out)
{
    MarvelCommonContext x;
    if(!c||!a||!out||!a->source||a->room!=c->room||
       !marvel_stage01_product_common_read_context(c,&x)||x.editor||x.network_connected||
       x.active_scene!=a->scene||a->native.common.obj.kind!=OBJ_ENEMY)return false;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(&c->common,&a->native.common);
    if(!e||e->eager!=a||!e->common_ops.owns_actual_actor||!e->common_ops.owns_actual_actor(e->common_ops.ctx,e->common))return false;
    *out=true;return true;
}
static bool owns_factory_teardown(void*ctx,const MarvelStage01LiveFactoryOwner*f)
{
    const MarvelStage01EagerSession*o=ctx;
    if(!o||!o->scoped||f!=&o->factory||f->room->phase!=MARVEL_STAGE01_ROOM_RETIRED||f->room->scene)return false;
    for(size_t i=0;i<f->character_count;++i)if(f->characters[i].admitted||f->characters[i].native.common.scene)return false;
    return true;
}
bool marvel_stage01_eager_session_retire_local(MarvelStage01EagerSession*o,MarvelStage01ClassLocalScope*s)
{
    if(!o||!o->prepared||o->failed||!o->scoped||!s||s->registry.room!=o->factory.room||
       !s->reset_active||!s->entered_loading||o->factory.room->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF)return false;
    Scene*scene=s->proof->room.scene;
    if(scene->objectCount!=(int)o->factory.character_count)return fail(o);
    for(size_t i=0;i<o->factory.character_count;++i){
        MarvelStage01LiveCharacter*a=o->factory.characters+i;Character*c=&a->native.common;
        MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(&o->common->common,c);
        if(!e||!a->initialized||!a->reset_done||a->post_reset_done||!a->admitted||
           !marvel_stage01_product_common_unlink_actor(o->common,e))return fail(o);
        for(size_t k=0;k<o->capacity;++k)if(o->sequence_rows[k].actor==a){
            if(!marvel_native_spawn_sequence_player_release(&o->sequence_rows[k].player))return fail(o);
            free(o->sequence_rows[k].ids);o->sequence_rows[k].ids=NULL;
        }
    }
    for(size_t i=o->factory.character_count;i-->0;){
        MarvelStage01LiveCharacter*a=o->factory.characters+i;Character*c=&a->native.common;
        c->obj.disposed=true;c->scene=NULL;sceneRemoveObject(scene,&c->obj);
        if(c->obj.index!=-1||c->obj.active)return fail(o);
        a->admitted=false;
        for(size_t k=0;k<o->capacity;++k)if(o->enemy_rows[k].actor==a&&
            !marvel_stage01_enemy_local_release(&o->enemy_rows[k].attacks))return fail(o);
        if(!marvel_stage01_common_runtime_retire_actor(&o->common->common,c))return fail(o);
    }
    if(scene->objectCount||!marvel_native_spawn_sequence_release(&o->sequences.source)||
       !marvel_stage01_class_local_scope_restore_loading(s)||!marvel_stage01_class_proof_revoke(s->proof)||
       !marvel_stage01_live_factory_dispose(&o->factory,owns_factory_teardown,o))return fail(o);
    free(o->subtype_rows);free(o->enemy_rows);free(o->effective_rows);free(o->sequence_rows);free(o->reset_rows);free(o->post_rows);
    o->subtype_rows=NULL;o->enemy_rows=NULL;o->effective_rows=NULL;o->sequence_rows=NULL;o->reset_rows=NULL;o->post_rows=NULL;
    o->prepared=false;return true;
}
