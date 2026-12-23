#include "marvel_stage01_native_body_spawn_services.h"

static bool active_body(MarvelStage01NativeBodySpawnServices *s,MarvelSceneIdentity actor,
                        MarvelStage01DetachedBody **out)
{
    if (!s || !s->placement || !s->materializer || !actor || !out ||
        s->materializer->failed || !s->placement->placement.ops)
        return false;
    const MarvelStage01PlacementOps *ops=s->placement->placement.ops;
    MarvelStage01PlacementRoom a={0},now={0};
    SceneObject *o=NULL,*confirmed=NULL;
    if (!ops->active_room || !ops->active_room(ops->ctx,&a) || !a.scene || !a.ids ||
        !a.generation || !marvel_scene_identity_resolve(a.ids,actor,&o) ||
        !ops->active_room(ops->ctx,&now) || now.scene!=a.scene || now.ids!=a.ids ||
        now.generation!=a.generation || now.scene_id!=a.scene_id ||
        !marvel_scene_identity_resolve(now.ids,actor,&confirmed) || confirmed!=o)
        return false;
    MarvelStage01DetachedBody *b=NULL;
    if (o->kind!=OBJ_PLAYER || ((Player *)o)->c.scene!=a.scene ||
        ((Player *)o)->marvelPlacementIdentity!=actor ||
        !marvel_stage01_native_materialized_body(s->materializer,(Player *)o,&b) ||
        b->phase!=MARVEL_NATIVE_BODY_READY)
        return false;
    *out=b; return true;
}
static bool set_info(void *ctx,MarvelSceneIdentity actor,MarvelSceneIdentity seat)
{
    MarvelStage01NativeBodySpawnServices *s=ctx; MarvelStage01DetachedBody *b;
    return active_body(s,actor,&b) && seat &&
        marvel_stage01_native_body_set_player_info(b,seat) &&
        active_body(s,actor,&b) && b->player_info==seat;
}
static bool character(void *ctx,MarvelSceneIdentity actor,MarvelSceneIdentity *out)
{
    MarvelStage01NativeBodySpawnServices *s=ctx; MarvelStage01DetachedBody *b;
    if (!out || !active_body(s,actor,&b)) return false;
    *out=b->character_info; return true;
}
static bool fixed(void *ctx,MarvelSceneIdentity actor,MarvelSceneIdentity *out)
{
    MarvelStage01NativeBodySpawnServices *s=ctx; MarvelStage01DetachedBody *b;
    if (!out || !active_body(s,actor,&b)) return false;
    *out=b->fixed_hero; return true;
}
static bool selected(void *ctx,MarvelSceneIdentity participant,MarvelSceneIdentity *out)
{
    MarvelStage01NativeBodySpawnServices *s=ctx; MarvelStage01DetachedBody *b;
    MarvelSceneIdentity actor=s && s->placement?s->placement->placement.pending_actor:0;
    unsigned current;
    MarvelSceneIdentity hero=0;
    if (!out || !active_body(s,actor,&b) || b->player_info!=participant ||
        !s->placement->placement_ops.read_current_hero_index ||
        !s->placement->placement_ops.read_current_hero_index(s->placement,
            participant,&current) || !active_body(s,actor,&b) ||
        !b->plan->source->read_actual_fixed_hero_ref ||
        !b->plan->source->read_actual_fixed_hero_ref(b->plan->source->ctx,participant,current,&hero) ||
        !active_body(s,actor,&b))
        return false;
    *out=hero; return true;
}
static bool spawn_sound(void *ctx,MarvelSceneIdentity actor)
{
    MarvelStage01NativeBodySpawnServices *s=ctx; MarvelStage01DetachedBody *b;
    return active_body(s,actor,&b) && b->character_info &&
        b->plan->source->play_original_spawn_sound &&
        b->plan->source->play_original_spawn_sound(b->plan->source->ctx,b,b->character_info) &&
        active_body(s,actor,&b);
}
static bool editor(void *ctx,bool *out)
{
    MarvelStage01NativeBodySpawnServices *s=ctx; MarvelStage01DetachedBody *b;
    MarvelSceneIdentity actor=s && s->placement?s->placement->placement.pending_actor:0;
    return out && active_body(s,actor,&b) && b->plan->source->read_original_editor &&
        b->plan->source->read_original_editor(b->plan->source->ctx,out) &&
        active_body(s,actor,&b);
}
static bool has_info(void *ctx,MarvelSceneIdentity actor,bool *out)
{
    MarvelStage01NativeBodySpawnServices *s=ctx; MarvelStage01DetachedBody *b;
    if (!out || !active_body(s,actor,&b)) return false;
    *out=b->player_info!=0; return true;
}
static bool enter_state(void *ctx,MarvelSceneIdentity actor,MarvelSpawnInEntry entry)
{
    MarvelStage01NativeBodySpawnServices *s=ctx; MarvelStage01DetachedBody *b;
    uint8_t state;
    switch(entry) {
    case MARVEL_SPAWN_IN_WAIT_FOR_PLAYER_INFO:state=MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO;break;
    case MARVEL_SPAWN_IN_EXISTING_CUTSCENE:state=MARVEL_NATIVE_SOURCE_CUTSCENE;break;
    case MARVEL_SPAWN_IN_IDLE:state=MARVEL_NATIVE_SOURCE_IDLE;break;
    default:return false;
    }
    return active_body(s,actor,&b) && marvel_stage01_native_body_change_state(b,state) &&
        active_body(s,actor,&b);
}
static bool observe_body(void *ctx,MarvelSceneIdentity actor,bool *out)
{
    MarvelStage01NativeBodySpawnServices *s=ctx; MarvelStage01DetachedBody *b;
    if (!out || !active_body(s,actor,&b) || b->player.c.box.w<=0 || b->player.c.box.h<=0)
        return false;
    /* Both supported original classes create actual body from their
     * nonempty typed CollisionBox at Actor2d.Init, source provider and
     * native materializer proof required to admit them. */
    *out=true;return true;
}
static bool reset_body(void *ctx,MarvelSceneIdentity actor)
{
    MarvelStage01NativeBodySpawnServices *s=ctx; MarvelStage01DetachedBody *b;
    return active_body(s,actor,&b) && b->plan->source->reset_original_prediction &&
        b->plan->source->reset_original_prediction(b->plan->source->ctx,b) &&
        active_body(s,actor,&b);
}
bool marvel_stage01_native_body_spawn_services_configure(
    MarvelStage01NativeBodySpawnServices *s,MarvelStage01NativeBodyOwner *body,
    MarvelStage01NativePlacementOwner *placement)
{
    if (!s || s->materializer || s->placement || !body || !placement) return false;
    s->materializer=body;s->placement=placement;
    s->spawn_in=(MarvelSpawnInOps){
        .ctx=s,.set_player_info=set_info,.read_cached_character_info=character,
        .read_selected_hero_info=selected,.read_actor_fixed_hero_info=fixed,
        .play_live_authored_spawn_sound=spawn_sound,.read_editor_mode=editor,
        .read_has_player_info=has_info,.enter_existing_player_state=enter_state
    };
    /* Height, Z, drop field, cached actual cutscene are native placement
     * owner operations, not duplicate source services in this table. */
    s->post_body=(MarvelSpawnPostBodyOps){.ctx=s,
        .observe_original_body_component=observe_body,.reset_original_displacement=reset_body};
    return true;
}
