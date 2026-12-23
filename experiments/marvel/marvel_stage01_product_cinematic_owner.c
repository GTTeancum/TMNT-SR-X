#include "marvel_stage01_product_cinematic_owner.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01ProductCinematicOwner *o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ProductCinematicOwner *o)
{return o&&!o->failed&&o->room&&!o->room->failed&&o->room->scene&&o->count<=o->actor_capacity;}
static MarvelStage01ProductCinematicActor *actor(MarvelStage01ProductCinematicOwner *o,MarvelStage01Id id)
{
    if(!live(o)||!id)return NULL;
    for(size_t i=0;i<o->count;++i) {
        MarvelStage01ProductCinematicActor *a=o->actors+i;
        if(a->driver.controller_id==id&&!a->retired&&
            marvel_stage01_native_room_cinematic_matches(&a->driver,a->driver.controller,o->room->scene))return a;
    }
    return NULL;
}
static bool mode(void *ctx,MarvelStage01Id id,MarvelStage01CinematicLiveMode *m)
{
    MarvelStage01ProductCinematicOwner *o=ctx;MarvelStage01ProductCinematicActor *a=actor(o,id);
    MarvelStage01Id active;
    if(!a||!m||!o->source->read_mode(o->source->ctx,id,m)||
        !o->room->ops->read_active_scene(o->room->ops->ctx,&active)||active!=o->room->scene_id||
        m->active_scene!=active||!o->source->owns_audio_manager(o->source->ctx)||
        !o->source->read_audio_initialized(o->source->ctx,&m->audio_initialized))return fail(o);
    m->step_playing=a->step_playing;
    m->can_send_lock=a->driver.sections->flags.can_send_lock; /* exact source serialized actor getter */
    return true;
}
static bool write_step(void *ctx,MarvelStage01Id id,bool v)
{MarvelStage01ProductCinematicActor *a=actor(ctx,id);if(!a)return fail(ctx);a->step_playing=v;return true;}
static bool base_reset(void *ctx,MarvelStage01Id id,CutscenePlayer *cp)
{
    MarvelStage01ProductCinematicOwner *o=ctx;MarvelStage01ProductCinematicActor *a=actor(o,id);
    if(!a||cp!=a->driver.controller||a->original_base_reset)return fail(o);
    const MarvelStage01TypedCatalog *catalog=o->room->plan->catalog;SceneObject *b=&cp->proxy.obj;
    bool visibility_group=false;
    for(size_t i=0;i<catalog->group_count;++i) {
        const MarvelStage01TypedGroup *g=catalog->groups+i;
        if(g->first_member>catalog->member_count||g->member_count>catalog->member_count-g->first_member)return fail(o);
        if(g->type==3)for(size_t j=0;j<g->member_count;++j)
            if(!memcmp(catalog->members+g->first_member+j,&a->driver.sections->source.actor_guid,sizeof(MarvelCookedGuid)))visibility_group=true;
    }
    MarvelStage01CinematicLiveMode view;
    if(!mode(o,id,&view)||view.editor||b->pooled)return fail(o);
    /* Original ParisObject.Reset #9700 (HasFocus=true; AddMessageLinks
     * only for pool) and GameObject2d.Reset #9457. Visibility activation
     * group is type3 (#9497), not ordinary group type1 (all actual Stage01). */
    a->has_focus=true;a->activation_by_visibility=false;
    if(!marvel_stage01_product_cast_actor_active(o->cast_owner,id,b,!visibility_group&&b->startActive))return fail(o);
    a->activation_by_visibility=visibility_group;b->flipped=false;a->force_sync=false;b->link=NULL;
    if(!o->source->reset_base_components(o->source->ctx,a))return fail(o);
    a->hit_event_count=0;a->handoff_timer=0.f;b->pos=b->initialPos;
    sceneInvalidate(o->room->scene,b);
    bool invalid=false;for(int i=0;i<o->room->scene->invalidatedCount;++i)if(o->room->scene->invalidated[i]==b)invalid=true;
    if(!invalid)return fail(o);
    a->original_base_reset=true;return true;
}
static bool base_tick(void *ctx,MarvelStage01Id id,CutscenePlayer *cp,float dt)
{
    MarvelStage01ProductCinematicOwner *o=ctx;MarvelStage01ProductCinematicActor *a=actor(o,id);
    if(!a||cp!=a->driver.controller||!a->original_base_reset||!isfinite(dt)||dt<0.f)return fail(o);
    /* Source GameObject2d.Tick #9464 actual HitEvent dictionary order;
     * original handoff timer on fresh local object is 0, no network update. */
    for(size_t i=0;i<a->hit_event_count;++i)
        if(!o->source->tick_hit_event(o->source->ctx,a,i,dt))return fail(o);
    if(a->handoff_timer>0.f&&!o->source->visit_handoff(o->source->ctx,a,dt))return fail(o);
    return true;
}
static bool scene_ready(void *ctx,MarvelStage01Id s,bool *out)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_product_cast_scene_ready(o->cast_owner,s,out);}
static bool set_active(void *ctx,MarvelStage01Id id,SceneObject *b,bool v)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_product_cast_actor_active(o->cast_owner,id,b,v);}
static bool lock(void *ctx,Scene *s,SceneObject *sender,bool boss,bool hide)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_cinematic_bus_send_lock(o->bus,s,sender,boss,hide);}
static bool unlock(void *ctx,Scene *s)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_cinematic_bus_send_unlock(o->bus,s);}
static bool spawn_players(void *ctx,MarvelStage01Id s,const float p[3],bool at,bool force)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&o->source->spawn_players&&o->source->spawn_players(o->source->ctx,s,p,at,force);}
static bool resolve_anim(void *ctx,MarvelStage01Id id,MarvelStage01Id *owner,Animator **a)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_product_cast_animator_resolve(o->cast_owner,id,owner,a);}
static bool anim_ready(void *ctx,MarvelStage01Id id,Animator *a)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_product_cast_animator_ready(o->cast_owner,id,a);}
static bool prepare_clip(void *ctx,MarvelStage01Id id,Animator *a,int32_t clip)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_product_cast_prepare_clip(o->cast_owner,id,a,clip);}
static bool bind_anim(void *ctx,MarvelStage01Id id,Animator *a,MarvelCookedBytes key,bool read,int32_t *index)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_product_cast_bind_animation_id(o->cast_owner,id,a,key,read,index);}
static bool play_anim(void *ctx,MarvelStage01Id id,SceneObject *a,MarvelCookedBytes key,bool keep,float speed)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_product_cast_actor_play(o->cast_owner,id,a,key,keep,speed);}
static bool rgba(void *ctx,MarvelStage01Id id,Animator *a,const uint8_t color[4])
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_product_cast_animator_rgba(o->cast_owner,id,a,color);}
static bool despawn(void *ctx,MarvelStage01Id id,SceneObject *a)
{MarvelStage01ProductCinematicOwner *o=ctx;return live(o)&&marvel_stage01_product_cast_actor_despawn(o->cast_owner,id,a);}
static bool audio_owns(MarvelStage01ProductCinematicOwner *o)
{return live(o)&&o->source->owns_audio_manager(o->source->ctx);}
#define AUDIO(NAME,ARGS,CALL) static bool NAME ARGS {MarvelStage01ProductCinematicOwner *o=ctx;return audio_owns(o)&&o->source->CALL;}
AUDIO(sound_looped,(void *ctx,MarvelCookedBytes k,bool *v),sound_is_looped(o->source->ctx,k,v))
AUDIO(sound_index,(void *ctx,MarvelCookedBytes k,int32_t *i),sound_index(o->source->ctx,k,i))
AUDIO(play_sound,(void *ctx,MarvelCookedBytes k,int32_t v),play_sound_id(o->source->ctx,k,v))
AUDIO(loop_sound,(void *ctx,int32_t i),play_loop_index(o->source->ctx,i))
AUDIO(sound_playing,(void *ctx,MarvelCookedBytes k,bool *v),sound_is_playing(o->source->ctx,k,v))
AUDIO(music,(void *ctx,MarvelCookedBytes k,bool l,bool r,float v),play_music_id(o->source->ctx,k,l,r,v))
AUDIO(music_playing,(void *ctx,bool *v),music_is_playing(o->source->ctx,v))
AUDIO(stop_music,(void *ctx,float v),stop_music(o->source->ctx,v))
AUDIO(play_index,(void *ctx,int32_t i,int32_t v),play_sound_index(o->source->ctx,i,v))
AUDIO(index_playing,(void *ctx,int32_t i,bool *v),sound_index_playing(o->source->ctx,i,v))
#undef AUDIO
static bool explicit_start(void *ctx,MarvelStage01NativeRoomCinematic *d)
{MarvelStage01ProductCinematicOwner *o=ctx;return actor(o,d->controller_id)&&marvel_ny_cut_player_start(&d->player);}
static void retire(void *ctx,MarvelStage01NativeRoomCinematic *d)
{
    MarvelStage01ProductCinematicOwner *o=ctx;
    if(!o||!d)return;
    for(size_t i=0;i<o->count;++i)if(&o->actors[i].driver==d){o->actors[i].retired=true;return;}
    o->failed=true;
}
static bool providers(const MarvelStage01ProductCinematicSourceOps *p)
{
    return p&&p->read_mode&&p->read_audio_initialized&&p->owns_audio_manager&&p->sound_is_looped&&p->sound_index&&
        p->play_sound_id&&p->play_loop_index&&p->sound_is_playing&&p->play_music_id&&p->music_is_playing&&p->stop_music&&
        p->play_sound_index&&p->sound_index_playing&&p->vo&&p->vo_characters&&p->vo_sounds&&
        p->reset_base_components&&p->tick_hit_event&&p->visit_handoff;
}
bool marvel_stage01_product_cinematics_prepare(MarvelStage01ProductCinematicOwner *o)
{
    if(!live(o)||o->bound||o->count||!o->writer||o->writer->failed||!o->writer->count||
        o->writer->catalog!=o->room->plan->catalog||o->writer->count!=o->program_count||
        o->actor_capacity<o->writer->count||o->cast_capacity<o->writer->cast_count||
        o->native_vo_total!=o->writer->vo_count||!o->programs||!o->actors||!o->cast_records||!o->cast_serial||
        !o->cast_owner||!o->cast_owner->bound||o->cast_owner->room!=o->room||
        !o->bus||!o->bus->bound||o->bus->room!=o->room||!o->camera||!o->camera->bound||
        o->camera->scene!=o->room->scene||o->camera->camera!=o->room->camera||!providers(o->source))return fail(o);
    o->product=(MarvelStage01CinematicProductOps){.ctx=o,.read_mode=mode,.write_step_playing=write_step,
        .visit_base_reset=base_reset,.visit_base_tick=base_tick,.scene_ready=scene_ready,.set_actor_active=set_active,
        .send_cinematic_lock=lock,.send_cinematic_unlock=unlock,.spawn_players=spawn_players,
        .resolve_native_animator=resolve_anim,.native_animator_ready=anim_ready,.prepare_native_clip=prepare_clip,.bind_typed_animation_id=bind_anim,
        .actor_play_animation=play_anim,.set_animator_rgba=rgba,.sound_is_looped=sound_looped,.sound_index=sound_index,
        .play_sound_id=play_sound,.play_loop_index=loop_sound,.sound_is_playing=sound_playing,.play_music_id=music,
        .music_is_playing=music_playing,.stop_music=stop_music,.despawn_actor=despawn,.play_sound_index=play_index,
        .sound_index_playing=index_playing,.vo=o->source->vo,.vo_characters=o->source->vo_characters,
        .vo_character_capacity=o->source->vo_character_capacity,.vo_sound_scratch=o->source->vo_sounds,
        .vo_sound_capacity=o->source->vo_sound_capacity,.camera=o->camera};
    size_t casts=0,controllers=0;const MarvelStage01RoomPlan *plan=o->room->plan;
    for(size_t i=0;i<plan->join_count;++i) {
        const MarvelStage01ActorJoin *j=plan->joins+i;
        if(j->native_kind!=OBJ_CUTSCENE)continue;
        if(controllers>=o->writer->count)return fail(o);
        const MarvelStage01NativeCinematicSections *s=o->writer->sections+controllers;
        const MarvelStage01ActorReceipt *r=o->room->storage.receipts+i;
        SceneObject *obj=NULL;
        if(!s->accepted||s->source.actor_ordinal!=j->source_ordinal||s->source.program!=o->programs+controllers||
            !marvel_scene_identity_resolve(&o->room->identities,r->actor_id,&obj)||
            !marvel_stage01_room_verify_actor_join(o->room,o->room->scene,i,r->admitted_row,obj)||
            casts>o->cast_capacity||(size_t)s->cutscene.castCount>o->cast_capacity-casts)return fail(o);
        MarvelStage01ProductCinematicActor *a=o->actors+controllers;
        if(a->driver.bound||a->casts.armed||a->effects.bound)return fail(o);
        a->driver=(MarvelStage01NativeRoomCinematic){.scene=o->room->scene,.controller=(CutscenePlayer*)obj,
            .ids=&o->room->identities,.scene_id=o->room->scene_id,.controller_id=r->actor_id,
            .first_spawn_marker=r->actor_id==o->room->intro_id?o->room->marker_id:0,
            .sections=s,.native_vo_total=o->native_vo_total,.program=o->programs+controllers,
            .inner=&a->inner,.outer=&a->outer,.owner_ctx=o,.explicit_start=explicit_start,.retire_storage=retire};
        a->casts=(MarvelStage01IntroCastOwner){.room_driver=&a->driver,.records=o->cast_records+casts,
            .capacity=(size_t)s->cutscene.castCount,.cast_serial=o->cast_serial};
        a->effects.native_vo_total=o->native_vo_total;
        ++o->count; /* retain reached partial owner on any failure */
        if(!marvel_stage01_product_cast_owner_configure_casts(o->cast_owner,&a->casts)||
            !marvel_stage01_native_cinematic_effects_configure(&a->effects,&a->casts,s,&o->product,&a->inner,&a->outer)||
            !marvel_stage01_native_room_cinematic_bind(&a->driver))return fail(o);
        casts+=(size_t)s->cutscene.castCount;++controllers;
    }
    if(controllers!=o->writer->count||casts!=o->writer->cast_count)return fail(o);
    o->bound=true;return marvel_stage01_product_cinematics_verify(o,false)||fail(o);
}
bool marvel_stage01_product_cinematics_verify(const MarvelStage01ProductCinematicOwner *o,bool reset_ready)
{
    if(!live(o)||!o->bound||o->count!=o->writer->count||o->cast_owner->failed||o->bus->failed||o->camera->failed)return false;
    if(reset_ready&&(!marvel_stage01_cinematic_bus_ready(o->bus)||!marvel_stage01_native_camera_effects_ready(o->camera)))return false;
    for(size_t i=0;i<o->count;++i) {
        const MarvelStage01ProductCinematicActor *a=o->actors+i;
        if(a->retired||a->effects.failed||a->casts.failed||
            !marvel_stage01_native_room_cinematic_matches(&a->driver,a->driver.controller,o->room->scene)||
            a->driver.resolved!=reset_ready||a->driver.program->initialized!=reset_ready||
            a->driver.player.reset_done!=reset_ready||a->original_base_reset!=reset_ready)return false;
    }
    return true;
}
