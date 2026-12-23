#include "marvel_stage01_native_placement_owner.h"

/* Exact exported Mission callbacks. Its owner is opaque here: use only
 * the independently authenticated final active room and authored node. */
extern bool marvel_stage01_room_active_placement(void *, MarvelStage01PlacementRoom *);
extern bool marvel_stage01_room_owns_player0spawn(void *, const MarvelStage01PlacementRoom *,
                                                  const SceneObject *);

static bool ready(const MarvelStage01NativePlacementOwner *o)
{
    return o && o->room && o->roster_source && o->global_pools &&
        o->native_lifecycle && o->placement.ops==&o->placement_ops &&
        o->placement_ops.ctx==o && o->selected.ctx==o;
}
static bool room(void *ctx,MarvelStage01PlacementRoom *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && marvel_stage01_room_active_placement(o->room,out);
}
static bool marker(void *ctx,const MarvelStage01PlacementRoom *view,const SceneObject *object)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && marvel_stage01_room_owns_player0spawn(o->room,view,object);
}
static bool earlier_view(void *ctx,MarvelSceneIdentity scene,MarvelSceneIdentity participant,
                         MarvelStage01EarlierSpawnView *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && o->roster_source->read_earlier_spawn_view &&
        o->roster_source->read_earlier_spawn_view(o->roster_source->ctx,scene,participant,out);
}
static bool roster_shape(void *ctx,MarvelSceneIdentity participant,MarvelStage01RosterShape *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && o->roster_source->read_roster_shape &&
        o->roster_source->read_roster_shape(o->roster_source->ctx,participant,out);
}
static bool fixed_hero(void *ctx,MarvelSceneIdentity participant,size_t fixed,MarvelStage01RosterSlot *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && o->roster_source->read_fixed_hero &&
        o->roster_source->read_fixed_hero(o->roster_source->ctx,participant,fixed,out);
}
static bool character_info(void *ctx,const MarvelStage01RosterSlot *row,MarvelStage01SelectedCharacter *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && o->roster_source->read_fixed_character_info &&
        o->roster_source->read_fixed_character_info(o->roster_source->ctx,row,out);
}
static bool default_template(void *ctx,MarvelCookedBytes *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && o->roster_source->read_default_template &&
        o->roster_source->read_default_template(o->roster_source->ctx,out);
}
static bool retained_roster(void *ctx,const MarvelStage01RosterShape *shape)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && o->roster_source->retains_roster &&
        o->roster_source->retains_roster(o->roster_source->ctx,shape);
}
static bool identity_for_selected(void *ctx,MarvelSceneIdentity character,MarvelCookedBytes path,
                                  bool beyond,MarvelSceneIdentity *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && marvel_stage01_native_pool_resolve_selected_template(
        o->global_pools,character,path,beyond,out);
}
static MarvelSpawnOuterResult earlier_gates(void *ctx,MarvelStage01Id scene,
    MarvelSceneIdentity participant,bool at_spawn,bool forced)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o)?marvel_stage01_selected_earlier_gates(&o->selected,scene,
        participant,at_spawn,forced):MARVEL_SPAWN_OUTER_UNAVAILABLE;
}
static bool selected_template(void *ctx,MarvelSceneIdentity participant,unsigned fixed,MarvelSceneIdentity *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && marvel_stage01_selected_template_identity(&o->selected,participant,fixed,out);
}
static bool actual_pool(void *ctx,MarvelSceneIdentity template_id,MarvelStage01PlacementPool *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && marvel_stage01_native_pool_view(o->global_pools,template_id,out);
}
static bool pool_owns_body(void *ctx,const MarvelStage01PlacementPool *p,const Player *body)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && marvel_stage01_native_pool_owns_body(o->global_pools,p,body);
}
static bool actual_retired_time(void *ctx,const Player *body,int64_t *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && marvel_stage01_native_pool_disposed_time(o->global_pools,body,out);
}

