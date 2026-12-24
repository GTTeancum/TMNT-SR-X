#include "marvel_original_audio_manager.h"
#include <math.h>
#include <string.h>

static MarvelOriginalAudioManager*active;
static bool fail(MarvelOriginalAudioManager*m){if(m)m->failed=true;return false;}
static bool live(const MarvelOriginalAudioManager*m){return m&&m->started&&!m->failed&&m->catalog&&m->catalog->accepted&&
    m->ops&&m->ops->owns_manager&&m->ops->owns_manager(m->ops->ctx,m)&&(!m->shared_endpoint||(m->ops->owns_shared_endpoint&&m->ops->owns_shared_endpoint(m->ops->ctx,m->catalog->generation)));}
bool marvel_original_audio_manager_ready(void*m){return live(m);}
static MarvelOriginalAudioState*state(MarvelOriginalAudioManager*m,int32_t h)
{
    MarvelOriginalAudioEvent e;
    if(!live(m)||!marvel_original_audio_event_by_handle(m->catalog,h,&e)||!e.plan||
       (m->single_source_handle?h!=m->single_source_handle:e.plan>m->count))return NULL;
    MarvelOriginalAudioState*s=m->states+(m->single_source_handle?0:e.plan-1);
    return s->configured&&s->event.handle==h&&!memcmp(e.guid,s->event.guid,16)?s:NULL;
}
static bool route(MarvelOriginalAudioManager*m,MarvelOriginalAudioState*s)
{return s&&(!(s->plan.automation&1)||m->ops->transform_source_pcm)&&m->ops->owns_event_route(m->ops->ctx,&s->event,&s->plan);}
static bool owns_channel(void*ctx,uint64_t gen,int ch)
{
    MarvelOriginalAudioState*s=ctx;MarvelOriginalAudioManager*m=s?s->manager:NULL;
    return m&&m->started&&m->catalog->generation==gen&&s->channel==ch&&m->ops->owns_voice(m->ops->ctx,gen,ch);
}
static bool verify_file(void*ctx,const MarvelOriginalPcmProof*p,FILE*f)
{
    MarvelOriginalAudioState*s=ctx;return s&&p==&s->variant.pcm&&f&&route(s->manager,s)&&
        p->source_generation==s->manager->catalog->generation&&p->key==s->variant.key;
}
static bool transform(void*ctx,const MarvelOriginalPcmProof*p,uint32_t first,uint8_t*pcm,uint32_t frames,unsigned channels)
{
    MarvelOriginalAudioState*s=ctx;MarvelOriginalAudioManager*m=s?s->manager:NULL;
    if(!s||!m||p!=&s->variant.pcm||!route(m,s))return false;
    if(!(s->plan.automation&1))return true;
    return m->ops->transform_source_pcm&&m->ops->transform_source_pcm(m->ops->ctx,&s->event,&s->plan,&s->variant,first,pcm,frames,channels);
}
static bool gain(MarvelOriginalAudioManager*m,MarvelOriginalAudioState*s,float*l,float*r)
{
    if(!route(m,s)||!m->ops->read_live_mix(m->ops->ctx,&s->event,&s->plan,&s->variant,&s->stream,s->release_remaining,s->release_total,l,r)||
       !isfinite(*l)||!isfinite(*r)||*l<0||*r<0)return false;
    float k=powf(10.f,(s->plan.static_db+s->variant.volume_db)/20.f);
    *l*=k;*r*=k;
    return isfinite(*l)&&isfinite(*r)&&*l<=8&&*r<=8;
}
static bool init_manager(MarvelOriginalAudioManager*m,const MarvelOriginalAudioCatalog*c,
    const MarvelOriginalAudioManagerOps*ops,MarvelOriginalAudioState*states,size_t cap,bool shared,int32_t single)
{
    if(!m||m->started||!c||!c->accepted||!ops||!states||single<0||
       cap<(single?1u:c->plan_count)||!ops->owns_manager||
       !ops->owns_event_route||!ops->random_index||!ops->game_random_unit||!ops->resolve_source_modulation||
       !ops->read_live_mix||!ops->begin_stop||!ops->before_start||!ops->after_start||
       !ops->claim_voice||!ops->owns_voice||!ops->release_voice||(shared&&(!ops->owns_shared_endpoint||!ops->owns_shared_endpoint(ops->ctx,c->generation))))return false;
    if(single){
        MarvelOriginalAudioEvent e;if(!shared||!marvel_original_audio_event_by_handle(c,single,&e)||!e.plan||(e.kind&1))return false;
    }
    size_t count=single?1u:c->plan_count;
    memset(states,0,count*sizeof*states);*m=(MarvelOriginalAudioManager){.catalog=c,.ops=ops,.states=states,.capacity=cap,
        .count=count,.current_music=-1,.single_source_handle=single,.shared_endpoint=shared};
    for(size_t i=0;i<c->event_count;i++){MarvelOriginalAudioEvent e;
        if(!marvel_original_audio_event_by_handle(c,(int32_t)i+1,&e))return fail(m);
        if(e.plan&&(!single||e.handle==single)){MarvelOriginalAudioState*s=states+(single?0:e.plan-1);
            if(s->configured||!marvel_original_audio_read_plan(c,&e,&s->plan))return fail(m);
            s->event=e;s->manager=m;s->configured=true;s->channel=s->last_variant=-1;
            s->pcm_ops=(MarvelOriginalPcmOps){.ctx=s,.verify_actual_file=verify_file,.owns_channel=owns_channel,.transform_pcm=transform};}
    }
    for(size_t i=0;i<m->count;i++)if(!states[i].configured)return fail(m);
    if(!shared&&ndspInit()!=0)return fail(m);m->started=true;
    if(!live(m)){if(!shared)ndspExit();m->started=false;return fail(m);}
    return true;
}
bool marvel_original_audio_manager_init(MarvelOriginalAudioManager*m,const MarvelOriginalAudioCatalog*c,
    const MarvelOriginalAudioManagerOps*ops,MarvelOriginalAudioState*s,size_t n)
{return init_manager(m,c,ops,s,n,false,0);}
bool marvel_original_audio_manager_init_shared(MarvelOriginalAudioManager*m,const MarvelOriginalAudioCatalog*c,
    const MarvelOriginalAudioManagerOps*ops,MarvelOriginalAudioState*s,size_t n)
{return init_manager(m,c,ops,s,n,true,0);}
bool marvel_original_audio_manager_init_shared_event(MarvelOriginalAudioManager*m,const MarvelOriginalAudioCatalog*c,
    const MarvelOriginalAudioManagerOps*ops,MarvelOriginalAudioState*s,size_t n,int32_t handle)
{return handle>0&&init_manager(m,c,ops,s,n,true,handle);}
bool marvel_original_audio_sound_index(void*ctx,MarvelCookedBytes name,int32_t*out)
{
    MarvelOriginalAudioManager*m=ctx;
    return live(m)&&marvel_original_audio_find_event(m->catalog,name,false,out);
}
bool marvel_original_audio_sound_ready(MarvelOriginalAudioManager*m,MarvelCookedBytes name)
{
    int32_t h;if(!marvel_original_audio_sound_index(m,name,&h))return false;
    return h>0&&route(m,state(m,h));
}
bool marvel_original_audio_sound_looped(void*ctx,MarvelCookedBytes name,bool*out)
{
    MarvelOriginalAudioManager*m=ctx;int32_t h;
    if(!out||!marvel_original_audio_sound_index(m,name,&h))return false;
    if(h<0){*out=false;return true;}
    MarvelOriginalAudioState*s=state(m,h);if(!route(m,s))return false;
    *out=s->plan.loop_kind!=0;return true;
}
static bool choose(MarvelOriginalAudioManager*m,MarvelOriginalAudioState*s,unsigned*out)
{
    unsigned count=s->plan.variants;
    if(s->plan.selection==0){*out=0;return count==1;}
    if(s->plan.selection!=2||count<2||count>16)return false;
    /* Source equal-weight SmartRandom = shuffle without a recent repeat.
     * Source-observable selection semantics; not an assertion of the exact
     * proprietary FMOD random sequence. Separate actual audio RNG owner. */
    uint32_t mask=(1u<<count)-1,eligible=mask&~s->played_mask;
    if(!eligible){s->played_mask=0;eligible=mask;if(s->last_variant>=0)eligible&=~(1u<<s->last_variant);}
    unsigned n=0;for(unsigned i=0;i<count;i++)if(eligible&(1u<<i))n++;
    unsigned pick=0;if(!n||!m->ops->random_index(m->ops->ctx,n-1,&pick)||pick>=n)return false;
    for(unsigned i=0;i<count;i++)if(eligible&(1u<<i)){if(!pick){*out=i;s->played_mask|=1u<<i;s->last_variant=(int)i;return true;}pick--;}
    return false;
}
static bool close_state(MarvelOriginalAudioManager*m,MarvelOriginalAudioState*s)
{
    if(s->channel>=0){
        if(!owns_channel(s,m->catalog->generation,s->channel))return false;
        marvel_original_pcm_close(&s->stream);
        if(marvel_original_pcm_source_live(&s->stream))return false;
        m->ops->release_voice(m->ops->ctx,m->catalog->generation,s->channel);
    }
    s->channel=-1;s->playing=s->stopping=false;s->renewed=false;s->release_remaining=s->release_total=0;return true;
}
static bool stop_state(MarvelOriginalAudioManager*m,MarvelOriginalAudioState*s,bool fade,float requested)
{
    if(!s||!s->playing)return true;
    float release=0;
    if(!route(m,s)||!m->ops->begin_stop(m->ops->ctx,&s->event,&s->plan,fade,requested,&release)||
       !isfinite(release)||release<0||(!fade&&release!=0))return false;
    if(release==0)return close_state(m,s);
    s->stopping=true;s->release_remaining=s->release_total=release;return true;
}
static bool play(MarvelOriginalAudioManager*m,MarvelOriginalAudioState*s,int32_t player)
{
    if(!route(m,s))return fail(m);
    if(s->cooldown>0)return true;
    if(s->event.chance<1){float r;if(!m->ops->game_random_unit(m->ops->ctx,&r)||!isfinite(r)||r<0||r>1)return fail(m);
        if(r>s->event.chance)return true;}
    if(s->plan.loop_kind&&s->playing&&!s->stopping){s->renewed=true;return true;}
    if(s->playing&&!close_state(m,s))return fail(m);
    unsigned variant;if(!choose(m,s,&variant)||
       !marvel_original_audio_read_variant(m->catalog,&s->event,&s->plan,variant,&s->variant))return fail(m);
    uint32_t first=s->variant.first;float semitones=s->variant.pitch;
    if(((s->plan.automation&6)&&!m->ops->resolve_source_modulation(m->ops->ctx,&s->event,&s->plan,&s->variant,&first,&semitones))||
       first<s->variant.first||first>=s->variant.end||!isfinite(semitones)||
       (!(s->plan.automation&2)&&first!=s->variant.first)||(!(s->plan.automation&4)&&semitones!=s->variant.pitch))return fail(m);
    float rate=(float)s->variant.pcm.sample_rate*powf(2.f,semitones/12.f),left=0,right=0;
    if(!gain(m,s,&left,&right)||!m->ops->before_start(m->ops->ctx,&s->event,player)||
       !m->ops->claim_voice(m->ops->ctx,m->catalog->generation,&s->channel)||s->channel<2||s->channel>=24||
       !owns_channel(s,m->catalog->generation,s->channel))return fail(m);
    uint32_t loop_first=s->plan.loop_kind==2?s->plan.loop_first:s->variant.first;
    uint32_t event_end=s->plan.loop_kind==2?s->variant.first+s->plan.timeline_end:s->variant.end;
    if(!marvel_original_pcm_open_timeline(&s->stream,&s->variant.pcm,&s->pcm_ops,s->channel,first,s->variant.end,event_end,
       s->plan.loop_kind!=0,s->plan.loop_kind?loop_first:0,rate,left,right)){(void)close_state(m,s);return fail(m);}
    s->playing=s->renewed=true;s->cooldown=s->event.cooldown;
    uint32_t duration=s->plan.timeline_end?s->plan.timeline_end:s->variant.end-s->variant.first;
    if(!m->ops->after_start(m->ops->ctx,&s->event,&s->plan,player,duration))return fail(m);
    return true;
}
bool marvel_original_audio_play_index(void*ctx,int32_t h,int32_t player)
{
    MarvelOriginalAudioManager*m=ctx;if(!live(m))return false;if(h<0)return true;
    MarvelOriginalAudioState*s=state(m,h);return s&&!(s->event.kind&1)?play(m,s,player):fail(m);
}
bool marvel_original_audio_play_sound(void*ctx,MarvelCookedBytes name,int32_t player)
{int32_t h;return marvel_original_audio_sound_index(ctx,name,&h)&&marvel_original_audio_play_index(ctx,h,player);}
bool marvel_original_audio_play_loop(void*ctx,int32_t h)
{MarvelOriginalAudioManager*m=ctx;MarvelOriginalAudioState*s=state(m,h);return s&&s->plan.loop_kind&&!(s->event.kind&1)?play(m,s,-1):fail(m);}
bool marvel_original_audio_index_playing(void*ctx,int32_t h,bool*out)
{
    MarvelOriginalAudioManager*m=ctx;if(!live(m)||!out)return false;
    if(h<0){*out=false;return true;}
    MarvelOriginalAudioState*s=state(m,h);if(!route(m,s))return false;
    if(!s->playing||s->stopping){*out=false;return true;}
    return marvel_original_pcm_is_playing(&s->stream,out);
}
bool marvel_original_audio_sound_playing(void*ctx,MarvelCookedBytes n,bool*out)
{int32_t h;return marvel_original_audio_sound_index(ctx,n,&h)&&marvel_original_audio_index_playing(ctx,h,out);}
static bool music_find(MarvelOriginalAudioManager*m,MarvelCookedBytes name,int32_t*out)
{
    if(!live(m)||!name.data||!out)return false;
    if(name.size>=3&&!memcmp(name.data,"MUS",3))return marvel_original_audio_find_event(m->catalog,name,true,out);
    /* Original PlayMusic uses EndsWith("/"+name), reject ambiguity rather
     * than guess an original runtime enumeration order. */
    *out=-1;for(size_t i=0;i<m->catalog->event_count;i++){
        MarvelOriginalAudioEvent e;if(!marvel_original_audio_event_by_handle(m->catalog,(int32_t)i+1,&e))return false;
        if((e.kind&1)&&e.name.size>name.size&&e.name.data[e.name.size-name.size-1]=='/'&&
           !memcmp(e.name.data+e.name.size-name.size,name.data,name.size)){if(*out>=0)return false;*out=e.handle;}
    }return true;
}
bool marvel_original_audio_stop_music(void*ctx,float fade)
{
    MarvelOriginalAudioManager*m=ctx;if(!live(m)||!isfinite(fade)||fade<0)return false;
    if(m->current_music>0&&!stop_state(m,state(m,m->current_music),true,fade))return fail(m);
    m->current_music=-1;m->requested_music_loop=false;m->current_music_name[0]=0;return true;
}
bool marvel_original_audio_play_music(void*ctx,MarvelCookedBytes name,bool loop,bool resume,float volume)
{
    MarvelOriginalAudioManager*m=ctx;int32_t h;
    if(!music_find(m,name,&h)||h<0||name.size>=sizeof m->current_music_name||!isfinite(volume))return fail(m);
    MarvelOriginalAudioState*s=state(m,h);
    /* Original AudioManagerBase.PlayMusic is no-op; the FMOD owner
     * stores requested loop flag separately, but the actual authored
     * event timeline decides playback. The volume argument is ignored
     * by the original FMOD owner, which uses its global MusicVolume. */
    if(!route(m,s)||s->plan.loop_kind!=2)return fail(m);
    if(resume&&m->current_music==h&&strlen(m->current_music_name)==name.size&&
       !memcmp(m->current_music_name,name.data,name.size))return true;
    if(!marvel_original_audio_stop_music(m,.2f)||!play(m,s,-1))return fail(m);
    m->requested_music_loop=loop;m->current_music=h;memcpy(m->current_music_name,name.data,name.size);m->current_music_name[name.size]=0;
    return true;
}
bool marvel_original_audio_music_playing(void*ctx,bool*out)
{
    MarvelOriginalAudioManager*m=ctx;return live(m)&&marvel_original_audio_index_playing(m,m->current_music,out);
}
bool marvel_original_audio_update(MarvelOriginalAudioManager*m,float dt,bool check_loops)
{
    if(!live(m)||!isfinite(dt)||dt<0)return false;
    for(size_t i=0;i<m->count;i++){MarvelOriginalAudioState*s=m->states+i;
        if(s->cooldown>0)s->cooldown-=dt;
        if(s->playing){
            if(check_loops&&s->plan.loop_kind&&!(s->event.kind&1)&&!s->renewed&&!s->stopping&&
               !stop_state(m,s,true,0))return fail(m);
            if(s->stopping){s->release_remaining-=dt;if(s->release_remaining<=0&&!close_state(m,s))return fail(m);}
            if(s->playing){bool playing;
                if(!marvel_original_pcm_update(&s->stream)||!marvel_original_pcm_is_playing(&s->stream,&playing))return fail(m);
                if(!playing){if(!close_state(m,s))return fail(m);}
                else{float l,r;if(!gain(m,s,&l,&r))return fail(m);float mix[12]={l,r};ndspChnSetMix(s->channel,mix);}
            }
        }
        if(check_loops)s->renewed=false;
    }return true;
}
static MarvelCookedBytes str(const char*n){return (MarvelCookedBytes){(const uint8_t*)n,n?strlen(n):0};}
static int hook_find(const char*n){int32_t h=-1;if(!marvel_original_audio_sound_index(active,str(n),&h))fail(active);return h;}
static bool hook_loop(int h){MarvelOriginalAudioState*s=state(active,h);if(h<0)return false;if(!route(active,s)){fail(active);return false;}return s->plan.loop_kind!=0;}
static void hook_play(int h){if(!marvel_original_audio_play_index(active,h,-1))fail(active);}
static void hook_stop(int h,bool immediate){if(h>=0){MarvelOriginalAudioState*s=state(active,h);if(!s||!stop_state(active,s,!immediate,0))fail(active);}}
static bool hook_playing(int h){bool p=false;if(!marvel_original_audio_index_playing(active,h,&p))fail(active);return p;}
static void hook_music(const char*n,const char*intro,bool l,bool r,float v)
{(void)intro;/* original AudioManager.PlayMusic ignores separate intro argument. */
 if(!marvel_original_audio_play_music(active,str(n),l,r,v))fail(active);}
