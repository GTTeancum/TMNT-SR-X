#include "marvel_stage01_original_starting_wave.h"
#include "marvel_stage01_product_level_format.h"
#include <math.h>
#include <string.h>
#include <limits.h>
static bool fail(MarvelStage01OriginalStartingWave*o)
{
    if(o){o->failed=true;if(o->room&&o->room->scene&&o->room->scene->nativeMembership)o->room->membership.fault=true;}
    return false;
}
static bool owned_row(MarvelStage01OriginalStartingWave*o,const SceneObject*b,size_t source)
{
    const MarvelStage01SourceRegistryRow*r=NULL;
    return o&&o->wave&&o->wave->registry&&o->room&&source<o->room->plan->catalog->object_count&&
        marvel_stage01_source_registry_find_body(o->wave->registry,b,&r)&&r&&r->source==o->room->plan->catalog->objects+source&&
        !r->external&&!r->pooled&&!r->pending&&!r->texture&&r->member_id&&b->initialized&&!b->disposed;
}
static bool local_host(MarvelStage01OriginalStartingWave*o)
{
    bool connected=true,host=false;
    return o->ops->read_network(o->ops->ctx,&connected,&host)&&!connected&&host;
}
static bool live(MarvelStage01OriginalStartingWave*o,Scene*s)
{
    return o&&o->prepared&&!o->failed&&o->frame&&o->frame->room==o->room&&o->frame->wave==o->wave&&
       o->room&&o->room->phase==MARVEL_STAGE01_ROOM_PUBLISHED&&o->room->room_generation==o->room_generation&&
       o->room->scene==s&&s&&s->started&&s->nativeMembership==&o->room->membership&&!s->nativeMembership->fault&&
       o->room->selection.original_story_handoff&&o->wave->configured&&!o->wave->failed&&o->wave->room==o->room&&
       o->wave->registry&&!o->wave->registry->class_proof&&o->room->membership.originalWaveOps==&o->wave->native&&
       owned_row(o,&o->camera->obj,15)&&owned_row(o,&o->block->obj,14)&&owned_row(o,&o->intro->proxy.obj,74)&&
       o->camera==o->room->camera&&o->intro==o->room->intro&&o->block->state==o->current&&local_host(o);
}
static bool group(MarvelStage01OriginalStartingWave*o,const LvlWave*w,const MarvelStage01TypedGroup**out)
{
    if(!o||!w||!out||!o->block->groups||w->group<0)return false;
    const MarvelStage01TypedCatalog*c=o->room->plan->catalog;const size_t i=(size_t)w->group;
    if(i>=c->group_count||i>=(size_t)o->block->groups->groupCount)return false;
    const MarvelStage01TypedGroup*g=c->groups+i;const LvlGroup*n=o->block->groups->groups+i;
    if(g->first_member>c->member_count||g->member_count>c->member_count-g->first_member||
       g->member_count>CAMBLOCK_MAX_CONTENT||n->firstMember<0||n->memberCount<0||
       n->memberCount!=(int32_t)g->member_count||(size_t)n->firstMember!=g->first_member)return false;
    *out=g;return true;
}
static bool resolve_group(MarvelStage01OriginalStartingWave*o,const LvlWave*w,SceneObject*members[CAMBLOCK_MAX_CONTENT],size_t*n)
{
    const MarvelStage01TypedGroup*g=NULL;const MarvelStage01TypedCatalog*c=o->room->plan->catalog;
    if(!n||!group(o,w,&g))return false;
    const LvlGroup*native=o->block->groups->groups+w->group;
    for(size_t i=0;i<g->member_count;++i){
        const int emitted=o->block->groups->members[native->firstMember+i];
        SceneObject*b=NULL;
        if(emitted<0||(size_t)emitted>=o->room->receipt_count||
           memcmp(c->members[g->first_member+i].identity,o->room->plan->joins[emitted].source_guid.identity,16)||
           !marvel_stage01_source_registry_read(o->wave->registry,c->members[g->first_member+i],&b)||!b||
           !owned_row(o,b,o->room->plan->joins[emitted].source_ordinal))return false;
        members[i]=b;
    }
    *n=g->member_count;return true;
}
bool marvel_stage01_original_starting_wave_prepare(MarvelStage01OriginalStartingWave*o,
    MarvelStage01OriginalFrameOwner*f,MarvelStage01OriginalWaveOwner*w,const MarvelStage01OriginalStartingWaveOps*ops)
{
    if(!o||o->prepared||!f||!f->configured||f->failed||!w||!w->configured||w->failed||f->wave!=w||
       f->room!=w->room||!w->registry||w->registry->class_proof||!ops||!ops->ctx||!ops->owns_actual_reset||
       !ops->tick_original_gameobject_base||!ops->read_current_camera||!ops->read_network||!ops->read_cheat40||
       !ops->read_current_cutscene_takeover||!ops->read_difficulty_inputs||!ops->read_camera_wave_debug||
       !ops->read_actual_cp_blocking)return false;
    MarvelStage01RoomOwner*r=f->room;SceneObject*block=NULL,*cp=NULL;
    if(!r||r->failed||(r->phase!=MARVEL_STAGE01_ROOM_READY&&r->phase!=MARVEL_STAGE01_ROOM_PUBLISHED)||
       !r->scene||!r->scene->started||!r->selection_observed||!r->selection.original_story_handoff||!r->scene_id||
       r->receipt_count!=412||!r->camera||!r->intro||!r->intro_block_id||!r->intro_id||
       !marvel_scene_identity_resolve(&r->identities,r->intro_block_id,&block)||!block||block->kind!=OBJ_CAMBLOCK||
       !marvel_scene_identity_resolve(&r->identities,r->intro_id,&cp)||cp!=&r->intro->proxy.obj||
       !cameraObjectProductResetReady(r->camera,r->scene)||!marvel_stage01_source_registry_ready(w->registry))return false;
    *o=(MarvelStage01OriginalStartingWave){.frame=f,.wave=w,.room=r,.ops=ops,.camera=r->camera,.block=(CamBlock*)block,
        .intro=r->intro,.room_generation=r->room_generation,.current=CAMBLOCK_IDLE,.previous=255,.changed=true,.prepared=true};
    CamBlock*b=o->block;
    if(!owned_row(o,block,14)||!owned_row(o,&r->camera->obj,15)||!owned_row(o,cp,74)||
       !ops->owns_actual_reset(ops->ctx,r,r->camera,b)||!b->data||!b->waves||!b->groups||
       b->state!=CAMBLOCK_IDLE||!b->obj.active||b->contentCount||b->currentWaveIndex||
       b->hasPlayedIntroWave||b->data->triggerPoint!=TRIGGERED_AT_IGNORE_WAYPOINTS||b->data->delayStart!=0.f||
       b->data->introWave!=-1||b->data->endBlockCount||b->data->waveCount!=14||b->managedManually||b->debugDisabled||
       r->camera->blocks[0]!=b||r->camera->productInitialQueue[0]!=b||!cp->active||!cp->startActive||
       b->waves[0].group!=184||!b->waves[0].startActive||b->waves[0].availableDifficulty!=7||
       b->waves[0].delayToNextWave!=.3f||b->waves[0].enemyThresholdToNextWave!=0)return fail(o);
    SceneObject*members[CAMBLOCK_MAX_CONTENT];size_t n=0;
    if(!resolve_group(o,b->waves,members,&n)||n!=1||members[0]!=cp)return fail(o);
    return true;
}
static bool authority(MarvelStage01OriginalStartingWave*o,SceneObject*b)
{
    bool allowed=false;
    return o->wave->source->read_authority(o->wave->source->ctx,o->room->scene,b,&allowed)&&allowed;
}
static bool change(MarvelStage01OriginalStartingWave*o,uint8_t state)
{
    if(!o||o->current!=o->block->state||state>CAMBLOCK_DONE)return false;
    o->previous=o->current;o->current=state;o->block->state=state;o->changed=true;return true;
}
/* Original CameraBlockTrigger.Role is host=1 even while disconnected.
 * ParisObject.SendMessage -> direct MessageSystem.SendMessageTo on the
 * actual initialized self, not broadcast. Original base for ids67/71
 * ignores; derived checks RemoteRole==1 (offline base RemoteRole0);
 * network flags true,true but actual disconnected means no packet.
 * Preserve reached exact local source receiver and typed payload visit. */