/* Remaining callbacks are the actual original typed owner services,
 * never substitute stock state constructors or fake virtual dispatch. */
#define ROUTE_HEAD(ctxname,field) \
    MarvelStage01NativePlacementOwner *o=(ctxname); \
    if (!ready(o) || !o->native_lifecycle->field) return false
#define ROUTE(field,...) o->native_lifecycle->field(o->native_lifecycle->ctx,__VA_ARGS__)

static bool can_spawn(void *ctx,MarvelStage01Id scene,MarvelSceneIdentity participant,bool *out)
{ ROUTE_HEAD(ctx,can_currently_spawn); return ROUTE(can_currently_spawn,scene,participant,out); }
static bool player_id(void *ctx,MarvelSceneIdentity seat,int32_t *out)
{ ROUTE_HEAD(ctx,read_original_player_id); return ROUTE(read_original_player_id,seat,out); }
static bool current_hero(void *ctx,MarvelSceneIdentity seat,unsigned *out)
{ ROUTE_HEAD(ctx,read_current_hero_index); return ROUTE(read_current_hero_index,seat,out); }
static bool enter_lock(void *ctx)
{
    ROUTE_HEAD(ctx,enter_original_pool_lock);
    return o->native_lifecycle->enter_original_pool_lock(o->native_lifecycle->ctx);
}
static void leave_lock(void *ctx)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    /* Stable configured owner is retained across full source lock visit,
     * including failure/withdrawal. Always release on actual entry. */
    if (o && o->native_lifecycle && o->native_lifecycle->leave_original_pool_lock)
        o->native_lifecycle->leave_original_pool_lock(o->native_lifecycle->ctx);
}
static bool pool_max(void *ctx,MarvelSceneIdentity id,bool *known,int32_t *max)
{ ROUTE_HEAD(ctx,read_registered_pool_max); return ROUTE(read_registered_pool_max,id,known,max); }
static bool pool_grow(void *ctx,MarvelSceneIdentity id,int32_t count,bool constructor,bool existing)
{ ROUTE_HEAD(ctx,grow_original_pool); return ROUTE(grow_original_pool,id,count,constructor,existing); }
static bool attach(void *ctx,Player *p,Scene *s)
{ ROUTE_HEAD(ctx,attach_scene); return ROUTE(attach_scene,p,s); }
static bool base_scene_object(void *ctx,Player *p,bool value)
{ ROUTE_HEAD(ctx,set_original_base_scene_object); return ROUTE(set_original_base_scene_object,p,value); }
static bool disposed(void *ctx,Player *p,bool value)
{ ROUTE_HEAD(ctx,set_original_disposed); return ROUTE(set_original_disposed,p,value); }
#define ROUTE_LIFECYCLE(wrapper,field) \
static bool wrapper(void *ctx,Player *p) \
{ ROUTE_HEAD(ctx,field); return ROUTE(field,p); }
ROUTE_LIFECYCLE(clear_creator,clear_original_creator)
ROUTE_LIFECYCLE(init_if_needed,init_original_if_needed)
ROUTE_LIFECYCLE(reset,reset_original)
ROUTE_LIFECYCLE(post_reset,post_reset_original)
ROUTE_LIFECYCLE(load,load_original)
ROUTE_LIFECYCLE(just_spawned,just_spawned_original)
#undef ROUTE_LIFECYCLE
static bool ordinary_spawn_in(void *ctx,const Player *body,MarvelSceneIdentity template_id)
{ ROUTE_HEAD(ctx,owns_ordinary_spawn_in); return ROUTE(owns_ordinary_spawn_in,body,template_id); }
static bool active(void *ctx,Player *p,bool value)
{ ROUTE_HEAD(ctx,set_original_virtual_active); return ROUTE(set_original_virtual_active,p,value); }
#undef ROUTE
#undef ROUTE_HEAD

