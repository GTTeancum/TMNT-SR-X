#include "marvel_original_audio_outer_tick.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelOriginalAudioOuterTick*t){if(t)t->failed=true;return false;}
static bool live(MarvelOriginalAudioOuterTick*t)
{return t&&t->prepared&&!t->failed&&t->frontend&&((t->manager&&marvel_original_audio_init_owns_prepared(t->manager)&&t->manager->frontend==t->frontend)||(!t->manager&&t->frontend->catalog&&t->frontend->catalog->accepted&&
    marvel_original_frontend_audio_shared_endpoint(t->frontend,t->frontend->catalog->generation)&&
    (!t->scoped_events||(t->scoped_events->catalog==t->frontend->catalog&&t->scoped_events->prepared&&!t->scoped_events->failed))));}
bool marvel_original_audio_outer_prepare(MarvelOriginalAudioOuterTick*t,MarvelOriginalFrontendAudio*a,MarvelOriginalEncounterAudioRuntime*events,
    const MarvelOriginalAudioOuterOps*ops)
{
    bool init=false,active=false;
    if(!t||t->prepared||!a||!ops||!ops->owns_outer_visit||!ops->read_actual_manager||
       !ops->write_original_game_active||!ops->set_original_root_bus_volume||!ops->owns_studio_update||
       !ops->read_actual_manager(ops->ctx,&init,&active)||!init||!active)return false;
    /* Actual AudioManagerBase ctor sets _gameActive=true. This fresh
     * composition is only before first true source AudioManager.Tick. */
    *t=(MarvelOriginalAudioOuterTick){.frontend=a,.scoped_events=events,.ops=ops,.prepared=true};
    return live(t)||fail(t);
}
bool marvel_original_audio_outer_prepare_product(MarvelOriginalAudioOuterTick*t,MarvelOriginalAudioInitOwner*m,const MarvelOriginalAudioOuterOps*ops)
{
    bool initialized,active;
    if(!t||t->prepared||!m||!ops||!ops->owns_outer_visit||!ops->attempt_original_root_bus||
       !ops->stop_actual_unreplayed_loop||!ops->owns_studio_update||
       !marvel_original_audio_init_read_manager(m,&initialized,&active)||!active)return false;
    *t=(MarvelOriginalAudioOuterTick){.frontend=m->frontend,.manager=m,.ops=ops,.prepared=true};
    return live(t)||fail(t);
}
bool marvel_original_audio_outer_reached_logo_release(void*u,uint64_t context,uint64_t clock)
{
    MarvelOriginalAudioOuterTick*t=u;
    return live(t)&&t->updating&&t->studio_update_inflight&&t->outer&&context&&context==t->release_context&&clock==t->release_clock&&
        t->ops->owns_studio_update(t->ops->ctx,t->outer);
}
bool marvel_original_audio_outer_reached_music_release(void*u,uint64_t context,uint64_t clock)
{return marvel_original_audio_outer_reached_logo_release(u,context,clock);}
bool marvel_original_audio_outer_tick(void*u,uint64_t outer,float dt,bool active,bool frame_changed)
{
    MarvelOriginalAudioOuterTick*t=u;bool initialized,old,new_active;
    if(!live(t)||t->updating||!outer||outer<=t->outer||!isfinite(dt)||dt<0||dt>.05f||
       !t->ops->owns_outer_visit(t->ops->ctx,outer,dt,active,frame_changed)||
       !(t->manager?marvel_original_audio_init_read_manager(t->manager,&initialized,&old):t->ops->read_actual_manager(t->ops->ctx,&initialized,&old))||(!t->manager&&!initialized))return fail(t);
    t->updating=true;t->outer=outer;
    /* Actual base AudioManager.Tick sets _gameActive before all
     * SoundEventInstance.Tick(dt,FrameChanged). The source volumes
     * provider must observe that same actual backing, never a guess. */
    if(t->manager){
        if(!marvel_original_audio_init_write_game_active(t->manager,active)||
           !marvel_original_audio_init_tick_instances(t->manager,dt,frame_changed,t->ops->ctx,t->ops->stop_actual_unreplayed_loop))return fail(t);
        bool ready=marvel_original_audio_init_endpoint_ready(t->manager);
        if(ready&&!marvel_original_frontend_audio_tick(t->frontend,&t->last))return fail(t);
        if(!t->ops->attempt_original_root_bus(t->ops->ctx,ready,old!=active,active?1.f:0.f))return fail(t);
        /* Original StudioSystem.update is not reached before the source
         * InternalInitialize sets _initialized. Native buffer servicing
         * above keeps a real early Logo voice alive, but is not a source
         * Studio update or a synthetic fadeout completion. */
        if(!marvel_original_audio_init_read_manager(t->manager,&initialized,&new_active)||new_active!=active)return fail(t);
        if(!initialized){t->updating=false;return true;}
        if(!ready)return fail(t);
    }else{
    if(!t->ops->write_original_game_active(t->ops->ctx,active)||
       !t->ops->read_actual_manager(t->ops->ctx,&initialized,&new_active)||!initialized||new_active!=active)return fail(t);
    MarvelOriginalAudioVolumes v;
    if(!t->frontend->ops->read_actual_source_volumes(t->frontend->ops->ctx,&v)||v.game_active!=active||
       !marvel_original_frontend_audio_tick(t->frontend,&t->last)||
       (t->scoped_events&&!marvel_original_encounter_audio_tick(t->scoped_events,dt,frame_changed)))return fail(t);
    if(old!=active&&!t->ops->set_original_root_bus_volume(t->ops->ctx,active?1.f:0.f))return fail(t);
    }
    if(!t->ops->owns_studio_update(t->ops->ctx,outer)||t->studio_updates==UINT64_MAX)return fail(t);
    t->studio_update_inflight=true;++t->studio_updates;
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
    bool pending=false;
    if(!marvel_original_frontend_audio_pending_logo_context(t->frontend,&t->release_context,&pending))return fail(t);
    if(pending){
        TmnxAudioStats actual;tmnxAudioSnapshot(&actual);t->release_clock=actual.frames;
        if(!marvel_original_frontend_audio_logo_release_update(t->frontend,t->release_context,t->release_clock))return fail(t);
    }
    if(!marvel_original_frontend_audio_pending_music_context(t->frontend,&t->release_context,&pending))return fail(t);
    if(pending){
        TmnxAudioStats actual;tmnxAudioSnapshot(&actual);t->release_clock=actual.frames;
        if(!marvel_original_frontend_audio_music_release_update(t->frontend,t->release_context,t->release_clock))return fail(t);
    }
#endif
    t->release_context=t->release_clock=0;t->studio_update_inflight=false;t->updating=false;return true;
}
