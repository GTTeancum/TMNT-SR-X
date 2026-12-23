/* Host regression for original Cutscene.Start enumerator ordering.
 * Stdin is the actual decoded original room Intro payload. Native lock
 * observer/event is a fixture, not a playable room or actual player. */
#include "cooked_cutscene_actions_live.h"
#include "cutscene.h"
#include <stdio.h>
#include <string.h>

static uint8_t payload[65536];
static MarvelNYCutCast casts[128];
static MarvelNYCutChapter chapters[32];
static MarvelNYCutAction actions[256];
static MarvelNYCutProgram program;
static Scene scene;
static CutscenePlayer cp;
static SceneObject lock_observer;
static LvlCutscene native_section={.castCount=21,.actionCount=1};
static LvlCutsceneAction native_action={.kind=CS_MARVEL_TELEPORT};
static unsigned init_count,resolve_count,effects_count,lock_count,position_count;
static bool saw_playing,saw_preaction,fail_after_lock;

static bool playing(void *ctx,const CutscenePlayer *actor)
{
    return ctx==&program&&actor==&cp&&actor->state==1&&program.begun&&!program.exhausted&&!program.failed;
}
static const CutscenePlayerDriver test_driver={.isPlaying=playing};
static void on_lock(SceneObject *o,Scene *s,SceneObject *sender,int message,const void *param)
{
    (void)param;
    if (o!=&lock_observer||s!=&scene||sender!=&cp.proxy.obj||message!=MSG_CUTSCENE_LOCK) return;
    ++lock_count;
    saw_playing=cutscenePlayerIsPlaying(&cp);
    saw_preaction=program.cursor==0&&position_count==0;
}
static const ObjectVT observer_vt={.message=on_lock};

