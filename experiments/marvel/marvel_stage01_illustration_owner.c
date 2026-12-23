#include "marvel_stage01_illustration_owner.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01IllustrationOwner*o){if(o)o->failed=true;return false;}
static bool owns(MarvelStage01IllustrationOwner*o,MarvelStage01Id id)
{return o&&!o->failed&&id==o->actor&&o->ops->owns_actual_context(o->ops->ctx,o->context,id);}
static MarvelStage01IllustrationCast *find(MarvelStage01IllustrationOwner*o,MarvelStage01Id id)
{if(!owns(o,o->actor))return NULL;for(size_t i=0;i<6;++i)if(o->cast[i].live&&o->cast[i].identity==id)return o->cast+i;return NULL;}
static bool art_owns(MarvelStage01IllustrationOwner*o,MarvelStage01IllustrationCast*c)
{return c&&o->ops->art->owns_animation(o->ops->art->ctx,c->source->animation_set,&c->lease);}
static bool prepare_clip(MarvelStage01IllustrationOwner*o,MarvelStage01IllustrationCast*c,int index)
{return art_owns(o,c)&&index>=0&&animatorRequireMarvelClip(&c->animator,(unsigned)index)&&
    animLoadRequiredVariantClip(c->lease.view,(unsigned)index,c->lease.texture_variant);}
static bool native_init(void*ctx,MarvelStage01Id actor,const MarvelCookedCutsceneCast*a,MarvelStage01Id*out)
{
    MarvelStage01IllustrationOwner*o=ctx;if(!owns(o,actor)||!a||!out||a->kind!=MARVEL_COOKED_CAST_ANIMATION||
        !marvel_cooked_string_equals(a->animation_set,"Animations\\CutsceneIllustrated\\Stage01Intro\\Stage01Intro")||
        a->render_flash_texture||*o->serial==UINT64_MAX)return false;
    for(size_t i=0;i<6;++i)if(&o->cast_source[i].authored==a){
        MarvelStage01IllustrationCast*c=o->cast+i;if(c->live)return false;c->source=a;
        if(!o->ops->art->acquire_animation(o->ops->art->ctx,a->animation_set,(MarvelCookedBytes){0},0,&c->lease)||
            !c->lease.view||!c->lease.resource||!c->lease.lease||!c->lease.source_generation||
            !art_owns(o,c)||c->lease.texture_variant!=0||c->lease.view->hdr->paletteRows)return false;
        animatorInit(&c->animator,c->lease.view);c->identity=++*o->serial;c->live=true;*out=c->identity;
        return true;
    }return false;
}
static bool reset_cast(void*ctx,MarvelStage01Id id,const MarvelCookedCutsceneCast*a)
{
    MarvelStage01IllustrationOwner*o=ctx;MarvelStage01IllustrationCast*c=find(o,id);
    if(!art_owns(o,c)||c->source!=a)return false;
    /* Base #19445 virtual position clear and alpha one. AnimationCast
     * #19483 Reset then actual AnimationID.GetAnimID; empty ID=-1 in source,
     * source native setter selects ordinal0, not an invented named clip. */
    c->visible=a->start_visible;memset(c->position,0,sizeof c->position);
    c->alpha=1;memset(c->rgba,255,4);c->flip=a->start_horizontal_flipped;
    animatorReset(&c->animator);
    int index=-1;
    if(a->start_animation.size){
        char name[128];if(a->start_animation.size>=sizeof name||memchr(a->start_animation.data,0,a->start_animation.size))return false;
        memcpy(name,a->start_animation.data,a->start_animation.size);name[a->start_animation.size]=0;
        index=animFind(c->lease.view,name);if(index<0)return false;
    }
    if(!prepare_clip(o,c,index<0?0:index))return false;
    animatorSetAnim(&c->animator,index);return !animatorMarvelMessageFault(&c->animator);
}
static bool read_cast(void*ctx,MarvelStage01Id id,MarvelNYCutView*v)
{
    MarvelStage01IllustrationOwner*o=ctx;MarvelStage01IllustrationCast*c=find(o,id);
    if(!v||!art_owns(o,c))return false;
    *v=(MarvelNYCutView){.animator=id,.alpha=c->alpha,.animation_finished=c->animator.finished,.can_do=true};
    memcpy(v->position,c->position,sizeof v->position);memcpy(v->anim_rgba,c->rgba,4);return true;
}
static bool tick_cast(void*ctx,MarvelStage01Id id,float dt)
{MarvelStage01IllustrationOwner*o=ctx;MarvelStage01IllustrationCast*c=find(o,id);if(!art_owns(o,c))return false;
 if(c->visible){animatorTick(&c->animator,dt);}
 return !animatorMarvelMessageFault(&c->animator);}
