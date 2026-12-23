#include "marvel_level01_newspaper_receiver_bridge.h"
#include <string.h>
static bool fault(MarvelLevel01NewspaperReceiverBridge*b){if(b)b->failed=true;return false;}
static bool source_member(MarvelLevel01NewspaperReceiverBridge*b,const SceneObject*body,
    size_t*index,const MarvelStage01SourceRegistryRow**row,uint64_t*allocation)
{
    if(!b||!b->prepared||b->failed||!body||!index||!row||!allocation||!b->spawn||b->spawn->failed||
       !b->common||b->common->failed||!b->spawn->registry||b->spawn->registry->room!=b->common->room||
       !b->common->active||b->common->active!=b->common->room->scene||!body->pooled||!body->transient||
       !body->initialized||!b->ops||!b->ops->read_actual_member_allocation)return false;
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!marvel_stage01_source_registry_find_body(b->spawn->registry,body,&r)||!r||
       !r->external||r->pending||r->external_owner!=b->spawn||!r->member_id)return false;
    for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++){
        MarvelStage01NewspaperMember*m=b->spawn->members+i;
        if(!m->particle||body!=&m->particle->native.obj)continue;
        if(!m->identity||m->pending||m->member_id!=r->member_id||memcmp(m->guid.identity,r->id.identity,16)||
           !marvel_newspaper_particle_owns_member(&b->spawn->particles,m->particle)||
           !b->ops->read_actual_member_allocation(b->ops->ctx,m,allocation)||!*allocation)return false;
        *row=r;*index=i;return true;
    }
    return false;
}
static bool owns(void*u,const SceneObject*body,MarvelSceneIdentity member,uint64_t allocation)
{
    MarvelLevel01NewspaperReceiverBridge*b=u;size_t i;const MarvelStage01SourceRegistryRow*r;uint64_t gen;
    return source_member(b,body,&i,&r,&gen)&&r->member_id==member&&gen==allocation;
}
static bool focus(void*u,const SceneObject*body,bool*out)
{
    MarvelLevel01NewspaperReceiverBridge*b=u;size_t i;const MarvelStage01SourceRegistryRow*r;uint64_t gen;
    if(!out||!source_member(b,body,&i,&r,&gen))return false;
    *out=b->spawn->members[i].has_focus;return true;
}
static bool process(void*u,SceneObject*body,SceneObject*sender,int32_t id,const void*payload)
{
    (void)sender;(void)payload; /* actual common MessageSystem already performs HasFocus/Disposed/ShouldProcessMessage. */
    MarvelLevel01NewspaperReceiverBridge*b=u;size_t i;const MarvelStage01SourceRegistryRow*r;uint64_t gen;
    int32_t role;bool despawning;
    if(id!=18||!source_member(b,body,&i,&r,&gen)||!b->linked_valid[i]||body->disposed||
       !b->ops->read_actual_remote_role(b->ops->ctx,b->spawn->members+i,&role,&despawning))return fault(b);
    /* Original ParisObject.ProcessMessage empty; GameObject2d type18
     * calls virtual Despawn only for RemoteRole==1&&!IsDespawning. */
    if(role==1&&!despawning)return b->ops->despawn_actual(b->ops->ctx,b->spawn->members+i)||fault(b);
    return true;
}
bool marvel_level01_newspaper_receiver_prepare(MarvelLevel01NewspaperReceiverBridge*b,MarvelStage01NewspaperSpawnOwner*s,
    MarvelStage01ProductCommonOwner*c,const MarvelLevel01NewspaperReceiverOps*o)
{
    if(!b||b->prepared||!s||!s->prepared||s->failed||!c||!c->prepared||c->failed||(c->class_only&&(!c->class_local_scene||!marvel_stage01_product_common_class_scene_live(c)))||
       !o||!o->read_actual_member_allocation||!o->read_actual_remote_role||!o->despawn_actual||
       !o->camera_owner||!o->actual_scene_visible_rect)return false;
    memset(b,0,sizeof *b);b->spawn=s;b->common=c;b->ops=o;b->prepared=true;return true;
}
bool marvel_level01_newspaper_link_message18(void*u,Scene*s,SceneObject*body)
{
    MarvelLevel01NewspaperReceiverBridge*b=u;size_t i;const MarvelStage01SourceRegistryRow*r;uint64_t gen;
    if(!source_member(b,body,&i,&r,&gen)||s!=b->common->active||body->disposed||!b->spawn->members[i].has_focus)return fault(b);
    MarvelProductExternalReceiver e={.ctx=b,.body=body,.member=r->member_id,.allocation=gen,
       .room_generation=b->common->room->room_generation,.owns=owns,.has_focus=focus,.process=process};
    if(b->linked_valid[i]&&(b->linked[i].member!=e.member||b->linked[i].allocation!=e.allocation||
       b->linked[i].room_generation!=e.room_generation))return fault(b);
    /* Source Link appends, not dedup; repeated actual source Reset retains
     * the same exact receiver identity until original UnlinkAll. */
    if(!marvel_stage01_product_common_link_external(b->common,&e,18))return fault(b);
    b->linked[i]=e;b->linked_valid[i]=true;b->visibility_valid[i]=false;return true;
}
bool marvel_level01_newspaper_just_spawned(void*u,Scene*s,MarvelParticleFXNative*p)
{
    MarvelLevel01NewspaperReceiverBridge*b=u;size_t i;const MarvelStage01SourceRegistryRow*r;uint64_t gen;
    if(!p||!source_member(b,&p->native.obj,&i,&r,&gen)||s!=b->common->active||p->native.obj.disposed||
       !b->linked_valid[i]||b->visibility_valid[i]||b->spawn->members[i].particle!=p)return fault(b);
    if(!marvel_stage01_product_common_default_visibility(b->common,b->linked+i,b->ops->camera_owner,
          b->ops->actual_scene_visible_rect,b->audible+i))return fault(b);
    b->visibility_valid[i]=true;return true;
}
bool marvel_level01_newspaper_source_visibility(MarvelLevel01NewspaperReceiverBridge*b,const SceneObject*body,bool*v,bool*a)
{
    size_t i;const MarvelStage01SourceRegistryRow*r;uint64_t gen;
    if(!v||!a||!source_member(b,body,&i,&r,&gen)||!b->visibility_valid[i])return false;
    *v=body->visibleOnScreen;*a=b->audible[i];return true;
}
bool marvel_level01_newspaper_unlink(MarvelLevel01NewspaperReceiverBridge*b,SceneObject*body)
{
    size_t i;const MarvelStage01SourceRegistryRow*r;uint64_t gen;
    if(!source_member(b,body,&i,&r,&gen)||!b->linked_valid[i]||
       !marvel_stage01_product_common_unlink_external(b->common,b->linked+i))return fault(b);
    b->linked_valid[i]=b->visibility_valid[i]=false;memset(b->linked+i,0,sizeof *b->linked);return true;
}