static bool init_cast(void *ctx,MarvelStage01Id owner,const MarvelCookedCutsceneCast *c,MarvelStage01Id *out)
{
    if (ctx!=&program||owner!=1||!c||!out)return false;
    *out=++init_count;return true;
}
static bool one_id(void *ctx,MarvelStage01Id id){return ctx==&program&&id!=0;}
static bool one_id_dt(void *ctx,MarvelStage01Id id,float dt){(void)dt;return one_id(ctx,id);}
static bool one_id_flag(void *ctx,MarvelStage01Id id,bool f){(void)f;return one_id(ctx,id);}
static bool one_id_float(void *ctx,MarvelStage01Id id,float f){(void)f;return one_id(ctx,id);}
static bool one_id_rgba(void *ctx,MarvelStage01Id id,const uint8_t f[4]){(void)f;return one_id(ctx,id);}
static bool reset_cast(void *ctx,MarvelStage01Id id,const MarvelCookedCutsceneCast *a)
{ return one_id(ctx,id)&&a; }
static bool get_cast(void *ctx,MarvelStage01Id id,MarvelNYCutView *v)
{ if (!one_id(ctx,id)||!v)return false;*v=(MarvelNYCutView){.can_do=true,.active=true};return true; }
static bool set_position(void *ctx,MarvelStage01Id id,const float v[3])
{ if(!one_id(ctx,id)||!v)return false;++position_count;return true; }
static bool resolve(void *ctx,MarvelStage01Id cast,uint8_t id,MarvelStage01Id *seat,MarvelStage01Id *actor)
{
    if (!one_id(ctx,cast)||!seat||!actor||id>=4||!program.begun) return false;
    ++resolve_count;*seat=0;*actor=0;return true;
}
static bool spawn(void *ctx,MarvelStage01Id id,const float v[3],bool at,bool force)
{(void)at;(void)force;return one_id(ctx,id)&&v;}
static bool spawn_all(void *ctx,const float v[3],bool at,bool force)
{(void)at;(void)force;return ctx==&program&&v;}
static bool curve(void *ctx,MarvelStage01Id id,MarvelStage01Id *out)
{if(!one_id(ctx,id)||!out)return false;*out=0;return true;}
static bool sample(void *ctx,MarvelStage01Id id,float t,MarvelNYCutCurve *out)
{(void)t;if(!one_id(ctx,id)||!out)return false;*out=(MarvelNYCutCurve){0};return true;}
static bool animation(void *ctx,MarvelStage01Id id,MarvelCookedBytes a,MarvelCookedBytes b,int32_t *x,int32_t *y)
{(void)a;(void)b;if(!one_id(ctx,id)||!x||!y)return false;*x=*y=0;return true;}
static bool actor_animation(void *ctx,MarvelStage01Id id,MarvelCookedBytes a)
{(void)a;return one_id(ctx,id);}
static bool select_anim(void *ctx,MarvelStage01Id id,int32_t a)
{(void)a;return one_id(ctx,id);}
static bool sound_info(void *ctx,MarvelCookedBytes a,bool *loop,int32_t *id)
{(void)a;if(ctx!=&program||!loop||!id)return false;*loop=false;*id=0;return true;}
static bool sound(void *ctx,MarvelCookedBytes a){(void)a;return ctx==&program;}
static bool loop_sound(void *ctx,int32_t id){(void)id;return ctx==&program;}
static bool sound_playing(void *ctx,MarvelCookedBytes a,bool *out)
{(void)a;if(ctx!=&program||!out)return false;*out=false;return true;}
static bool music(void *ctx,MarvelCookedBytes a,bool loop){(void)a;(void)loop;return ctx==&program;}
static bool playing_music(void *ctx,bool *out)
{if(ctx!=&program||!out)return false;*out=false;return true;}
static bool screen_fade(void *ctx,MarvelStage01Id id,bool flag,float f,const uint8_t rgba[4])
{(void)flag;(void)f;return one_id(ctx,id)&&rgba;}
static bool screen_is_fading(void *ctx,MarvelStage01Id id,bool *out)
{if(!one_id(ctx,id)||!out)return false;*out=false;return true;}
static bool start_effects(void *ctx,MarvelStage01Id id)
{
    if (!one_id(ctx,id)||id!=1||resolve_count!=4) return false;
    ++effects_count;
    /* Symbolic native MSG_CUTSCENE_LOCK is the semantic counterpart of
     * original #15; don't send the raw original integer into native slots. */
    sceneBroadcast(&scene,&cp.proxy.obj,MSG_CUTSCENE_LOCK,NULL);
    return saw_playing&&saw_preaction&&!fail_after_lock;
}
static const MarvelNYCutOps ops={
    .ctx=&program,.init_cast=init_cast,.reset_prefix=one_id,.reset_cast=reset_cast,
    .clear_reset_lock_owner=one_id,.get_cast=get_cast,.cast_tick=one_id_dt,.cast_post=one_id,
    .set_position=set_position,.set_visible=one_id_flag,.set_active=one_id_flag,.set_alpha=one_id_float,
    .set_anim_rgba=one_id_rgba,.resolve_player=resolve,.spawn_player=spawn,.spawn_players=spawn_all,
    .get_curve=curve,.sample_curve=sample,.resolve_animation=animation,.actor_play_animation=actor_animation,
    .animator_replay=one_id,.animator_select=select_anim,.sound_info=sound_info,.sound_request=sound,
    .loop_sound_request=loop_sound,.sound_playing=sound_playing,.music_request=music,
    .music_playing=playing_music,.screen_fade=screen_fade,.screen_is_fading=screen_is_fading,
    .start_effects_after_resolve=start_effects,.stop=one_id_flag
};
static bool test(size_t n,bool should_fail)
{
    const MarvelNYCutBuffers b={casts,chapters,actions,128,32,256};
    MarvelCookedActionIssue issue;
    program=(MarvelNYCutProgram){0};
    init_count=resolve_count=effects_count=lock_count=position_count=0;
    saw_playing=saw_preaction=false;fail_after_lock=should_fail;
    cp=(CutscenePlayer){.state=1,.cs=&native_section,.actionData=&native_action,
        .authoredDriver=&test_driver,.authoredOwner=&program,.scene=&scene};
    cp.proxy.obj.kind=OBJ_CUTSCENE;
    if (!marvel_ny_cut_program_read((MarvelCookedBytes){payload,n},&b,&program,&issue)||
        program.cast_count!=21||program.action_count!=29||
        !marvel_ny_cut_program_init(&program,&ops,1)||init_count!=21) return false;
    const bool ok=marvel_ny_cut_program_begin(&program,&ops,true,true,true);
    if (ok==should_fail||effects_count!=1||lock_count!=1||!saw_playing||!saw_preaction||
        resolve_count!=4) return false;
    if (should_fail) {
        if (!program.failed||!program.begun||program.cursor!=0||position_count!=0||
            marvel_ny_cut_program_begin(&program,&ops,true,true,true)||
            marvel_ny_cut_program_reset(&program,&ops)||effects_count!=1||resolve_count!=4)
            return false;
    } else if (program.failed||program.cursor!=4||position_count==0||
               !cutscenePlayerIsPlaying(&cp)) return false;
    return true;
}
int main(void)
{
    const size_t n=fread(payload,1,sizeof payload,stdin);
    if (!n||!feof(stdin)) return 1;
    sceneInit(&scene,NULL,NULL,NULL);
    lock_observer=(SceneObject){.vt=&observer_vt,.initialized=true};
    sceneLink(&scene,MSG_CUTSCENE_LOCK,&lock_observer);
    if (!test(n,false)) { puts("ordering fixture failed");return 2; }
    puts("Actual Intro source order: 4 PlayerCast resolves, native synchronous lock observer sees playing BEFORE first action");
    if (!test(n,true)) { puts("sticky failure fixture failed");return 3; }
    puts("Failure after emitted lock remains sticky; no initial actions, no reset/replay");
    sceneFree(&scene);
    return 0;
}
