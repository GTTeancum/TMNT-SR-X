#include "marvel_stage01_class_repeat_reset.h"
#include "marvel_stage01_source_reset_registry.h"
#include <string.h>
static bool fail(MarvelStage01ClassRepeatReset*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ClassRepeatReset*o)
{
    return o&&o->prepared&&!o->failed&&o->scope&&o->scope->prepared&&!o->scope->failed&&o->scope->entered_loading&&gContextLoading&&
       o->scope->reset_active&&o->scope->proof->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
       o->scope->proof->room.scene_id==0&&o->scope->proof->constructed==412&&o->scope->proof->initialized==412&&
       o->joint&&o->joint->camera.boss.scope==o->scope&&o->joint->complete_authored&&
       o->scope->registry.class_proof==o->scope->proof&&marvel_stage01_source_registry_active_scene(&o->scope->registry,o->scope->proof->room.scene);
}
static void progress(MarvelStage01ClassRepeatReset*o,MarvelStage01ClassRepeatPhase p,size_t ordinal)
{o->phase=p;o->current_ordinal=ordinal;if(o->progress)*o->progress=((uint32_t)p<<16)|(uint32_t)(ordinal+1);}
bool marvel_stage01_class_repeat_owns_reset(void*u,const MarvelStage01ClassLocalScope*s,uint64_t visit)
{
    MarvelStage01ClassRepeatReset*o=u;return live(o)&&s==o->scope&&visit==2&&
       o->phase>=MARVEL_REPEAT_REVERSE_RESET&&o->phase<=MARVEL_REPEAT_REVERSE_POSTRESET&&
       o->generation==s->registry.generation&&o->generation!=o->old_generation;
}
static bool prefix(void*u,const MarvelStage01SourceRegistry*r)
{MarvelStage01ClassRepeatReset*o=u;return live(o)&&o->phase==MARVEL_REPEAT_REGISTRY&&r==&o->scope->registry&&r->generation==o->old_generation;}
static bool clear_overlay(void*u,const MarvelStage01SourceRegistry*r,uint64_t gen)
{MarvelStage01ClassRepeatReset*o=u;return live(o)&&o->phase==MARVEL_REPEAT_REGISTRY&&r==&o->scope->registry&&o->ops->clear_overlay_registry(o->ops->ctx,r,gen);}
static bool set_overlay(void*u,const MarvelStage01SourceRegistry*r,size_t i,uint64_t gen)
{MarvelStage01ClassRepeatReset*o=u;return live(o)&&o->phase==MARVEL_REPEAT_REGISTRY&&r==&o->scope->registry&&o->ops->set_overlay_scene(o->ops->ctx,r,i,gen);}
static bool set_scene(void*u,MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{
    MarvelStage01ClassRepeatReset*o=u;
    if(!live(o)||o->phase!=MARVEL_REPEAT_REGISTRY||r!=&o->scope->registry||!v)return false;
    if(v->external_owner==&o->newspaper->spawn)return marvel_stage01_newspaper_product_rebind_current(o->newspaper,v);
    if(v->external_owner==&o->joint->dumpsters)return marvel_stage01_dumpster_scene_rebind_current(&o->joint->dumpsters,v);
    if(v->external||v->pooled)return false; /* this exact prehero scope has no other runtime source bodies */
    return o->ops->set_same_authored_scene(o->ops->ctx,r,v);
}
static bool owns_set(void*u,const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{
    MarvelStage01ClassRepeatReset*o=u;
    if(!live(o)||r!=&o->scope->registry||!v||v->registration_generation!=r->generation)return false;
    if(v->external_owner==&o->newspaper->spawn||v->external_owner==&o->joint->dumpsters){
        const MarvelStage01SourceRegistryRow*again=NULL;return marvel_stage01_source_registry_find_body(r,v->body,&again)&&again==v;
    }
    return o->ops->owns_current_registry_set(o->ops->ctx,r,v);
}
static bool dynamic_unspawn(MarvelStage01ClassRepeatReset*o)
{
    Scene*s=o->scope->proof->room.scene;MarvelStage01SourceRegistry*r=&o->scope->registry;
    for(int i=s->objectCount;i-->0;){
        SceneObject*b=s->objects[i];const MarvelStage01SourceRegistryRow*v=NULL;
        if(!marvel_stage01_source_registry_find_body(r,b,&v)||!v)return false;
        if(!v->external&&!v->pooled)continue;
        if(!v->external||!b->pooled||!b->transient||!v->member_id||v->pending)return false;
        const int previous=s->objectCount;const MarvelSceneIdentity id=v->member_id;const void*owner=v->external_owner;
        bool ok=owner==&o->newspaper->spawn?marvel_stage01_newspaper_product_unspawn(o->newspaper,b):
           owner==&o->joint->dumpsters?marvel_stage01_dumpster_scene_unspawn(&o->joint->dumpsters,b):false;
        SceneObject*again=NULL;
        if(!ok||s->objectCount!=previous-1||b->index!=-1||!b->disposed||b->active||
          marvel_scene_identity_resolve(&o->scope->proof->room.identities,id,&again))return false;
        ++o->transient_unspawns;
    }
    return o->transient_unspawns==5&&r->count==417&&s->objectCount==412&&
       marvel_stage01_dumpster_scene_begin_repeat(&o->joint->dumpsters);
}
static bool owns_actor(void*u,const MarvelStage01ClassAdmissionProof*p,size_t i,const SceneObject*b)
{
    MarvelStage01ClassRepeatReset*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    return live(o)&&o->phase==MARVEL_REPEAT_REVERSE_RESET&&p==o->scope->proof&&i<412&&b==o->batch->actors[i]&&
       o->current_ordinal==p->joins[i].source_ordinal&&marvel_stage01_source_registry_find_body(&o->scope->registry,b,&r)&&
       r&&r->source==p->plan.catalog->objects+o->current_ordinal&&r->member_id==p->receipts[i].actor_id;
}
static bool reverse_reset(MarvelStage01ClassRepeatReset*o)
{
    MarvelStage01ClassAdmissionProof*p=o->scope->proof;
    for(size_t ordinal=417;ordinal-->0;){
        const MarvelStage01TypedActor*a=p->plan.catalog->objects+ordinal;
        progress(o,MARVEL_REPEAT_REVERSE_RESET,ordinal);
        if(a->is_texture){
            if(!marvel_stage01_source_registry_refresh_texture(&o->scope->registry,ordinal)||
               !o->ops->texture_reset(o->ops->ctx,o->scope,ordinal))return false;
            ++o->texture_resets;continue;
        }
        size_t i=0;for(;i<412;++i)if(p->joins[i].source_ordinal==ordinal)break;
        size_t found=SIZE_MAX;
        if(i==412||!marvel_stage01_source_registry_refresh_authored(&o->scope->registry,o->batch->actors[i],&found)||found!=ordinal||
           !marvel_stage01_native_class_batch_repeat_reset(o->batch,i,o,owns_actor))return false;
        ++o->plain_and_class_resets;
    }
    for(size_t i=2;i-->0;){
        if(!o->ops->overlay_reset(o->ops->ctx,o->scope,i))return false;++o->overlay_resets;
    }
    return o->plain_and_class_resets==412&&o->texture_resets==5&&o->overlay_resets==2;
}
static bool owns_post(void*u,const MarvelStage01ClassLocalScope*s)
{MarvelStage01ClassRepeatReset*o=u;return live(o)&&s==o->scope&&o->phase==MARVEL_REPEAT_REVERSE_POSTRESET&&o->plain_and_class_resets==412&&o->texture_resets==5&&o->overlay_resets==2;}
static bool empty_post(void*u,MarvelStage01ClassLocalScope*s,size_t ordinal,const SceneObject*b)
{MarvelStage01ClassRepeatReset*o=u;return owns_post(o,s)&&o->ops->record_inherited_postreset(o->ops->ctx,s,ordinal,b);}
bool marvel_stage01_class_repeat_run(MarvelStage01ClassRepeatReset*o,MarvelStage01ClassLocalScope*s,MarvelStage01NativeClassBatch*b,
    MarvelStage01JointRoomScope*j,MarvelStage01FullPostResetOwner*p,MarvelStage01NewspaperProductOwner*n,
    const MarvelStage01ClassRepeatOps*h,MarvelStage01SourceRegistryRow*scratch,size_t cap)
{
    if(!o||o->prepared||!s||!b||!b->completed||b->proof!=s->proof||b->constructed!=412||!j||!p||!p->receipt.complete||
       !n||!h||!h->ctx||!h->owns_first_complete||!h->source_reset_prefix||!h->clear_overlay_registry||!h->set_overlay_scene||
       !h->set_same_authored_scene||!h->owns_current_registry_set||!h->begin_actual_repeated_class_owners||!h->texture_reset||
       !h->overlay_reset||!h->finish_actual_repeated_class_owners||!h->record_inherited_postreset||!h->overlay_postreset||
       !h->run_actual_visibility||!h->run_actual_collision_reset||!scratch||cap<432)return false;
    volatile uint32_t*progress_ptr=o->progress;
    *o=(MarvelStage01ClassRepeatReset){.scope=s,.batch=b,.joint=j,.post=p,.newspaper=n,.ops=h,.registry_scratch=scratch,
       .scratch_capacity=cap,.old_generation=s->registry.generation,.prepared=true,.progress=progress_ptr};
    if(!live(o)||!h->owns_first_complete(h->ctx,s)||s->registry.count!=422||s->proof->room.scene->objectCount!=417)return fail(o);
    progress(o,MARVEL_REPEAT_ENTERED,0);
    if(!h->source_reset_prefix(h->ctx,s))return fail(o);
    progress(o,MARVEL_REPEAT_REGISTRY,0);
    o->registry_ops=(MarvelStage01RepeatRegistryOps){o,prefix,clear_overlay,set_overlay,set_scene,owns_set};
    if(!marvel_stage01_repeat_registry_rebind(&o->registry,&s->registry,scratch,cap,&o->registry_ops))return fail(o);
    o->generation=s->registry.generation;
    progress(o,MARVEL_REPEAT_TRANSIENTS,0);
    if(!dynamic_unspawn(o))return fail(o);
    progress(o,MARVEL_REPEAT_REVERSE_RESET,0);
    if(!h->begin_actual_repeated_class_owners(h->ctx,s,2)||!reverse_reset(o)||
       !h->finish_actual_repeated_class_owners(h->ctx,s,2))return fail(o);
    progress(o,MARVEL_REPEAT_REVERSE_POSTRESET,0);
    if(!marvel_stage01_full_post_reset_begin_repeat(p,s,o,owns_post))return fail(o);
    p->repeat_empty_ctx=o;p->repeat_empty_postreset=empty_post;
    if(!marvel_stage01_full_post_reset_run(p,s))return fail(o);
    for(size_t i=2;i-->0;)if(!h->overlay_postreset(h->ctx,s,i))return fail(o);
    progress(o,MARVEL_REPEAT_VISIBILITY,0);
    if(!h->run_actual_visibility(h->ctx,s,&o->visibility_visits)||o->visibility_visits<419)return fail(o);
    progress(o,MARVEL_REPEAT_COLLISION,0);
    if(!h->run_actual_collision_reset(h->ctx,s,&o->collision_reset_visits)||o->collision_reset_visits!=2)return fail(o);
    progress(o,MARVEL_REPEAT_COMPLETE,0);o->complete=true;return true;
}
