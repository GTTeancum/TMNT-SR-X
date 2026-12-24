#include "marvel_original_audio_init_guest_probe.h"
#include <SDL_thread.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    const MarvelOriginalAudioInitGuestOps*ops;
    const MarvelOriginalAudioScalarMix*mix;const MarvelOriginalLayerCatalog*layers;const MarvelOriginalVoiceCurves*curves;
    MarvelCookedBytes engine,menu;
    uint64_t generation;uint32_t main_thread,worker_thread,global_visits;
    MarvelOriginalAudioInitOwner owner;MarvelOriginalFrontendAudio frontend;
    MarvelOriginalFrontendAudioOps frontend_ops;MarvelOriginalAudioInitOps init_ops;
    MarvelOriginalAudioSourceInstance instances[MARVEL_ORIGINAL_PUBLIC_EVENTS];
    bool worker_live,worker_ok;
} Scope;
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data==b.data&&a.size==b.size;}
static bool live(Scope*s,uint64_t g){return s&&s->ops&&s->generation==g&&s->ops->owns_exclusive_scope(s->ops->ctx,g,s->engine,s->menu);}
static bool owns(void*u,uint64_t g){return live(u,g);}
static bool menu(void*u,MarvelCookedBytes b,uint64_t g){Scope*s=u;return live(s,g)&&eq(b,s->menu);}
static bool volumes(void*u,MarvelOriginalAudioVolumes*v){Scope*s=u;return live(s,s->generation)&&marvel_original_audio_init_read_volumes(&s->owner,v);}
static bool no_menu(void*u,const char*k,bool music,MarvelCookedBytes b){(void)u;(void)k;(void)music;(void)b;return false;}
static bool no_cinematic(void*u,MarvelCookedBytes b,bool m,bool l,bool r,int32_t i){(void)u;(void)b;(void)m;(void)l;(void)r;(void)i;return false;}
static bool no_before(void*u,const MarvelOriginalAudioEvent*e,int32_t i){(void)u;(void)e;(void)i;return false;}
static bool no_after(void*u,const MarvelOriginalAudioEvent*e,int32_t i,uint32_t d){(void)u;(void)e;(void)i;(void)d;return false;}
static bool no_replacement(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes b,float f){(void)u;(void)e;(void)b;(void)f;return false;}
static bool manager(void*u,const MarvelOriginalAudioInitOwner*o,uint64_t g,MarvelCookedBytes b){Scope*s=u;return live(s,g)&&o==&s->owner&&eq(b,s->engine);}
static bool visit(void*u,const MarvelOriginalAudioInitOwner*o){Scope*s=u;return manager(s,o,s->generation,s->engine)&&s->worker_live&&s->worker_thread==SDL_ThreadID()&&s->worker_thread!=s->main_thread;}
static bool endpoint(void*u,const MarvelOriginalAudioInitOwner*o,const MarvelOriginalFrontendAudio*a){Scope*s=u;return manager(s,o,s->generation,s->engine)&&a==&s->frontend&&marvel_original_frontend_audio_shared_endpoint((void*)a,s->generation);}
static bool prepare_endpoint(void*u,MarvelOriginalAudioInitOwner*o,MarvelOriginalFrontendAudio*a){Scope*s=u;return visit(s,o)&&a==&s->frontend&&marvel_original_frontend_audio_prepare(a,s->mix->catalog,s->mix,s->layers,s->curves,s->menu,&s->frontend_ops);}
static bool write_global(void*u,const MarvelOriginalAudioInitOwner*o,const MarvelOriginalAudioSourceParameter*p,float f,bool initial){
    Scope*s=u;const char*const names[]={"Vol_Master","Vol_SFX","Vol_VO"};
    if(!visit(s,o)||!initial||s->global_visits>=3||!marvel_cooked_string_equals(p->name,names[s->global_visits]))return false;
    const float values[]={o->volumes.master,o->volumes.sfx,o->volumes.vo};
    if(f!=values[s->global_visits])return false;s->global_visits++;return true;
}
static bool state(void*u,const MarvelOriginalAudioInitOwner*o,const MarvelOriginalAudioSourceInstance*x,uint32_t*out){
    Scope*s=u;return marvel_original_audio_init_read_frontend_playback(&s->owner,o,x,out);
}
static int worker(void*u){Scope*s=u;s->worker_thread=SDL_ThreadID();s->worker_live=true;
    s->worker_ok=marvel_original_audio_init_worker(&s->owner);s->worker_live=false;return s->worker_ok?0:1;}
