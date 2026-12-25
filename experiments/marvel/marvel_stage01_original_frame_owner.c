#include "marvel_stage01_original_frame_owner.h"
#include <math.h>
static bool fail(MarvelStage01OriginalFrameOwner*o)
{ if(o){o->failed=true;if(o->source&&o->source->fault)o->source->fault(o->source->ctx);}return false; }
static bool live(const MarvelStage01OriginalFrameOwner*o,Scene*s)
{
    return o&&o->configured&&!o->failed&&o->room&&o->room->phase==MARVEL_STAGE01_ROOM_PUBLISHED&&
        o->room->scene==s&&s&&s->started&&s->nativeMembership==&o->room->membership&&!o->room->membership.fault&&
        o->room->membership.originalFrameOps==&o->native&&marvel_stage01_source_registry_ready(o->wave->registry);
}
static bool actual(MarvelStage01OriginalFrameOwner*o,Scene*s,SceneObject*m,uint64_t incarnation)
{
    uint64_t now=0;
    return live(o,s)&&m&&incarnation&&sceneNativeMembershipRead(&o->room->membership,s,m,&now)&&now==incarnation&&
        o->source->owns_member(o->source->ctx,s,m,incarnation);
}
static bool phase(MarvelStage01OriginalFrameOwner*o,Scene*s,MarvelStage01FrameVisit v,float dt)
{
    if(!live(o,s)||o->source_phase_in_progress||o->actor_visit_in_progress||o->logical_visit_in_progress)return fail(o);
    o->source_phase_in_progress=true;o->active_source_phase=v;o->active_source_delta=dt;
    bool ok=o->source->visit_source(o->source->ctx,s,v,dt)&&live(o,s);
    o->source_phase_in_progress=false;return ok||fail(o);
}
bool marvel_stage01_original_frame_phase_current(const MarvelStage01OriginalFrameOwner*o,const Scene*s,
    MarvelStage01FrameVisit v,float dt)
{return o&&live(o,(Scene*)s)&&s->nativeMembership->inOriginalFrame&&o->source_phase_in_progress&&
    !o->actor_visit_in_progress&&!o->logical_visit_in_progress&&o->active_source_phase==v&&o->active_source_delta==dt;}