bool marvel_stage01_native_placement_owner_configure(
    MarvelStage01NativePlacementOwner *o,struct MarvelStage01RoomOwner *room_owner,
    const MarvelStage01SelectedTemplateOwner *roster,MarvelStage01NativePoolRegistry *pools,
    const MarvelStage01PlacementOps *life)
{
    if (!o || o->placement.ops || !room_owner || !roster || !pools || !life ||
        !roster->read_earlier_spawn_view || !roster->read_roster_shape ||
        !roster->read_fixed_hero || !roster->read_fixed_character_info || !roster->retains_roster ||
        !pools->proof || !life->can_currently_spawn || !life->read_original_player_id ||
        !life->read_current_hero_index || !life->enter_original_pool_lock ||
        !life->leave_original_pool_lock || !life->attach_scene ||
        !life->set_original_base_scene_object || !life->set_original_disposed ||
        !life->clear_original_creator ||
        !life->reset_original || !life->post_reset_original || !life->load_original ||
        !life->just_spawned_original || !life->owns_ordinary_spawn_in ||
        !life->typed_spawn_in || !life->post_spawn ||
        !life->set_original_virtual_active || !life->notice)
        return false;
    o->room=room_owner; o->roster_source=roster; o->global_pools=pools;
    o->native_lifecycle=life;
    o->selected=(MarvelStage01SelectedTemplateOwner){
        .ctx=o,.read_earlier_spawn_view=earlier_view,.read_roster_shape=roster_shape,
        .read_fixed_hero=fixed_hero,.read_fixed_character_info=character_info,
        .read_default_template=default_template,.resolve_template_identity=identity_for_selected,
        .retains_roster=retained_roster
    };
    o->placement_ops=(MarvelStage01PlacementOps){
        .ctx=o,.active_room=room,.owns_authored_player0spawn=marker,
        .earlier_outer_gates=earlier_gates,.can_currently_spawn=can_spawn,
        .read_template=selected_template,.read_original_player_id=player_id,
        .read_current_hero_index=current_hero,.read_template_pool=actual_pool,
        .enter_original_pool_lock=enter_lock,.leave_original_pool_lock=leave_lock,
        .read_registered_pool_max=pool_max,.grow_original_pool=pool_grow,
        .read_disposed_time=actual_retired_time,.owns_template_body=pool_owns_body,
        .attach_scene=attach,.set_original_base_scene_object=base_scene_object,
        .set_original_disposed=disposed,.clear_original_creator=clear_creator,
        .init_original_if_needed=init_if_needed,.reset_original=reset,
        .post_reset_original=post_reset,.load_original=load,
        .just_spawned_original=just_spawned,.owns_ordinary_spawn_in=ordinary_spawn_in,
        .typed_spawn_in=life->typed_spawn_in,.post_spawn=life->post_spawn,
        .set_original_virtual_active=active,.notice=life->notice
    };
    o->placement=(MarvelStage01NativePlacement){.ops=&o->placement_ops};
    return true;
}

bool marvel_stage01_native_owner_active_scene(void *ctx,MarvelStage01Id *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && marvel_stage01_native_active_scene(&o->placement,out);
}
MarvelNYCutSpawnVisit marvel_stage01_native_owner_visit_spawn(void *ctx,MarvelStage01Id scene,
    MarvelStage01Id participant,MarvelNYPosition pos,bool at,bool forced)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o)?marvel_stage01_native_visit_spawn_player(
        &o->placement,scene,participant,pos,at,forced):MARVEL_NY_CUT_SPAWN_UNAVAILABLE;
}
bool marvel_stage01_native_owner_floor(void *ctx,MarvelSceneIdentity actor,float *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && marvel_stage01_native_spawn_height(&o->placement,actor,out);
}
bool marvel_stage01_native_owner_fixed_index(void *ctx,MarvelSceneIdentity actor,unsigned *out)
{
    MarvelStage01NativePlacementOwner *o=ctx;
    return ready(o) && marvel_stage01_native_fixed_index(&o->placement,actor,out);
}
