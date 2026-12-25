#include "marvel_stage01_source_boot_context_manager.h"
#include "scene.h"
#include "marvel_product_context_state.h"
#include "marvel_product_boot_shared_identity.h"
#include <math.h>
#include <string.h>
static const uint8_t black[4]={0,0,0,255};
static const char video_type[]="Paris.Engine.Cutscenes.VideoContext, ParisEngine, Version=1.0.0.0, Culture=neutral, PublicKeyToken=null";
static bool fail(MarvelBootContextManager*m){if(m)m->failed=true;return false;}
static bool live(MarvelBootContextManager*m){return m&&m->prepared&&!m->failed&&m->ops&&m->fields&&m->fields->ready&&m->serial&&m->ops->owns_global_boot(m->ops->ctx,m->fields);}
static bool span(MarvelCookedBytes a,MarvelCookedBytes b){return a.data==b.data&&a.size==b.size&&a.data&&a.size;}
static bool stop_music(MarvelBootContextManager*m,MarvelBootContextRequest q,bool switching){
    if(!live(m)||m->music_in_flight||!q.fade_music||!isfinite(q.duration)||q.duration<0)return false;
    m->music_request=q;m->music_in_flight=true;m->music_is_switch=switching;
    bool ok=m->ops->fade_original_music(m->ops->ctx,q.duration);
    m->music_in_flight=false;m->music_is_switch=false;
    memset(&m->music_request,0,sizeof m->music_request);
    return ok;
}
bool marvel_boot_context_manager_owns_music_visit(const MarvelBootContextManager*m,float d,MarvelBootContextRequest*out,bool*switching){
    if(!m||!out||!switching||!m->prepared||m->failed||!m->music_in_flight||!m->music_request.fade_music||
       !isfinite(d)||d<0||m->music_request.duration!=d||m->request_pending||m->worker||
       !m->ops->owns_global_boot(m->ops->ctx,m->fields))return false;
    const MarvelBootContextRequest*q=&m->music_request;
    if(m->music_is_switch){
        if(!q->ticket||!m->ops->owns_switch_occurrence(m->ops->ctx,q))return false;
        if(q->initial){if(m->current||m->loading_state!=(m->ops->source_context_state?0u:5u)||q->source_context||q->target!=MARVEL_BOOT_LOGO||d!=0)return false;}
        else if(!m->ticking||q->source_context!=m->current||q->from!=m->current_kind||
                !marvel_boot_context_manager_owns_context((MarvelBootContextManager*)m,q->from,q->source_context))return false;
    }else if(q->initial||q->ticket||q->source_context!=m->current||q->from!=m->current_kind||
             !marvel_boot_context_manager_owns_context((MarvelBootContextManager*)m,q->from,q->source_context))return false;
    *out=*q;*switching=m->music_is_switch;return true;
}
static bool request(MarvelBootContextManager*m,MarvelBootContextRequest q){
    if(!live(m)||m->request_pending||m->worker||!q.type.data||!q.type.size||!isfinite(q.duration)||q.duration<0)return fail(m);
    if(!marvel_product_boot_next_identity(m->ops->source_context_state,m->serial,&q.ticket))return fail(m);
    if(!m->ops->owns_switch_occurrence(m->ops->ctx,&q))return fail(m);
    /* Source ContextManager.SwitchToContext setter/StopMusic order. */
    contextFadeOut(q.duration,q.rgba);
    if(q.fade_music&&!stop_music(m,q,true))return fail(m);
    gContextFade.requestFadeOut=false;
    m->loading_state=0;m->next=q;m->request_pending=true;
    if(m->ops->source_context_state&&!marvel_product_context_state_request(m->ops->source_context_state,q.ticket,q.source_context,q.target))return fail(m);
    return true;
}
bool marvel_boot_context_manager_prepare(MarvelBootContextManager*m,const MarvelBootContextManagerOps*o,
    const MarvelSourceBootFrontendFields*f,uint64_t*serial){
    if(!m||m->prepared||m->failed||!o||!f||!f->ready||!serial||
       !o->owns_global_boot||!o->owns_switch_occurrence||!o->fade_original_music||!o->begin_actual_load||
       !o->observe_actual_load||!o->owns_actual_registered||!o->source_virtual_context_fade_in||
       !o->source_loading_animation_visible||!o->source_send_message14||!o->owns_frame_visit||!o->tick_debug_prefix||
       !o->tick_loading_overlays||!o->tick_popup_and_read_gates||!o->tick_registered_context||!o->source_pause_current_context||
       !o->tick_dlc_tail||!o->owns_global_boot(o->ctx,f)||(!f->entry.data||!f->logo.data||f->entry.size!=f->logo.size||memcmp(f->entry.data,f->logo.data,f->entry.size)))return false;
    /* Original GameSettings fields are distinct spans for equal strings.
     * EntryPoint and Logo context are independently validated by typed
     * fields reader, so pointer equality isn't required here. */
    const unsigned initial=o->source_context_state?0u:5u;
    if(o->source_context_state&&(!o->source_context_state->context_initialized||m->loading_state!=initial||
       o->source_context_state->loading_state!=initial))return false;
    *m=(MarvelBootContextManager){.ops=o,.fields=f,.serial=serial,.prepared=true,.loading_state=initial};
    MarvelBootContextRequest q={.target=MARVEL_BOOT_LOGO,.type=f->entry,.initial=true,.fade_music=true};
    memcpy(q.rgba,black,4);return request(m,q);
}
bool marvel_boot_context_manager_owns_entry(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t ticket){
    MarvelBootContextManager*m=u;
    if(!live(m)||!id||!ticket)return false;
    bool loading=m->request_pending&&m->worker&&m->next.target==k&&m->next.ticket==ticket;
    bool entered=m->current==id&&m->current_kind==k&&m->entered_ticket==ticket;
    return (loading||entered)&&m->ops->owns_actual_registered(m->ops->ctx,k,id,ticket);
}
bool marvel_boot_context_manager_owns_context(void*u,MarvelSourceBootKind k,uint64_t id){
    MarvelBootContextManager*m=u;if(!live(m)||!id)return false;
    if(m->current==id&&m->current_kind==k)return marvel_boot_context_manager_owns_entry(m,k,id,m->entered_ticket);
    return m->request_pending&&m->worker&&marvel_boot_context_manager_owns_entry(m,k,id,m->next.ticket);
}
static bool owns_current(MarvelBootContextManager*m,uint64_t id){
    if(!live(m)||!id)return false;
    return (m->current==id&&marvel_boot_context_manager_owns_context(m,m->current_kind,id))||
        (m->request_pending&&m->worker&&marvel_boot_context_manager_owns_context(m,m->next.target,id));
}
bool marvel_boot_context_manager_switch_video(void*u,uint64_t id,MarvelCookedBytes path,MarvelCookedBytes after,float d,const uint8_t rgba[4],bool add,bool music){
    MarvelBootContextManager*m=u;
    if(!live(m)||!m->ticking||m->current_kind!=MARVEL_BOOT_LOGO||m->current!=id||!owns_current(m,id)||!span(path,m->fields->opening_video)||
       !span(after,m->fields->main_menu)||d!=.5f||!rgba||memcmp(rgba,black,4)||add||!music)return false;
    /* Last authored FMOD logo cannot skip, so the actual source duration
     * at this reached inter-context request is .5, not .1. */
    MarvelBootContextRequest q={.from=MARVEL_BOOT_LOGO,.target=MARVEL_BOOT_VIDEO,.source_context=id,.type={(const uint8_t*)video_type,sizeof video_type-1},
        .video_path=path,.after_video=after,.duration=d,.fade_music=music};memcpy(q.rgba,rgba,4);return request(m,q);
}
bool marvel_boot_context_manager_switch_main(void*u,uint64_t id,MarvelCookedBytes type,float d,const uint8_t rgba[4],bool add,bool music){
    MarvelBootContextManager*m=u;
    if(!live(m)||!m->ticking||m->current_kind!=MARVEL_BOOT_VIDEO||m->current!=id||!owns_current(m,id)||!span(type,m->fields->main_menu)||
       d!=0||!rgba||memcmp(rgba,black,4)||add||!music)return false;
    MarvelBootContextRequest q={.from=MARVEL_BOOT_VIDEO,.target=MARVEL_BOOT_MAIN,.source_context=id,.type=type,.duration=d,.fade_music=music};
    memcpy(q.rgba,rgba,4);return request(m,q);
}
bool marvel_boot_context_manager_fade_in(void*u,uint64_t id,float d){
    MarvelBootContextManager*m=u;
    if(!owns_current(m,id)||!isfinite(d)||d<0)return false;
    contextFadeIn(d);return true;
}
bool marvel_boot_context_manager_fade_out(void*u,uint64_t id,float d,const uint8_t rgba[4],bool music){
    MarvelBootContextManager*m=u;
    if(!owns_current(m,id)||!isfinite(d)||d<0||!rgba)return false;
    contextFadeOut(d,rgba);
    if(music){MarvelBootContextRequest q={.source_context=id,.from=m->current_kind,.duration=d,.fade_music=true};
        memcpy(q.rgba,rgba,4);if(!stop_music(m,q,false))return fail(m);}
    return true;
}
bool marvel_boot_context_manager_read_fade(void*u,uint64_t id,unsigned*out){
    MarvelBootContextManager*m=u;if(!owns_current(m,id)||!out)return false;*out=(unsigned)gContextFade.state;return *out<=3;
}
static bool done(MarvelBootContextManager*m,const MarvelBootContextLoadObservation*v){
    if(!m->worker||!m->request_pending||!v->actual_context||v->actual_context==m->current||
       v->worker!=m->worker||v->alive||!v->stopped||!v->source_tick_cutscene_finished||
       !m->ops->owns_actual_registered(m->ops->ctx,m->next.target,v->actual_context,m->next.ticket))return false;
    if(m->ops->source_context_state&&!marvel_product_context_state_done(m->ops->source_context_state,m->worker,m->next.ticket,v->actual_context))return false;
    m->current=v->actual_context;m->current_kind=m->next.target;m->entered_ticket=m->next.ticket;
    m->worker=0;m->request_pending=false;m->just_done_loading=true;
    /* Original no-delayed/no-controller/noneditor branch DoneLoading:
     * StartContextFadeIn (state4/virtual) then RequestFadeIn(.3), hide
     * actual loading animator, clear render-loading, send Message14. */
    m->loading_state=4;
    if(!m->ops->source_virtual_context_fade_in(m->ops->ctx,m->current))return false;
    contextFadeIn(.3f);
    if(!m->ops->source_loading_animation_visible(m->ops->ctx,false))return false;
    m->should_render_loading=false;return m->ops->source_send_message14(m->ops->ctx);
}
volatile unsigned marvel_base_context_diagnostic_phase;
bool marvel_boot_context_manager_tick(MarvelBootContextManager*m,uint64_t visit,float dt){
    marvel_base_context_diagnostic_phase=1;
    if(!live(m)||m->ticking||!visit||visit<=m->last_visit||!isfinite(dt)||dt<0||
       !m->ops->owns_frame_visit(m->ops->ctx,visit,dt))return fail(m);
    m->last_visit=visit;m->ticking=true;
    const MarvelBootContextManagerOps*o=m->ops;bool ok=false;
    marvel_base_context_diagnostic_phase=2;
    if(!o->tick_debug_prefix(o->ctx,dt))goto end;
    marvel_base_context_diagnostic_phase=3;
    if(m->just_done_loading){
        if(m->loading_state!=4)goto end;
        m->just_done_loading=false;ok=!o->source_context_state||marvel_product_context_state_clear_done(o->source_context_state);goto end;
    }
    marvel_base_context_diagnostic_phase=4;
    if(!o->tick_loading_overlays(o->ctx,dt))goto end;
    if(m->worker){
        marvel_base_context_diagnostic_phase=5;
        MarvelBootContextLoadObservation v={0};
        if(!o->observe_actual_load(o->ctx,m->worker,&v)||v.worker!=m->worker||v.alive==v.stopped)goto end;
        if(v.stopped&&v.source_tick_cutscene_finished){marvel_base_context_diagnostic_phase=6;ok=done(m,&v);goto end;}
    }
    marvel_base_context_diagnostic_phase=7;
    if(gContextFade.changed){
        if(gContextFade.state==FADER_FADED_OUT&&!gContextFade.requestFadeOut&&m->loading_state==0){
            if(!m->request_pending||m->worker||!m->ops->owns_switch_occurrence(m->ops->ctx,&m->next))goto end;
            m->should_render_loading=true;
            marvel_base_context_diagnostic_phase=8;
            if(!o->begin_actual_load(o->ctx,&m->next,&m->worker)||!m->worker)goto end;
        }else if(gContextFade.state==FADER_FADED_IN){
            gContextFade.requestFadeOut=false;
            if(m->loading_state==4){m->loading_state=5;ok=!o->source_context_state||marvel_product_context_state_faded(o->source_context_state);goto end;}
        }
    }
    marvel_base_context_diagnostic_phase=9;
    contextFadeTick(dt);
    MarvelBootContextTickGates g={0};
    marvel_base_context_diagnostic_phase=10;
    if(!o->tick_popup_and_read_gates(o->ctx,dt,&g)||g.editor||g.network_connected)goto end;
    bool tick=(!g.popup_visible||g.popup_tick_base)&&!g.cheat_visible&&!g.debug_level_visible&&!g.debug_save_visible&&
        !g.debug_multiplayer_paused&&!g.freeze_context&&m->current&&!m->worker&&
        (m->loading_state==0||m->loading_state==5)&&!m->should_render_loading;
    if(tick){
        marvel_base_context_diagnostic_phase=11;
        if(!marvel_boot_context_manager_owns_context(m,m->current_kind,m->current)||
           !o->tick_registered_context(o->ctx,m->current_kind,m->current,visit,dt))goto end;
        marvel_base_context_diagnostic_phase=12;
        if(!g.game_active&&g.have_local_host&&!o->source_pause_current_context(o->ctx))goto end;
    }
    marvel_base_context_diagnostic_phase=13;
    ok=o->tick_dlc_tail(o->ctx,dt);
end:
    if(ok)marvel_base_context_diagnostic_phase=100;
    m->ticking=false;return ok||fail(m);
}
