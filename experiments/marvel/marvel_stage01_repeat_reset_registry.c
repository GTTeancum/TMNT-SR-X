#include "marvel_stage01_repeat_reset_registry.h"
#include <string.h>
static bool fail(MarvelStage01RepeatRegistry*o){if(o){o->failed=true;if(o->registry)o->registry->failed=true;}return false;}
static bool same_id(MarvelCookedGuid a,MarvelCookedGuid b){return memcmp(a.identity,b.identity,16)==0;}
static bool add(MarvelStage01RepeatRegistry*o,const MarvelStage01SourceRegistryRow*r)
{
    if(!r||r->pending||!r->registration_generation||r->registration_generation!=o->previous_generation||
       same_id(r->id,(MarvelCookedGuid){0})||o->count>=o->capacity)return false;
    for(size_t j=0;j<o->count;++j)if(same_id(o->rows[j].id,r->id)||(r->body&&r->body==o->rows[j].body))return false;
    o->rows[o->count++]=*r;return true;
}
static bool actual_member(MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{
    if(v->texture)return !v->body&&!v->member_id&&!v->external&&!v->pooled&&v->source&&v->source->is_texture;
    SceneObject*b=NULL;uint64_t life=0;
    return v->body&&v->member_id&&marvel_scene_identity_resolve(&r->room->identities,v->member_id,&b)&&b==v->body&&
       sceneNativeMembershipRead(r->room->scene->nativeMembership,r->room->scene,b,&life)&&life&&b->initialized;
}
static bool select_order(MarvelStage01RepeatRegistry*o)
{
    MarvelStage01SourceRegistry*r=o->registry;const MarvelStage01TypedCatalog*c=r->room->plan->catalog;
    if(c->object_count!=417)return false;
    for(size_t i=0;i<417;++i){
        const MarvelStage01TypedActor*a=c->objects+i;const MarvelStage01SourceRegistryRow*match=NULL;
        for(size_t j=0;j<r->count;++j){
            const MarvelStage01SourceRegistryRow*v=r->rows+j;
            if(v->source!=a||v->external||v->pooled)continue;
            if(match)return false;match=v;
        }
        if(!match||!actual_member(r,match)||!same_id(match->id,a->common.id)||
           (a->is_texture&&!r->owns_static_texture(r->texture_ctx,r->room,i,a))||!add(o,match))return false;
    }
    /* Runtime appended rows are in actual native Scene order. The two
       original inserted ColorOverlay logical source identities precede
       this list and use separate actual overlay owner callbacks. */
    const Scene*s=r->room->scene;
    for(int i=0;i<s->objectCount;++i){
        const SceneObject*b=s->objects[i];const MarvelStage01SourceRegistryRow*match=NULL;
        for(size_t j=0;j<r->count;++j)if(r->rows[j].body==b){if(match)return false;match=r->rows+j;}
        if(!match)continue; /* actual separately authenticated overlays */
        if(!match->external&&!match->pooled)continue;
        if(!actual_member(r,match)||!add(o,match))return false;
    }
    return o->count==r->count;
}
bool marvel_stage01_repeat_registry_rebind(MarvelStage01RepeatRegistry*o,MarvelStage01SourceRegistry*r,
    MarvelStage01SourceRegistryRow*rows,size_t capacity,const MarvelStage01RepeatRegistryOps*ops)
{
    if(!o||o->begun||o->failed||!r||!r->prepared||r->failed||!r->room||!r->room->scene||!r->generation||!r->serial||
       *r->serial==UINT64_MAX||!rows||rows==r->rows||capacity<r->count||r->count<417||
       !ops||!ops->ctx||!ops->owns_actual_repeat_prefix||!ops->clear_actual_overlay_registry||!ops->set_actual_overlay_scene||
       !ops->set_actual_same_scene||!ops->owns_actual_set_scene||!ops->owns_actual_repeat_prefix(ops->ctx,r)||
       !marvel_stage01_source_registry_active_scene(r,r->room->scene))return false;
    bool ready=r->class_proof?marvel_stage01_source_registry_class_ready(r):marvel_stage01_source_registry_ready(r);
    if(!ready)return false;
    *o=(MarvelStage01RepeatRegistry){.registry=r,.rows=rows,.capacity=capacity,.ops=ops,.previous_generation=r->generation,.begun=true};
    if(!select_order(o))return fail(o);
    /* Original source ClearAll does not dispose actors or alter mutable
       object values. Retain actual stable row lifetimes in scratch only
       for the one synchronous source SetScene pass. */
    memset(r->rows,0,r->count*sizeof *r->rows);r->count=0;r->generation=++*r->serial;o->generation=r->generation;
    if(!ops->clear_actual_overlay_registry(ops->ctx,r,o->generation))return fail(o);
    for(size_t i=0;i<2;++i){
        if(!ops->set_actual_overlay_scene(ops->ctx,r,i,o->generation))return fail(o);++o->visits;
    }
    for(size_t i=0;i<o->count;++i){
        const MarvelStage01SourceRegistryRow*v=o->rows+i;
        if(r->count>=r->capacity||r->count!=i||!actual_member(r,v)||
           !ops->set_actual_same_scene(ops->ctx,r,v)||r->count!=i||r->generation!=o->generation)return fail(o);
        MarvelStage01SourceRegistryRow x=*v;x.registration_generation=o->generation;
        for(size_t j=0;j<i;++j)if(same_id(r->rows[j].id,x.id))return fail(o);
        r->rows[r->count++]=x;
        if(!ops->owns_actual_set_scene(ops->ctx,r,r->rows+i))return fail(o);
        ++o->visits;
    }
    if(r->count!=o->count||o->visits!=o->count+2||
       !(r->class_proof?marvel_stage01_source_registry_class_ready(r):marvel_stage01_source_registry_ready(r)))return fail(o);
    /* Clear independent borrowed references; actual source registry owns
       the stable rows after rebind, no second live dictionary. */
    memset(rows,0,o->count*sizeof *rows);o->done=true;return true;
}

static bool same_authored(const MarvelStage01RepeatRegistry*o,const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v,bool complete)
{
    if(!o||o->registry!=r||!o->begun||o->done||o->failed||!r||!v||v->external||v->pooled||v->pending||
       !v->source||!r->generation||r->generation!=o->generation||
       v->registration_generation!=(complete?r->generation:o->previous_generation)||
       !marvel_stage01_source_registry_active_scene(r,r->room->scene))return false;
    const MarvelStage01TypedCatalog*c=r->room->plan->catalog;size_t i=0;
    for(;i<c->object_count;++i)if(c->objects+i==v->source)break;
    if(i>=417||!same_id(v->id,v->source->common.id))return false;
    if(v->texture)return !v->body&&!v->member_id&&v->source->is_texture&&r->owns_static_texture(r->texture_ctx,r->room,i,v->source);
    const size_t n=r->class_proof?412:r->room->receipt_count;size_t j=0;for(;j<n;++j)if(r->room->plan->joins[j].source_ordinal==i)break;
    if(j>=n||v->member_id!=r->room->storage.receipts[j].actor_id||
       v->native_row!=r->room->storage.receipts[j].admitted_row||!actual_member((MarvelStage01SourceRegistry*)r,v)||
       v->body->disposed||v->body->transient||v->body->pooled||v->body->kind!=r->room->plan->joins[j].native_kind||
       v->body->startActive!=v->source_start_active||v->body->initialPos.x!=v->source_initial_position.x||
       v->body->initialPos.y!=v->source_initial_position.y||v->body->initialPos.z!=v->source_initial_position.z)return false;
    if(r->class_proof){if(r->class_proof->receipts[j].actor_id!=v->member_id||r->class_proof->receipts[j].admitted_row!=v->native_row)return false;}
    else if(!marvel_stage01_room_verify_actor_join((void*)r->room,r->room->scene,j,v->native_row,v->body))return false;
    return true;
}
bool marvel_stage01_repeat_registry_authored_set_same_scene(const MarvelStage01RepeatRegistry*o,MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{
    if(!same_authored(o,r,v,false))return false;
    /* Original GameObject2d.SetScene: old actual Scene retained while
       its dictionary was cleared; unregister absent source row then
       assign SAME Scene and register. Source membership relation is
       represented by this registry; actual native membership untouched. */
    for(size_t i=0;i<r->count;++i)if(same_id(r->rows[i].id,v->id)||(v->body&&r->rows[i].body==v->body))return false;
    return true;
}
bool marvel_stage01_repeat_registry_authored_owns_set_scene(const MarvelStage01RepeatRegistry*o,const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{
    if(!same_authored(o,r,v,true)||!r->count||v!=r->rows+r->count-1)return false;
    if(v->texture)return true;
    const MarvelStage01SourceRegistryRow*actual=NULL;
    return marvel_stage01_source_registry_find_body(r,v->body,&actual)&&actual==v;
}
