#include "marvel_stage01_native_boot_audio_bridge.h"
#include <math.h>
#include <string.h>
static bool live(MarvelStage01NativeBootAudioBridge*b){
    return b&&b->prepared&&!b->failed&&b->session&&b->endpoint&&b->generation&&b->order&&
        marvel_original_frontend_audio_shared_endpoint(b->endpoint,b->generation)&&
        b->session->prepared&&!b->session->failed&&b->session->generation==b->generation&&
        b->session->authority&&b->session->authority->owns_actual_global_boot(b->session->authority->ctx,b->session->fields,b->session->engine,b->generation);
}
static bool fail(MarvelStage01NativeBootAudioBridge*b){if(b)b->failed=true;return false;}
static bool current(MarvelStage01NativeBootAudioBridge*b,MarvelSourceBootKind k,uint64_t id){
    return live(b)&&id&&b->session->kind==k&&b->session->context==id&&b->session->context_ops&&
        b->session->context_ops->owns_context(b->session->context_ops->ctx,k,id);
}
static bool logo(MarvelStage01NativeBootAudioBridge*b,uint64_t id,const char*key,bool stop){
    MarvelStage01NativeBootSession*s=b?b->session:NULL;
    return current(b,MARVEL_BOOT_LOGO,id)&&s->logo.live&&!s->logo.failed&&s->logo.logo<3&&s->logo_sound_in_flight&&
        key&&s->logo_sound&&!strcmp(key,s->logo_sound)&&!strcmp(key,marvel_source_original_logos[s->logo.logo].sound)&&
        s->logo_sound_playing!=stop;
}
bool marvel_stage01_native_boot_audio_reached_logo(void*u,uint64_t id,const char*key,bool stop,int32_t player,bool fade,int32_t source){
    MarvelStage01NativeBootAudioBridge*b=u;int32_t original,handle;
    return logo(b,id,key,stop)&&player==-1&&fade==stop&&
        marvel_original_logo_source_index(b->order,key,&original,&handle)&&source==original;
}
bool marvel_stage01_native_boot_audio_logo_play(void*u,uint64_t id,const char*key,int32_t player){
    MarvelStage01NativeBootAudioBridge*b=u;
    return (logo(b,id,key,false)&&player==-1&&marvel_original_frontend_audio_logo_play(b->endpoint,b->order,id,key,player))||fail(b);
}
bool marvel_stage01_native_boot_audio_logo_stop(void*u,uint64_t id,const char*key,bool fade){
    MarvelStage01NativeBootAudioBridge*b=u;
    return (logo(b,id,key,true)&&fade&&marvel_original_frontend_audio_logo_stop(b->endpoint,b->order,id,key,fade))||fail(b);
}
static bool video(MarvelStage01NativeBootAudioBridge*b,uint64_t id){
    return current(b,MARVEL_BOOT_VIDEO,id)&&b->video_proof&&b->video_proof->source.verified&&
        b->session->video_source==&b->video_proof->source&&b->session->opening.live&&!b->session->opening.failed;
}
static bool owns_video(void*u,uint64_t id,const MarvelOriginalPcmProof*p){
    MarvelStage01NativeBootAudioBridge*b=u;return video(b,id)&&marvel_stage01_opening_video_proof_owns_audio(b->video_proof,p);
}
static bool verify(void*u,uint64_t id,const MarvelOriginalPcmProof*p,FILE*f){
    MarvelStage01NativeBootAudioBridge*b=u;return owns_video(b,id,p)&&b->session->media_call==3&&
        marvel_stage01_opening_video_proof_verify_audio(b->video_proof,p,f);
}
static bool gain(void*u,uint64_t id,float g){
    MarvelStage01NativeBootAudioBridge*b=u;return video(b,id)&&b->session->media_call==1&&isfinite(g)&&g==b->session->media_gain;
}
static bool mute(void*u,uint64_t id,bool v){
    MarvelStage01NativeBootAudioBridge*b=u;return video(b,id)&&b->session->media_call==2&&v==b->session->media_mute;
}
static bool play(void*u,uint64_t id){
    MarvelStage01NativeBootAudioBridge*b=u;return video(b,id)&&b->session->media_call==3&&b->session->opening.phase==MARVEL_VIDEO_PLAYING;
}
static bool stop(void*u,uint64_t id,bool natural){
    MarvelStage01NativeBootAudioBridge*b=u;
    return video(b,id)&&b->session->media_call==4&&natural==b->session->video.natural_end&&
        (b->session->opening.phase==MARVEL_VIDEO_DONE||b->session->opening.phase==MARVEL_VIDEO_SKIPPING);
}
static bool dispose(void*u,uint64_t id){
    MarvelStage01NativeBootAudioBridge*b=u;return video(b,id)&&b->session->media_call==5&&b->session->opening.transition_requested;
}
bool marvel_stage01_native_boot_audio_prepare(MarvelStage01NativeBootAudioBridge*b,MarvelStage01NativeBootSession*s,
    MarvelOriginalFrontendAudio*a,const MarvelOriginalLogoOrder*o,uint64_t gen){
    if(!b||b->prepared||b->failed||!s||!a||!o||!gen||!marvel_original_frontend_audio_shared_endpoint(a,gen)||
       o->catalog!=a->catalog)return false;
    *b=(MarvelStage01NativeBootAudioBridge){.session=s,.endpoint=a,.order=o,.generation=gen,.prepared=true};
    b->video_ops=(MarvelOriginalVideoAudioOps){.ctx=b,.owns_video_context=owns_video,.verify_original_track=verify,
        .owns_actual_gain=gain,.owns_actual_mute=mute,.reached_actual_play=play,.reached_actual_stop=stop,.reached_actual_dispose=dispose};
    return true;
}
bool marvel_stage01_native_boot_audio_bind_video(MarvelStage01NativeBootAudioBridge*b,const MarvelStage01OpeningVideoProofOwner*o){
    if(!live(b)||b->video_proof||!o||!o->prepared||o->failed||!o->source.verified||o->source.failed||
       o->source.generation!=b->generation||o->source.proof!=&o->proof)return fail(b);
    b->video_proof=o;return true;
}
