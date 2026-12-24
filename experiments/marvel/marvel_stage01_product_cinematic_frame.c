#include "marvel_stage01_product_cinematic_frame.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01ProductCinematicFrame*f){if(f)f->failed=true;return false;}
static bool live(const MarvelStage01ProductCinematicFrame*f,Scene*s){
    return f&&f->ready&&!f->failed&&f->cinematics&&f->cinematics->bound&&!f->cinematics->failed&&f->frame&&
        f->frame->configured&&!f->frame->failed&&f->frame->room==f->cinematics->room&&f->frame->room&&
        f->frame->room->phase==MARVEL_STAGE01_ROOM_PUBLISHED&&f->frame->room->scene==s&&s&&s->started&&
        s->nativeMembership==&f->frame->room->membership&&!f->frame->room->membership.fault&&
        f->cinematics->count<=f->capacity&&f->last_tick;
}
static MarvelStage01ProductCinematicActor*find(MarvelStage01ProductCinematicFrame*f,Scene*s,SceneObject*body,size_t*out,uint64_t*incarnation){
    if(!live(f,s)||!body||body->kind!=OBJ_CUTSCENE||!out||!incarnation||!sceneNativeMembershipRead(&f->frame->room->membership,s,body,incarnation)||!*incarnation)return NULL;
    for(size_t i=0;i<f->cinematics->count;i++){
        MarvelStage01ProductCinematicActor*a=f->cinematics->actors+i;MarvelStage01NativeRoomCinematic*d=&a->driver;
        if(!d->controller||&d->controller->proxy.obj!=body)continue;
        CutscenePlayer*cp=d->controller;
        if(a->retired||a->casts.failed||a->effects.failed||!d->resolved||!d->player.reset_done||!a->original_base_reset||
           d->program->class_reset_only||!body->initialized||!cp->authoredDriver||cutscenePlayerAuthoredFailed(cp)||
           cp->state<0||cp->state>2||!marvel_stage01_native_room_cinematic_matches(d,cp,s))return NULL;
        *out=i;return a;
    }
    return NULL;
}
bool marvel_stage01_product_cinematic_frame_prepare(MarvelStage01ProductCinematicFrame*f,MarvelStage01ProductCinematicOwner*o,
    MarvelStage01OriginalFrameOwner*frame,uint64_t*stamps,size_t cap){
    if(!f||f->ready||f->failed||!o||!frame||frame->room!=o->room||!o->bound||o->failed||!o->count||
       o->count>cap||!stamps||o->count!=30||!marvel_stage01_product_cinematics_verify(o,true))return false;
    for(size_t i=0;i<o->count;i++)if(o->actors[i].driver.program->class_reset_only)return false;
    memset(stamps,0,o->count*sizeof *stamps);
    *f=(MarvelStage01ProductCinematicFrame){.cinematics=o,.frame=frame,.last_tick=stamps,.capacity=cap,.ready=true};return true;
}
bool marvel_stage01_product_cinematic_should_count(MarvelStage01ProductCinematicFrame*f,Scene*s,SceneObject*body,bool*out){
    size_t i;uint64_t inc;MarvelStage01ProductCinematicActor*a=find(f,s,body,&i,&inc);
    if(!a||!out)return fail(f);
    /* Source CutscenePlayer.ShouldCountWaveObject reads live source Actor
     * Active followed by authored BlockWaveCompletion and current FSM. */
    *out=body->active&&a->driver.sections->flags.block_wave_completion&&a->driver.controller->state!=MARVEL_NY_CUT_PLAYER_FINISHED;
    return true;
}
bool marvel_stage01_product_cinematic_actor_tick(MarvelStage01ProductCinematicFrame*f,Scene*s,SceneObject*body,
    MarvelStage01ActorFrameVisit visit,float dt){
    size_t i;uint64_t inc;MarvelStage01ProductCinematicActor*a=find(f,s,body,&i,&inc);
    if(!a||visit!=MARVEL_ACTOR_FRAME_TICK||!marvel_stage01_original_frame_actor_current(f->frame,s,body,visit)||!isfinite(dt)||dt<0||
       f->frame->frames_completed==UINT64_MAX||!body->vt||!body->vt->tick)return fail(f);
    bool snapshot=false;
    for(size_t k=0;k<f->frame->count;k++)if(f->frame->tick_snapshot[k].body==body){
        if(snapshot||f->frame->tick_snapshot[k].incarnation!=inc)return fail(f);
        snapshot=true;
    }
    uint64_t frame=f->frame->frames_completed+1;
    if(!snapshot||f->last_tick[i]>=frame)return fail(f);
    /* Original layer captured source active/ShouldTick/ShouldProcess
     * before PreTick; don't re-evaluate active here and skip a valid
     * source snapshot visit. Native cpTick dispatches typed source driver. */
    body->vt->tick(body,s,dt);
    size_t again;uint64_t same;MarvelStage01ProductCinematicActor*b=find(f,s,body,&again,&same);
    if(!b||b!=a||again!=i||same!=inc||cutscenePlayerAuthoredFailed(a->driver.controller))return fail(f);
    f->last_tick[i]=frame;return true;
}