static bool post_cast(void*ctx,MarvelStage01Id id){return find(ctx,id)!=NULL;}
static bool position(void*ctx,MarvelStage01Id id,const float p[3])
{MarvelStage01IllustrationCast*c=find(ctx,id);if(!c||!p||!isfinite(p[0])||!isfinite(p[1])||!isfinite(p[2]))return false;memcpy(c->position,p,sizeof c->position);return true;}
static bool visible(void*ctx,MarvelStage01Id id,bool v){MarvelStage01IllustrationCast*c=find(ctx,id);if(!c)return false;c->visible=v;return true;}
static bool alpha(void*ctx,MarvelStage01Id id,float v){MarvelStage01IllustrationCast*c=find(ctx,id);if(!c||!isfinite(v))return false;c->alpha=fminf(1,fmaxf(0,v));c->rgba[3]=(uint8_t)(c->alpha*255.f);return true;}
static bool rgba(void*ctx,MarvelStage01Id id,const uint8_t v[4]){MarvelStage01IllustrationCast*c=find(ctx,id);if(!c||!v)return false;memcpy(c->rgba,v,4);return true;}
static bool prefix(void*ctx,MarvelStage01Id id){return owns(ctx,id);}
static bool start_effects(void*ctx,MarvelStage01Id id){MarvelStage01IllustrationOwner*o=ctx;return owns(o,id)&&o->ops->start_effects(o->ops->ctx,id,o->cut_lock);}
static bool stop_effects(void*ctx,MarvelStage01Id id,bool unlock){MarvelStage01IllustrationOwner*o=ctx;return owns(o,id)&&o->ops->stop_effects(o->ops->ctx,id,unlock);}
/* Positively absent from this actual 35-action program. Refuse if reached. */
static bool no_active(void*c,MarvelStage01Id i,bool v){(void)c;(void)i;(void)v;return false;}
static bool no_player(void*c,MarvelStage01Id i,uint8_t j,MarvelStage01Id*s,MarvelStage01Id*a){(void)c;(void)i;(void)j;(void)s;(void)a;return false;}
static bool no_spawn(void*c,MarvelStage01Id i,const float p[3],bool a,bool f){(void)c;(void)i;(void)p;(void)a;(void)f;return false;}
static bool no_spawn_all(void*c,const float p[3],bool a,bool f){return no_spawn(c,0,p,a,f);}
static bool no_curve(void*c,MarvelStage01Id i,MarvelStage01Id*r){(void)c;(void)i;(void)r;return false;}
static bool no_sample(void*c,MarvelStage01Id i,float f,MarvelNYCutCurve*p){(void)c;(void)i;(void)f;(void)p;return false;}
static bool no_anim(void*c,MarvelStage01Id i,MarvelCookedBytes a,MarvelCookedBytes b,int32_t*x,int32_t*y){(void)c;(void)i;(void)a;(void)b;(void)x;(void)y;return false;}
static bool no_actor_anim(void*c,MarvelStage01Id i,MarvelCookedBytes n){(void)c;(void)i;(void)n;return false;}
static bool no_replay(void*c,MarvelStage01Id i){(void)c;(void)i;return false;}
static bool no_select(void*c,MarvelStage01Id i,int32_t j){(void)c;(void)i;(void)j;return false;}
static bool sound_info(void*c,MarvelCookedBytes b,bool*l,int32_t*i){MarvelStage01IllustrationOwner*o=c;return owns(o,o->actor)&&o->ops->sound_info(o->ops->ctx,b,l,i);}
static bool sound(void*c,MarvelCookedBytes b){MarvelStage01IllustrationOwner*o=c;return owns(o,o->actor)&&o->ops->sound_request(o->ops->ctx,b);}
static bool sound_loop(void*c,int32_t i){MarvelStage01IllustrationOwner*o=c;return owns(o,o->actor)&&o->ops->loop_sound_request(o->ops->ctx,i);}
static bool sound_playing(void*c,MarvelCookedBytes b,bool*v){MarvelStage01IllustrationOwner*o=c;return owns(o,o->actor)&&o->ops->sound_playing(o->ops->ctx,b,v);}
static bool music(void*c,MarvelCookedBytes b,bool l){MarvelStage01IllustrationOwner*o=c;return owns(o,o->actor)&&o->ops->music_request(o->ops->ctx,b,l);}
static bool music_playing(void*c,bool*v){MarvelStage01IllustrationOwner*o=c;return owns(o,o->actor)&&o->ops->music_playing(o->ops->ctx,v);}
static bool screen_fade(void*c,MarvelStage01Id i,bool s,float d,const uint8_t r[4]){MarvelStage01IllustrationOwner*o=c;return owns(o,i)&&marvel_ny_cut_fade_request(&o->fade,s,d,r);}
static bool fading(void*c,MarvelStage01Id i,bool*v){MarvelStage01IllustrationOwner*o=c;if(!owns(o,i)||!v)return false;*v=marvel_ny_cut_fade_is_fading(&o->fade);return true;}
static bool view(void*c,MarvelStage01Id i,MarvelNYCutPlayerView*v)
{
    MarvelStage01IllustrationOwner*o=c;if(!owns(o,i)||!o->ops->read_mode(o->ops->ctx,i,v)||
        v->active_scene||v->editor||v->network_host_synched||v->start_on_reset||!v->can_start_without_authority)return false;
    v->phase=o->phase;v->time=o->time;v->client_failsafe=o->failsafe;v->start_active=o->start_active;return true;
}
static bool set_failsafe(void*c,MarvelStage01Id i,float v){MarvelStage01IllustrationOwner*o=c;if(!owns(o,i))return false;o->failsafe=v;return true;}
static bool reset_base(void*c,MarvelStage01Id i){MarvelStage01IllustrationOwner*o=c;return owns(o,i)&&o->ops->base_reset(o->ops->ctx,i,&o->active,&o->start_active);}
static bool reset_fade(void*c,MarvelStage01Id i){MarvelStage01IllustrationOwner*o=c;if(!owns(o,i))return false;marvel_ny_cut_fade_reset(&o->fade);return true;}
static bool lock_flag(void*c,MarvelStage01Id i,bool f){MarvelStage01IllustrationOwner*o=c;if(!owns(o,i))return false;o->cut_lock=f;return true;}
static bool time_set(void*c,MarvelStage01Id i,float t){MarvelStage01IllustrationOwner*o=c;if(!owns(o,i))return false;o->time=t;return true;}
static bool disable(void*c,MarvelStage01Id i){MarvelStage01IllustrationOwner*o=c;if(!owns(o,i))return false;o->active=o->start_active=false;return true;}
static bool force_sync(void*c,MarvelStage01Id i,bool s){MarvelStage01IllustrationOwner*o=c;if(!owns(o,i)||s)return false;o->force_sync=s;return true;}
static bool phase_set(void*c,MarvelStage01Id i,MarvelNYCutPlayerPhase p,bool r){MarvelStage01IllustrationOwner*o=c;(void)r;if(!owns(o,i))return false;o->phase=p;return true;}
static bool black(void*c,MarvelStage01Id i){MarvelStage01IllustrationOwner*o=c;if(!owns(o,i))return false;memset(o->background,0,3);o->background[3]=255;return true;}
static bool base_tick(void*c,MarvelStage01Id i,float dt){MarvelStage01IllustrationOwner*o=c;return owns(o,i)&&o->ops->base_tick(o->ops->ctx,i,dt);}
static bool no_scene(void*c,MarvelStage01Id i,bool*v){(void)c;(void)i;(void)v;return false;}
static bool fade_tick(void*c,MarvelStage01Id i,float dt){MarvelStage01IllustrationOwner*o=c;return owns(o,i)&&marvel_ny_cut_fade_tick(&o->fade,dt);}
bool marvel_stage01_illustration_init(MarvelStage01IllustrationOwner*o,const MarvelStage01IllustrationOps*p,
    uint64_t*serial,MarvelStage01Id context,MarvelStage01Id actor,MarvelCookedBytes key,MarvelCookedBytes payload)
{
    if(!o||o->ready||o->failed||!p||!context||!actor||!serial||*serial<actor||
        !p->art||!p->art->acquire_animation||!p->art->owns_animation||!p->owns_selected_source||!p->owns_actual_context||
        !p->read_mode||!p->base_reset||!p->base_tick||!p->start_effects||!p->stop_effects||
        !p->sound_info||!p->sound_request||!p->loop_sound_request||!p->sound_playing||!p->music_request||!p->music_playing||
        !p->draw_background||!p->draw_cast||!p->draw_fade||
        !marvel_cooked_string_equals(key,"Cutscenes\\Level01Illustration\\Intro")||
        !p->owns_selected_source(p->ctx,context,actor,key,payload))return fail(o);
    o->ops=p;o->context=context;o->actor=actor;o->serial=serial;o->phase=MARVEL_NY_CUT_PLAYER_UNINITIALIZED;
    MarvelNYCutBuffers b={o->cast_source,o->chapters,o->actions,6,1,35};
    if(!marvel_ny_cut_program_read(payload,&b,&o->program,NULL)||o->program.cast_count!=6||
        o->program.chapter_count!=1||o->program.action_count!=35)return fail(o);
    for(size_t i=0;i<35;++i)switch(o->actions[i].authored.kind){
      case MARVEL_COOKED_CUT_PLAY_MUSIC:case MARVEL_COOKED_CUT_PLAY_SFX:case MARVEL_COOKED_CUT_SCREEN_FADE:
      case MARVEL_COOKED_CUT_SET_ALPHA:case MARVEL_COOKED_CUT_TELEPORT:case MARVEL_COOKED_CUT_TRANSLATE:
      case MARVEL_COOKED_CUT_ALPHA_FADE:case MARVEL_COOKED_CUT_SET_ANIM_COLOR:case MARVEL_COOKED_CUT_WAIT:
      case MARVEL_COOKED_CUT_COLOR_FADE:break;default:return fail(o);
    }
    o->inner=(MarvelNYCutOps){.ctx=o,.init_cast=native_init,.reset_prefix=prefix,.reset_cast=reset_cast,.clear_reset_lock_owner=prefix,
        .get_cast=read_cast,.cast_tick=tick_cast,.cast_post=post_cast,.set_position=position,.set_visible=visible,.set_active=no_active,
        .set_alpha=alpha,.set_anim_rgba=rgba,.resolve_player=no_player,.spawn_player=no_spawn,.spawn_players=no_spawn_all,
        .get_curve=no_curve,.sample_curve=no_sample,.resolve_animation=no_anim,.actor_play_animation=no_actor_anim,
        .animator_replay=no_replay,.animator_select=no_select,.sound_info=sound_info,.sound_request=sound,.loop_sound_request=sound_loop,
        .sound_playing=sound_playing,.music_request=music,.music_playing=music_playing,.screen_fade=screen_fade,
        .screen_is_fading=fading,.start_effects_after_resolve=start_effects,.stop=stop_effects};
    o->outer=(MarvelNYCutPlayerOps){.ctx=o,.view=view,.apply_level_start_spawner_lock=prefix,.set_failsafe=set_failsafe,
        .base_reset=reset_base,.fade_reset=reset_fade,.publish_cut_lock_flag=lock_flag,.set_time=time_set,
        .disable_active_and_start_active=disable,.set_force_network_sync=force_sync,.publish_state=phase_set,
        .set_background_black=black,.base_tick=base_tick,.scene_ready=no_scene,.fade_tick=fade_tick};
    o->bridge=(MarvelNYCutPlayerBridge){.program=&o->program,.inner=&o->inner,.outer=&o->outer};
    if(!black(o,actor)||!marvel_ny_cut_program_init(&o->program,&o->inner,actor))return fail(o);
    o->ready=true;return true;
}
bool marvel_stage01_illustration_reset(MarvelStage01IllustrationOwner*o)
{if(!o||!o->ready||o->reset||!owns(o,o->actor)||!marvel_ny_cut_player_reset(&o->bridge))return fail(o);
 o->active=true;o->reset=true;return true;}