static bool self_message(MarvelStage01OriginalStartingWave*o,int id,bool has_int,int32_t value)
{
    if(!owned_row(o,&o->block->obj,14)||!local_host(o))return false;
    if(id==71&&!has_int){++o->source_self71_visits;return true;}
    if(id==67&&has_int&&value==o->block->currentWaveIndex){
        o->last_self_wave_index=value;++o->source_self67_visits;return true;
    }
    return false;
}
static bool activate(MarvelStage01OriginalStartingWave*o,Scene*s)
{
    CamBlock*b=o->block;CameraObject*c=o->camera;size_t players=0;int max=0;bool custom=false;int32_t value=0;
    if(!authority(o,&b->obj)||!authority(o,&c->obj)||!b->obj.active||o->current!=CAMBLOCK_IDLE||
       c->active||s->currentCameraBlock||s->camera->blocked||
       !o->ops->read_difficulty_inputs(o->ops->ctx,&players,&max,&custom,&value)||max<0||players>INT_MAX||
       !isfinite(b->obj.pos.x)||!isfinite(b->obj.pos.y)||fabsf(b->obj.pos.x)>1000000.f||fabsf(b->obj.pos.y)>1000000.f||b->obj.pos.x!=(float)(int)b->obj.pos.x||b->obj.pos.y!=(float)(int)b->obj.pos.y)return false;
    /* BeatEmUpCamera.TriggerCameraBlock original writes _cameraBlock.
     * Native physical StageCamera block constraint mirror; no forced
     * source camera movement here. Exact source zone native projection. */
    c->active=b;s->currentCameraBlock=&b->obj;
    const int zone[4]={b->data->zone.x+(int)b->obj.pos.x,b->data->zone.y+(int)b->obj.pos.y,b->data->zone.w,b->data->zone.h};
    cameraSetBlock(s->camera,zone,b->data->pathMin,b->data->pathMax);
    if(!change(o,CAMBLOCK_ACTIVATING))return false;
    const int count=(int)players>max?max:(int)players;
    b->difficulty=count<=1?1:count<=3?2:4;
    if(custom&&value>=1&&value<=3)b->difficulty=1<<(value-1);
    if(!o->wave->native.wander_offsets(o->wave->native.ctx,s,b->data->wanderScreenOffsetPositionTop,
        b->data->wanderScreenOffsetPositionMiddle,b->data->wanderScreenOffsetPositionBottom))return false;
    b->localTimer=b->data->delayStart;
    return self_message(o,71,false,0);
}
static bool blocking(MarvelStage01OriginalStartingWave*o,Scene*s,SceneObject*b,bool*out)
{
    if(b->kind==OBJ_CUTSCENE)return o->ops->read_actual_cp_blocking(o->ops->ctx,s,b,out);
    return o->wave->native.count_blocking(o->wave->native.ctx,s,b,out);
}
static int next_wave(const CamBlock*b)
{
    for(int i=b->currentWaveIndex+1;i<b->data->waveCount;++i)
      if(((b->waves[i].availableDifficulty&b->difficulty)||b->waves[i].startActive)&&!b->disabled[i])return i;
    return b->data->waveCount;
}
static bool start_wave(MarvelStage01OriginalStartingWave*o,Scene*s)
{
    CamBlock*b=o->block;
    if(!authority(o,&b->obj)||b->data->introWave!=-1||b->contentCount<0||b->contentCount>CAMBLOCK_MAX_CONTENT)return false;
    const int next=next_wave(b);
    /* Source next-wave exhaustion has additional exact StateDone/Cameo/
     * music effects; this owner never pretends they completed. */
    if(next<0||next>=b->data->waveCount||b->duplicate[next])return false;
    b->currentWaveIndex=next;
    for(int i=b->contentCount;i-->0;){
        bool holds=false;
        if(!blocking(o,s,b->content[i],&holds))return false;
        if(!holds){memmove(b->content+i,b->content+i+1,(size_t)(b->contentCount-i-1)*sizeof *b->content);--b->contentCount;}
    }
    b->forceDelayNextWave=false;
    const LvlWave*w=b->waves+next;SceneObject*members[CAMBLOCK_MAX_CONTENT],*post[CAMBLOCK_MAX_CONTENT];size_t n=0,post_n=0;
    if(!resolve_group(o,w,members,&n)||n>CAMBLOCK_MAX_CONTENT-(size_t)b->contentCount)return false;
    for(size_t i=0;i<n;++i){
        SceneObject*a=members[i];b->content[b->contentCount++]=a;
        /* Source InternalStartWave adds actual members. It does NOT
         * reset or send #36 for a genuine StartActive wave/member. */
        if(w->startActive||a->startActive)continue;
        if(a->kind!=OBJ_CUTSCENE&&a->active)return false;
        if(a->kind==OBJ_ENEMY){
            bool yes=false;
            if(!o->wave->source->read_authority(o->wave->source->ctx,s,a,&yes))return false;
            if(!yes)continue;
        }
        if(!o->wave->native.reset(o->wave->native.ctx,s,a,false)||
           !o->wave->native.set_active(o->wave->native.ctx,s,a,true))return false;
        post[post_n++]=a;
    }
    for(size_t i=0;i<post_n;++i){
        SceneObject*a=post[i];
        if(!w->startActive&&!a->startActive&&!o->wave->native.reset(o->wave->native.ctx,s,a,true))return false;
        if(!o->wave->native.send_message(o->wave->native.ctx,s,&b->obj,a,MSG_WAVE_START))return false;
        ++o->source_message36_visits;
    }
    if(!self_message(o,67,true,next)||!isfinite(w->delayToNextWave))return false;
    if(w->delayToNextWave>0){
        bool any=false;
        for(size_t i=0;i<n;++i){bool holds=false;if(!blocking(o,s,members[i],&holds))return false;if(holds){any=true;break;}}
        b->forceDelayNextWave=!any;b->delayNextWaveTimer=w->delayToNextWave;
    }
    ++o->source_wave_starts;return true;
}
static bool camera_tick(MarvelStage01OriginalStartingWave*o,Scene*s,float dt,uint64_t stamp)
{
    CameraObject*c=o->camera;CamBlock*b=o->block;bool cheat=false,takeover=false;CameraObject*actual=NULL;
    if(o->last_camera==stamp||!o->ops->tick_original_gameobject_base(o->ops->ctx,s,&c->obj,dt)||
       !o->ops->read_current_camera(o->ops->ctx,s,&actual)||actual!=c||!authority(o,&c->obj))return false;
    o->last_camera=stamp;
    if(c->active)return c->active==b&&s->currentCameraBlock==&b->obj&&o->current!=CAMBLOCK_DONE;
    if(o->triggered||s->currentCameraBlock||c->blockCount!=16||c->blocks[0]!=b||
       !o->ops->read_cheat40(o->ops->ctx,&cheat)||!o->ops->read_current_cutscene_takeover(o->ops->ctx,c,&takeover))return false;
    if(cheat||takeover)return true;
    if(o->last_block!=stamp||!activate(o,s))return false;
    /* Original camera.Tick removes exactly first reached source queue
     * item after TriggerBlock, not an early reset-time collector. */
    memmove(c->blocks,c->blocks+1,(size_t)(c->blockCount-1)*sizeof *c->blocks);
    --c->blockCount;c->blocks[c->blockCount]=NULL;o->triggered=true;
    return true;
}
static bool block_tick(MarvelStage01OriginalStartingWave*o,Scene*s,float dt,uint64_t stamp)
{
    CamBlock*b=o->block;CameraObject*c=NULL;
    if(o->last_block==stamp||!o->ops->tick_original_gameobject_base(o->ops->ctx,s,&b->obj,dt)||
       !o->ops->read_current_camera(o->ops->ctx,s,&c)||c!=o->camera||!isfinite(o->allowed_to_fly_timer))return false;
    o->last_block=stamp;
    if(o->allowed_to_fly_timer>0)o->allowed_to_fly_timer-=dt;
    if(o->current==CAMBLOCK_IDLE)return !o->triggered&&s->camera->waypointCount==2;
    if(!o->triggered||c->active!=b||s->currentCameraBlock!=&b->obj||!authority(o,&b->obj)||b->managedManually)return false;
    if(o->current==CAMBLOCK_ACTIVATING){
        if(b->localTimer>0){b->localTimer-=dt;return true;}
        /* Actual authored IgnoreWaypoints source branch: no fake
         * inside-zone threshold or synthetic camera position. */
        if(b->data->triggerPoint!=TRIGGERED_AT_IGNORE_WAYPOINTS||b->contentCount)return false;
        b->currentWaveIndex=-1;
        return start_wave(o,s)&&change(o,CAMBLOCK_ACTIVE)&&
           o->wave->native.broadcast(o->wave->native.ctx,s,&b->obj,MSG_CAMBLOCK_ACTIVE_START);
    }
    if(o->current!=CAMBLOCK_ACTIVE||b->currentWaveIndex<0||b->currentWaveIndex>=b->data->waveCount||
       b->contentCount<0||b->contentCount>CAMBLOCK_MAX_CONTENT)return false;
    b->delayNextWaveTimer-=dt;const LvlWave*w=b->waves+b->currentWaveIndex;
    int count=0;
    for(int i=0;i<b->contentCount;++i){bool holds=false;if(!blocking(o,s,b->content[i],&holds))return false;if(holds)++count;}
    int threshold=next_wave(b)>=b->data->waveCount?0:w->enemyThresholdToNextWave;
    bool next=count<=threshold&&!b->forceDelayNextWave;
    if(w->delayToNextWave>0.f&&b->delayNextWaveTimer<=0.f)next=true;
    if(!next)return true;
    bool debug=false;
    if(!o->ops->read_camera_wave_debug(o->ops->ctx,&debug)||debug)return false;
    return start_wave(o,s); /* exact next actual source group only */
}
bool marvel_stage01_original_starting_wave_actor_tick(MarvelStage01OriginalStartingWave*o,Scene*s,SceneObject*b,float dt)
{
    if(!live(o,s)||!isfinite(dt)||dt<0||o->frame->frames_completed==UINT64_MAX||
       !marvel_stage01_original_frame_actor_current(o->frame,s,b,MARVEL_ACTOR_FRAME_TICK))return fail(o);
    const uint64_t stamp=o->frame->frames_completed+1;
    bool accepted=false;
    if(b==&o->camera->obj)accepted=camera_tick(o,s,dt,stamp);
    else if(b==&o->block->obj)accepted=block_tick(o,s,dt,stamp);
    return accepted||fail(o);
}
