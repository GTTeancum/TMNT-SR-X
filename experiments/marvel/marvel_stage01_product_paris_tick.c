#include "marvel_stage01_product_paris_tick.h"
#include <math.h>
#include <stddef.h>
volatile unsigned marvel_paris_tick_diagnostic_phase;
static bool fail(MarvelProductParisTick*p){if(p)p->failed=true;return false;}
bool marvel_product_paris_tick_prepare(MarvelProductParisTick*p,const MarvelProductParisTickOps*o)
{
    if(!p||p->prepared||p->failed||!o||
        !o->owns_outer_frame||!o->read_init_state||!o->start_init||!o->finish_init||
        !o->read_source_frame_step||!o->read_game_active||!o->read_steam_overlay||
        !o->set_input_game_active||!o->set_context_frame_changed||!o->read_context_frame_changed||
        !o->visit||!o->audio_tick||!o->read_music_debug_trace||!o->read_button_just_pressed||
        !o->clear_music_trace_logs||!o->read_should_exit||!o->uninit||!o->exit_game)return fail(p);
    *p=(MarvelProductParisTick){.ops=o,.prepared=true};return true;
}
static bool visit(MarvelProductParisTick*p,MarvelParisTickVisit v,uint64_t outer,uint64_t fixed,float dt){
 if(!p||!p->prepared||p->failed||p->exited||p->source_visit_live||p->audio_visit_live||!outer||outer!=p->last_outer||!isfinite(dt)||dt<0)return false;
 marvel_paris_tick_diagnostic_phase=100u+(unsigned)v;
 p->source_visit_live=true;p->source_visit=v;p->source_outer=outer;p->source_fixed=fixed;p->source_dt=dt;
 bool ok=p->ops->visit(p->ops->ctx,v,outer,fixed,dt);p->source_visit_live=false;return ok;
}
bool marvel_product_paris_tick_owns_source_visit(const MarvelProductParisTick*p,MarvelParisTickVisit v,uint64_t outer,uint64_t fixed,float dt){
 return p&&p->prepared&&!p->failed&&!p->exited&&p->source_visit_live&&outer&&outer==p->last_outer&&p->source_visit==v&&p->source_outer==outer&&p->source_fixed==fixed&&p->source_dt==dt;
}
bool marvel_product_paris_tick(MarvelProductParisTick*p,uint64_t outer,float elapsed)
{
    marvel_paris_tick_diagnostic_phase=1;
    if(!p||!p->prepared||p->failed||p->exited||p->audio_visit_live||p->source_visit_live||!outer||outer<=p->last_outer||
       !isfinite(elapsed)||elapsed<0||!p->ops->owns_outer_frame(p->ops->ctx,outer,elapsed))return fail(p);
    const MarvelProductParisTickOps*o=p->ops;
    p->last_outer=outer;bool initialized,initializing,active,overlay,changed,debug,pressed,exit;
    marvel_paris_tick_diagnostic_phase=2;
    if(!o->read_init_state(o->ctx,&initialized,&initializing))return fail(p);
    /* #52 0x0c..0x29: return on either preinitialized branch. */
    marvel_paris_tick_diagnostic_phase=3;
    if(!initialized)return (initializing?o->finish_init(o->ctx):o->start_init(o->ctx))||fail(p);
    marvel_paris_tick_diagnostic_phase=4;
    float dt=elapsed<0.05f?elapsed:0.05f,step;
    if(!o->read_source_frame_step(o->ctx,&step)||step!=0.01666666753590107f)return fail(p);
    marvel_paris_tick_diagnostic_phase=5;
    p->frame_accumulator+=dt;
    if(!isfinite(p->frame_accumulator)||
       !visit(p,MARVEL_PARIS_RENDERER_TICK,outer,0,dt)||
       !visit(p,MARVEL_PARIS_SAVE_TICK,outer,0,elapsed)||
       !visit(p,MARVEL_PARIS_ACHIEVEMENT_TICK,outer,0,elapsed)||
       (marvel_paris_tick_diagnostic_phase=6,!o->read_game_active(o->ctx,&active))||(marvel_paris_tick_diagnostic_phase=7,!o->read_steam_overlay(o->ctx,&overlay))||
       (marvel_paris_tick_diagnostic_phase=8,!o->set_input_game_active(o->ctx,active&&!overlay))||(marvel_paris_tick_diagnostic_phase=9,!o->set_context_frame_changed(o->ctx,false)))return fail(p);
    while(p->frame_accumulator>=step){
        if(p->next_fixed==UINT64_MAX)return fail(p);
        uint64_t fixed=++p->next_fixed;
        marvel_paris_tick_diagnostic_phase=10;
        if(!o->set_context_frame_changed(o->ctx,true)||
           !visit(p,MARVEL_PARIS_INPUT_TICK,outer,fixed,step)||
           !visit(p,MARVEL_PARIS_ACTION_TICK,outer,fixed,step)||
           !visit(p,MARVEL_PARIS_CONTEXT_TICK,outer,fixed,step))return fail(p);
        marvel_paris_tick_diagnostic_phase=11;
        float next=p->frame_accumulator-step;
        if(next>=p->frame_accumulator)return fail(p);
        p->frame_accumulator=next;
        if(!visit(p,MARVEL_PARIS_EPIC_TICK,outer,fixed,step)||
           !visit(p,MARVEL_PARIS_PLATFORM_TICK,outer,fixed,step)||
           !visit(p,MARVEL_PARIS_PLAYER_TICK,outer,fixed,step))return fail(p);
    }
    /* Actual AudioManager.Tick once per outer frame, even zero fixed steps.
     * Re-read original Game.IsActive (not Steam-overlay-filtered input),
     * and actual source ContextManager.FrameChanged AFTER fixed calls. */
    if(!visit(p,MARVEL_PARIS_IAP_TICK,outer,0,0)||
       (marvel_paris_tick_diagnostic_phase=12,!o->read_game_active(o->ctx,&active))||(marvel_paris_tick_diagnostic_phase=13,!o->read_context_frame_changed(o->ctx,&changed)))return fail(p);
    marvel_paris_tick_diagnostic_phase=14;
    p->audio_visit_live=true;p->audio_dt=dt;p->audio_game_active=active;p->audio_frame_changed=changed;
    bool audio_ok=o->audio_tick(o->ctx,outer,dt,active,changed);
    p->audio_visit_live=false;
    if(!audio_ok||(marvel_paris_tick_diagnostic_phase=15,!o->read_music_debug_trace(o->ctx,&debug)))return fail(p);
    marvel_paris_tick_diagnostic_phase=16;
    if(debug&&(!o->read_button_just_pressed(o->ctx,0,11,&pressed)||
        (pressed&&!o->clear_music_trace_logs(o->ctx))))return fail(p);
    if(!visit(p,MARVEL_PARIS_NETWORK_TICK,outer,0,dt)||
       !visit(p,MARVEL_PARIS_GAMEINFO_TICK,outer,0,dt)||(marvel_paris_tick_diagnostic_phase=17,!o->read_should_exit(o->ctx,&exit)))return fail(p);
    marvel_paris_tick_diagnostic_phase=18;
    if(exit){if(!o->uninit(o->ctx)||!o->exit_game(o->ctx))return fail(p);p->exited=true;}
    marvel_paris_tick_diagnostic_phase=200;return true;
}

bool marvel_product_paris_tick_owns_audio_visit(const MarvelProductParisTick*p,uint64_t outer,float dt,bool active,bool changed)
{return p&&p->prepared&&!p->failed&&!p->exited&&p->audio_visit_live&&outer&&outer==p->last_outer&&dt==p->audio_dt&&active==p->audio_game_active&&changed==p->audio_frame_changed;}
