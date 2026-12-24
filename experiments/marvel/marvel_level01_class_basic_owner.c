#include "marvel_level01_class_basic_owner.h"
#include "marvel_level01_original_basic_shadow_floor.h"
#include "marvel_stage01_class_local_scope.h"
#include <string.h>
static bool fail(MarvelLevel01ClassBasicOwner*o){if(o)o->failed=true;return false;}
static bool scope(const MarvelLevel01ClassBasicOwner*o,const MarvelStage01ClassAdmissionProof*p)
{return o&&o->prepared&&!o->failed&&p&&p==o->proof&&p->prepared&&!p->failed&&!p->room.failed&&p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
    !p->room.scene_id&&o->common&&o->common->class_local_scene&&o->common->room==&p->room&&marvel_stage01_product_common_class_scene_live(o->common)&&
    o->draw&&o->draw->room==p->room.scene&&o->draw->stage==p->stage&&!o->draw->room->marvelOriginalSourceCount&&!o->draw->stage->marvelOriginalSourceCount;}
static MarvelLevel01ClassBasicEntry*entry(MarvelLevel01ClassBasicOwner*o,const SceneObject*b)
{if(!o||!b)return NULL;for(size_t i=0;i<60;i++)if(o->entries[i].constructed&&b==&o->entries[i].body.obj)return o->entries+i;return NULL;}
static bool current(MarvelLevel01ClassBasicOwner*o,MarvelLevel01ClassBasicEntry*e)
{
    const MarvelStage01SourceRegistryRow*r=NULL;
    return e&&scope(o,o->proof)&&e->receipt&&e->row&&o->registry&&o->registry->prepared&&!o->registry->failed&&o->registry->room==&o->proof->room&&
       o->common->active==e->body.scene&&marvel_stage01_source_registry_find_body(o->registry,&e->body.obj,&r)&&r&&!r->pooled&&!r->external&&!r->pending&&
       r->native_row==e->row&&r->source==o->package->catalog->objects+e->receipt->source_ordinal&&
       !memcmp(r->id.identity,e->receipt->guid.identity,16)&&marvel_draw_same_actual_actor(o->draw,e->receipt->emitted_index,e->row,&e->body.obj)&&
       o->ops->owns_actual_views(o->ops->ctx,o->package,e->receipt,e->native_set,e->body_view,e->blob_view);
}
static bool msg_actor(void*u,const Scene*s,const BasicAnim*b,const Animator*a)
{MarvelLevel01ClassBasicEntry*e=u;if(!e)return false;e->event_stage=1;bool ok=b==&e->body&&s==b->scene&&a==&b->anim&&current(e->owner,e);if(ok)e->event_stage=2;return ok;}
static bool msg_origin(void*u,const BasicAnim*b,const AnimSet*set)
{MarvelLevel01ClassBasicEntry*e=u;if(!e)return false;e->event_stage=10;bool ok=b==&e->body&&set==e->native_set&&set==b->anim.set&&current(e->owner,e);if(ok)e->event_stage=11;return ok;}
static bool msg_gate(void*u,const Scene*s,const BasicAnim*b,bool*out)
{
    MarvelLevel01ClassBasicEntry*e=u;MarvelCommonContext ctx;
    if(!out||!b||!msg_actor(u,s,b,&b->anim)||!marvel_stage01_product_common_read_context(e->owner->common,&ctx)||ctx.active_scene!=s)return false;
    *out=!ctx.scene_messages_disabled;e->event_stage=*out?4:5;return true;
}
static bool msg_sound(void*u,const BasicAnim*b,const AnimSet*set,const char*key)
{MarvelLevel01ClassBasicEntry*e=u;return msg_origin(u,b,set)&&e->owner->ops->qualify_actual_sound&&e->owner->ops->qualify_actual_sound(e->owner->ops->ctx,b,set,key);}
static bool msg_custom(void*u,const BasicAnim*b,const AnimSet*set,const MarvelTypedAnimationValue*v)
{
    MarvelLevel01ClassBasicEntry*e=u;if(!v||!msg_origin(u,b,set))return false;MarvelLevel01ClassBasicOwner*o=e->owner;
    if(v->type==MARVEL_CUSTOM_SPAWN){e->event_stage=20;bool ok=o->spawn&&marvel_level01_basic_spawn_qualify(o->spawn,b->scene,b,set,v);if(ok)e->event_stage=21;return ok;}
    return o->ops->qualify_other_custom&&o->ops->qualify_other_custom(o->ops->ctx,b,set,v);
}
static bool msg_deliver(void*u,BasicAnim*b,const AnimSet*set,const MarvelTypedAnimationValue*v)
{
    MarvelLevel01ClassBasicEntry*e=u;if(!msg_custom(u,b,set,v))return false;MarvelLevel01ClassBasicOwner*o=e->owner;
    if(v->type==MARVEL_CUSTOM_SPAWN){e->event_stage=30;SceneObject*result=NULL;bool ok=marvel_level01_basic_spawn_deliver(o->spawn,b->scene,b,set,v,&result)&&result!=NULL;if(ok)e->event_stage=31;return ok;}
    return o->ops->deliver_other_custom&&o->ops->deliver_other_custom(o->ops->ctx,b,set,v);
}
static bool class_scope(void*u,const Scene*s,const BasicAnim*b)
{MarvelLevel01ClassBasicOwner*o=u;MarvelLevel01ClassBasicEntry*e=b?entry(o,&b->obj):NULL;return current(o,e)&&s==b->scene&&o->common->class_loading&&gContextLoading&&o->common->active_scene_stores==1;}
bool marvel_level01_class_basic_prepare(MarvelLevel01ClassBasicOwner*o,MarvelStage01ClassAdmissionProof*p,const MarvelLevel01VisualPackage*k,
    MarvelStage01SourceRegistry*r,MarvelStage01ProductCommonOwner*c,MarvelLevel01OriginalDrawOwner*d,const MarvelLevel01ClassBasicOps*ops)
{
    if(!o||o->prepared||!p||!k||!k->accepted||k->receipts.basics.count!=60||k->receipts.placed.count!=412||!r||!c||!d||
       !ops||!ops->actual_views||!ops->owns_actual_views||!ops->owns_actual_source_rng||!ops->owns_source_shadow_posttick||!p->room.plan||
       d->basics!=&k->receipts.basics||d->placed!=&k->receipts.placed||p->room.plan->catalog!=k->catalog)return false;
    memset(o,0,sizeof *o);o->proof=p;o->package=k;o->registry=r;o->common=c;o->draw=d;o->ops=ops;o->prepared=true;
    return scope(o,p)||fail(o);
}
bool marvel_level01_class_basic_bind_spawn(MarvelLevel01ClassBasicOwner*o,const MarvelLevel01BasicSpawnOps*s)
{if(!o||!scope(o,o->proof)||o->spawn||!s||!s->current_source_actor||!s->spawn_actual)return false;o->spawn=s;return true;}
bool marvel_level01_class_basic_construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t emitted,const LvlObject*row,SceneObject**out)
{
    MarvelLevel01ClassBasicOwner*o=u;if(!scope(o,p)||!row||!out||row->kind!=LVL_OBJ_BASICANIM||row->data<0||row->data>=60||emitted>=412||o->common->active)return fail(o);
    const MarvelStage01BasicReceipt*r=o->package->receipts.basics.receipts+row->data;MarvelLevel01ClassBasicEntry*e=o->entries+row->data;
    const LvlHeader*h=o->package->receipts.profile.header;const LvlBasicAnim*record=(const LvlBasicAnim*)((const uint8_t*)h+h->basicAnimsOffset)+row->data;
    if(e->constructed||r->native_index!=(size_t)row->data||r->emitted_index!=emitted||memcmp(record,o->package->receipts.basics.records+row->data,sizeof *record)||
       !o->ops->actual_views(o->ops->ctx,o->package,r,&e->native_set,&e->body_view,&e->blob_view)||!e->native_set||!e->body_view||
       !o->ops->owns_actual_views(o->ops->ctx,o->package,r,e->native_set,e->body_view,e->blob_view)||
       !basicAnimPrepareOriginalShell(&e->body,record,row,e->native_set,p->room.scene))return fail(o);
    e->owner=o;e->receipt=r;e->row=row;e->constructed=true;o->constructed++;*out=&e->body.obj;return true;
}
bool marvel_level01_class_basic_owns_shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*t,const LvlObject*row,const SceneObject*b)
{
    MarvelLevel01ClassBasicOwner*o=u;MarvelLevel01ClassBasicEntry*e=entry(o,b);
    return scope(o,p)&&e&&row==e->row&&j&&j->emitted_index==e->receipt->emitted_index&&j->source_ordinal==e->receipt->source_ordinal&&
       t==o->package->catalog->objects+j->source_ordinal&&!memcmp(t->common.id.identity,e->receipt->guid.identity,16)&&
       b->kind==OBJ_BASICANIM&&!b->initialized&&e->body.marvelOriginalShell&&!e->body.marvelVisualBound;
}
bool marvel_level01_class_basic_owns_init_context(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{MarvelLevel01ClassBasicOwner*o=u;MarvelLevel01ClassBasicEntry*e=entry(o,b);return scope(o,p)&&e&&class_scope(o,e->body.scene,&e->body);}
static bool init_links(void*u,BasicAnim*b,Scene*s,bool changed)
{
    MarvelLevel01ClassBasicOwner*o=u;MarvelLevel01ClassBasicEntry*e=entry(o,&b->obj);
    /* Exact 60 source Basic rows: no pool, full own+triggered RGBA equal.
     * Original AddMessageLinks therefore adds neither message21 nor22. */
    return current(o,e)&&s==b->scene&&!b->obj.pooled&&!changed&&!memcmp(b->data->animationColor,b->data->triggeredColor,4);
}
#ifdef TMNX_MARVEL_ORIGINAL_BASIC_SHADOW_FLOOR
static bool actual_shadow_floor(void*u,const Scene*s,const BasicAnim*b,float*out)
{
    MarvelLevel01ClassBasicEntry*e=u;return e&&b==&e->body&&e->init&&e->reset&&current(e->owner,e)&&
        marvel_level01_original_basic_shadow_floor(&e->owner->proof->room,s,b,out);
}
#endif
#ifdef TMNX_MARVEL_BASIC_SOURCE_INVALIDATION
static bool actual_source_invalidation(void*u,Scene*s,BasicAnim*b)
{
    MarvelLevel01ClassBasicEntry*e=u;
    return e&&b==&e->body&&e->init&&e->reset_inflight&&current(e->owner,e)&&
       s==b->scene&&e->owner->common->class_loading&&gContextLoading&&
       b->obj.pos.x==b->obj.initialPos.x&&b->obj.pos.y==b->obj.initialPos.y&&b->obj.pos.z==b->obj.initialPos.z&&
       marvel_stage01_common_runtime_invalidate_game_object(&e->owner->common->common,&b->obj);
}
#endif
bool marvel_level01_class_basic_init(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    MarvelLevel01ClassBasicOwner*o=u;MarvelLevel01ClassBasicEntry*e=entry(o,b);
    if(!marvel_level01_class_basic_owns_init_context(u,p,b)||!e||e->init)return fail(o);
    MarvelLevel01BasicMessageOwner*msg=NULL;const MarvelStage01TypedActor*t=o->package->catalog->objects+e->receipt->source_ordinal;
    if(e->native_set->marvelClipMeta){e->messages=(MarvelLevel01BasicMessageOwner){.ctx=e,.room=e->body.scene,.body=&e->body,
       .original_concrete_basic_type=t->type==MARVEL_COOKED_STAGE_BASIC_SHADOW?2u:1u,.current_original_owner=msg_actor,.owns_original_origin=msg_origin,
       .original_message_gate=msg_gate,.qualify_exact_sound=msg_sound,.qualify_custom=msg_custom,.deliver_custom=msg_deliver};msg=&e->messages;}
    if(!marvel_level01_bind_original_basic_class_draw(o->draw,e->receipt->emitted_index,e->row,&e->body,e->body_view,e->blob_view,msg,o,class_scope)||
       !basicAnimCompleteOriginalInit(&e->body,e->body.scene,init_links,o))return fail(o);
#ifdef TMNX_MARVEL_ORIGINAL_BASIC_SHADOW_FLOOR
    if(e->body.data->hasShadow){e->body.marvelShadowFloorOwner=e;e->body.marvelReadOriginalShadowFloor=actual_shadow_floor;}
#endif
#ifdef TMNX_MARVEL_BASIC_SOURCE_INVALIDATION
    e->body.marvelSourceInvalidationOwner=e;
    e->body.marvelInvalidateOriginalGameObject=actual_source_invalidation;
#endif
    e->init=true;o->inits++;return true;
}
bool marvel_level01_class_basic_verify_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{MarvelLevel01ClassBasicOwner*o=u;MarvelLevel01ClassBasicEntry*e=entry(o,b);return scope(o,p)&&current(o,e)&&e->init&&b->initialized&&e->body.marvelVisualBound&&!animatorMarvelMessageFault(&e->body.anim);}
bool marvel_level01_class_basic_begin_repeat(MarvelLevel01ClassBasicOwner*o,const MarvelStage01ClassLocalScope*s,void*ctx,
    bool(*owns)(void*,const MarvelStage01ClassLocalScope*,uint64_t))
{
    if(!o||!s||!scope(o,o->proof)||s->proof!=o->proof||&s->registry!=o->registry||s->common!=o->common||
       !ctx||!owns||o->repeat_scope||o->resets!=60||o->inits!=60||o->constructed!=60||
       o->common->active_scene_stores!=3||!o->common->class_loading||!gContextLoading||!owns(ctx,s,2))return false;
    for(size_t i=0;i<60;i++){
        MarvelLevel01ClassBasicEntry*e=o->entries+i;
        if(!current(o,e)||!e->reset||e->reset_inflight||e->reset_visits!=1||!e->reset_registry_generation||
           e->reset_registry_generation>=s->registry.generation||e->post_tick)return false;
    }
    o->repeat_scope=s;o->repeat_ctx=ctx;o->owns_actual_repeat=owns;o->repeat_registry_generation=s->registry.generation;
    return true;
}
bool marvel_level01_class_basic_finish_repeat(MarvelLevel01ClassBasicOwner*o)
{
    if(!o||!scope(o,o->proof)||!o->repeat_scope||!o->owns_actual_repeat(o->repeat_ctx,o->repeat_scope,2)||
       o->repeat_registry_generation!=o->registry->generation||o->repeat_resets!=60||o->resets!=60||o->inits!=60)return false;
    for(size_t i=0;i<60;i++){
        MarvelLevel01ClassBasicEntry*e=o->entries+i;
        if(!current(o,e)||!e->reset||e->reset_visits!=2||e->reset_registry_generation!=o->repeat_registry_generation)return false;
    }
    return true;
}
bool marvel_level01_class_basic_reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    MarvelLevel01ClassBasicOwner*o=u;MarvelLevel01ClassBasicEntry*e=entry(o,b);
    if(e)e->reset_stage=1;
    bool repeating=o&&o->repeat_scope&&o->repeat_registry_generation==o->registry->generation&&o->common->active_scene_stores==3&&
       o->owns_actual_repeat&&o->owns_actual_repeat(o->repeat_ctx,o->repeat_scope,2);
    if(!marvel_level01_class_basic_verify_init(u,p,b)||e->reset_inflight||
       (repeating?(!e->reset||e->reset_visits!=1||e->reset_registry_generation>=o->registry->generation):(e->reset||e->reset_visits||o->common->active_scene_stores!=2))||
       !o->spawn||!o->common->class_loading||!gContextLoading||
       !o->ops->owns_actual_source_rng(o->ops->ctx,e->body.scene)||!b->vt||!b->vt->reset)return fail(o);
    e->reset_stage=2;e->event_stage=0;e->reset_inflight=true;b->vt->reset(b,e->body.scene);e->reset_inflight=false;e->reset_stage=3;
    if(!current(o,e)||!o->ops->owns_actual_source_rng(o->ops->ctx,e->body.scene)||animatorMarvelMessageFault(&e->body.anim)||e->body.marvelVisualFault||e->body.anim.anim!=e->receipt->clip||
       (b->active!=b->startActive)||e->body.anim.visible!=(b->startActive&&e->body.data->startVisible)||
       e->body.obj.pos.x!=e->body.obj.initialPos.x||e->body.obj.pos.y!=e->body.obj.initialPos.y||e->body.obj.pos.z!=e->body.obj.initialPos.z)return fail(o);
    e->reset_stage=4;e->reset=true;e->reset_registry_generation=o->registry->generation;e->reset_visits++;if(repeating)o->repeat_resets++;else o->resets++;return true;
}
bool marvel_level01_class_basic_verify_reset(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{MarvelLevel01ClassBasicOwner*o=u;MarvelLevel01ClassBasicEntry*e=entry(o,b);return marvel_level01_class_basic_verify_init(u,p,b)&&e->reset&&e->reset_registry_generation==o->registry->generation&&!e->body.marvelVisualFault&&!animatorMarvelMessageFault(&e->body.anim);}
bool marvel_level01_class_basic_owns_visibility(MarvelLevel01ClassBasicOwner*o,const BasicAnim*b)
{
    MarvelLevel01ClassBasicEntry*e=b?entry(o,&b->obj):NULL;return e&&current(o,e)&&e->init&&e->reset&&e->reset_registry_generation==o->registry->generation&&b->obj.initialized&&
      !b->obj.disposed&&b->anim.set==e->native_set&&b->anim.audible==&b->obj.animAudible&&!b->marvelVisualFault;
}
bool marvel_level01_class_basic_shadow_posttick(MarvelLevel01ClassBasicOwner*o,const BasicAnim*b)
{
    MarvelLevel01ClassBasicEntry*e=b?entry(o,&b->obj):NULL;if(!current(o,e)||!e->reset||e->post_tick||!b->data->hasShadow||!b->obj.active||!b->obj.vt->postTick||
       !o->ops->owns_source_shadow_posttick(o->ops->ctx,b->scene,b))return fail(o);
    e->body.obj.vt->postTick(&e->body.obj,b->scene,0);if(!e->body.marvelShadowCurrent)return fail(o);e->post_tick=true;return true;
}
bool marvel_level01_class_basic_owns_draw(void*u,const Scene*s,const BasicAnim*b,const MarvelStage01BasicReceipt*r)
{MarvelLevel01ClassBasicOwner*o=u;MarvelLevel01ClassBasicEntry*e=b?entry(o,&b->obj):NULL;return current(o,e)&&e->receipt==r&&e->body.scene==s&&e->init&&e->reset&&e->reset_registry_generation==o->registry->generation&&(!b->obj.active||!b->data->hasShadow||(e->post_tick&&b->marvelShadowCurrent));}
