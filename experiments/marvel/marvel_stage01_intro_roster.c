#include "marvel_stage01_intro_roster.h"
#include "player.h"

static bool room_ok(MarvelStage01IntroRoster *r)
{
    MarvelStage01Id active=0;
    if (!r||!r->room||!r->room_id||!r->ids||r->ids->scene!=r->room||
        !r->participants||r->participants->count>MARVEL_SCENE_SEATS||
        !r->active_scene||!r->active_scene(r->ctx,&active)||active!=r->room_id)
        return false;
    for (unsigned i=0;i<r->participants->count;++i)
        if (r->participants->seats[i].count>MARVEL_SCENE_HEROES_PER_SEAT)
            return false;
    return true;
}
static const Player *body(MarvelStage01IntroRoster *r,MarvelStage01Id id)
{
    SceneObject *o=NULL;
    if (!room_ok(r)||!id||!marvel_scene_identity_resolve(r->ids,id,&o)||
        o->kind!=OBJ_PLAYER||((const Player*)o)->c.scene!=r->room)
        return NULL;
    return (const Player*)o;
}
bool marvel_stage01_intro_find_player_info(void *ctx,uint8_t id,MarvelStage01Id *out)
{
    MarvelStage01IntroRoster *r=ctx;
    /* Original PlayerCast.FindPlayerInfo MethodDef #19682 searches the
     * actual PlayerManager.Players order, comparing real PlayerID. The
     * first match wins, including a ready-but-not-yet-spawned seat. */
    if (!r||!out||!r->player_count||!r->player_at||!r->player_id) return false;
    const size_t n=r->player_count(r->ctx);
    for (size_t i=0;i<n;++i) {
        MarvelStage01Id participant=0;
        int32_t current;
        if (!r->player_at(r->ctx,i,&participant)||!participant||
            !r->player_id(r->ctx,participant,&current)) return false;
        if (current==(int32_t)id) { *out=participant;return true; }
    }
    *out=0;
    return true;
}
bool marvel_stage01_intro_read_player_flag(void *ctx,MarvelStage01Id id,
                                          MarvelScenePlayerProperty property,bool *out)
{
    MarvelStage01IntroRoster *r=ctx;
    const Player *p=body(r,id);
    bool active;
    if (!p||!out||!r->read_active||!r->read_active(r->ctx,id,p,&active)) return false;
    if (property==MARVEL_SCENE_RAW_ACTIVE||!active) {
        if (property!=MARVEL_SCENE_RAW_ACTIVE&&property!=MARVEL_SCENE_ACTIVE_PLAYER_OBJECT)
            return false;
        *out=active;return true;
    }
    if (property!=MARVEL_SCENE_ACTIVE_PLAYER_OBJECT) return false;
    /* Game.Player.IsActiveHero #9525 and IsActivePlayerObject #9526:
     * Active AND source FSM not state0 (WaitForGameToLoad) AND actual PlayerInfo present
     * AND CurrentHeroIndex equals this PlayerIndex; then actual HP > 0.
     * Preserve the reached order; no stock PlayerHasControl gate. */
    bool state0;
    if (!r->read_source_state0||!r->read_source_state0(r->ctx,id,p,&state0))
        return false;
    if (state0) {*out=false;return true;}
    MarvelStage01Id info=0;
    if (!r->read_player_info||!r->read_player_info(r->ctx,id,p,&info)) return false;
    if (!info) {*out=false;return true;}
    unsigned selected,fixed;
    if (!r->read_current_hero_index||!r->read_player_index||
        !r->read_current_hero_index(r->ctx,info,&selected)||
        !r->read_player_index(r->ctx,id,p,&fixed)) return false;
    MarvelSceneBinding mapped;
    if (!marvel_scene_actor_binding(r->participants,id,&mapped)||
        mapped.participant!=info||mapped.hero_index!=fixed) return false;
    if (selected!=fixed) {*out=false;return true;}
    int32_t hp;
    if (!r->read_hp||!r->read_hp(r->ctx,id,p,&hp)) return false;
    *out=hp>0;return true;
}
bool marvel_stage01_intro_player_can_do(void *ctx,MarvelStage01Id id,bool *out)
{
    MarvelStage01IntroRoster *r=ctx;
    const Player *p=body(r,id);
    bool dead;
    /* Player.CanDoCutsceneActions #9468: !Character.IsDead. */
    if (!p||!out||!r->read_dead||!r->read_dead(r->ctx,id,p,&dead)) return false;
    *out=!dead;return true;
}
static size_t count(void *ctx)
{
    MarvelStage01IntroRoster *r=ctx;return r->player_count(r->ctx);
}
static bool at(void *ctx,size_t i,MarvelStage01Id *out)
{
    MarvelStage01IntroRoster *r=ctx;return r->player_at(r->ctx,i,out);
}
static bool ready(void *ctx,MarvelStage01Id seat,bool *out)
{
    MarvelStage01IntroRoster *r=ctx;
    const MarvelStage01SelectedTemplateOwner *o=r->selected;
    MarvelStage01RosterShape shape={0};
    if (!o||!o->read_roster_shape||!o->retains_roster||!out||
        !o->read_roster_shape(o->ctx,seat,&shape)||shape.participant!=seat||
        !o->retains_roster(o->ctx,&shape)) return false;
    size_t eligible=0;
    for (size_t i=0;i<shape.hero_count;++i) {
        MarvelStage01RosterSlot slot;
        if (!marvel_stage01_read_retained_hero_slot(o,&shape,i,&slot)) return false;
        if (slot.slot_used&&slot.character_index>=0&&slot.palette_index>=0) ++eligible;
    }
    *out=eligible>=shape.hero_limit;
    return true;
}
static bool get_player(void *ctx,MarvelStage01Id scene,MarvelStage01Id seat,MarvelStage01Id *out)
{
    MarvelStage01IntroRoster *r=ctx;
    return room_ok(r)&&scene==r->room_id&&marvel_scene_representative(
        r->participants,seat,marvel_stage01_intro_read_player_flag,r,out);
}
static bool player_ready(void *ctx,MarvelStage01Id id,bool *out)
{
    MarvelStage01IntroRoster *r=ctx;
    const Player *p=body(r,id);
    return p&&r->read_ready_for_lock&&r->read_ready_for_lock(r->ctx,id,p,out);
}
bool marvel_stage01_intro_scene_ready(void *ctx,MarvelStage01Id scene,bool *out)
{
    MarvelStage01IntroRoster *r=ctx;
    if (!room_ok(r)||scene!=r->room_id||!r->selected||!r->player_count||!r->player_at)
        return false;
    const MarvelNYCutSceneReadyOps ops={
        .ctx=r,.seat_count=count,.seat_at=at,.roster_ready=ready,
        .get_player=get_player,.player_ready=player_ready
    };
    return marvel_ny_cinematic_scene_ready(&ops,scene,out);
}
