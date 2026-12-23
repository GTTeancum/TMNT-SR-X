#include "marvel_stage01_native_room_cinematic.h"

bool marvel_stage01_native_room_cinematic_matches(
    const MarvelStage01NativeRoomCinematic *d,const CutscenePlayer *cp,const Scene *scene)
{
    SceneObject *object=NULL;
    return d&&d->bound&&!d->retired&&!d->failed&&cp&&scene&&
        d->controller==cp&&d->scene==scene&&cp->scene==scene&&
        d->ids&&d->ids->scene==scene&&d->sections&&d->sections->accepted&&
        d->program&&d->sections->source.program==d->program&&
        !d->program->failed&&cp->cs&&cp->data&&cp->casts&&cp->castData&&cp->actionData&&
        cp->cs->castCount==(int32_t)d->program->cast_count&&
        cp->cs->actionCount==(int32_t)d->program->action_count&&
        marvel_scene_identity_resolve(d->ids,d->controller_id,&object)&&object==&cp->proxy.obj&&
        object->kind==OBJ_CUTSCENE;
}
static bool fail(MarvelStage01NativeRoomCinematic *d)
{if(d)d->failed=true;return false;}

static bool resolve(void *ctx,CutscenePlayer *cp)
{
    MarvelStage01NativeRoomCinematic *d=ctx;
    if (!marvel_stage01_native_room_cinematic_matches(d,cp,cp->scene)||d->resolved)
        return fail(d);
    if (d->first_spawn_marker&&!marvel_ny_cut_require_stage01_first_spawn(
            d->program,d->controller_id,d->first_spawn_marker))
        return fail(d);
    if (!marvel_ny_cut_program_init(d->program,d->inner,d->controller_id))
        return fail(d);
    d->player=(MarvelNYCutPlayerBridge){.program=d->program,.inner=d->inner,.outer=d->outer,
        .required_active_scene=d->scene_id};
    d->resolved=true;
    return true;
}
static bool reset(void *ctx,CutscenePlayer *cp,Scene *s)
{
    MarvelStage01NativeRoomCinematic *d=ctx;
    return (marvel_stage01_native_room_cinematic_matches(d,cp,s)&&d->resolved&&
        marvel_ny_cut_player_reset(&d->player))||fail(d);
}
static bool tick(void *ctx,CutscenePlayer *cp,Scene *s,float dt)
{
    MarvelStage01NativeRoomCinematic *d=ctx;
    return (marvel_stage01_native_room_cinematic_matches(d,cp,s)&&d->resolved&&
        marvel_ny_cut_player_tick(&d->player,dt))||fail(d);
}
static bool start(void *ctx,CutscenePlayer *cp)
{
    MarvelStage01NativeRoomCinematic *d=ctx;
    return (marvel_stage01_native_room_cinematic_matches(d,cp,cp->scene)&&d->resolved&&
        d->explicit_start&&d->explicit_start(d->owner_ctx,d))||fail(d);
}
static bool playing(void *ctx,const CutscenePlayer *cp)
{
    const MarvelStage01NativeRoomCinematic *d=ctx;
    /* Original CutscenePlayer.IsPlaying #19758: outer state 1 AND
     * inner IsDone false. Inner enumerator starts before lock effects. */
    return marvel_stage01_native_room_cinematic_matches(d,cp,cp->scene)&&d->resolved&&
        cp->state==MARVEL_NY_CUT_PLAYER_PLAYING&&d->program->begun&&!d->program->exhausted;
}
static bool done(void *ctx,const CutscenePlayer *cp)
{
    const MarvelStage01NativeRoomCinematic *d=ctx;
    return marvel_stage01_native_room_cinematic_matches(d,cp,cp->scene)&&d->resolved&&
        cp->state==MARVEL_NY_CUT_PLAYER_FINISHED;
}
static void retire(void *ctx,CutscenePlayer *cp)
{
    MarvelStage01NativeRoomCinematic *d=ctx;
    if (!d||d->retired||d->controller!=cp)return;
    d->bound=false;d->retired=true;
    d->retire_storage(d->owner_ctx,d);
}
bool marvel_stage01_native_room_cinematic_bind(MarvelStage01NativeRoomCinematic *d)
{
    static const CutscenePlayerDriver driver={.resolve=resolve,.reset=reset,.tick=tick,
        .start=start,.isPlaying=playing,.isDone=done,.retire=retire};
    if (!d||d->bound||d->resolved||d->retired||d->failed||!d->scene||!d->controller||
        !d->scene_id||!d->controller_id||!d->ids||!d->program||!d->inner||!d->outer||
        !d->sections||!d->sections->accepted||!d->retire_storage||d->program->initialized||
        d->program->owner||d->program->begun||d->program->required_spawn_marker||
        d->sections->source.program!=d->program)
        return false;
    const MarvelStage01TypedCatalog *catalog=d->sections->source.room;
    if (!catalog||!catalog->objects||catalog->object_count>catalog->object_capacity||
        d->sections->source.actor_ordinal>=catalog->object_count) return false;
    const MarvelStage01TypedActor *row=catalog->objects+d->sections->source.actor_ordinal;
    const bool intro=marvel_cooked_string_equals(row->common.name,"IntroCutscene");
    if (intro!=(d->first_spawn_marker!=0)) return false;
    if (!intro)
        for (size_t i=0;i<d->program->action_count;++i)
            if (d->program->actions[i].authored.kind==MARVEL_COOKED_CUT_SPAWN_PLAYER)
                return false; /* actual source census: only Intro contains SpawnPlayer */
    CutscenePlayer *cp=d->controller;
    if (!cutscenePlayerRequiresAuthoredDriver(cp)||
        d->sections->first_vo>d->native_vo_total||d->sections->vo_count>d->native_vo_total-d->sections->first_vo||
        (d->sections->vo_count&&!cp->vos)||
        !marvel_stage01_native_cinematic_matches_complete(d->sections,cp->cs,cp->data,cp->castData,
            d->program->cast_count,cp->actionData,d->program->action_count,
            d->sections->vo_count?cp->vos+d->sections->first_vo:NULL,d->sections->vo_count))
        return false;
    d->bound=true;
    if (!marvel_stage01_native_room_cinematic_matches(d,cp,d->scene)||
        !cutscenePlayerBindAuthoredDriver(cp,&driver,d)) {
        d->bound=false;return false;
    }
    /* Original IsBlockingWaveCompletion #19755 is authored flag AND not
     * Finished. Native WaveProxy must reflect the actual source flag even
     * before first reset; Crowd false is not a permanent stock blocker. */
    cp->proxy.blocking=d->sections->flags.block_wave_completion;
    return true;
}
