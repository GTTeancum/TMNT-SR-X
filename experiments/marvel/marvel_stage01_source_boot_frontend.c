#include "marvel_stage01_source_boot_frontend.h"
#include <math.h>
#include <string.h>
static bool fields(void*ctx,const MarvelCookedGlobalField*f){
    MarvelSourceBootFrontendFields*b=ctx;unsigned bit=0;MarvelCookedBytes*dst=NULL;
    if(f->list||strcmp(f->owner,"GameSettings"))return true;
    if(!strcmp(f->name,"GameContextEntryPoint")){bit=1;dst=&b->entry;}
    else if(!strcmp(f->name,"GameContextLogo")){bit=2;dst=&b->logo;}
    else if(!strcmp(f->name,"GameContextMainMenu")){bit=4;dst=&b->main_menu;}
    else if(!strcmp(f->name,"OpeningVideoPath")){bit=8;dst=&b->opening_video;}
    else return true;
    if((b->found&bit)||f->kind!=MARVEL_GLOBAL_STRING||f->width!=1||f->index||f->wire_type.size||!f->u.text[0].size)return false;
    b->found|=bit;*dst=f->u.text[0];return true;
}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
bool marvel_source_boot_frontend_fields_read(MarvelCookedBytes b,MarvelSourceBootFrontendFields*out){
    if(!out||!b.data||!b.size)return false;
    MarvelSourceBootFrontendFields d={.source=b};MarvelCookedStage01Globals g={0};MarvelCookedGameSettingsOps op={.ctx=&d,.field=fields};
    if(marvel_cooked_game_settings_read(b,&op,&g,NULL)!=MARVEL_GAME_SETTINGS_OK||d.found!=15||!same(d.entry,d.logo)||
       !marvel_cooked_string_equals(d.entry,"Paris.Game.Menu.LogoScreen, Game, Version=1.0.0.987, Culture=neutral, PublicKeyToken=null")||
       !marvel_cooked_string_equals(d.main_menu,"Paris.Game.Menu.MainMenu, Game, Version=1.0.0.987, Culture=neutral, PublicKeyToken=null")||
       !marvel_cooked_string_equals(d.opening_video,"Videos\\MCI_IntroAnimation"))return false;
    d.ready=true;*out=d;return true;
}
/* Exact ordinary original LogoScreen..cctor source IL. No synthetic logo
 * asset or timing, no substitute audio. Frame/texture owner must provide
 * each actual exact source resource when reached. */
