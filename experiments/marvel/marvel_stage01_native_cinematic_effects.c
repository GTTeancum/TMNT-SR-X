#include "marvel_stage01_native_cinematic_effects.h"
#include "player.h"
#include <math.h>
#include <string.h>

static bool live(MarvelStage01NativeCinematicEffects *e)
{
    if (!e||!e->bound||e->failed||!e->casts||!e->product||
        e->casts->effects_ctx!=e||e->casts->failed||!e->casts->armed)
        return false;
    MarvelStage01IntroCastOwner *c=e->casts;
    if (c->driver)
        return !c->room_driver&&marvel_stage01_native_intro_matches(c->driver,c->controller,c->scene);
    return c->room_driver&&marvel_stage01_native_room_cinematic_matches(c->room_driver,c->controller,c->scene);
}
static bool fail(MarvelStage01NativeCinematicEffects *e)
{if(e)e->failed=true;return false;}
static MarvelStage01NativeCinematicEffects *inner(void *ctx)
{
    MarvelStage01IntroCastOwner *c=ctx;
    MarvelStage01NativeCinematicEffects *e=c?c->effects_ctx:NULL;
    return e&&e->casts==c?e:NULL;
}
static bool owner(MarvelStage01NativeCinematicEffects *e,MarvelStage01Id actor)
{return live(e)&&actor==e->casts->controller_id;}
static bool read_mode(MarvelStage01NativeCinematicEffects *e,MarvelStage01CinematicLiveMode *m)
{
    return live(e)&&e->product->read_mode(e->product->ctx,e->casts->controller_id,m)&&
        m->active_scene==e->casts->scene_id&&!m->editor;
}
static bool spawner_contains(Scene *s,SceneObject *o)
{
    if (!s||s->spawnDisablerCount<0||s->spawnDisablerCount>SCENE_MAX_SPAWN_DISABLERS) return false;
    for (int i=0;i<s->spawnDisablerCount;++i) if (s->spawnDisablers[i]==o) return true;
    return false;
}
static bool request_lock(MarvelStage01NativeCinematicEffects *e)
{
    Scene *s=e->casts->scene;
    SceneObject *o=&e->casts->controller->proxy.obj;
    if (s->spawnDisablerCount<0||s->spawnDisablerCount>SCENE_MAX_SPAWN_DISABLERS) return false;
    sceneRequestSpawnerDisabled(s,o); /* actual native Scene owner */
    return spawner_contains(s,o);
}

