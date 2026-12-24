#include "marvel_stage01_native_boot_session.h"
#include "cooked_boot_settings.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01NativeBootSession*s){if(s)s->failed=true;return false;}
static bool global(MarvelStage01NativeBootSession*s){return s&&s->prepared&&!s->failed&&s->authority&&s->authority->owns_actual_global_boot(s->authority->ctx,s->fields,s->engine,s->generation);}
static bool current(MarvelStage01NativeBootSession*s,MarvelSourceBootKind k,uint64_t id){
    return global(s)&&s->kind==k&&s->context==id&&id&&s->context_ops->owns_context(s->context_ops->ctx,k,id);
}
static bool owns_fields(void*u,const MarvelSourceBootFrontendFields*f){MarvelStage01NativeBootSession*s=u;return global(s)&&s->fields==f&&s->context_ops->owns_fields(s->context_ops->ctx,f);}
static bool owns_context(void*u,MarvelSourceBootKind k,uint64_t id){return current(u,k,id);}
static bool owns_current(MarvelStage01NativeBootSession*s,uint64_t id){return s&&current(s,s->kind,id);}
#define FORWARD(name,member) static bool name(void*u,uint64_t id){MarvelStage01NativeBootSession*s=u;return owns_current(s,id)&&s->context_ops->member(s->context_ops->ctx,id);}
FORWARD(base_init,context_init)
FORWARD(base_reset,context_reset)
FORWARD(base_uninit,context_uninit)
#undef FORWARD
static bool base_tick(void*u,uint64_t id,float dt){
    MarvelStage01NativeBootSession*s=u;
    return owns_current(s,id)&&s->context_ops->context_tick(s->context_ops->ctx,id,dt)&&
        (s->kind!=MARVEL_BOOT_VIDEO||marvel_stage01_native_opening_video_tick(&s->video));
}
static bool shader(void*u,uint64_t id,bool b){MarvelStage01NativeBootSession*s=u;return owns_current(s,id)&&s->context_ops->display_shader(s->context_ops->ctx,id,b);}
static bool logo_clear(void*u,uint64_t id){MarvelStage01NativeBootSession*s=u;return current(s,MARVEL_BOOT_LOGO,id)&&marvel_stage01_native_logo_visual_clear(s->logo_visual,id);}
static bool logo_load(void*u,uint64_t id,const MarvelSourceLogoInfo*l,int a){MarvelStage01NativeBootSession*s=u;return current(s,MARVEL_BOOT_LOGO,id)&&marvel_stage01_native_logo_visual_load(s->logo_visual,id,l,a);}
static bool logo_tick(void*u,uint64_t id,float dt){MarvelStage01NativeBootSession*s=u;return current(s,MARVEL_BOOT_LOGO,id)&&marvel_stage01_native_logo_visual_tick(s->logo_visual,id,dt);}
static bool logo_sound_play(void*u,uint64_t id,const char*key,int32_t instance){
    MarvelStage01NativeBootSession*s=u;if(!current(s,MARVEL_BOOT_LOGO,id)||s->logo_sound_in_flight||!key||
        strcmp(key,marvel_source_original_logos[s->logo.logo].sound)||instance!=-1)return false;
    s->logo_sound=key;s->logo_sound_playing=true;s->logo_sound_in_flight=true;
    bool ok=s->context_ops->logo_sound_play(s->context_ops->ctx,id,key,instance);s->logo_sound_in_flight=false;return ok;
}
static bool logo_sound_stop(void*u,uint64_t id,const char*key,bool fade){
    MarvelStage01NativeBootSession*s=u;if(!current(s,MARVEL_BOOT_LOGO,id)||s->logo_sound_in_flight||!key||
        strcmp(key,marvel_source_original_logos[s->logo.logo].sound)||!fade)return false;
    s->logo_sound=key;s->logo_sound_playing=false;s->logo_sound_in_flight=true;
    bool ok=s->context_ops->logo_sound_stop(s->context_ops->ctx,id,key,fade);s->logo_sound_in_flight=false;return ok;
}
static bool context_fade(void*u,uint64_t id,unsigned*out){MarvelStage01NativeBootSession*s=u;return owns_current(s,id)&&s->context_ops->read_context_fade(s->context_ops->ctx,id,out);}
static bool fade_in(void*u,uint64_t id,float d){MarvelStage01NativeBootSession*s=u;return owns_current(s,id)&&s->context_ops->fade_in(s->context_ops->ctx,id,d);}
static bool fade_out(void*u,uint64_t id,float d,const uint8_t c[4],bool music){MarvelStage01NativeBootSession*s=u;return owns_current(s,id)&&s->context_ops->fade_out(s->context_ops->ctx,id,d,c,music);}
static bool save_loading(void*u,bool*out){MarvelStage01NativeBootSession*s=u;return global(s)&&s->context_ops->save_loading(s->context_ops->ctx,out);}
static bool pressed(void*u,uint64_t id,bool a,bool b,bool*out){MarvelStage01NativeBootSession*s=u;return current(s,MARVEL_BOOT_LOGO,id)&&s->context_ops->someone_pressed(s->context_ops->ctx,id,a,b,out);}
static bool switch_video(void*u,uint64_t id,MarvelCookedBytes key,MarvelCookedBytes after,float d,const uint8_t c[4],bool flag,bool music){
    MarvelStage01NativeBootSession*s=u;return current(s,MARVEL_BOOT_LOGO,id)&&key.data==s->fields->opening_video.data&&after.data==s->fields->main_menu.data&&
       s->context_ops->switch_to_video(s->context_ops->ctx,id,key,after,d,c,flag,music);
}
static bool switch_main(void*u,uint64_t id,MarvelCookedBytes key,float d,const uint8_t c[4],bool flag,bool music){
    MarvelStage01NativeBootSession*s=u;return current(s,MARVEL_BOOT_VIDEO,id)&&key.data==s->fields->main_menu.data&&
       s->context_ops->switch_to_main(s->context_ops->ctx,id,key,d,c,flag,music);
}
static bool video_create(void*u,uint64_t id,MarvelCookedBytes key){
    MarvelStage01NativeBootSession*s=u;
    return current(s,MARVEL_BOOT_VIDEO,id)&&key.data==s->fields->opening_video.data&&
       marvel_stage01_native_opening_video_create(&s->video,s->video_source,s->video_ops,s->audio_endpoint,s->video_audio_ops,id);
}
static bool video_sampler(void*u,uint64_t id,bool b){MarvelStage01NativeBootSession*s=u;return current(s,MARVEL_BOOT_VIDEO,id)&&s->context_ops->video_sampler(s->context_ops->ctx,id,b);}
static bool video_state(void*u,uint64_t id,unsigned*out){MarvelStage01NativeBootSession*s=u;return current(s,MARVEL_BOOT_VIDEO,id)&&marvel_stage01_native_opening_video_state(&s->video,out);}
static bool video_gain(void*u,uint64_t id,float g){
    MarvelStage01NativeBootSession*s=u;if(!current(s,MARVEL_BOOT_VIDEO,id)||s->media_call)return false;
    s->media_call=1;s->media_gain=g;bool ok=marvel_stage01_native_opening_video_volume(&s->video,g);s->media_call=0;return ok;
}
static bool video_mute(void*u,uint64_t id,bool b){
    MarvelStage01NativeBootSession*s=u;if(!current(s,MARVEL_BOOT_VIDEO,id)||s->media_call)return false;
    s->media_call=2;s->media_mute=b;bool ok=marvel_stage01_native_opening_video_muted(&s->video,b);s->media_call=0;return ok;
}
#define MEDIA(name,n,fn) static bool name(void*u,uint64_t id){MarvelStage01NativeBootSession*s=u; if(!current(s,MARVEL_BOOT_VIDEO,id)||s->media_call)return false; s->media_call=n;bool ok=fn(&s->video);s->media_call=0;return ok;}
MEDIA(video_play,3,marvel_stage01_native_opening_video_play)
MEDIA(video_stop,4,marvel_stage01_native_opening_video_stop)
MEDIA(video_dispose,5,marvel_stage01_native_opening_video_dispose)
#undef MEDIA
static bool video_mix(void*u,bool*m,float*music,float*factor,float*app){
    MarvelStage01NativeBootSession*s=u;return global(s)&&s->context_ops->video_mix(s->context_ops->ctx,m,music,factor,app)&&*factor==s->video_factor;
}
static bool video_a_or_start(void*u,uint64_t id,bool*out){MarvelStage01NativeBootSession*s=u;return current(s,MARVEL_BOOT_VIDEO,id)&&s->context_ops->video_a_or_start(s->context_ops->ctx,id,out);}
static bool video_fade_reset(void*u,uint64_t id){MarvelStage01NativeBootSession*s=u;if(!current(s,MARVEL_BOOT_VIDEO,id))return false;marvel_ny_cut_fade_reset(&s->video_fade);return true;}
static bool video_fade_tick(void*u,uint64_t id,float dt){MarvelStage01NativeBootSession*s=u;return current(s,MARVEL_BOOT_VIDEO,id)&&marvel_ny_cut_fade_tick(&s->video_fade,dt);}
static bool video_fade_start(void*u,uint64_t id,float duration){MarvelStage01NativeBootSession*s=u;const uint8_t black[4]={0,0,0,255};return current(s,MARVEL_BOOT_VIDEO,id)&&marvel_ny_cut_fade_request(&s->video_fade,true,duration,black);}
static bool video_fade_read(void*u,uint64_t id,unsigned*state,float*intensity){MarvelStage01NativeBootSession*s=u;if(!current(s,MARVEL_BOOT_VIDEO,id)||!state||!intensity)return false;*state=s->video_fade.state;*intensity=marvel_ny_cut_fade_intensity(&s->video_fade);return true;}
bool marvel_stage01_native_boot_session_prepare(MarvelStage01NativeBootSession*s,
    const MarvelStage01NativeBootAuthority*a,const MarvelSourceBootFrontendOps*o,
    const MarvelSourceBootFrontendFields*f,MarvelCookedBytes engine,uint64_t generation){
    float factor=0;
    if(!s||s->prepared||s->failed||!a||!a->owns_actual_global_boot||!a->owns_initial_logo_entry||!a->owns_reached_transition||
       !a->owns_actual_tick||!a->draw_original_context_base||!a->enter_actual_main_menu||!o||!o->owns_fields||!o->owns_context||!o->context_init||!o->context_reset||
       !o->context_tick||!o->context_uninit||!o->display_shader||!o->logo_sound_play||!o->logo_sound_stop||!o->read_context_fade||
       !o->fade_in||!o->fade_out||!o->save_loading||!o->someone_pressed||!o->switch_to_video||!o->switch_to_main||!o->video_sampler||
       !o->video_mix||!o->video_a_or_start||!f||!f->ready||!generation||!a->owns_actual_global_boot(a->ctx,f,engine,generation)||
       !marvel_cooked_boot_engine_video_volume_factor(engine,&factor,NULL))return fail(s);
    s->authority=a;s->context_ops=o;s->fields=f;s->engine=engine;s->generation=generation;s->video_factor=factor;s->prepared=true;
    s->source_ops=(MarvelSourceBootFrontendOps){.ctx=s,.owns_fields=owns_fields,.owns_context=owns_context,.context_init=base_init,
        .context_reset=base_reset,.context_tick=base_tick,.context_uninit=base_uninit,.display_shader=shader,.clear_current_logo=logo_clear,
        .load_logo=logo_load,.logo_animator_tick=logo_tick,.logo_sound_play=logo_sound_play,.logo_sound_stop=logo_sound_stop,
        .read_context_fade=context_fade,.fade_in=fade_in,.fade_out=fade_out,.save_loading=save_loading,.someone_pressed=pressed,
        .switch_to_video=switch_video,.switch_to_main=switch_main,.video_create=video_create,.video_dispose=video_dispose,
        .video_sampler=video_sampler,.video_play=video_play,.video_stop=video_stop,.video_state=video_state,.video_volume=video_gain,
        .video_muted=video_mute,.video_mix=video_mix,.video_a_or_start=video_a_or_start,.video_fade_reset=video_fade_reset,
        .video_fade_tick=video_fade_tick,.video_fade_start=video_fade_start,.video_fade_read=video_fade_read};
    return true;
}
bool marvel_stage01_native_boot_session_enter_logo(MarvelStage01NativeBootSession*s,MarvelStage01NativeLogoVisual*v,uint64_t id,uint64_t ticket){
    if(!global(s)||s->context||!v||!v->prepared||v->context!=id||!id||!ticket||
       !s->authority->owns_initial_logo_entry(s->authority->ctx,id,ticket))return fail(s);
    s->kind=MARVEL_BOOT_LOGO;s->context=s->logo_context=id;s->logo_visual=v;
    return marvel_source_logo_enter(&s->logo,s->fields,&s->source_ops,id)||fail(s);
}
bool marvel_stage01_native_boot_session_tick(MarvelStage01NativeBootSession*s,uint64_t visit,float dt){
    if(!global(s)||!visit||visit<=s->last_visit||!isfinite(dt)||dt<0||!owns_current(s,s->context)||
       !s->authority->owns_actual_tick(s->authority->ctx,s->context,visit,dt)||s->main_entered)return fail(s);
    s->last_visit=visit;
    if(s->kind==MARVEL_BOOT_LOGO&&!s->logo_retired)return marvel_source_logo_tick(&s->logo,dt)||fail(s);
    if(s->kind==MARVEL_BOOT_VIDEO&&!s->video_retired)return marvel_source_opening_video_tick(&s->opening,dt)||fail(s);
    return fail(s);
}
bool marvel_stage01_native_boot_session_draw(MarvelStage01NativeBootSession*s)
{
    if(!global(s)||!owns_current(s,s->context)||s->main_entered)return fail(s);
    const uint8_t black[4]={0,0,0,255};
    if(s->kind==MARVEL_BOOT_LOGO&&!s->logo_retired&&s->logo.logo<3){
        const MarvelSourceLogoInfo*l=marvel_source_original_logos+s->logo.logo;
        return (s->authority->draw_original_context_base(s->authority->ctx,s->context,l->clear)&&
            marvel_stage01_native_logo_visual_draw(s->logo_visual,s->context))||fail(s);
    }
    if(s->kind==MARVEL_BOOT_VIDEO&&!s->video_retired){
        if(!s->authority->draw_original_context_base(s->authority->ctx,s->context,black)||
            !marvel_stage01_native_opening_video_draw(&s->video))return fail(s);
        /* VideoContext.Render ColorFadeFX only while actual native player
         * is Playing and FadeState !=0 with source nonzero alpha. Source
         * ColorFadeFX.GetCurrentColor uses source FromNonPremultiplied.
         * This source video fade is always original Black. */
        unsigned state;
        if(!marvel_stage01_native_opening_video_state(&s->video,&state))return fail(s);
        if(state==1&&s->video_fade.state&&s->video_fade.rgba[3]){
            float w,h,t=marvel_ny_cut_fade_intensity(&s->video_fade);
            if(!s->video_ops->owns_current_render(s->video_ops->ctx,s->context,&w,&h)||!isfinite(t)||t<0||t>1||
                s->video_fade.rgba[0]||s->video_fade.rgba[1]||s->video_fade.rgba[2])return fail(s);
            unsigned a=(unsigned)(t*((float)s->video_fade.rgba[3]/255.f)*255.f);
            if(a>255||!C2D_DrawRectSolid(0,0,0,w,h,C2D_Color32(0,0,0,a)))return fail(s);
        }
        return true;
    }
    return fail(s);
}
bool marvel_stage01_native_boot_session_retire_logo(MarvelStage01NativeBootSession*s){
    if(!current(s,MARVEL_BOOT_LOGO,s?s->context:0)||s->logo_retired||!s->logo.transition_requested||
       !marvel_stage01_native_logo_visual_retire(s->logo_visual,s->context)||!marvel_source_logo_retire(&s->logo))return fail(s);
    s->logo_retired=true;return true;
}
bool marvel_stage01_native_boot_session_enter_video(MarvelStage01NativeBootSession*s,const MarvelStage01OriginalVideoSourceLease*v,
    const MarvelStage01NativeOpeningVideoOps*o,MarvelOriginalFrontendAudio*a,const MarvelOriginalVideoAudioOps*audio,uint64_t id,uint64_t ticket){
    if(!global(s)||!s->logo_retired||!s->logo.transition_requested||s->kind!=MARVEL_BOOT_LOGO||!id||id==s->logo_context||!ticket||
       !v||!v->verified||v->failed||v->generation!=s->generation||!o||!a||!audio||
       !s->authority->owns_reached_transition(s->authority->ctx,MARVEL_BOOT_LOGO,s->logo_context,MARVEL_BOOT_VIDEO,id,ticket))return fail(s);
    s->kind=MARVEL_BOOT_VIDEO;s->context=s->video_context=id;s->video_source=v;s->video_ops=o;s->audio_endpoint=a;s->video_audio_ops=audio;
    return marvel_source_opening_video_enter(&s->opening,s->fields,&s->source_ops,id)||fail(s);
}
bool marvel_stage01_native_boot_session_retire_video(MarvelStage01NativeBootSession*s){
    if(!current(s,MARVEL_BOOT_VIDEO,s?s->context:0)||s->video_retired||!s->opening.transition_requested||
       !marvel_source_opening_video_retire(&s->opening))return fail(s);
    s->video_retired=true;return true;
}
bool marvel_stage01_native_boot_session_enter_main(MarvelStage01NativeBootSession*s,uint64_t id,uint64_t ticket){
    if(!global(s)||!s->video_retired||!s->opening.transition_requested||s->kind!=MARVEL_BOOT_VIDEO||!id||id==s->video_context||!ticket||
       !s->authority->owns_reached_transition(s->authority->ctx,MARVEL_BOOT_VIDEO,s->video_context,MARVEL_BOOT_MAIN,id,ticket))return fail(s);
    s->kind=MARVEL_BOOT_MAIN;s->context=id;
    if(!current(s,MARVEL_BOOT_MAIN,id)||!s->authority->enter_actual_main_menu(s->authority->ctx,id,ticket,s->fields->main_menu))return fail(s);
    s->main_entered=true;return true;
}
