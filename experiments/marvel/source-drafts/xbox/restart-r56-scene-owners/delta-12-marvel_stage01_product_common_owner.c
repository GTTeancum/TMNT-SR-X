#include "marvel_stage01_product_common_owner.h"
#include "marvel_scene_constructor_active_receipt.h"
#include <string.h>
static bool span(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool fail(MarvelStage01ProductCommonOwner*o,const SceneObject*a,const char*why)
{
    if(o&&!o->failed){o->failed=true;o->common.failed=true;
        if(o->hooks&&o->hooks->fault)o->hooks->fault(o->hooks->ctx,a,why);}
    return false;
}
static bool current(const MarvelStage01ProductCommonOwner*o,MarvelNYNativeCurrentContext*out)
{
    const MarvelNYNativeContextOwner*c=o?o->contexts:NULL;
    return c&&c->live&&!c->failed&&c->story==o->catalog->story&&c->ops&&c->ops->read_active&&
        c->ops->read_active(c->ops->ctx,out)&&out->actual_context&&out->actual_context==c->current.actual_context&&
        out->kind==c->current.kind;
}
bool marvel_stage01_product_common_owns_globals(void*u,MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t gen)
{
    MarvelStage01ProductCommonOwner*o=u;
    if(o&&o->pre_context)return !o->failed&&!o->class_only&&!o->catalog&&!o->contexts&&!o->room&&!o->active&&o->hooks&&
      o->hooks->owns_precontext_globals&&span(engine,o->pre_engine)&&span(game,o->pre_game)&&gen==o->source_generation&&
      o->hooks->owns_precontext_globals(o->hooks->ctx,engine,game,gen);
    if(o&&o->class_only)return !o->failed&&o->class_scope&&o->owns_class_scope&&
        span(engine,o->class_engine)&&span(game,o->class_game)&&gen==o->source_generation&&
        o->owns_class_scope(o->class_scope,engine,game,gen);
    const MarvelStageDataCatalogOwner*c=o?o->catalog:NULL;
    const MarvelNYStoryStartup*s=c?c->story:NULL;
    if(!o||o->failed||!c||!c->live||c->generation!=o->catalog_generation||!s||
       s->phase==MARVEL_NY_STORY_EMPTY||s->phase==MARVEL_NY_STORY_FAILED||
       s->global_status!=MARVEL_GAME_SETTINGS_OK||s->stage_status!=MARVEL_STAGE_LIST_OK||
       !span(c->source,s->globals.stages)||gen!=o->source_generation||
       !span(engine,s->globals.engine_source)||!span(game,s->globals.game_source))return false;
    return true;
}
static bool room_live(const MarvelStage01ProductCommonOwner*o,MarvelNYNativeCurrentContext*current_context)
{
    MarvelStageDataLiveSelection v;
    const MarvelStage01RoomOwner*r=o?o->room:NULL;
    return r&&r->scene&&r->scene_id&&r->room_generation&&!r->failed&&
        r->phase>=MARVEL_STAGE01_ROOM_STAGED&&r->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&
        r->plan&&r->plan->original&&r->plan->catalog&&
        span(r->plan->catalog->accepted_scene,r->plan->original->scene_bytes)&&
        marvel_stage_data_read_live_selection(o->catalog,&v)&&v.original_story_handoff&&
        r->selection.stage_data==v.stage_data&&r->selection.catalog_generation==v.catalog_generation&&
        current(o,current_context)&&current_context->kind==MARVEL_NY_NATIVE_STAGE&&
        current_context->actual_context==v.stage_context&&
        marvel_ny_native_context_owns(o->contexts,MARVEL_NY_STORY_STAGE,v.stage_ticket,v.stage_context);
}
bool marvel_stage01_product_common_read_precontext_hook_flags(const MarvelProductCommonHooks*h,MarvelProductEngineFlags*f)
{
    if(!h||!f||!h->owns_precontext_worker||!h->owns_precontext_worker(h->ctx))return false;
    if(h->read_precontext_engine_flags){
        /* One actual synchronized top ContextInfo and native Loading
         * snapshot, not a second unlocked check after a real switch. */
        return h->read_precontext_engine_flags(h->ctx,f)&&!f->editor&&!f->network_connected;
    }
    return h->read_engine_flags&&h->read_engine_flags(h->ctx,f)&&
       (!f->context||(h->owns_precontext_frontend&&h->owns_precontext_frontend(h->ctx,f->context)))&&
       !f->editor&&!f->network_connected&&gContextLoading==f->loading;
}
bool marvel_stage01_product_common_read_disable_invalidation(const MarvelStage01ProductCommonOwner*o,bool*out)
{
    if(!o||!out||o->failed)return false;
    if(!o->class_only&&o->hooks&&o->hooks->read_collision_invalidation)
        return o->hooks->read_collision_invalidation(o->hooks->ctx,out);
    *out=o->collision_invalidation_disabled;return true;
}
static bool set_disable(MarvelStage01ProductCommonOwner*o,bool value)
{
    if(!o)return false;
    if(!o->class_only&&o->hooks&&o->hooks->set_collision_invalidation)
        return o->hooks->set_collision_invalidation(o->hooks->ctx,value);
    o->collision_invalidation_disabled=value;return true;
}
bool marvel_stage01_product_common_precontext_engine_flags(const MarvelStage01ProductCommonOwner*o,MarvelProductEngineFlags*f)
{
    return o&&o->prepared&&!o->failed&&o->pre_context&&!o->class_only&&!o->contexts&&!o->catalog&&!o->room&&!o->active&&
        marvel_stage01_product_common_read_precontext_hook_flags(o->hooks,f);
}
bool marvel_stage01_product_common_read_context(void*u,MarvelCommonContext*out)
{
    MarvelStage01ProductCommonOwner*o=u;MarvelNYNativeCurrentContext c;
    MarvelProductEngineFlags f;bool invalid=false;
    if(o&&o->pre_context){
        if(!out||!o->prepared||o->failed||o->class_only||o->catalog||o->contexts||o->room||o->active||!o->hooks||
           !marvel_stage01_product_common_precontext_engine_flags(o,&f)||
           !marvel_stage01_product_common_read_disable_invalidation(o,&invalid)||
           !marvel_stage01_product_common_owns_globals(o,o->pre_engine,o->pre_game,o->source_generation))return false;
        *out=(MarvelCommonContext){.source_generation=o->source_generation,.scene_is3d=o->common.settings.engine_typed.default_3d_scenes,
          .scene_messages_disabled=o->messages_disabled,.collision_invalidation_disabled=invalid};return true;
    }
    if(o&&o->class_only) {
        /* Exact original pre-context class constructor scope:
         * Scene2d.Active static null; retail ContextManager ctor no
         * EditorMode/Loading, no network attachment. Explicit class
         * diagnostic owner proves no native Story/Scene ticks. */
        if(!out||!(o->class_local_scene?marvel_stage01_product_common_class_scene_live(o):
           marvel_stage01_product_common_class_only_live(o))||
           gContextLoading!=(o->class_local_scene?o->class_loading:false))return false;
        *out=(MarvelCommonContext){.active_scene=o->active,.source_generation=o->source_generation,
           .room_generation=o->active?o->room->room_generation:0,
           .scene_is3d=o->active?o->room->plan->original->playfield.is_3d:o->common.settings.engine_typed.default_3d_scenes,
           .scene_messages_disabled=o->messages_disabled,
           .collision_invalidation_disabled=o->collision_invalidation_disabled};
        return true;
    }
    if(!o||!o->prepared||!out||o->failed||!current(o,&c)||!o->hooks->read_engine_flags||
       !o->hooks->read_engine_flags(o->hooks->ctx,&f)||f.context!=c.actual_context||
       f.editor||f.network_connected)return false; /* scoped actual local retail product, no guessed flags */
    const MarvelNYStoryGlobals*g=&o->catalog->story->globals;
    if(!marvel_stage01_product_common_owns_globals(o,g->engine_source,g->game_source,o->source_generation))return false;
    bool is3d=g->engine.default_3d_scenes;uint64_t generation=0;
    if(o->active) {
        if(!room_live(o,&c)||o->active!=o->room->scene||!o->room->plan->original->has_collision||
            o->room->prepared.native_scene!=o->active)return false;
        is3d=o->room->plan->original->playfield.is_3d;generation=o->room->room_generation;
    }
    /* Wave typed animator uses this actual source Loading observation for
     * original audio-only gate. Root owns native transition, not a guessed fade. */
    if(gContextLoading!=f.loading||!marvel_stage01_product_common_read_disable_invalidation(o,&invalid))return false;
    *out=(MarvelCommonContext){.active_scene=o->active,.source_generation=o->source_generation,.room_generation=generation,
        .editor=f.editor,.network_connected=f.network_connected,.scene_is3d=is3d,.scene_messages_disabled=o->messages_disabled,
        .collision_invalidation_disabled=invalid};
    return true;
}
bool marvel_stage01_product_common_read_active(void*u,MarvelStage01Id*out)
{
    MarvelStage01ProductCommonOwner*o=u;MarvelCommonContext c;
    if(!out||!marvel_stage01_product_common_read_context(o,&c))return false;
    *out=c.active_scene?(o->class_local_scene?o->class_scene_token:o->room->scene_id):0;return true;
}
static bool actor(const MarvelStage01ProductCommonOwner*o,const MarvelStage01CommonRuntimeActor*a)
{
    /* Caller address must first be a real stable common owner entry.
     * Common owns_actual_actor revalidates actual immutable source/lease,
     * independent native allocation, and native membership if admitted. */
    if(!o||!o->prepared||o->failed||!a)return false;
    bool found=false;for(size_t i=0;i<o->common.capacity;i++)if(o->common.actors+i==a){found=true;break;}
    return found&&a->registered&&a->runtime==&o->common&&a->common&&a->character&&
        a->common_ops.owns_actual_actor&&a->common_ops.owns_actual_actor(a->common_ops.ctx,a->common);
}
static bool link(void*u,MarvelStage01CommonRuntimeActor*a,int32_t id)
{
    MarvelStage01ProductCommonOwner*o=u;
    if(!actor(o,a)||id<0||o->link_count>=o->link_capacity||o->link_serial==UINT64_MAX)return false;
    if(a->hero&&(id==15||id==16||id==30)){
        if(o->class_local_scene){
            if(!marvel_stage01_product_common_class_scene_live(o)||!o->active||a->character->scene!=o->active)return false;
        }else if(!o->cinematics||!marvel_stage01_cinematic_link_player_message(o->cinematics,&a->hero->player,id))return false;
    }
    o->links[o->link_count++]=(MarvelProductCommonLink){.actor=a,.allocation=a->allocation_generation,.source_generation=a->source_generation,.serial=++o->link_serial,.message=id};
    return true;
}
static bool external_live(MarvelStage01ProductCommonOwner*o,const MarvelProductExternalReceiver*r)
{
    MarvelCommonContext c;SceneObject*actual=NULL;
    return o&&r&&r->ctx&&r->body&&r->member&&r->allocation&&r->room_generation&&
        r->owns&&r->has_focus&&r->process&&
        marvel_stage01_product_common_read_context(o,&c)&&c.active_scene&&
        c.room_generation==r->room_generation&&o->room&&o->room->scene==c.active_scene&&
        marvel_scene_identity_resolve(&o->room->identities,r->member,&actual)&&actual==r->body&&
        r->owns(r->ctx,r->body,r->member,r->allocation);
}
static bool same_external(const MarvelProductExternalReceiver*a,const MarvelProductExternalReceiver*b)
{
    return a->ctx==b->ctx&&a->body==b->body&&a->member==b->member&&a->allocation==b->allocation&&
        a->room_generation==b->room_generation&&a->owns==b->owns&&a->has_focus==b->has_focus&&a->process==b->process;
}
bool marvel_stage01_product_common_link_external(MarvelStage01ProductCommonOwner*o,const MarvelProductExternalReceiver*r,int32_t id)
{
    if(!external_live(o,r)||id<0||((id==15||id==16||id==30)&&
       !marvel_stage01_product_common_class_scene_live(o))||
       o->link_count>=o->link_capacity||o->link_serial==UINT64_MAX)return false;
    o->links[o->link_count++]=(MarvelProductCommonLink){.allocation=r->allocation,.source_generation=o->source_generation,
        .serial=++o->link_serial,.message=id,.external=*r};
    return true;
}
bool marvel_stage01_product_common_unlink_external(MarvelStage01ProductCommonOwner*o,const MarvelProductExternalReceiver*r)
{
    if(!external_live(o,r))return false;
    for(size_t i=o->link_count;i-->0;)if(!o->links[i].actor&&same_external(&o->links[i].external,r)){
        memmove(o->links+i,o->links+i+1,(o->link_count-i-1)*sizeof *o->links);--o->link_count;}
    return true;
}
bool marvel_stage01_product_common_default_visibility(MarvelStage01ProductCommonOwner*o,
    const MarvelProductExternalReceiver*r,void*camera,bool(*visible_rect)(void*,const Scene*,Rect,bool*),bool*audible)
{
    bool visible;
    if(!external_live(o,r)||!camera||!visible_rect||!audible||
       !visible_rect(camera,o->active,(Rect){0,0,0,0},&visible))return false;
    /* Original GameObject2d.RecomputeVisibleAudibleOnScreen; absent
     * explicit source audibility zone falls through to visibility. */
    r->body->visibleOnScreen=visible;*audible=visible;return true;
}
bool marvel_stage01_product_common_unlink_actor(MarvelStage01ProductCommonOwner*o,MarvelStage01CommonRuntimeActor*a)
{
    if(!actor(o,a))return false;
    bool cinema=false;
    for(size_t i=0;i<o->link_count;i++)if(o->links[i].actor==a&&o->links[i].allocation==a->allocation_generation&&
        (o->links[i].message==15||o->links[i].message==16||o->links[i].message==30))cinema=true;
    if(a->hero&&cinema){
        if(o->class_local_scene){if(!marvel_stage01_product_common_class_scene_live(o))return false;}
        else if(!o->cinematics||!marvel_stage01_cinematic_unlink_receiver(o->cinematics,&a->hero->player))return false;
    }
    /* Original UnlinkAll loops every channel; Unlink removes every
     * occurrence. Common array preserves per-channel relative order. */
    for(size_t i=o->link_count;i-->0;)if(o->links[i].actor==a&&o->links[i].allocation==a->allocation_generation){
        memmove(o->links+i,o->links+i+1,(o->link_count-i-1)*sizeof *o->links);--o->link_count;
    }
    a->source_messages_linked=false;return true;
}
static bool clear_link(void*u,MarvelStage01CommonRuntimeActor*a,SceneObject*parent)
{
    MarvelStage01ProductCommonOwner*o=u;
    return actor(o,a)&&parent&&a->character->obj.link==parent&&
        o->hooks->clear_source_parent_child&&o->hooks->clear_source_parent_child(o->hooks->ctx,a,parent);
}
static bool msg_can(void*u,const MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{
    MarvelStage01ProductCommonOwner*o=u;
    return actor(o,a)&&n&&s&&d&&o->hooks->animation_can&&o->hooks->animation_deliver&&
        o->hooks->animation_can(o->hooks->ctx,a,n,s,k,t,d);
}
static bool msg_deliver(void*u,MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{
    MarvelStage01ProductCommonOwner*o=u;
    return msg_can(u,a,n,s,k,t,d)&&o->hooks->animation_deliver(o->hooks->ctx,a,n,s,k,t,d);
}
static bool sound_qualify(void*u,const MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,const char*d)
{
    MarvelStage01ProductCommonOwner*o=u;MarvelCommonContext c;
    return actor(o,a)&&n&&s&&n->set==s&&d&&*d&&marvel_stage01_product_common_read_context(o,&c)&&
        !c.editor&&gContextLoading&&o->hooks->animation_sound_qualify&&o->hooks->animation_sound_qualify(o->hooks->ctx,a,n,s,d);
}
static bool anim_finished(void*u,MarvelStage01CommonRuntimeActor*a,const Animator*n)
{
    /* ParisEngine AnimatedGameObject.AnimationFinished #17800 is ret;
     * concrete Stage01 enemy/Breakable and selected Nova/Web/Spider have
     * no override (actual MethodDef inventory). */
    return actor(u,a)&&n==&a->character->anim;
}
static void fault(void*u,const SceneObject*a,const char*why){(void)fail(u,a,why);}
bool marvel_stage01_product_common_prepare(MarvelStage01ProductCommonOwner*o,const MarvelStageDataCatalogOwner*c,
    const MarvelNYNativeContextOwner*n,const MarvelProductCommonHooks*h,MarvelAttackFXRuntime*fx,
    MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*anim,MarvelStage01CommonRuntimeActor*actors,size_t capacity,
    uint64_t*serial,MarvelProductCommonLink*links,size_t link_cap)
{
    const MarvelNativeAttackOwner*attack=marvel_attack_fx_runtime_attack_owner(fx);
    if(!o||o->prepared||!c||!n||!h||!h->read_engine_flags||!attack||!links||!link_cap||!c->story||!c->live||
       !span(attack->settings_source,c->story->globals.game_source))return false;
    *o=(MarvelStage01ProductCommonOwner){.catalog=c,.contexts=n,.hooks=h,.links=links,.link_capacity=link_cap,
        .source_generation=attack->source_generation,.catalog_generation=c->generation};
    o->common_ops=(MarvelCommonRuntimeOps){.ctx=o,.owns_global_source=marvel_stage01_product_common_owns_globals,
        .read_context=marvel_stage01_product_common_read_context,.link_original_message=link,.clear_original_link=clear_link,
        .source_message_can=msg_can,.source_message_deliver=msg_deliver,.source_sound_qualify=sound_qualify,.source_animation_finished=anim_finished,.fault=fault};
    if(!marvel_stage01_common_runtime_prepare(&o->common,&o->common_ops,fx,p,anim,
          c->story->globals.engine_source,o->source_generation,actors,capacity,serial))return fail(o,NULL,"original common global owner");
    o->prepared=true;return true;
}
static bool owns_published_precontext(void*u,const MarvelNativeAttackOwner*a)
{
    MarvelStage01ProductCommonOwner*o=u;MarvelProductEngineFlags f;
    return o&&o->pre_context&&!o->class_only&&!o->failed&&!o->contexts&&!o->catalog&&!o->room&&!o->active&&
        marvel_stage01_product_common_read_precontext_hook_flags(o->hooks,&f)&&a&&marvel_native_attack_owner_published_live(a)&&
        a->source_generation==o->source_generation&&span(a->settings_source,o->pre_game)&&
        marvel_stage01_product_common_owns_globals(o,o->pre_engine,o->pre_game,o->source_generation);
}
static bool prepare_precontext(MarvelStage01ProductCommonOwner*o,MarvelCookedBytes engine,MarvelCookedBytes game,
    const MarvelProductCommonHooks*h,MarvelAttackFXRuntime*fx,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*anim,
    MarvelStage01CommonRuntimeActor*actors,size_t cap,uint64_t*serial,MarvelProductCommonLink*links,size_t link_cap,bool published)
{
 const MarvelNativeAttackOwner*a=published?marvel_attack_fx_runtime_published_attack_owner(fx):marvel_attack_fx_runtime_attack_owner(fx);MarvelProductEngineFlags flags;
 if(!o||o->prepared||!h||!h->owns_precontext_globals||
    (published&&(!h->read_precontext_engine_flags||!h->read_collision_invalidation||!h->set_collision_invalidation))||
    !marvel_stage01_product_common_read_precontext_hook_flags(h,&flags)||
    !a||!span(a->settings_source,game)||!engine.data||!engine.size||!links||!link_cap)return false;
 *o=(MarvelStage01ProductCommonOwner){.hooks=h,.links=links,.link_capacity=link_cap,.source_generation=a->source_generation,
    .pre_context=true,.pre_engine=engine,.pre_game=game};
 o->common_ops=(MarvelCommonRuntimeOps){.ctx=o,.owns_global_source=marvel_stage01_product_common_owns_globals,
   .read_context=marvel_stage01_product_common_read_context,.link_original_message=link,.clear_original_link=clear_link,
   .source_message_can=msg_can,.source_message_deliver=msg_deliver,.source_sound_qualify=sound_qualify,.source_animation_finished=anim_finished,.fault=fault,
   .owns_published_attack_precontext=published?owns_published_precontext:NULL};
 bool ok=published?marvel_stage01_common_runtime_prepare_published(&o->common,&o->common_ops,fx,p,anim,engine,o->source_generation,actors,cap,serial):
   marvel_stage01_common_runtime_prepare(&o->common,&o->common_ops,fx,p,anim,engine,o->source_generation,actors,cap,serial);
 if(!ok)return fail(o,NULL,"actual pre-context common globals");
 o->prepared=true;return true;
}
bool marvel_stage01_product_common_prepare_precontext(MarvelStage01ProductCommonOwner*o,MarvelCookedBytes engine,MarvelCookedBytes game,
    const MarvelProductCommonHooks*h,MarvelAttackFXRuntime*fx,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*anim,
    MarvelStage01CommonRuntimeActor*actors,size_t cap,uint64_t*serial,MarvelProductCommonLink*links,size_t link_cap)
{return prepare_precontext(o,engine,game,h,fx,p,anim,actors,cap,serial,links,link_cap,false);}
bool marvel_stage01_product_common_prepare_precontext_published(MarvelStage01ProductCommonOwner*o,MarvelCookedBytes engine,MarvelCookedBytes game,
    const MarvelProductCommonHooks*h,MarvelAttackFXRuntime*fx,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*anim,
    MarvelStage01CommonRuntimeActor*actors,size_t cap,uint64_t*serial,MarvelProductCommonLink*links,size_t link_cap)
{return prepare_precontext(o,engine,game,h,fx,p,anim,actors,cap,serial,links,link_cap,true);}
bool marvel_stage01_product_common_enter_context_owner(MarvelStage01ProductCommonOwner*o,const MarvelStageDataCatalogOwner*c,const MarvelNYNativeContextOwner*n)
{
 bool invalid;
 if(!o||!o->prepared||o->failed||!o->pre_context||o->class_only||o->active||o->room||o->contexts||o->catalog||
    !marvel_stage01_product_common_read_disable_invalidation(o,&invalid)||invalid||!marvel_attack_fx_runtime_attack_owner(o->common.fx)||!c||!c->live||!c->story||!n||!n->live||n->failed||n->story!=c->story||
    !span(o->pre_engine,c->story->globals.engine_source)||!span(o->pre_game,c->story->globals.game_source)||
    !marvel_stage01_product_common_owns_globals(o,o->pre_engine,o->pre_game,o->source_generation))return false;
 o->catalog=c;o->catalog_generation=c->generation;o->contexts=n;o->pre_context=false;o->common.published_attack_precontext=false;
 MarvelCommonContext cx;if(!marvel_stage01_product_common_read_context(o,&cx)||cx.active_scene)return fail(o,NULL,"actual first native product context");
 return true;
}
bool marvel_stage01_product_common_class_only_live(const MarvelStage01ProductCommonOwner*o)
{
    return o&&o->prepared&&o->class_only&&!o->class_local_scene&&!o->room&&!o->active&&!o->catalog&&!o->contexts&&!o->cinematics&&
        marvel_stage01_product_common_owns_globals((void*)o,o->class_engine,o->class_game,o->source_generation);
}
bool marvel_stage01_product_common_class_scene_live(const MarvelStage01ProductCommonOwner*o)
{
    const MarvelStage01RoomOwner*r=o?o->room:NULL;
    return o&&o->prepared&&o->class_only&&o->class_local_scene&&!o->failed&&!o->catalog&&!o->contexts&&!o->cinematics&&
        r&&r->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&!r->failed&&!r->scene_id&&r->scene&&
        r->room_generation&&r->scene->nativeMembership==&r->membership&&!r->membership.fault&&!r->scene->started&&
        r->plan&&r->plan->original&&r->plan->catalog&&r->prepared.native_scene==r->scene&&
        span(r->plan->catalog->accepted_scene,r->plan->original->scene_bytes)&&
        (!o->active||o->active==r->scene)&&o->class_scene_token&&o->class_scene_scope&&o->owns_class_scene&&
        o->owns_class_scene(o->class_scene_scope,r,o->class_scene_token,false)&&
        marvel_stage01_product_common_owns_globals((void*)o,o->class_engine,o->class_game,o->source_generation);
}
bool marvel_stage01_product_common_bind_class_scene(MarvelStage01ProductCommonOwner*o,MarvelStage01RoomOwner*r,
    uint64_t token,const void*scope,bool(*owns)(const void*,const MarvelStage01RoomOwner*,uint64_t,bool))
{
    if(!marvel_stage01_product_common_class_only_live(o)||!r||r->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF||
       !token||!scope||!owns||!owns(scope,r,token,false)||r->scene_id)return false;
    o->room=r;o->class_local_scene=true;o->class_scene_token=token;o->class_scene_scope=scope;o->owns_class_scene=owns;
    if(!marvel_stage01_product_common_class_scene_live(o)||!marvel_stage01_common_runtime_attach_room(&o->common,r))
        return fail(o,NULL,"actual local class diagnostic room");
    return true;
}
bool marvel_stage01_product_common_class_scene_active(MarvelStage01ProductCommonOwner*o,bool reset)
{
    if(!marvel_stage01_product_common_class_scene_live(o)||!o->owns_class_scene(o->class_scene_scope,o->room,o->class_scene_token,true))return false;
    if(!reset){
        if(o->active||o->active_scene_stores)return false;
        o->active=o->room->scene;o->active_scene_stores=1;
    }else{
        if(o->active!=o->room->scene||o->active_scene_stores!=1)return false;
        o->messages_disabled=false;o->active=o->room->scene;o->active_scene_stores=2;
    }
    return true;
}
bool marvel_stage01_product_common_class_scene_loading(MarvelStage01ProductCommonOwner*o,bool loading)
{
    if(!marvel_stage01_product_common_class_scene_live(o)||gContextLoading!=loading)return false;
    o->class_loading=loading;return true;
}
bool marvel_stage01_product_common_prepare_class_only(MarvelStage01ProductCommonOwner*o,MarvelCookedBytes engine,
    MarvelCookedBytes game,const void*scope,bool(*owns)(const void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),
    const MarvelProductCommonHooks*h,MarvelAttackFXRuntime*fx,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*anim,
    MarvelStage01CommonRuntimeActor*actors,size_t capacity,uint64_t*serial,MarvelProductCommonLink*links,size_t link_cap)
{
    const MarvelNativeAttackOwner*attack=marvel_attack_fx_runtime_attack_owner(fx);
    if(!o||o->prepared||!scope||!owns||!h||!attack||!span(game,attack->settings_source)||!links||!link_cap||
       !owns(scope,engine,game,attack->source_generation)||gContextLoading)return false;
    *o=(MarvelStage01ProductCommonOwner){.hooks=h,.links=links,.link_capacity=link_cap,.source_generation=attack->source_generation,
        .class_only=true,.class_engine=engine,.class_game=game,.class_scope=scope,.owns_class_scope=owns};
    o->common_ops=(MarvelCommonRuntimeOps){.ctx=o,.owns_global_source=marvel_stage01_product_common_owns_globals,
        .read_context=marvel_stage01_product_common_read_context,.link_original_message=link,.clear_original_link=clear_link,
        .source_message_can=msg_can,.source_message_deliver=msg_deliver,.source_sound_qualify=sound_qualify,.source_animation_finished=anim_finished,.fault=fault};
    if(!marvel_stage01_common_runtime_prepare(&o->common,&o->common_ops,fx,p,anim,engine,o->source_generation,actors,capacity,serial))
        return fail(o,NULL,"actual detached class source globals");
    o->prepared=true;return marvel_stage01_product_common_class_only_live(o);
}
bool marvel_stage01_product_common_attach_room(MarvelStage01ProductCommonOwner*o,MarvelStage01RoomOwner*r,MarvelStage01CinematicBus*b)
{
    if(!o||!o->prepared||o->class_only||o->failed||o->room||!r||!b||b->room!=r)return false;
    o->room=r;o->cinematics=b;MarvelNYNativeCurrentContext c;
    if(!room_live(o,&c)||!marvel_stage01_common_runtime_attach_room(&o->common,r))return fail(o,NULL,"original room/common context");
    return true;
}
bool marvel_stage01_product_common_constructor_active_owns(const MarvelStage01ProductCommonOwner*o,const MarvelStage01RoomOwner*r)
{
    return o&&r&&o->prepared&&!o->failed&&!o->pre_context&&!o->class_only&&!o->class_local_scene&&
       o->room==r&&o->common.room==r&&!r->failed&&
       marvel_scene_constructor_active_receipt(o->constructor_active_stores,o->constructor_active_room_generation,
           o->active,r->scene,r->room_generation);
}
bool marvel_stage01_product_common_constructor_active(MarvelStage01ProductCommonOwner*o,MarvelStage01RoomOwner*r,void*ctx,
    bool(*owns_actual_constructor_store)(void*,const MarvelStage01RoomOwner*))
{
    MarvelNYNativeCurrentContext c;
    if(!o||!r||!ctx||!owns_actual_constructor_store||!o->prepared||o->failed||o->pre_context||o->class_only||o->class_local_scene||
       o->room!=r||o->common.room!=r||r->phase!=MARVEL_STAGE01_ROOM_STAGED||r->failed||
       !r->scene||r->scene->objectCount||o->active||o->active_scene_stores||o->constructor_active_stores||
       o->constructor_active_room_generation||!room_live(o,&c)||!owns_actual_constructor_store(ctx,r))return false;
    /* #13022 018d same real process Active backing, independent from
       subsequent #13169 Init and both Reset and Stage switch stores. */
    o->active=r->scene;o->constructor_active_room_generation=r->room_generation;o->constructor_active_stores=1;
    return marvel_stage01_product_common_constructor_active_owns(o,r);
}
bool marvel_stage01_product_common_phase(MarvelStage01ProductCommonOwner*o,MarvelStage01RoomOwner*r,MarvelStage01RoomSourcePhase p)
{
    MarvelNYNativeCurrentContext c;
    if(!o||o->room!=r||!room_live(o,&c)||r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED)return false;
    switch(p){
    case MARVEL_ROOM_INIT_OPEN_ACTIVE_CONTEXT: /* Scene2d.Init #static active store */
        if(o->active_scene_stores||
           (o->constructor_active_stores?!marvel_stage01_product_common_constructor_active_owns(o,r):
              (o->active||o->constructor_active_room_generation)))return false;
        o->active=r->scene;o->active_scene_stores=1;return true;
    case MARVEL_ROOM_RESET_SCENE_FLAGS_AND_CACHE:
        if(o->active!=r->scene||o->active_scene_stores!=1)return false;
        o->messages_disabled=false;return true; /* actual original setter */
    case MARVEL_ROOM_RESET_ACTIVE_SCENE_AND_REGISTRY:
        if(o->active!=r->scene||o->active_scene_stores!=1)return false;
        o->active=r->scene;o->active_scene_stores=2;return true;
    default:return false; /* only reached source operations owned here, no fake other phase */
    }
}
bool marvel_stage01_product_common_pool_begin(MarvelStage01ProductCommonOwner*o,bool global,MarvelProductPoolScope*s)
{
    MarvelNYNativeCurrentContext c;MarvelProductEngineFlags f;bool invalid;
    if(o&&o->pre_context){
        MarvelCommonContext cx;if(!s||s->entered||!marvel_stage01_product_common_read_context(o,&cx)||cx.active_scene||
           !o->hooks->set_use_global_content||!marvel_stage01_product_common_precontext_engine_flags(o,&f))return false;
        if(!marvel_stage01_product_common_read_disable_invalidation(o,&invalid)||!set_disable(o,true))return false;
        if(!o->hooks->set_use_global_content(o->hooks->ctx,global)){(void)set_disable(o,invalid);return false;}
        *s=(MarvelProductPoolScope){invalid,f.use_global_content,true};return true;
    }
    if(o&&o->class_only){
        if(!s||s->entered||!(o->class_local_scene?marvel_stage01_product_common_class_scene_live(o):marvel_stage01_product_common_class_only_live(o)))return false;
        *s=(MarvelProductPoolScope){o->collision_invalidation_disabled,o->class_global_content,true};
        o->collision_invalidation_disabled=true;o->class_global_content=global;return true;
    }
    if(!o||!s||s->entered||!o->hooks->set_use_global_content||!current(o,&c)||
       !o->hooks->read_engine_flags(o->hooks->ctx,&f)||f.context!=c.actual_context)return false;
    if(!marvel_stage01_product_common_read_disable_invalidation(o,&invalid)||!set_disable(o,true))return false;
    if(!o->hooks->set_use_global_content(o->hooks->ctx,global)){(void)set_disable(o,invalid);return false;}
    *s=(MarvelProductPoolScope){invalid,f.use_global_content,true};return true;
}
bool marvel_stage01_product_common_pool_restore_global(MarvelStage01ProductCommonOwner*o,MarvelProductPoolScope*s)
{
    if(!o||!s||!s->entered||s->global_restored)return false;
    if(o->class_only)o->class_global_content=s->old_global;
    else if(!o->hooks||!o->hooks->set_use_global_content||!o->hooks->set_use_global_content(o->hooks->ctx,s->old_global))return false;
    s->global_restored=true;return true;
}
bool marvel_stage01_product_common_pool_end(MarvelStage01ProductCommonOwner*o,MarvelProductPoolScope*s)
{
    if(o&&o->class_only){
        if(!s||!s->entered||!(o->class_local_scene?marvel_stage01_product_common_class_scene_live(o):marvel_stage01_product_common_class_only_live(o)))return false;
        if(!s->global_restored&&!marvel_stage01_product_common_pool_restore_global(o,s))return false;
        o->collision_invalidation_disabled=s->old_invalid;s->entered=false;return true;
    }
    if(!o||!s||!s->entered||!o->hooks||!o->hooks->set_use_global_content)return false;
    bool global=s->global_restored||marvel_stage01_product_common_pool_restore_global(o,s);
    bool invalid=set_disable(o,s->old_invalid);
    if(!global||!invalid)return false;s->entered=false;return true;
}
bool marvel_stage01_product_common_disable_anim_messages(MarvelStage01ProductCommonOwner*o,Scene*s,bool value)
{
    MarvelCommonContext c;if(!marvel_stage01_product_common_read_context(o,&c)||!s||s!=c.active_scene)return false;
    o->messages_disabled=value;return true;
}
bool marvel_stage01_product_common_send(MarvelStage01ProductCommonOwner*o,SceneObject*sender,int32_t id,const void*p)
{
    MarvelCommonContext c;if(!marvel_stage01_product_common_read_context(o,&c)||id<0||
       ((id==15||id==16||id==30)&&!marvel_stage01_product_common_class_scene_live(o))||
       !o->hooks->class_message||!o->hooks->message_context||!o->hooks->message_game_info||!o->hooks->message_achievement)return false;
    if(!o->hooks->owns_complete_common_channel||!o->hooks->owns_complete_common_channel(o->hooks->ctx,id))return false;
    size_t count=0;
    for(size_t i=0;i<o->link_count;i++)if(o->links[i].message==id)++count;
    /* Original #13792 takes initial per-channel Count-1 then indexes
     * the current mutable list at each reached index in reverse order.
     * If a callback removes too many earlier entries source would throw;
     * fail closed rather than change ordering or pretend completion. */
    for(size_t idx=count;idx-->0;){
        const MarvelProductCommonLink*entry=NULL;size_t at=0;
        for(size_t i=0;i<o->link_count;i++)if(o->links[i].message==id&&at++==idx){entry=o->links+i;break;}
        if(!entry)return fail(o,sender,"original MessageSystem index invalidated");
        const MarvelProductCommonLink l=*entry;
        if(!l.actor){
            const MarvelProductExternalReceiver*r=&l.external;bool focus;
            if(l.source_generation!=o->source_generation||l.allocation!=r->allocation||!external_live(o,r)||
               !r->has_focus(r->ctx,r->body,&focus))return fail(o,sender,"stale external source message receiver");
            if(!focus||r->body->disposed)continue;
            const Scene*sender_scene=NULL;
            if(sender&&(!o->hooks->sender_scene||!o->hooks->sender_scene(o->hooks->ctx,sender,&sender_scene)))return false;
            if(sender&&sender_scene!=c.active_scene)continue;
            if(!r->process(r->ctx,r->body,sender,id,p))return fail(o,r->body,"original external typed source class message receiver");
            continue;
        }
        if(!actor(o,l.actor)||l.actor->allocation_generation!=l.allocation||l.actor->source_generation!=l.source_generation)return fail(o,sender,"stale source message receiver");
        Character*a=l.actor->character;
        if(!l.actor->common->animated.has_focus||a->obj.disposed)continue;
        const Scene*sender_scene=NULL;
        if(sender&&(!o->hooks->sender_scene||!o->hooks->sender_scene(o->hooks->ctx,sender,&sender_scene)))return false;
        if(sender&&sender_scene!=a->scene)continue; /* source GameObject2d.ShouldProcessMessage */
        if(!o->hooks->class_message(o->hooks->ctx,l.actor,sender,id,p))return fail(o,&a->obj,"original source class message receiver");
    }
    return o->hooks->message_context(o->hooks->ctx,sender,id,p)&&
        o->hooks->message_game_info(o->hooks->ctx,sender,id,p)&&o->hooks->message_achievement(o->hooks->ctx,sender,id,p);
}