static bool view(void *ctx,MarvelStage01Id actor,MarvelNYCutPlayerView *out)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    MarvelStage01CinematicLiveMode mode={0};
    if (!out||!owner(e,actor)||!read_mode(e,&mode)) return fail(e);
    const CutscenePlayer *cp=e->casts->controller;
    const int state=cp->state;
    if (state!=MARVEL_NY_CUT_PLAYER_IDLE&&state!=MARVEL_NY_CUT_PLAYER_PLAYING&&
        state!=MARVEL_NY_CUT_PLAYER_FINISHED&&state!=MARVEL_NY_CUT_PLAYER_UNINITIALIZED)
        return fail(e);
    *out=(MarvelNYCutPlayerView){.phase=(MarvelNYCutPlayerPhase)state,
        .authority=mode.authority,.can_start_without_authority=mode.can_start_without_authority,
        .network_host_synched=e->flags.network_host_synched,.host_send_end=e->flags.host_send_end,
        .audio_initialized=mode.audio_initialized,.editor=mode.editor,.step_playing=mode.step_playing,
        .force_paused=mode.force_paused,.can_send_lock=mode.can_send_lock,
        .forced_spawn_skips=mode.forced_spawn_nonzero&&mode.force_spawn_should_skip,
        .stage_intro_disabled=mode.stage_intro_disabled,.start_active=cp->proxy.obj.startActive,
        .start_on_reset=e->flags.start_on_reset,.wait_override_present=mode.wait_override_present,
        .wait_override=mode.wait_override,.active_scene=mode.active_scene,
        .time=cp->time,.client_failsafe=e->client_failsafe};
    return true;
}
static bool apply_level_start_lock(void *ctx,MarvelStage01Id actor)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    MarvelStage01CinematicLiveMode mode={0};
    if (!owner(e,actor)||!read_mode(e,&mode)) return fail(e);
    /* CutscenePlayer.ApplyLockIfLevelStartCutscene #19776: actual
     * ActiveScene, StartActive, ForcedSpawnPos==Zero, CanSendLock. */
    if (!e->casts->controller->proxy.obj.startActive||mode.forced_spawn_nonzero||!mode.can_send_lock)
        return true;
    return request_lock(e)||fail(e);
}
static bool failsafe(void *ctx,MarvelStage01Id actor,float v)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    if (!owner(e,actor)||!isfinite(v)) return fail(e);
    e->client_failsafe=v;return true;
}
static bool base_reset(void *ctx,MarvelStage01Id actor)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    return (owner(e,actor)&&e->product->visit_base_reset(e->product->ctx,actor,e->casts->controller))||fail(e);
}
static bool fade_reset(void *ctx,MarvelStage01Id actor)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    if (!owner(e,actor)) return fail(e);
    marvel_ny_cut_fade_reset(&e->fade);return true;
}
static bool cut_lock_flag(void *ctx,MarvelStage01Id actor,bool v)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    if (!owner(e,actor)) return fail(e);
    e->casts->controller->canSendCutsceneLock=v;return true;
}
static bool time_value(void *ctx,MarvelStage01Id actor,float v)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    if (!owner(e,actor)||!isfinite(v)) return fail(e);
    e->casts->controller->time=v;return true;
}
static bool disable_active(void *ctx,MarvelStage01Id actor)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    if (!owner(e,actor)) return fail(e);
    SceneObject *o=&e->casts->controller->proxy.obj;
    o->startActive=false;
    if (!e->product->set_actor_active(e->product->ctx,actor,o,false)) return fail(e);
    return !o->active||fail(e);
}
static bool force_sync(void *ctx,MarvelStage01Id actor,bool v)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    if (!owner(e,actor)) return fail(e);
    e->force_network_sync=v;return true;
}
static bool publish_state(void *ctx,MarvelStage01Id actor,MarvelNYCutPlayerPhase phase,bool reset)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    if (!owner(e,actor)||(phase!=MARVEL_NY_CUT_PLAYER_IDLE&&
        phase!=MARVEL_NY_CUT_PLAYER_PLAYING&&phase!=MARVEL_NY_CUT_PLAYER_FINISHED))
        return fail(e);
    CutscenePlayer *cp=e->casts->controller;
    /* Source FSM.SetState #9757 previous=255; FSM.ChangeState #9758
     * retains earlier state. The typed bridge separately executes the
     * reached state constructor/action side effect. */
    e->previous_phase=reset?MARVEL_NY_CUT_PLAYER_UNINITIALIZED:(MarvelNYCutPlayerPhase)cp->state;
    cp->state=(int)phase;
    cp->proxy.blocking=e->flags.block_wave_completion&&phase!=MARVEL_NY_CUT_PLAYER_FINISHED;
    return true;
}
static bool background_black(void *ctx,MarvelStage01Id actor)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    if (!owner(e,actor)) return fail(e);
    memcpy(e->background,(const uint8_t[4]){0,0,0,255},4);return true;
}
static bool base_tick(void *ctx,MarvelStage01Id actor,float dt)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    return (owner(e,actor)&&e->product->visit_base_tick(e->product->ctx,actor,e->casts->controller,dt))||fail(e);
}
static bool scene_ready(void *ctx,MarvelStage01Id scene,bool *out)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    return (live(e)&&scene==e->casts->scene_id&&out&&e->product->scene_ready(e->product->ctx,scene,out))||fail(e);
}
static bool fade_tick(void *ctx,MarvelStage01Id actor,float dt)
{
    MarvelStage01NativeCinematicEffects *e=ctx;
    return (owner(e,actor)&&marvel_ny_cut_fade_tick(&e->fade,dt))||fail(e);
}

