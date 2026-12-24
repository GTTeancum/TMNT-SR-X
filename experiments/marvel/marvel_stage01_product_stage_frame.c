#include "marvel_stage01_product_stage_frame.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01ProductStageFrame*o){if(o)o->failed=true;return false;}
static bool ready(const MarvelStage01ProductStageFrame*o)
{return o&&o->prepared&&!o->failed&&o->stage&&o->stage->prepared&&!o->stage->failed&&o->stage->global&&o->stage->global->current_stage;}
bool marvel_stage01_product_stage_frame_prepare(MarvelStage01ProductStageFrame*o,MarvelStage01ProductStageContextOwner*s,
    const MarvelStage01ProductStageFrameOps*h,SceneObject**rows,size_t cap)
{
    if(!o||o->prepared||!s||!s->prepared||!h||!h->ctx||!h->owns_actual_stage_constructor||!h->owns_actual_stage_reset_tail||
      !h->owns_fixed_context_tick||!h->read_original_host||!h->read_actual_room_exit||!h->read_actual_scene_switch||
      !h->read_actual_scene_should_reset||!h->read_actual_paused||!h->read_time_in_stage||!h->set_time_in_stage||
      !h->set_presence||!h->read_level_progression||!h->owns_actual_source_rng||!h->read_actual_players||!h->owns_player_and_info||
      !h->send_original_intro_vo28||!rows||!cap||!h->owns_actual_stage_constructor(h->ctx,s))return false;
    /* Actual Stage..ctor source _delayLevelIntroVO=.5; timer CLR0. */
    *o=(MarvelStage01ProductStageFrame){.stage=s,.ops=h,.targets=rows,.capacity=cap,.intro_vo_delay=.5f,.prepared=true};return true;
}
bool marvel_stage01_product_stage_frame_reset_tail(MarvelStage01ProductStageFrame*o)
{
    bool host;
    if(!ready(o)||o->reset_done||o->stage->story->phase!=MARVEL_NY_STORY_STAGE_INITIALIZED||
       !o->stage->entering||!o->stage->repeated_reset.actual_complete||!o->ops->owns_actual_stage_reset_tail(o->ops->ctx,o->stage)||
       !o->ops->read_original_host(o->ops->ctx,&host))return fail(o);
    const MarvelCookedStageRow*r=&o->stage->global->current_stage->occurrence.row;
    o->played_intro_vo=r->skip_generic_intro_vo||!host;
    /* Stage.Reset does not reset delay or periodic presence timer. */
    if(!o->ops->set_presence(o->ops->ctx,1,r->index,0.f))return fail(o);
    ++o->presence_updates;o->reset_done=true;return true;
}
static bool intro_vo(MarvelStage01ProductStageFrame*o,Scene*s,float dt,bool host)
{
    if(!host){o->played_intro_vo=true;return true;}
    if(o->played_intro_vo)return true;
    o->intro_vo_delay-=dt;
    if(o->intro_vo_delay>0.f)return true;
    size_t n=0;
    if(!o->ops->read_actual_players(o->ops->ctx,s,o->targets,o->capacity,&n)||n>o->capacity||
       !o->ops->owns_actual_source_rng(o->ops->ctx,s))return false;
    for(size_t i=0;i<n;++i){
        SceneObject*b=o->targets[i];bool info;uint64_t life=0;
        if(!b||b->kind!=OBJ_PLAYER||!sceneNativeMembershipRead(s->nativeMembership,s,b,&life)||!life||
           !o->ops->owns_player_and_info(o->ops->ctx,s,b,&info))return false;
        for(size_t j=0;j<i;++j)if(o->targets[j]==b)return false;
    }
    while(n&&!o->played_intro_vo){
        if(n>INT32_MAX)return false;int at=sceneRandomInt(s,"Stage.Tick.IntroVO",0,(int)n-1);
        if(at<0||(size_t)at>=n)return false;
        SceneObject*b=o->targets[at];bool info;
        if(!o->ops->owns_player_and_info(o->ops->ctx,s,b,&info))return false;
        if(b->active&&info){
            if(!o->ops->send_original_intro_vo28(o->ops->ctx,s,b))return false;
            ++o->vo_requests;o->played_intro_vo=true;break;
        }
        memmove(o->targets+at,o->targets+at+1,(n-(size_t)at-1)*sizeof *o->targets);--n;
    }
    o->intro_vo_delay=.5f;return true;
}
bool marvel_stage01_product_stage_frame_tick(MarvelStage01ProductStageFrame*o,uint64_t visit,float dt)
{
    GameRunProductMountedView m;bool exit,host,paused,should_reset,switching;
    if(!ready(o)||!o->reset_done||!o->stage->focused||!o->stage->mounted||
       !visit||visit<=o->last_fixed||!isfinite(dt)||dt<0.f||gContextLoading||!o->stage->launch->loading_completed||
       !o->ops->owns_fixed_context_tick(o->ops->ctx,o->stage,visit,dt)||
       !marvel_stage01_product_story_launch_read_mount(o->stage->launch,&m)||
       !o->ops->read_actual_room_exit(o->ops->ctx,&exit)||exit)return fail(o);
    /* Context.Tick inherited literal ret. Actual active Scene.Tick exactly
       once; its source owner dispatches all virtual class actors including
       original CamBlock/Camera/CP Idle (which may naturally start Intro). */
    MarvelStage01OriginalFrameOwner*f=o->stage->session->frame;uint64_t prior=f->frames_completed;
    sceneTick(m.scene,dt);
    if(m.scene->nativeMembership->fault||f->failed||f->frames_completed!=prior+1||
       !o->ops->read_actual_paused(o->ops->ctx,m.scene,&paused))return fail(o);
    ++o->scene_ticks;
    if(!paused){
        float time;
        if(!o->ops->read_time_in_stage(o->ops->ctx,&time)||!isfinite(time)||time<0.f||
           !o->ops->set_time_in_stage(o->ops->ctx,fminf(time+dt,3599.989990234375f)))return fail(o);
    }
    if(!o->ops->read_original_host(o->ops->ctx,&host)||!intro_vo(o,m.scene,dt,host))return fail(o);
    o->presence_timer-=dt;
    if(o->presence_timer<=0.f){
        float p;
        if(!o->ops->read_level_progression(o->ops->ctx,&p)||!isfinite(p)||
           !o->ops->set_presence(o->ops->ctx,1,o->stage->global->current_stage->occurrence.row.index,p))return fail(o);
        o->presence_timer=15.f;++o->presence_updates;
    }
    /* Original reached source scene reset/switch/exit requests must be
       independently implemented, never treated as normal first-frame. */
    if(!o->ops->read_actual_scene_should_reset(o->ops->ctx,&should_reset)||should_reset||
       !o->ops->read_actual_scene_switch(o->ops->ctx,&switching)||switching)return fail(o);
    o->last_fixed=visit;return true;
}