bool marvel_stage01_illustration_tick(MarvelStage01IllustrationOwner*o,float dt)
{return (o&&o->reset&&owns(o,o->actor)&&marvel_ny_cut_player_tick(&o->bridge,dt))||fail(o);}
bool marvel_stage01_illustration_draw(MarvelStage01IllustrationOwner*o)
{
    if(!o||!o->reset||!owns(o,o->actor))return fail(o);
    if(o->phase!=MARVEL_NY_CUT_PLAYER_PLAYING)return true;
    if(!o->ops->draw_background(o->ops->ctx,o->actor,o->background))return fail(o);
    for(size_t i=0;i<6;++i){MarvelStage01IllustrationCast*c=o->cast+i;
        if(c->visible&&(!art_owns(o,c)||!prepare_clip(o,c,c->animator.anim)||!o->ops->draw_cast(o->ops->ctx,o->actor,c)))return fail(o);}
    return o->ops->draw_fade(o->ops->ctx,o->actor,&o->fade)||fail(o);
}
bool marvel_stage01_illustration_view(const MarvelStage01IllustrationOwner*o,bool hold,MarvelNYStoryIllustrationView*v)
{if(!o||!o->reset||o->failed||!v)return false;*v=(MarvelNYStoryIllustrationView){.active=o->active,.done=o->phase==MARVEL_NY_CUT_PLAYER_FINISHED,.hold_to_skip_triggered=hold};return true;}