static bool reset_prefix(void *ctx,MarvelStage01Id actor)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    MarvelStage01CinematicLiveMode mode={0};
    if (!owner(e,actor)||!read_mode(e,&mode)||mode.preview_environment) return fail(e);
    e->render_offset[0]=e->render_offset[1]=0.f;return true;
}
static bool clear_reset_owner(void *ctx,MarvelStage01Id actor)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    if (!owner(e,actor)) return fail(e);
    /* After Stop(false), original Reset clears its lock-owner field;
     * level-start spawner request is not released by this reset. */
    e->casts->controller->lockOwner=false;return true;
}
static bool start_effects(void *ctx,MarvelStage01Id actor)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    if (!owner(e,actor)||!e->casts->runtime_program->begun) return fail(e);
    CutscenePlayer *cp=e->casts->controller;
    if (e->flags.fade_music_on_start&&!e->product->stop_music(e->product->ctx,.5f)) return fail(e);
    /* Cutscene.Start #18804, called StatePlaying with original arg2=true:
     * actual selected Cast player resolves complete BEFORE these effects.
     * Request actual native spawner hold, then semantic global lock with
     * original hide-bodies and boss flag. */
    if (!cp->canSendCutsceneLock) return true;
    cp->lockOwner=true;
    return (request_lock(e)&&e->product->send_cinematic_lock(e->product->ctx,e->casts->scene,
        &cp->proxy.obj,e->flags.boss_intro,e->flags.hide_bodies))||fail(e);
}
static bool stop(void *ctx,MarvelStage01Id actor,bool unlock)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    if (!owner(e,actor)||!e->casts->runtime_program->exhausted) return fail(e);
    CutscenePlayer *cp=e->casts->controller;
    /* Cutscene.Stop #18806 already cleared iterator/wait/loop requests in
     * the typed program. It clears StepPlaying, not stop-playing each SFX. */
    if (!e->product->write_step_playing(e->product->ctx,actor,false)) return fail(e);
    if (!unlock||!cp->canSendCutsceneLock) return true;
    if (cp->lockOwner) {
        Scene *s=e->casts->scene;
        if (s->spawnDisablerCount<0||s->spawnDisablerCount>SCENE_MAX_SPAWN_DISABLERS) return fail(e);
        sceneStopRequestSpawnerDisabled(s,&cp->proxy.obj);
        if (spawner_contains(s,&cp->proxy.obj)) return fail(e);
        cp->lockOwner=false;
    }
    return !e->flags.unlock_if_locked||e->product->send_cinematic_unlock(e->product->ctx,e->casts->scene)||fail(e);
}
static bool set_active(void *ctx,MarvelStage01Id actor,bool active)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    SceneObject *o=NULL;
    if (!live(e)||!marvel_scene_identity_resolve(e->casts->ids,actor,&o)) return fail(e);
    /* Real actor's source virtual Active setter; especially BeetleIntro
     * and crowd actors, no stock WaveProxy or forced raw flags. */
    return e->product->set_actor_active(e->product->ctx,actor,o,active)||fail(e);
}
static bool spawn_players(void *ctx,const float pos[3],bool at,bool force)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (live(e)&&e->product->spawn_players&&
        e->product->spawn_players(e->product->ctx,e->casts->scene_id,pos,at,force))||fail(e);
}
static Animator *animator(MarvelStage01NativeCinematicEffects *e,MarvelStage01Id id)
{
    if (!live(e)||!id) return NULL;
    MarvelStage01Id actor=0;
    Animator *a=NULL;
    if (!e->product->resolve_native_animator(e->product->ctx,id,&actor,&a)||!actor||!a||
        !a->set||!a->set->hdr||!e->product->native_animator_ready(e->product->ctx,actor,a))
        return NULL;
    /* The actual retained original BasicGameObjectCast.SetGameObject
     * captured this Animator on this same room-native actor. */
    for (size_t i=0;i<e->casts->count;++i) {
        const MarvelStage01IntroNativeCastRecord *c=e->casts->records+i;
        SceneObject *object=NULL;
        if (c->actor==actor&&c->animator==a&&marvel_scene_identity_resolve(e->casts->ids,actor,&object)&&
            c->native->obj==object) return a;
    }
    return NULL;
}
static bool set_rgba(void *ctx,MarvelStage01Id id,const uint8_t rgba[4])
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    Animator *a=animator(e,id);
    return (a&&rgba&&e->product->set_animator_rgba(e->product->ctx,id,a,rgba))||fail(e);
}
static bool animation(void *ctx,MarvelStage01Id id,MarvelCookedBytes typed,MarvelCookedBytes name,
                      int32_t *chosen,int32_t *current)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    Animator *a=animator(e,id);
    int32_t selected=-1;
    if (!a||!chosen||!current||!e->product->bind_typed_animation_id(
        e->product->ctx,id,a,typed,!name.size,&selected)) return fail(e);
    if (name.size) {
        /* Original PlayAnimation.Start #18949 chooses fallback name when
         * nonempty, otherwise typed AnimationID.GetAnimID after Source set.
         * Actual source-qualified native animator dictionary is ordinal
         * ignore-case. Do not silently select a different animation. */
        char key[128];
        if (!name.data||name.size>=sizeof key||memchr(name.data,0,name.size)) return fail(e);
        memcpy(key,name.data,name.size);key[name.size]=0;
        selected=animFind(a->set,key);
    }
    if (selected<0||selected>=a->set->hdr->animCount) return fail(e);
    *chosen=selected;*current=a->anim;return true;
}
static bool actor_animation(void *ctx,MarvelStage01Id actor,MarvelCookedBytes name)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    SceneObject *o=NULL;
    return (live(e)&&marvel_scene_identity_resolve(e->casts->ids,actor,&o)&&
        e->product->actor_play_animation(e->product->ctx,actor,o,name,false,1.f))||fail(e);
}
static bool replay(void *ctx,MarvelStage01Id id)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    Animator *a=animator(e,id);
    if (!a||a->anim<0||a->anim>=a->set->hdr->animCount||!e->product->prepare_native_clip||
        !e->product->prepare_native_clip(e->product->ctx,id,a,a->anim)) return fail(e);
    animatorReplay(a);return !animatorMarvelMessageFault(a)||fail(e);
}
static bool select_animation(void *ctx,MarvelStage01Id id,int32_t selected)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    Animator *a=animator(e,id);
    if (!a||selected<0||selected>=a->set->hdr->animCount||!e->product->prepare_native_clip||
        !e->product->prepare_native_clip(e->product->ctx,id,a,selected)) return fail(e);
    animatorSetAnim(a,selected);return !animatorMarvelMessageFault(a)||fail(e);
}
static bool sound_info(void *ctx,MarvelCookedBytes key,bool *loop,int32_t *index)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    bool is_loop;
    int32_t actual=-1;
    if (!live(e)||!loop||!index||!e->product->sound_is_looped(e->product->ctx,key,&is_loop)||
        (is_loop&&(!e->product->sound_index(e->product->ctx,key,&actual)||actual<0)))
        return fail(e);
    *loop=is_loop;*index=actual;return true;
}
static bool sound(void *ctx,MarvelCookedBytes key)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (live(e)&&e->product->play_sound_id(e->product->ctx,key,-1))||fail(e);
}
static bool loop_sound(void *ctx,int32_t id)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (live(e)&&id>=0&&e->product->play_loop_index(e->product->ctx,id))||fail(e);
}
static bool sound_playing(void *ctx,MarvelCookedBytes key,bool *out)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (live(e)&&out&&e->product->sound_is_playing(e->product->ctx,key,out))||fail(e);
}
static bool music(void *ctx,MarvelCookedBytes key,bool loop)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (live(e)&&e->product->play_music_id(e->product->ctx,key,loop,false,1.f))||fail(e);
}
static bool music_playing(void *ctx,bool *out)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (live(e)&&out&&e->product->music_is_playing(e->product->ctx,out))||fail(e);
}
static bool screen_fade(void *ctx,MarvelStage01Id actor,bool start,float duration,const uint8_t rgba[4])
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (owner(e,actor)&&marvel_ny_cut_fade_request(&e->fade,start,duration,rgba))||fail(e);
}
static bool screen_is_fading(void *ctx,MarvelStage01Id actor,bool *out)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    if (!owner(e,actor)||!out) return fail(e);
    *out=marvel_ny_cut_fade_is_fading(&e->fade);return true;
}