static void step(Scope*s,MarvelOriginalAudioInitGuestRecord*r,uint32_t n){r->step=n;if(s->ops->progress)*s->ops->progress=n;}
bool marvel_original_audio_init_guest_probe(MarvelOriginalAudioInitGuestRecord*r,const MarvelOriginalAudioDescriptionSource*d,
    const MarvelOriginalAudioScalarMix*m,const MarvelOriginalLayerCatalog*l,const MarvelOriginalVoiceCurves*v,
    MarvelCookedBytes engine,MarvelCookedBytes menus,const MarvelOriginalAudioInitGuestOps*ops)
{
    if(!r||r->step||!d||!d->accepted||!m||!m->accepted||!l||!l->accepted||!v||!v->accepted||
       m->catalog!=d->identities->catalog||l->catalog!=m->catalog||v->catalog!=m->catalog||!ops||!ops->owns_exclusive_scope)return false;
    Scope*s=calloc(1,sizeof *s);if(!s)return false;
    s->ops=ops;s->mix=m;s->layers=l;s->curves=v;s->engine=engine;s->menu=menus;s->generation=m->catalog->generation;s->main_thread=SDL_ThreadID();
    r->diagnostic_only=true;step(s,r,1);
    s->frontend_ops=(MarvelOriginalFrontendAudioOps){.ctx=s,.owns_audio_session=owns,.owns_menu_source=menu,.owns_native_endpoint=owns,.read_actual_source_volumes=volumes,
        .reached_menu_request=no_menu,.reached_cinematic_request=no_cinematic,.before_source_sound=no_before,.after_source_sound=no_after,.qualify_music_replacement=no_replacement};
    s->init_ops=(MarvelOriginalAudioInitOps){.ctx=s,.owns_actual_source_manager=manager,.owns_actual_init_visit=visit,.prepare_actual_endpoint=prepare_endpoint,
        .owns_actual_endpoint=endpoint,.owns_actual_global_write=write_global,.read_actual_playback_state=state};
    if(!live(s,s->generation)||!marvel_original_audio_init_prepare(&s->owner,d,&s->frontend,engine,s->instances,MARVEL_ORIGINAL_PUBLIC_EVENTS,&s->init_ops)||
       !marvel_original_audio_init_find_current_sfx(&s->owner,"LogoScreen/DotemuLogoSFX",&r->logo_before)||r->logo_before!=-1||
       marvel_original_audio_init_prefix_endpoint(&s->owner))return false;
    step(s,r,2);SDL_Thread*t=SDL_CreateThread(worker,"OriginalAudioInitScope",s);if(!t)return false;
    int result=-1;SDL_WaitThread(t,&result);r->actual_worker_joined=true;r->worker_id=s->worker_thread;
    if(result||!s->worker_ok||s->worker_live||s->worker_thread==s->main_thread)return false;
    step(s,r,3);
    if(!marvel_original_audio_init_owns(&s->owner)||!marvel_original_audio_init_find_current_sfx(&s->owner,"LogoScreen/DotemuLogoSFX",&r->logo_after)||r->logo_after!=2||
       !marvel_original_audio_init_prefix_endpoint(&s->owner)||s->global_visits!=3)return false;
    r->created=s->owner.created;r->sfx=s->owner.sfx;r->music=s->owner.music;r->callbacks=s->owner.callbacks;r->settings_rows=s->owner.settings_rows;
    r->settings_writes=s->owner.settings_writes;r->initial_globals=s->owner.initial_volume_writes;r->bank_visits=s->owner.bank_visits;r->parameters=s->owner.parameter_rows;
    r->source_samples=s->frontend.layer_sample_count;r->source_bytes=s->frontend.layer_sample_bytes;
    TmnxAudioStats stats;tmnxAudioSnapshot(&stats);r->physical_opens=stats.physical_opens;r->output_callbacks=stats.callbacks;
    for(size_t i=0;i<s->owner.created;i++)if(s->owner.instances[i].physical_requested||s->owner.instances[i].state!=MARVEL_SOURCE_AUDIO_STOPPED)r->active_voices++;
    r->actual_endpoint=true;r->actual_no_play=!r->active_voices&&!s->frontend.current_music;
    if(!r->actual_no_play||!marvel_original_frontend_audio_retire(&s->frontend))return false;
    r->retired=true;step(s,r,4);free(s);return true;
}
