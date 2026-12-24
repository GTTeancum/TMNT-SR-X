#include "marvel_original_encounter_audio_runtime.h"
#include <math.h>
#include <string.h>
static bool owner(void*u,const MarvelOriginalAudioManager*m)
{
    MarvelOriginalEncounterAudioRuntime*o=u;
    return o&&o->prepared&&!o->failed&&m==&o->manager&&m->catalog==o->catalog&&o->catalog->accepted&&
       o->ops->owns_live_audio_session(o->ops->ctx,o->catalog->generation)&&o->ops->owns_live_native_endpoint(o->ops->ctx,o->catalog->generation);
}
static bool endpoint(void*u,uint64_t g)
{MarvelOriginalEncounterAudioRuntime*o=u;return o&&o->catalog&&g==o->catalog->generation&&o->ops->owns_live_native_endpoint(o->ops->ctx,g);}
static bool owns_rng(void*u,uint64_t g)
{MarvelOriginalEncounterAudioRuntime*o=u;return o&&o->catalog&&g==o->catalog->generation&&o->ops->owns_live_audio_session(o->ops->ctx,g);}
static bool source_unit(void*u,float*x){MarvelOriginalEncounterAudioRuntime*o=u;return owns_rng(u,o->catalog->generation)&&o->ops->audio_random_unit(o->ops->ctx,x);}
static bool random_index(void*u,unsigned max,unsigned*out)
{MarvelOriginalEncounterAudioRuntime*o=u;return owner(u,&o->manager)&&o->ops->audio_random_index(o->ops->ctx,max,out);}
static bool game_unit(void*u,float*x)
{MarvelOriginalEncounterAudioRuntime*o=u;return owner(u,&o->manager)&&o->ops->source_game_random_unit(o->ops->ctx,x);}
static bool route(void*u,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p)
{
    MarvelOriginalEncounterAudioRuntime*o=u;MarvelOriginalAudioVolumes vol;MarvelOriginalAudioScalarProjection projection;
    return owner(u,&o->manager)&&o->ops->owns_actual_event_mix(o->ops->ctx,e,p)&&(o->preview_only?marvel_original_preview_projection_route(&o->projection,e,p):marvel_original_encounter_projection_route(&o->projection,e,p))&&
      o->ops->read_volumes(o->ops->ctx,&vol)&&marvel_original_audio_scalar_project(o->mix,e,p,&vol,&projection)&&projection.scalar_only;
}
static bool modulation(void*u,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,const MarvelOriginalAudioVariant*v,uint32_t*f,float*semitones)
{MarvelOriginalEncounterAudioRuntime*o=u;return route(u,e,p)&&(o->preview_only?marvel_original_preview_projection_modulation(&o->projection,e,p,v,f,semitones):marvel_original_encounter_projection_modulation(&o->projection,e,p,v,f,semitones));}
static bool mix(void*u,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,const MarvelOriginalAudioVariant*v,
    const MarvelOriginalPcmStream*stream,float release_remaining,float release_total,float*l,float*r)
{
    (void)v;(void)stream;MarvelOriginalEncounterAudioRuntime*o=u;MarvelOriginalAudioVolumes vol;MarvelOriginalAudioScalarProjection x;
    if(!route(u,e,p)||!l||!r||release_remaining||release_total||!o->ops->read_volumes(o->ops->ctx,&vol)||
       !marvel_original_audio_scalar_project(o->mix,e,p,&vol,&x)||!x.scalar_only)return false;
    *l=*r=x.vca_gain;return isfinite(*l)&&*l>=0;
}
static bool stop(void*u,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,bool fade,float requested,float*out)
{
    MarvelOriginalEncounterAudioRuntime*o=u;
    /* Active authored DSP/release is not guessed. This scalar owner
     * supports only an actual qualified immediate release. */
    return route(u,e,p)&&o->ops->qualify_stop(o->ops->ctx,e,p,fade,requested,out)&&*out==0;
}
static bool before(void*u,const MarvelOriginalAudioEvent*e,int32_t player)
{MarvelOriginalEncounterAudioRuntime*o=u;return owner(u,&o->manager)&&o->pending_actor&&o->pending_event==e->handle&&o->pending_player==player&&o->ops->before_sound(o->ops->ctx,e,player);}
static bool after(void*u,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,int32_t player,uint32_t duration)
{MarvelOriginalEncounterAudioRuntime*o=u;return route(u,e,p)&&o->pending_actor&&o->pending_event==e->handle&&o->pending_player==player&&o->ops->after_sound(o->ops->ctx,e,player,duration);}
static bool claim(void*u,uint64_t gen,int*out){MarvelOriginalEncounterAudioRuntime*o=u;return endpoint(u,gen)&&o->ops->claim_voice(o->ops->ctx,gen,out);}
static bool owns(void*u,uint64_t gen,int ch){MarvelOriginalEncounterAudioRuntime*o=u;return endpoint(u,gen)&&o->ops->owns_voice(o->ops->ctx,gen,ch);}
static void release(void*u,uint64_t gen,int ch){MarvelOriginalEncounterAudioRuntime*o=u;if(endpoint(u,gen))o->ops->release_voice(o->ops->ctx,gen,ch);else o->failed=true;}
static bool prepare(MarvelOriginalEncounterAudioRuntime*o,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalEncounterAudioOps*ops,MarvelOriginalAudioState*states,size_t capacity,bool preview)
{
    if(!o||o->prepared||!c||!c->accepted||!m||!m->accepted||m->catalog!=c||!ops||!states||capacity<(preview?1u:c->plan_count)||
       !ops->owns_live_audio_session||!ops->owns_live_native_endpoint||!ops->reached_source_event||!ops->reached_source_tick||
       !ops->read_volumes||!ops->owns_actual_event_mix||!ops->audio_random_index||!ops->audio_random_unit||!ops->source_game_random_unit||
       !ops->before_sound||!ops->after_sound||!ops->qualify_stop||!ops->claim_voice||!ops->owns_voice||!ops->release_voice)return false;
    memset(o,0,sizeof *o);o->catalog=c;o->mix=m;o->ops=ops;o->states=states;o->state_capacity=capacity;o->preview_only=preview;
    o->projection=(MarvelOriginalEncounterProjection){c,o,owns_rng,source_unit};
    o->manager_ops=(MarvelOriginalAudioManagerOps){.ctx=o,.owns_manager=owner,.owns_shared_endpoint=endpoint,.owns_event_route=route,
      .random_index=random_index,.game_random_unit=game_unit,.resolve_source_modulation=modulation,
      .read_live_mix=mix,.begin_stop=stop,.before_start=before,.after_start=after,.claim_voice=claim,.owns_voice=owns,.release_voice=release};
    o->prepared=true;
    bool ok=false;
    if(preview){
        const char*name="SFX/Players/Spiderman/SelectIdle";int32_t id;MarvelOriginalAudioEvent ev;MarvelOriginalAudioPlan plan;
        ok=marvel_original_audio_find_event(c,(MarvelCookedBytes){(const uint8_t*)name,strlen(name)},false,&id)&&id>0&&
           marvel_original_audio_event_by_handle(c,id,&ev)&&marvel_original_audio_read_plan(c,&ev,&plan)&&
           marvel_original_preview_projection_route(&o->projection,&ev,&plan)&&
           marvel_original_audio_manager_init_shared_event(&o->manager,c,&o->manager_ops,states,capacity,id);
    }else ok=marvel_original_audio_manager_init_shared(&o->manager,c,&o->manager_ops,states,capacity);
    if(!ok){o->failed=true;return false;}
    return true;
}
bool marvel_original_encounter_audio_prepare(MarvelOriginalEncounterAudioRuntime*o,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalEncounterAudioOps*ops,MarvelOriginalAudioState*states,size_t capacity)
{return prepare(o,c,m,ops,states,capacity,false);}
bool marvel_original_preview_audio_prepare(MarvelOriginalEncounterAudioRuntime*o,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalEncounterAudioOps*ops,MarvelOriginalAudioState*states,size_t capacity)
{return prepare(o,c,m,ops,states,capacity,true);}
bool marvel_original_encounter_audio_play(MarvelOriginalEncounterAudioRuntime*o,const void*actor,MarvelCookedBytes name,int32_t player)
{
    int32_t handle;MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;
    if(!o||!actor||o->pending_actor||!owner(o,&o->manager)||o->source_occurrences==UINT64_MAX||
       !marvel_original_audio_find_event(o->catalog,name,false,&handle)||handle<=0||
       !marvel_original_audio_event_by_handle(o->catalog,handle,&e)||!marvel_original_audio_read_plan(o->catalog,&e,&p)||
       !route(o,&e,&p)||!o->ops->reached_source_event(o->ops->ctx,actor,&e,player))return false;
    o->pending_actor=actor;o->pending_event=handle;o->pending_player=player;
    bool ok=marvel_original_audio_play_index(&o->manager,handle,player);
    o->pending_actor=NULL;o->pending_event=0;
    if(!ok)o->failed=true;else ++o->source_occurrences;return ok;
}
bool marvel_original_encounter_audio_tick(MarvelOriginalEncounterAudioRuntime*o,float dt,bool check)
{
    if(!o||o->pending_actor||!owner(o,&o->manager)||!o->ops->reached_source_tick(o->ops->ctx,dt,check))return false;
    bool ok=marvel_original_audio_update(&o->manager,dt,check);if(!ok)o->failed=true;return ok;
}
bool marvel_original_encounter_audio_retire(MarvelOriginalEncounterAudioRuntime*o)
{
    if(!o||o->pending_actor||!owner(o,&o->manager))return false;
    marvel_original_audio_retire(&o->manager);
    if(o->manager.started||o->failed)return false;
    memset(o,0,sizeof *o);return true;
}