static bool visit_actor(MarvelStage01OriginalFrameOwner*o,Scene*s,SceneObject*m,uint64_t incarnation,
    MarvelStage01ActorFrameVisit v,float dt)
{
    if(!actual(o,s,m,incarnation)||o->actor_visit_in_progress||o->logical_visit_in_progress)return fail(o);
    o->active_actor_visit=m;o->active_actor_incarnation=incarnation;o->active_actor_phase=v;o->actor_visit_in_progress=true;
    bool accepted=o->source->actor_visit(o->source->ctx,s,m,v,dt)&&o->source->actor_verify(o->source->ctx,s,m,v);
    o->actor_visit_in_progress=false;o->active_actor_visit=NULL;o->active_actor_incarnation=0;
    return accepted||fail(o);
}
bool marvel_stage01_original_frame_actor_current(const MarvelStage01OriginalFrameOwner*o,const Scene*s,
    const SceneObject*m,MarvelStage01ActorFrameVisit v)
{
    uint64_t current=0;
    /* sceneVisitOriginalFrameMembers is also used on original deferred
     * Playfield.PostTick pause recovery. The authoritative native frame
     * callback scope is active in both cases, no synthetic direct call. */
    return o&&o->configured&&!o->failed&&o->room&&o->room->phase==MARVEL_STAGE01_ROOM_PUBLISHED&&
       s&&s==o->room->scene&&s->started&&s->nativeMembership==&o->room->membership&&
       s->nativeMembership->inOriginalFrame&&!s->nativeMembership->fault&&
       s->nativeMembership->originalFrameOps==&o->native&&o->actor_visit_in_progress&&
       o->active_actor_visit==m&&m&&o->active_actor_phase==v&&o->active_actor_incarnation&&
       sceneNativeMembershipRead(s->nativeMembership,s,m,&current)&&current==o->active_actor_incarnation;
}
typedef struct Visit {MarvelStage01OriginalFrameOwner*owner;float dt;bool ready;} Visit;
static bool init_load(void*ctx,Scene*s,SceneObject*m,uint64_t incarnation)
{
    Visit*v=ctx;
    if(!actual(v->owner,s,m,incarnation))return fail(v->owner);
    return m->initialized||visit_actor(v->owner,s,m,incarnation,MARVEL_ACTOR_FRAME_INIT_LOAD,v->dt);
}
static bool build_tick(void*ctx,Scene*s,SceneObject*m,uint64_t incarnation)
{
    Visit*v=ctx;MarvelStage01OriginalFrameOwner*o=v->owner;
    MarvelStage01ActorFramePredicates p;
    if(!actual(o,s,m,incarnation)||!m->initialized||!o->source->predicates(o->source->ctx,s,m,&p))return fail(o);
    if(!m->active||(!v->ready&&!p.ticked_when_not_ready)||!p.should_tick||!p.should_process)return true;
    if(o->count>=o->capacity)return fail(o);
    o->tick_snapshot[o->count++]=(MarvelStage01FrameActorRef){.body=m,.incarnation=incarnation};return true;
}
static bool post_member(void*ctx,Scene*s,SceneObject*m,uint64_t incarnation)
{
    Visit*v=ctx;MarvelStage01OriginalFrameOwner*o=v->owner;MarvelStage01ActorFramePredicates p;
    if(!actual(o,s,m,incarnation)||!o->source->predicates(o->source->ctx,s,m,&p))return fail(o);
    if(!m->active||!m->initialized)return true;
    if(p.should_process)return visit_actor(o,s,m,incarnation,MARVEL_ACTOR_FRAME_POSTTICK,v->dt);
    /* Original GameObjectLayer.PostTick checks actual IObjectWithBodyComponent
     * before disabling body. Source class owner must attest genuine absence. */
    return visit_actor(o,s,m,incarnation,MARVEL_ACTOR_FRAME_BODY_DISABLE,v->dt);
}
static bool visible_member(void*ctx,Scene*s,SceneObject*m,uint64_t incarnation)
{
    Visit*v=ctx;MarvelStage01OriginalFrameOwner*o=v->owner;MarvelStage01ActorFramePredicates p;
    if(!actual(o,s,m,incarnation)||!o->source->predicates(o->source->ctx,s,m,&p))return fail(o);
    return !p.should_tick||!p.should_process||!p.needs_visibility||
           visit_actor(o,s,m,incarnation,MARVEL_ACTOR_FRAME_VISIBILITY,v->dt);
}
static bool same_ref(const MarvelStage01FrameActorRef*a,const MarvelStage01FrameActorRef*b)
{
    return a->body==b->body&&a->source==b->source&&a->member==b->member&&a->incarnation==b->incarnation&&
        a->room_generation==b->room_generation&&a->source_ordinal==b->source_ordinal&&a->native_overlay==b->native_overlay&&
        a->overlay_allocation==b->overlay_allocation&&a->texture==b->texture&&a->overlay==b->overlay&&a->dynamic==b->dynamic;
}
static bool logical_shape(const MarvelStage01OriginalFrameOwner*o,const MarvelStage01FrameActorRef*r)
{
    if(!r||r->room_generation!=o->room->room_generation||r->body||r->member||r->incarnation||r->dynamic||r->overlay==r->texture)return false;
    if(r->texture)return r->source&&r->source->is_texture&&r->source_ordinal<o->room->plan->catalog->object_count&&
        r->source==o->room->plan->catalog->objects+r->source_ordinal&&!r->native_overlay&&!r->overlay_allocation;
    return !r->source&&r->source_ordinal==SIZE_MAX&&r->native_overlay&&r->overlay_allocation&&
        (r->native_overlay==&o->room->scene->foregroundOverlay||r->native_overlay==&o->room->scene->backgroundOverlay);
}
bool marvel_stage01_original_frame_logical_current(const MarvelStage01OriginalFrameOwner*o,const Scene*s,
    const MarvelStage01FrameActorRef*r,MarvelStage01ActorFrameVisit v)
{
    return o&&live(o,(Scene*)s)&&s->nativeMembership->inOriginalFrame&&o->logical_visit_in_progress&&
        !o->actor_visit_in_progress&&o->active_actor_phase==v&&logical_shape(o,r)&&same_ref(r,&o->active_logical_visit);
}
static bool logical_visit(MarvelStage01OriginalFrameOwner*o,Scene*s,const MarvelStage01FrameActorRef*r,
    MarvelStage01ActorFrameVisit v,float dt)
{
    if(!live(o,s)||!logical_shape(o,r)||o->logical_visit_in_progress||o->actor_visit_in_progress)return fail(o);
    o->logical_visit_in_progress=true;o->active_logical_visit=*r;o->active_actor_phase=v;
    bool ok=o->source->logical_actor_visit(o->source->ctx,s,r,v,dt)&&
        o->source->logical_actor_verify(o->source->ctx,s,r,v)&&live(o,s);
    o->logical_visit_in_progress=false;o->active_logical_visit=(MarvelStage01FrameActorRef){0};
    return ok||fail(o);
}
typedef enum LayerPass {SOURCE_LAYER_INIT,SOURCE_LAYER_BUILD,SOURCE_LAYER_POST,SOURCE_LAYER_VISIBILITY} LayerPass;
static bool logical_pass(Visit*v,Scene*s,const MarvelStage01FrameActorRef*r,LayerPass pass)
{
    MarvelStage01OriginalFrameOwner*o=v->owner;bool initialized=false,active=false;
    MarvelStage01ActorFramePredicates p={0};
    if(!logical_shape(o,r)||!o->source->read_logical_member(o->source->ctx,s,r,&initialized,&active,&p))return fail(o);
    switch(pass){
    case SOURCE_LAYER_INIT:
        return initialized||logical_visit(o,s,r,MARVEL_ACTOR_FRAME_INIT_LOAD,v->dt);
    case SOURCE_LAYER_BUILD:
        if(!initialized)return fail(o);
        if(!active||(!v->ready&&!p.ticked_when_not_ready)||!p.should_tick||!p.should_process)return true;
        if(o->count>=o->capacity)return fail(o);
        o->tick_snapshot[o->count++]=*r;return true;
    case SOURCE_LAYER_POST:
        if(!active||!initialized)return true;
        return logical_visit(o,s,r,p.should_process?MARVEL_ACTOR_FRAME_POSTTICK:MARVEL_ACTOR_FRAME_BODY_DISABLE,v->dt);
    case SOURCE_LAYER_VISIBILITY:
        return !p.should_tick||!p.should_process||!p.needs_visibility||logical_visit(o,s,r,MARVEL_ACTOR_FRAME_VISIBILITY,v->dt);
    }
    return fail(o);
}
static bool layer_pass(Visit*v,Scene*s,LayerPass pass,SceneOriginalMemberVisit physical)
{
    MarvelStage01OriginalFrameOwner*o=v->owner;const MarvelStage01FrameActorRef*rows=NULL;size_t count=0;
    if(!live(o,s)||!physical||!o->source->read_original_layer(o->source->ctx,s,&rows,&count))return fail(o);
    bool ok=false;size_t physical_count=0,texture_count=0,overlay_count=0;
    if(!rows||count!=(size_t)s->objectCount+7||count>o->capacity||count<419)goto leave;
    /* Independent proof: exact source logical list order, not a synthetic
       extra body list. Physical subsequence is actual native list order.
       This first product room owner only admits the source 417-authored
       prefix; source-authorized removals need a later exact owner. */
    for(size_t i=0;i<count;++i){const MarvelStage01FrameActorRef*r=rows+i;
        if(i<2){const void*expected=i==0?(const void*)&s->foregroundOverlay:(const void*)&s->backgroundOverlay;
            if(!r->overlay||r->native_overlay!=expected)goto leave;
        }else if(i<419){
            if(r->overlay||r->dynamic||r->source_ordinal!=i-2||
               r->source!=o->room->plan->catalog->objects+i-2)goto leave;
        }else if(!r->dynamic||!r->body)goto leave;
        if(r->body){uint64_t life=0;if(r->texture||r->overlay||physical_count>=(size_t)s->objectCount||
            s->objects[physical_count++]!=r->body||!sceneNativeMembershipRead(s->nativeMembership,s,r->body,&life)||
            life!=r->incarnation)goto leave;}
        else{if(!logical_shape(o,r))goto leave;
            if(r->texture)++texture_count;else ++overlay_count;}
    }
    if(physical_count!=(size_t)s->objectCount||texture_count!=5||overlay_count!=2)goto leave;
    for(size_t i=0;i<count;++i){const MarvelStage01FrameActorRef*r=rows+i;
        if(!r->body){if(!logical_pass(v,s,r,pass))goto leave;continue;}
        uint64_t incarnation=0;
        /* Same actual native membership rule as sceneVisitOriginalFrameMembers:
           source callback can remove/reuse a later current native actor. */
        if(!sceneNativeMembershipRead(s->nativeMembership,s,r->body,&incarnation)){
            if(s->nativeMembership->fault)goto leave;continue;}
        if(incarnation!=r->incarnation)continue;
        if(!physical(v,s,r->body,r->incarnation))goto leave;
    }
    ok=true;
leave:
    if(!o->source->release_original_layer(o->source->ctx,s,rows,count))ok=false;
    return ok||fail(o);
}
static bool tick_ref(MarvelStage01OriginalFrameOwner*o,Scene*s,const MarvelStage01FrameActorRef*r,
    MarvelStage01ActorFrameVisit v,float dt)
{return r->body?visit_actor(o,s,r->body,r->incarnation,v,dt):logical_visit(o,s,r,v,dt);}
static bool playfield_post(MarvelStage01OriginalFrameOwner*o,Scene*s,float dt)
{
    Visit v={o,dt,true};
    return phase(o,s,MARVEL_FRAME_PLAYFIELD_PRE_GO_POSTTICK,dt)&&
        phase(o,s,MARVEL_FRAME_GO_LAYER_BASE_POSTTICK_AND_REMOVE,dt)&&
        layer_pass(&v,s,SOURCE_LAYER_POST,post_member)&&
        layer_pass(&v,s,SOURCE_LAYER_VISIBILITY,visible_member)&&
        phase(o,s,MARVEL_FRAME_GO_LAYER_OUTSIDE_SCENE_AND_LINKS,dt)&&
        phase(o,s,MARVEL_FRAME_PLAYFIELD_POST_GO_POSTTICK,dt);
}
static bool context(MarvelStage01OriginalFrameOwner*o,Scene*s,MarvelStage01FrameContext*c)
{
    return live(o,s)&&o->source->read_source_context(o->source->ctx,o->room,c)&&
           isfinite(c->speed_ratio)&&c->speed_ratio>=0;
}
static bool tick(void*ctx,Scene*s,float dt)
{
    MarvelStage01OriginalFrameOwner*o=ctx;MarvelStage01FrameContext c;
    if(!live(o,s)||o->in_frame||!isfinite(dt)||dt<0||o->frames_completed==UINT64_MAX||!context(o,s,&c))return fail(o);
    o->in_frame=true;o->count=0;
    if(!phase(o,s,MARVEL_FRAME_RESET_CACHE_AND_SHOULD_RESET,dt))return fail(o);
    bool held=false;if(!c.paused&&!o->source->tick_source_freeze_frame(o->source->ctx,s,dt,&held))return fail(o);
    if(held){o->in_frame=false;++o->frames_completed;return true;}
    const float scaled=dt*c.speed_ratio;if(!isfinite(scaled)||!phase(o,s,MARVEL_FRAME_BASE_CONTEXT_TICK,scaled)||!context(o,s,&c))return fail(o);
    /* TestEveryoneReady is the actual source result captured before Playfield.Tick. */
    const bool everyone_ready=c.everyone_ready;
    if(!c.paused&&!c.joining_network){
        if(c.playfield_present){
            Visit v={o,scaled,c.scene_ready};
            if(!phase(o,s,MARVEL_FRAME_PLAYFIELD_PRE_GO_TICK,scaled)||!phase(o,s,MARVEL_FRAME_GO_LAYER_BASE_TICK,scaled)||
               !layer_pass(&v,s,SOURCE_LAYER_INIT,init_load)||!layer_pass(&v,s,SOURCE_LAYER_BUILD,build_tick))return fail(o);
            /* Original GameObjectLayer constructs one _objectsToTick list;
             * PreTick and Tick visit that exact same ordered snapshot. A
             * retired incarnation fails rather than dereference stale data. */
            for(size_t i=0;i<o->count;++i){const MarvelStage01FrameActorRef*r=o->tick_snapshot+i;
                if(!tick_ref(o,s,r,MARVEL_ACTOR_FRAME_PRETICK,scaled))return fail(o);}
            for(size_t i=0;i<o->count;++i){const MarvelStage01FrameActorRef*r=o->tick_snapshot+i;
                if(!tick_ref(o,s,r,MARVEL_ACTOR_FRAME_TICK,scaled))return fail(o);}
            if(!phase(o,s,MARVEL_FRAME_PLAYFIELD_POST_GO_TICK_AND_TILESETS,scaled)||!context(o,s,&c))return fail(o);
        }
        if(everyone_ready&&c.active_scene&&(!phase(o,s,MARVEL_FRAME_COLLISION_INVALIDATE_AND_BODY_TICK,scaled)||
           !phase(o,s,MARVEL_FRAME_ATTACK_BOX_COLLISION,scaled)))return fail(o);
    }else if(!phase(o,s,MARVEL_FRAME_PAUSED_OR_JOINING_CAMERA_HUD,scaled))return fail(o);
    if(!phase(o,s,MARVEL_FRAME_MAIN_HUD,scaled)||!phase(o,s,MARVEL_FRAME_SET_TILE_FREEZE,scaled)||!context(o,s,&c))return fail(o);
    o->post_pending=everyone_ready&&c.playfield_present&&c.paused&&!c.joining_network;
    o->pending_delta=scaled;
    if(everyone_ready&&!c.paused&&c.playfield_present&&!c.joining_network&&!playfield_post(o,s,scaled))return fail(o);
    if(scaled>0&&!phase(o,s,MARVEL_FRAME_CAMERA_UPDATE_POSITION,scaled))return fail(o);
    if(!context(o,s,&c))return fail(o);
    if(!c.paused&&!c.joining_network&&!phase(o,s,MARVEL_FRAME_DAMAGE_DISPLAY,scaled))return fail(o);
    if(!phase(o,s,MARVEL_FRAME_DEBUG_AND_ADJUST_CAMERAS,scaled)||!phase(o,s,MARVEL_FRAME_SPAWN_PLAYERS,scaled)||
       !phase(o,s,MARVEL_FRAME_CLEAN_LOCK_AND_FAILSAFE,scaled)||!phase(o,s,MARVEL_FRAME_RESET_IF_REQUESTED,scaled)||
       !phase(o,s,MARVEL_FRAME_SCENE_INFO_POSTTICK,scaled))return fail(o);
    o->in_frame=false;++o->frames_completed;return true;
}
static bool post(void*ctx,Scene*s,float dt)
{
    MarvelStage01OriginalFrameOwner*o=ctx;
    if(!live(o,s)||o->in_frame||!o->post_pending||!isfinite(dt)||!o->source->resume_post_allowed(o->source->ctx,s))return fail(o);
    /* Copied native pause-resume visit only with actual original pending
     * Playfield.PostTick proof. Never replay a normal completed frame. */
    if(!playfield_post(o,s,o->pending_delta))return fail(o);
    o->post_pending=false;return true;
}
bool marvel_stage01_original_frame_owner_prepare(MarvelStage01OriginalFrameOwner*o,MarvelStage01RoomOwner*r,
    MarvelStage01OriginalWaveOwner*w,const MarvelStage01OriginalFrameOps*ops,MarvelStage01FrameActorRef*scratch,size_t cap)
{
    if(!o||o->configured||!r||!w||!ops||!ops->ctx||!ops->read_source_context||!ops->tick_source_freeze_frame||
       !ops->visit_source||!ops->owns_member||!ops->predicates||!ops->actor_visit||!ops->actor_verify||
       !ops->read_original_layer||!ops->release_original_layer||!ops->read_logical_member||!ops->logical_actor_visit||!ops->logical_actor_verify||
       !ops->resume_post_allowed||!ops->fault||!scratch||cap<SCENE_MAX_OBJECTS+7u)return false;
    o->room=r;o->wave=w;o->source=ops;o->tick_snapshot=scratch;o->capacity=cap;
    o->native=(SceneOriginalFrameOps){.ctx=o,.tick_original_scene=tick,.post_tick_original_playfield=post};
    o->configured=true;return true;
}