static bool try_animation_name(void *ctx,MarvelStage01Id id,MarvelCookedBytes name,int32_t *found,int32_t *current)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    Animator *a=animator(e,id);
    char key[128];
    if(!a||!found||!current||name.size>=sizeof key||(name.size&&(!name.data||memchr(name.data,0,name.size))))return fail(e);
    if(name.size)memcpy(key,name.data,name.size);
    key[name.size]=0;
    int selected=animFind(a->set,key);
    if(selected>=a->set->hdr->animCount)return fail(e);
    *found=selected;*current=a->anim;return true;
}
static bool camera_view(void *ctx,MarvelStage01Id id,bool *scene,bool *camera,bool *shake,bool *fade)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (owner(e,id)&&e->product->camera&&marvel_stage01_native_camera_effects_view(
        e->product->camera,scene,camera,shake,fade))||fail(e);
}
static bool camera_shake(void *ctx,MarvelStage01Id id,const float v[2],float duration)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (owner(e,id)&&e->product->camera&&marvel_stage01_native_camera_effects_shake(
        e->product->camera,v,duration))||fail(e);
}
static bool camera_fade(void *ctx,MarvelStage01Id id,bool start,float duration,const uint8_t rgba[4])
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (owner(e,id)&&e->product->camera&&marvel_stage01_native_camera_effects_fade(
        e->product->camera,start,duration,rgba))||fail(e);
}
static bool despawn_actor(void *ctx,MarvelStage01Id actor)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);SceneObject *o=NULL;
    return (live(e)&&e->product->despawn_actor&&marvel_scene_identity_resolve(e->casts->ids,actor,&o)&&
        e->product->despawn_actor(e->product->ctx,actor,o))||fail(e);
}
static bool stop_music(void *ctx,float seconds)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (live(e)&&e->product->stop_music(e->product->ctx,seconds))||fail(e);
}
static bool vo_choose(void *ctx,const MarvelCookedVoice *voices,size_t n,bool alive,int32_t *index)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    if(!live(e))return fail(e);
    const MarvelStage01CinematicProductOps *p=e->product;
    return marvel_stage01_vo_choose(p->vo,voices,n,alive,p->vo_characters,p->vo_character_capacity,
        p->vo_sound_scratch,p->vo_sound_capacity,index)||fail(e);
}
static bool play_sound_index(void *ctx,int32_t index)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (live(e)&&e->product->play_sound_index&&index>=0&&e->product->play_sound_index(e->product->ctx,index,-1))||fail(e);
}
static bool sound_index_playing(void *ctx,int32_t index,bool *out)
{
    MarvelStage01NativeCinematicEffects *e=inner(ctx);
    return (live(e)&&e->product->sound_index_playing&&out&&index>=0&&e->product->sound_index_playing(e->product->ctx,index,out))||fail(e);
}
bool marvel_stage01_native_cinematic_effects_configure(
    MarvelStage01NativeCinematicEffects *e,MarvelStage01IntroCastOwner *casts,
    const MarvelStage01NativeCinematicSections *source,const MarvelStage01CinematicProductOps *p,
    MarvelNYCutOps *in,MarvelNYCutPlayerOps *outer)
{
    if (!e||e->bound||e->failed||!casts||!casts->armed||casts->effects_ctx||!source||!source->accepted||
        !p||!in||!outer||!p->read_mode||!p->write_step_playing||!p->visit_base_reset||!p->visit_base_tick||!p->scene_ready||
        !p->set_actor_active||!p->send_cinematic_lock||!p->send_cinematic_unlock||
        !p->resolve_native_animator||!p->native_animator_ready||!p->prepare_native_clip||!p->bind_typed_animation_id||
        !p->actor_play_animation||!p->set_animator_rgba||!p->sound_is_looped||!p->sound_index||
        !p->play_sound_id||!p->play_loop_index||!p->sound_is_playing||!p->play_music_id||
        !p->music_is_playing||!p->stop_music)
        return false;
    /* Check same actual native source section before original owner
     * consumes/moves its prepared program. */
    CutscenePlayer *cp=casts->controller;
    const MarvelNYCutProgram *prepared=casts->driver?&casts->driver->source->prepared:casts->runtime_program;
    if (!cp||!prepared||source->source.program!=prepared||
        source->first_vo>e->native_vo_total||source->vo_count>e->native_vo_total-source->first_vo||
        (source->vo_count&&!cp->vos)||
        !marvel_stage01_native_cinematic_matches_complete(source,cp->cs,cp->data,cp->castData,
            prepared->cast_count,cp->actionData,prepared->action_count,
            source->vo_count?cp->vos+source->first_vo:NULL,source->vo_count))
        return false;
    /* Camera may not have visited its first original Reset yet, but it
     * must already be the concrete bound same-room native owner. */
    if(p->camera&&(!p->camera->bound||p->camera->scene!=casts->scene||
        p->camera->scene_id!=casts->scene_id||p->camera->ids!=casts->ids))return false;
    const size_t native_vo_total=e->native_vo_total;
    *e=(MarvelStage01NativeCinematicEffects){.native_vo_total=native_vo_total,.casts=casts,.sections=source,.product=p,.flags=source->flags,
        .background={0,0,0,255},.previous_phase=MARVEL_NY_CUT_PLAYER_UNINITIALIZED,.bound=true};
    casts->effects_ctx=e;
    /* Actual source FSM constructor #9747 initializes current/next/
     * previous to 255, not the native stock CutscenePlayer zero state. */
    cp->state=MARVEL_NY_CUT_PLAYER_UNINITIALIZED;
    cp->proxy.blocking=source->flags.block_wave_completion;
    *in=(MarvelNYCutOps){.ctx=casts,.reset_prefix=reset_prefix,.clear_reset_lock_owner=clear_reset_owner,
        .set_active=set_active,.set_anim_rgba=set_rgba,.spawn_players=spawn_players,
        .resolve_animation=animation,.actor_play_animation=actor_animation,.animator_replay=replay,
        .animator_select=select_animation,.sound_info=sound_info,.sound_request=sound,
        .loop_sound_request=loop_sound,.sound_playing=sound_playing,.music_request=music,
        .music_playing=music_playing,.screen_fade=screen_fade,.screen_is_fading=screen_is_fading,
        .start_effects_after_resolve=start_effects,.stop=stop,
        .camera_view=p->camera?camera_view:NULL,.camera_shake=p->camera?camera_shake:NULL,
        .camera_fade=p->camera?camera_fade:NULL,.despawn_actor=p->despawn_actor?despawn_actor:NULL,
        .try_animation_name=try_animation_name,.stop_music=stop_music,
        .vo_choose=p->vo&&p->vo_characters&&p->vo_sound_scratch?vo_choose:NULL,
        .play_sound_index=p->play_sound_index?play_sound_index:NULL,
        .sound_index_playing=p->sound_index_playing?sound_index_playing:NULL};
    if (!marvel_stage01_intro_cast_ops(casts,in)) {e->failed=true;return false;}
    *outer=(MarvelNYCutPlayerOps){.ctx=e,.view=view,.apply_level_start_spawner_lock=apply_level_start_lock,
        .set_failsafe=failsafe,.base_reset=base_reset,.fade_reset=fade_reset,
        .publish_cut_lock_flag=cut_lock_flag,.set_time=time_value,
        .disable_active_and_start_active=disable_active,.set_force_network_sync=force_sync,
        .publish_state=publish_state,.set_background_black=background_black,.base_tick=base_tick,
        .scene_ready=scene_ready,.fade_tick=fade_tick};
    return true;
}