static void hook_stop_music(float t){if(!marvel_original_audio_stop_music(active,t))fail(active);}
static const char*hook_current(void){return live(active)&&active->current_music>0?active->current_music_name:NULL;}
bool marvel_original_audio_qualify_animation_sound(void*ctx,const char*name)
{return name&&*name&&marvel_original_audio_sound_ready(ctx,str(name));}
static void hook_name(const char*name)
{if(name&&!marvel_original_audio_play_sound(active,str(name),-1))fail(active);}
static const AudioHooks kHooks={hook_find,hook_loop,hook_play,hook_stop,hook_playing,hook_music,hook_stop_music,hook_current};
bool marvel_original_audio_bind_hooks(MarvelOriginalAudioManager*m)
{
    if(!live(m)||m->hooks_bound||active||gAudioHooks||gPlaySoundHook)return false;
    active=m;gAudioHooks=&kHooks;gPlaySoundHook=hook_name;m->hooks_bound=true;return true;
}
void marvel_original_audio_retire(MarvelOriginalAudioManager*m)
{
    if(!m||!m->started)return;
    for(size_t i=0;i<m->count;i++)if(m->states[i].channel>=0&&!close_state(m,m->states+i)){fail(m);return;}
    if(active==m&&gAudioHooks==&kHooks&&gPlaySoundHook==hook_name){gAudioHooks=NULL;gPlaySoundHook=NULL;active=NULL;}
    if(!m->shared_endpoint)ndspExit();m->started=m->hooks_bound=false;
}
