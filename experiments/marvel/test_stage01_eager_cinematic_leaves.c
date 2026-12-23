/* Host fixture only: typed input is the actual private source program.
 * Callback receivers are explicit isolated test doubles, never production
 * native actors, animation data, selected roster, camera or audio. */
#include "cooked_cutscene_actions_live.h"
#include "marvel_stage01_native_vo.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
static uint8_t payload[65536];
static MarvelNYCutCast casts[128];
static MarvelNYCutChapter chapters[32];
static MarvelNYCutAction actions[256];
static MarvelCookedVoice voices[128];
static MarvelNYCutProgram program;
static unsigned init_count,resolve_count,position_count,shake_count,fade_count,despawn_count,flip_count,initial_count,stop_count,vo_count,play_count;
static bool scene_present=true,camera_present=true,shaking,fading,animation_finished;
static int32_t current_animation;
static const MarvelCookedCutsceneAction *expected;
static const MarvelCookedVoice *expected_voices;
static size_t expected_voice_count;
static float last_pos[3],last_duration;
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
{ if (!one_id(ctx,id)||!v)return false;*v=(MarvelNYCutView){.can_do=true,.active=true,.actor=id+1000,.animator=id+2000,.animated_actor_class=true,.position={(float)id,1,2},.animation_finished=animation_finished,.current_animation=current_animation};return true; }
static bool set_position(void *ctx,MarvelStage01Id id,const float v[3])
{ if(!one_id(ctx,id)||!v)return false;++position_count;memcpy(last_pos,v,sizeof last_pos);return true; }
static bool resolve(void *ctx,MarvelStage01Id cast,uint8_t id,MarvelStage01Id *seat,MarvelStage01Id *actor)
{
    if (!one_id(ctx,cast)||!seat||!actor||id>=4) return false;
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
static MarvelCookedBytes clip(unsigned n)
{
    switch(n){case 0:return expected->u.hop.antic_anim;case 1:return expected->u.hop.jump_anim;
    case 2:return expected->u.hop.peak_anim;case 3:return expected->u.hop.fall_anim;
    case 4:return expected->u.hop.land_anim;default:return expected->u.hop.end_anim;}
}
static bool actor_animation(void *ctx,MarvelStage01Id id,MarvelCookedBytes a)
{
    if(!one_id(ctx,id))return false;
    if(expected&&expected->kind==MARVEL_COOKED_CUT_HOP) {
        for(unsigned i=0;i<6;++i){MarvelCookedBytes c=clip(i);if(a.data==c.data&&a.size==c.size){current_animation=(int32_t)i;return true;}}
        return false;
    }
    return true;
}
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

static bool camera_view_fixture(void *ctx,MarvelStage01Id id,bool *s,bool *c,bool *sh,bool *f)
{if(!one_id(ctx,id))return false;*s=scene_present;*c=camera_present;*sh=shaking;*f=fading;return true;}
static bool shake_fixture(void *ctx,MarvelStage01Id id,const float v[2],float d)
{if(!one_id(ctx,id)||memcmp(v,expected->u.camera_shake.intensity,sizeof expected->u.camera_shake.intensity)||d!=expected->u.camera_shake.duration)return false;++shake_count;shaking=true;return true;}
static bool fade_fixture(void *ctx,MarvelStage01Id id,bool start,float d,const uint8_t rgba[4])
{if(!one_id(ctx,id)||start!=(expected->u.fade.mode==1)||memcmp(rgba,expected->u.fade.rgba,4))return false;++fade_count;last_duration=d;fading=d>0.f;return true;}
static bool despawn_fixture(void *ctx,MarvelStage01Id id)
{if(!one_id(ctx,id)||id<1000)return false;++despawn_count;return true;}
static bool flip_fixture(void *ctx,MarvelStage01Id id,bool flag)
{if(!one_id(ctx,id)||flag!=expected->u.flag)return false;++flip_count;return true;}
static bool initial_fixture(void *ctx,MarvelStage01Id id,const float xyz[3])
{if(!one_id(ctx,id)||!xyz)return false;++initial_count;memcpy(last_pos,xyz,sizeof last_pos);return true;}
static bool try_clip(void *ctx,MarvelStage01Id id,MarvelCookedBytes name,int32_t *found,int32_t *current)
{
    if(!one_id(ctx,id))return false;
    *current=current_animation;*found=-1;
    if(!name.size)return true;
    for(unsigned i=0;i<6;++i){MarvelCookedBytes c=clip(i);if(name.data==c.data&&name.size==c.size){*found=(int32_t)i;return true;}}
    return false;
}
static bool stop_music_fixture(void *ctx,float duration)
{if(ctx!=&program||duration!=(expected->u.duration>0.f?expected->u.duration:.2f))return false;++stop_count;return true;}
static bool choose_fixture(void *ctx,const MarvelCookedVoice *v,size_t n,bool alive,int32_t *id)
{if(ctx!=&program||v!=expected_voices||n!=expected_voice_count||alive!=expected->u.voices.needs_alive)return false;++vo_count;*id=42;return true;}
static bool play_index_fixture(void *ctx,int32_t id)
{if(ctx!=&program||id!=42)return false;++play_count;return true;}
static bool playing_index_fixture(void *ctx,int32_t id,bool *out)
{if(ctx!=&program||id!=42)return false;*out=false;return true;}
static MarvelNYCutOps ops={
    .ctx=&program,.init_cast=init_cast,.reset_prefix=one_id,.reset_cast=reset_cast,
    .clear_reset_lock_owner=one_id,.get_cast=get_cast,.cast_tick=one_id_dt,.cast_post=one_id,
    .set_position=set_position,.set_visible=one_id_flag,.set_active=one_id_flag,.set_alpha=one_id_float,
    .set_anim_rgba=one_id_rgba,.resolve_player=resolve,.spawn_player=spawn,.spawn_players=spawn_all,
    .get_curve=curve,.sample_curve=sample,.resolve_animation=animation,.actor_play_animation=actor_animation,
    .animator_replay=one_id,.animator_select=select_anim,.sound_info=sound_info,.sound_request=sound,
    .loop_sound_request=loop_sound,.sound_playing=sound_playing,.music_request=music,.music_playing=playing_music,
    .screen_fade=screen_fade,.screen_is_fading=screen_is_fading,.start_effects_after_resolve=one_id,.stop=one_id_flag,
    .camera_view=camera_view_fixture,.camera_shake=shake_fixture,.camera_fade=fade_fixture,
    .despawn_actor=despawn_fixture,.set_horizontal_flip=flip_fixture,.set_initial_position=initial_fixture,
    .try_animation_name=try_clip,.stop_music=stop_music_fixture,.vo_choose=choose_fixture,
    .play_sound_index=play_index_fixture,.sound_index_playing=playing_index_fixture};
int main(void)
{
    size_t n=fread(payload,1,sizeof payload,stdin);
    MarvelNYCutBuffers b={casts,chapters,actions,128,32,256};MarvelCookedActionIssue issue;
    if(!n||!feof(stdin)||!marvel_ny_cut_program_read_complete((MarvelCookedBytes){payload,n},&b,voices,128,&program,&issue))return 1;
    bool extended=false;
    for(size_t i=0;i<program.action_count;++i)
        if(program.actions[i].authored.kind>=MARVEL_COOKED_CUT_SHAKE_CAMERA||program.actions[i].authored.kind==MARVEL_COOKED_CUT_VO_FROM_LIST)extended=true;
    if(!extended)return 0;
    MarvelNYCutOps missing=ops;
    missing.camera_view=NULL;missing.vo_choose=NULL;missing.try_animation_name=NULL;missing.set_horizontal_flip=NULL;
    missing.set_initial_position=NULL;missing.stop_music=NULL;missing.despawn_actor=NULL;
    bool requires=false;
    for(size_t i=0;i<program.action_count;++i)
        if(program.actions[i].authored.kind!=MARVEL_COOKED_CUT_WAIT_ANIMATION_FINISH&&
            (program.actions[i].authored.kind>=MARVEL_COOKED_CUT_SHAKE_CAMERA||program.actions[i].authored.kind==MARVEL_COOKED_CUT_VO_FROM_LIST))requires=true;
    if(requires&&(marvel_ny_cut_program_init(&program,&missing,1)||init_count))return 2;
    if(!marvel_ny_cut_program_init(&program,&ops,1))return 3;
    for(size_t i=0;i<program.action_count;++i) {
        MarvelNYCutAction *q=program.actions+i;
        expected=&q->authored;
        if(expected->kind<MARVEL_COOKED_CUT_SHAKE_CAMERA&&expected->kind!=MARVEL_COOKED_CUT_VO_FROM_LIST)continue;
        expected_voices=expected->kind==MARVEL_COOKED_CUT_VO_FROM_LIST?program.voices+q->first_voice:NULL;
        expected_voice_count=expected->kind==MARVEL_COOKED_CUT_VO_FROM_LIST?expected->u.voices.count:0;
        bool done=false;
        unsigned previous=shake_count+fade_count+despawn_count+flip_count+initial_count+stop_count+vo_count+play_count+position_count;
        if(!marvel_ny_cut_action_start(&program,&ops,i,true))return 4;
        switch(expected->kind) {
        case MARVEL_COOKED_CUT_SHAKE_CAMERA:
            if(!marvel_ny_cut_action_done(&program,&ops,i,&done)||!done)return 5;
            shaking=false;if(!marvel_ny_cut_action_done(&program,&ops,i,&done)||done)return 6;
            break;
        case MARVEL_COOKED_CUT_CAMERA_FADE:
            if(last_duration!=expected->u.fade.duration)return 7;
            fading=false;if(!marvel_ny_cut_action_tick(&program,&ops,i,0.f)||last_duration!=0.f)return 8;
            break;
        case MARVEL_COOKED_CUT_HOP:
            animation_finished=true;
            for(unsigned k=0;k<12;++k){if(!marvel_ny_cut_action_tick(&program,&ops,i,fmaxf(expected->u.hop.duration,.01f)))return 9;}
            if(!marvel_ny_cut_action_done(&program,&ops,i,&done)||!done||memcmp(last_pos,q->target,sizeof last_pos))return 10;
            animation_finished=false;break;
        case MARVEL_COOKED_CUT_WAIT_ANIMATION_FINISH:
            animation_finished=true;if(!marvel_ny_cut_action_done(&program,&ops,i,&done)||!done)return 11;
            animation_finished=false;break;
        case MARVEL_COOKED_CUT_VO_FROM_LIST:
            if(!marvel_ny_cut_action_done(&program,&ops,i,&done)||!done||q->sound_index!=42)return 12;
            break;
        case MARVEL_COOKED_CUT_STOP_MUSIC:
            if(!marvel_ny_cut_action_done(&program,&ops,i,&done)||!done)return 13;
            break;
        default:break;
        }
        unsigned after=shake_count+fade_count+despawn_count+flip_count+initial_count+stop_count+vo_count+play_count+position_count;
        if(expected->kind!=MARVEL_COOKED_CUT_WAIT_ANIMATION_FINISH&&after<=previous)return 14;
    }
    printf("actual parsed extended leaves: shake=%u fade=%u despawn=%u flip=%u initial=%u stop=%u vo=%u played=%u position=%u\n",
        shake_count,fade_count,despawn_count,flip_count,initial_count,stop_count,vo_count,play_count,position_count);
    return 0;
}