const MarvelSourceLogoInfo marvel_source_original_logos[3]={
 {"Animations\\Global\\Tribute\\Tribute","LogoScreen/TributeLogoSFX",{112,95},5,1,{255,255,255,255},true,false,true},
 {"Animations\\Global\\Dotemu\\Dotemu","LogoScreen/DotemuLogoSFX",{145,23},5,1,{255,255,255,255},true,false,true},
 {"Global\\Logos\\fmod-logo","",{0,0},2,1,{0,0,0,255},false,true,false}
};
static bool valid(const MarvelSourceBootFrontendOps*o,const MarvelSourceBootFrontendFields*f,MarvelSourceBootKind k,uint64_t id){
    return o&&f&&f->ready&&id&&o->owns_fields&&o->owns_context&&o->owns_fields(o->ctx,f)&&o->owns_context(o->ctx,k,id);
}
static bool logo_live(MarvelSourceLogoOwner*v){return v&&v->live&&!v->failed&&v->logo<3&&valid(v->ops,v->fields,MARVEL_BOOT_LOGO,v->context);}
static bool lfail(MarvelSourceLogoOwner*v){if(v)v->failed=true;return false;}
static bool load(MarvelSourceLogoOwner*v){
    const MarvelSourceBootFrontendOps*o=v->ops;const MarvelSourceLogoInfo*l=marvel_source_original_logos+v->logo;
    if(!o->clear_current_logo(o->ctx,v->context)||!o->load_logo(o->ctx,v->context,l,l->animated?0:-1))return false;
    v->started_sfx=false;v->remaining=l->duration;return true;
}
bool marvel_source_logo_enter(MarvelSourceLogoOwner*v,const MarvelSourceBootFrontendFields*f,const MarvelSourceBootFrontendOps*o,uint64_t id){
    if(!v||v->live||v->failed||!valid(o,f,MARVEL_BOOT_LOGO,id)||!o->context_init||!o->context_tick||!o->context_uninit||!o->display_shader||
       !o->clear_current_logo||!o->load_logo||!o->logo_animator_tick||!o->logo_sound_play||!o->logo_sound_stop||
       !o->read_context_fade||!o->fade_in||!o->fade_out||!o->save_loading||!o->someone_pressed||!o->switch_to_video)return lfail(v);
    *v=(MarvelSourceLogoOwner){.ops=o,.fields=f,.context=id,.live=true};
    /* LogoScreen.Init actual order. */
    return (o->context_init(o->ctx,id)&&o->display_shader(o->ctx,id,false)&&load(v)&&o->fade_in(o->ctx,id,1.f))||lfail(v);
}
bool marvel_source_logo_tick(MarvelSourceLogoOwner*v,float dt){
    if(!logo_live(v)||v->transition_requested||!isfinite(dt)||dt<0)return lfail(v);
    const MarvelSourceBootFrontendOps*o=v->ops;const MarvelSourceLogoInfo*l=marvel_source_original_logos+v->logo;
    unsigned fade;
    if(!o->context_tick(o->ctx,v->context,dt)||!o->read_context_fade(o->ctx,v->context,&fade))return lfail(v);
    if(fade==0){
        if(!v->started_sfx){
            /* Even empty source SoundID is original call: actual audio
             * owner proves no event, never fake play or skip known audio. */
            if(!o->logo_sound_play(o->ctx,v->context,l->sound,-1))return lfail(v);
            v->started_sfx=true;
        }
        if(!o->logo_animator_tick(o->ctx,v->context,dt))return lfail(v);
        if(v->remaining>0)v->remaining-=dt;
        bool skip=false;if(l->can_skip&&!o->someone_pressed(o->ctx,v->context,true,false,&skip))return lfail(v);
        bool end=v->remaining<=0.f;
        if(!end){bool loading;if(!o->save_loading(o->ctx,&loading))return lfail(v);end=!loading&&skip;}
        if(end){
            if(!o->logo_sound_stop(o->ctx,v->context,l->sound,true))return lfail(v);
            v->skipped_last=skip;
            float duration=skip?.1f:.5f;
            if(v->logo<2){if(!o->fade_out(o->ctx,v->context,duration,l->clear,true))return lfail(v);}
            else{
                if(!o->switch_to_video(o->ctx,v->context,v->fields->opening_video,v->fields->main_menu,duration,l->clear,false,true))return lfail(v);
                v->transition_requested=true;
            }
        }
    }else if(fade==1){
        if(v->logo>=2)return lfail(v); /* old context must now transition */
        ++v->logo;if(!load(v)||!o->fade_in(o->ctx,v->context,v->skipped_last?.3f:.5f))return lfail(v);
        v->skipped_last=false;
    }
    return true;
}
bool marvel_source_logo_retire(MarvelSourceLogoOwner*v){
    if(!logo_live(v)||!v->ops->context_uninit(v->ops->ctx,v->context)||!v->ops->display_shader(v->ops->ctx,v->context,true))return lfail(v);
    v->live=false;return true;
}
static bool vfail(MarvelSourceOpeningVideoOwner*v){if(v)v->failed=true;return false;}
static bool video_live(MarvelSourceOpeningVideoOwner*v){return v&&v->live&&!v->failed&&valid(v->ops,v->fields,MARVEL_BOOT_VIDEO,v->context);}
static bool mix(MarvelSourceOpeningVideoOwner*v,float scale,bool initialize){
    bool mute;float music,factor,app;const MarvelSourceBootFrontendOps*o=v->ops;
    if(!o->video_mix(o->ctx,&mute,&music,&factor,&app)||!isfinite(music)||!isfinite(factor)||!isfinite(app))return false;
    if(mute){if(!initialize)return true;return o->video_volume(o->ctx,v->context,0)&&o->video_muted(o->ctx,v->context,true);}
    return o->video_volume(o->ctx,v->context,scale*music*factor*app);
}
static bool change(MarvelSourceOpeningVideoOwner*v,MarvelSourceOpeningVideoPhase phase){
    const MarvelSourceBootFrontendOps*o=v->ops;const uint8_t black[4]={0,0,0,255};v->phase=phase;
    switch(phase){
    case MARVEL_VIDEO_IDLE:return o->video_fade_reset(o->ctx,v->context);
    case MARVEL_VIDEO_PLAYING:return mix(v,1.f,true)&&o->video_play(o->ctx,v->context);
    case MARVEL_VIDEO_SKIPPING:return o->video_fade_start(o->ctx,v->context,.5f);
    case MARVEL_VIDEO_DONE:
        if(!o->video_stop(o->ctx,v->context)||!o->switch_to_main(o->ctx,v->context,v->fields->main_menu,0.f,black,false,true))return false;
        v->transition_requested=true;return true;
    }
    return false;
}
bool marvel_source_opening_video_enter(MarvelSourceOpeningVideoOwner*v,const MarvelSourceBootFrontendFields*f,const MarvelSourceBootFrontendOps*o,uint64_t id){
    if(!v||v->live||v->failed||!valid(o,f,MARVEL_BOOT_VIDEO,id)||!o->context_init||!o->context_reset||!o->context_tick||!o->context_uninit||
       !o->display_shader||!o->video_create||!o->video_dispose||!o->video_sampler||!o->video_play||!o->video_stop||!o->video_state||
       !o->video_volume||!o->video_muted||!o->video_mix||!o->video_a_or_start||!o->video_fade_reset||!o->video_fade_tick||
       !o->video_fade_start||!o->video_fade_read||!o->switch_to_main)return vfail(v);
    *v=(MarvelSourceOpeningVideoOwner){.fields=f,.ops=o,.context=id,.live=true};
    /* Actual VideoContext.Init, actual Reset, StateIdle constructor. */
    unsigned state;
    return (o->context_init(o->ctx,id)&&o->display_shader(o->ctx,id,false)&&o->video_create(o->ctx,id,f->opening_video)&&
       o->context_reset(o->ctx,id)&&o->video_sampler(o->ctx,id,true)&&o->video_state(o->ctx,id,&state)&&
       (!state||o->video_stop(o->ctx,id))&&change(v,MARVEL_VIDEO_IDLE))||vfail(v);
}
bool marvel_source_opening_video_tick(MarvelSourceOpeningVideoOwner*v,float dt){
    if(!video_live(v)||v->transition_requested||!isfinite(dt)||dt<0)return vfail(v);
    const MarvelSourceBootFrontendOps*o=v->ops;
    if(!o->context_tick(o->ctx,v->context,dt)||!o->video_fade_tick(o->ctx,v->context,dt))return vfail(v);
    switch(v->phase){
    case MARVEL_VIDEO_IDLE:return change(v,MARVEL_VIDEO_PLAYING)||vfail(v);
    case MARVEL_VIDEO_PLAYING:{
        unsigned state;bool skip;
        if(!mix(v,1.f,false)||!o->video_state(o->ctx,v->context,&state))return vfail(v);
        /* Original Playing tick tests real stopped state, ChangeState Done,
         * then CheckSkip actual A/Start even on that same visit. */
        if(state==0&&!change(v,MARVEL_VIDEO_DONE))return vfail(v);
        if(!o->video_a_or_start(o->ctx,v->context,&skip))return vfail(v);
        if(skip&&!change(v,MARVEL_VIDEO_SKIPPING))return vfail(v);
        return true;
    }
    case MARVEL_VIDEO_SKIPPING:{
        unsigned state;float intensity;
        if(!o->video_fade_read(o->ctx,v->context,&state,&intensity)||!isfinite(intensity)||!mix(v,1.f-intensity,false))return vfail(v);
        if(state==1&&(!o->video_stop(o->ctx,v->context)||!change(v,MARVEL_VIDEO_DONE)))return vfail(v);
        return true;
    }
    case MARVEL_VIDEO_DONE:return true;
    }
    return vfail(v);
}
bool marvel_source_opening_video_retire(MarvelSourceOpeningVideoOwner*v){
    if(!video_live(v)||!v->ops->context_uninit(v->ops->ctx,v->context)||!v->ops->display_shader(v->ops->ctx,v->context,true)||
       !v->ops->video_sampler(v->ops->ctx,v->context,false)||!v->ops->video_dispose(v->ops->ctx,v->context))return vfail(v);
    v->live=false;return true;
}
