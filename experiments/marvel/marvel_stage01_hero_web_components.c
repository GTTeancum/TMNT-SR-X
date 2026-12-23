#include "marvel_stage01_hero_web_components.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static bool live(const MarvelSourceWebComponents*w)
{
    return w&&w->initialized&&w->owner&&w->swing.owner==w->owner&&w->swing.player==&w->owner->player&&
        w->swing.character==&w->owner->player.c&&w->rope.set==w->owner->web_view.native_anim&&
        w->owner->web_tip.set==w->rope.set&&w->width&&w->offsets&&w->speeds&&w->delays&&w->dissolve_delays;
}
bool marvel_source_web_components_init(MarvelSourceWebComponents*w,MarvelStage01DetachedBody*b,
    MarvelStage01CommonRuntimeActor*a,float res)
{
    if(!w||w->initialized||!b||!a||a->hero!=b||!b->has_web||!b->web_view.native_anim||
       !b->web_view.native_anim->hdr||b->web_view.native_anim->hdr->msgCount||
       !isfinite(res)||res<1||res>32768)return false;
    size_t n=(size_t)res;
    w->owner=b;w->swing.owner=b;w->swing.player=&b->player;w->swing.character=&b->player.c;
    w->width=n;
    w->offsets=calloc(n,sizeof *w->offsets);w->speeds=calloc(n,sizeof *w->speeds);
    w->delays=calloc(n,sizeof *w->delays);w->dissolve_delays=calloc(n,sizeof *w->dissolve_delays);
    if(!w->offsets||!w->speeds||!w->delays||!w->dissolve_delays)return false;
    w->distortion_axis=1; /* exact original DistortionRenderer.DistortAxis */
    w->tip_idle=b->web_idle_clip;w->tip_grazed=b->web_grazed_clip;
    if(w->tip_idle<0||w->tip_grazed<0)return false;
    /* Distinct native data-set pointer same actual source asset. No
     * messages in owned WebPull clip catalog; source initial rope hidden.
     * Original Character.AddComponent appends then OnAdd (inherited ret). */
    animatorInit(&w->rope,b->web_view.native_anim);
    animatorInit(&b->web_tip,b->web_view.native_anim);
    w->rope.visible=false;w->visible=false;w->initialized=true;
    if(!marvel_stage01_common_runtime_add_component(a,w))return false;
    return live(w);
}
bool marvel_source_web_swing_reset(MarvelSourceWebComponents*w)
{
    if(!live(w))return false;
    MarvelSourceWebSwing*s=&w->swing;
    s->start=s->attached=(Vec3){0,0,0};
    s->distance=s->target_distance=s->distance_speed=s->angle=s->angle_speed=s->angle_direction=0;
    s->reversal_count=s->kick_count=0;s->hit_wall=s->holding=s->activated=s->prevent_activate=false;
    s->cooldown=s->auto_input_cooldown=s->time_since_last=0;s->pre_swing_state_present=false;s->pre_swing_state=0;
    /* original Reset does not clear local_timer/previous_speed */
    return true;
}
bool marvel_source_web_rope_hide(MarvelSourceWebComponents*w)
{if(!live(w))return false;w->visible=false;w->rope.visible=false;return true;}
bool marvel_source_web_component_visit(MarvelSourceWebComponents*w,const void*p,MarvelStage01CommonComponentPhase k,float dt)
{
    if(!live(w)||p!=w)return false;
    switch(k){
    case MARVEL_COMMON_COMPONENT_RESET:
        animatorReset(&w->rope);animatorStop(&w->rope);w->visible=false;w->track_owner=true;w->priority_offset=-.0001f;return true;
    case MARVEL_COMMON_COMPONENT_TICK:
        if(w->visible||w->rope.visible)return false; /* actual later visible distortion owner required */
        if(w->owner->player.c.visible)animatorTick(&w->rope,dt);
        return !w->rope.visible;
    case MARVEL_COMMON_COMPONENT_POSTTICK:
        if(w->track_owner){w->rope_position=w->owner->common.animated.animator_position;
            w->flipped=w->owner->player.c.obj.flipped;}return true;
    case MARVEL_COMMON_COMPONENT_PRETICK:case MARVEL_COMMON_COMPONENT_POSTRESET:return true; /* inherited source CharacterComponent ret */
    default:return false;
    }
}
bool marvel_source_web_component_pause(MarvelSourceWebComponents*w,bool pause)
{if(!live(w))return false;w->rope.paused=pause;return true;}
void marvel_source_web_components_release(MarvelSourceWebComponents*w)
{if(w){free(w->offsets);free(w->speeds);free(w->delays);free(w->dissolve_delays);memset(w,0,sizeof *w);}}
