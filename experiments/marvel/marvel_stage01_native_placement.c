#include "marvel_stage01_native_placement.h"

#include <math.h>
#include <limits.h>
#include <string.h>
#include "marvel_stage01_publish_placed_player.h"
#include "marvel_stage01_spawn_height_provider.h"

static bool valid_room(const MarvelStage01PlacementRoom *r)
{
    return r && r->scene_id && r->player0spawn && r->generation &&
        r->scene && r->stage && r->stage_extent &&
        r->stage->blob && (const void *)r->stage->hdr==r->stage->blob &&
        r->prepared && r->prepared->native_stage==r->stage &&
        r->prepared->native_scene==r->scene &&
        r->prepared->floor.map && r->prepared->floor.map==r->scene->map &&
        r->scene->map!=&r->stage->map &&
        r->ids && r->ids->scene==r->scene && r->scene->nativeMembership &&
        r->ids->ctx==r->scene->nativeMembership &&
        r->ids->read_lifetime==sceneNativeMembershipRead &&
        r->scene->nativeMembership->scene==r->scene &&
        !r->scene->nativeMembership->fault &&
        r->participants && r->participants->count<=MARVEL_SCENE_SEATS;
}

static bool same_room(const MarvelStage01PlacementRoom *a,
                      const MarvelStage01PlacementRoom *b)
{
    /* Compare captured scalar generation/address identity before reading
     * any retained room backing. Only the current provider view is
     * dereferenced here. */
    return a && b && a->scene_id==b->scene_id && a->player0spawn==b->player0spawn &&
        a->generation==b->generation && a->scene==b->scene &&
        a->stage==b->stage && a->stage_extent==b->stage_extent &&
        a->prepared==b->prepared && a->ids==b->ids &&
        a->participants==b->participants && valid_room(b);
}

static bool live_room(MarvelStage01NativePlacement *c, MarvelStage01PlacementRoom *out)
{
    MarvelStage01PlacementRoom r={0};
    if (!c || c->failed || !c->ops || !c->ops->active_room || !out ||
        !c->ops->active_room(c->ops->ctx,&r) || !valid_room(&r) ||
        (c->visiting && !same_room(&c->captured,&r)))
        return false;
    *out=r;
    return true;
}

static bool retained_room(MarvelStage01NativePlacement *c,
                          const MarvelStage01PlacementRoom *old)
{
    MarvelStage01PlacementRoom now;
    return live_room(c,&now) && same_room(old,&now);
}

bool marvel_stage01_native_active_scene(void *ctx, MarvelStage01Id *out)
{
    MarvelStage01NativePlacement *c=ctx;
    MarvelStage01PlacementRoom r={0};
    if (!c || c->failed || !out || !c->ops || !c->ops->active_room ||
        !c->ops->active_room(c->ops->ctx,&r))
        return false;
    if (!r.scene_id && !r.scene && !c->visiting) {
        *out=0; // genuine reported absent Scene2d.Active, not failed lookup
        return true;
    }
    if (!valid_room(&r) || (c->visiting && !same_room(&r,&c->captured)))
        return false;
    *out=r.scene_id;
    return true;
}

static bool live_player(MarvelStage01NativePlacement *c, MarvelSceneIdentity actor,
                        MarvelStage01PlacementRoom *r, Player **out)
{
    SceneObject *object=NULL,*confirmed=NULL;
    if (!actor || !out || !live_room(c,r) ||
        !marvel_scene_identity_resolve(r->ids,actor,&object) ||
        !retained_room(c,r) ||
        !marvel_scene_identity_resolve(r->ids,actor,&confirmed) ||
        object!=confirmed || object->kind!=OBJ_PLAYER)
        return false;
    Player *player=(Player *)object;
    if (player->c.scene!=r->scene || &player->c.obj!=object)
        return false;
    *out=player;
    return true;
}

bool marvel_stage01_native_spawn_height(void *ctx, MarvelSceneIdentity actor, float *out)
{
    MarvelStage01NativePlacement *c=ctx;
    MarvelStage01PlacementRoom r;
    Player *body=NULL;
    float pending;
    if (!out || !live_player(c,actor,&r,&body)) return false;
    const MarvelStage01SpawnHeightProvider provider={
        .active_room=r.scene,.room_ids=r.ids,.native_player=body,
        .active_floor=&r.prepared->floor
    };
    SceneObject *confirmed=NULL;
    if (!marvel_stage01_spawn_height_from_registered_player(&provider,actor,&pending) ||
        !retained_room(c,&r) || !marvel_scene_identity_resolve(r.ids,actor,&confirmed) ||
        confirmed!=(SceneObject *)body)
        return false;
    *out=pending;
    return true;
}

bool marvel_stage01_native_fixed_index(void *ctx, MarvelSceneIdentity actor, unsigned *out)
{
    MarvelStage01NativePlacement *c=ctx;
    MarvelStage01PlacementRoom r;
    Player *body;
    if (!out || !live_player(c,actor,&r,&body) ||
        body->marvelPlacementIdentity!=actor ||
        body->marvelPlayerIndex>=MARVEL_SCENE_HEROES_PER_SEAT)
        return false;
    *out=body->marvelPlayerIndex;
    return true;
}

static bool get_seat(const MarvelStage01PlacementRoom *r, MarvelSceneIdentity participant,
                     const MarvelSceneSeat **out)
{
    if (!participant || !out || !valid_room(r)) return false;
    const MarvelSceneSeat *seat=NULL;
    for (unsigned i=0;i<r->participants->count;++i) {
        const MarvelSceneSeat *p=&r->participants->seats[i];
        if (!p->participant || p->count>MARVEL_SCENE_HEROES_PER_SEAT)
            return false;
        if (p->participant==participant) {
            if (seat) return false;
            seat=p;
        }
    }
    *out=seat; // NULL is the genuine absent participant key
    return true;
}

static bool list_exists(void *ctx, MarvelSceneIdentity participant, bool *out)
{
    MarvelStage01NativePlacement *c=ctx;
    MarvelStage01PlacementRoom r;
    const MarvelSceneSeat *seat;
    if (!out || !live_room(c,&r) || !get_seat(&r,participant,&seat)) return false;
    *out=seat!=NULL;
    return true;
}

static bool list_count(void *ctx, MarvelSceneIdentity participant, unsigned *out)
{
    MarvelStage01NativePlacement *c=ctx;
    MarvelStage01PlacementRoom r;
    const MarvelSceneSeat *seat=NULL;
    if (!out || !live_room(c,&r) || !get_seat(&r,participant,&seat) || !seat)
        return false;
    *out=seat->count;
    return true;
}

static bool list_at(void *ctx, MarvelSceneIdentity participant, unsigned fixed,
                    MarvelSceneIdentity *out)
{
    MarvelStage01NativePlacement *c=ctx;
    MarvelStage01PlacementRoom r;
    const MarvelSceneSeat *seat=NULL;
    if (!out || !live_room(c,&r) || !get_seat(&r,participant,&seat) ||
        !seat || fixed>=seat->count || !seat->actor[fixed])
        return false;
    *out=seat->actor[fixed];
    return true;
}

static bool template_at(void *ctx, MarvelSceneIdentity participant, unsigned fixed,
                        MarvelSceneIdentity *out)
{
    MarvelStage01NativePlacement *c=ctx;
    MarvelStage01PlacementRoom r;
    MarvelSceneIdentity template_id=0;
    if (!out || !live_room(c,&r) || !c->ops->read_template ||
        fixed>=MARVEL_SCENE_HEROES_PER_SEAT ||
        !c->ops->read_template(c->ops->ctx,participant,fixed,&template_id) ||
        !retained_room(c,&r))
        return false;
    *out=template_id; // genuine empty is allowed at the outer gate
    return true;
}

static bool pool_at(MarvelStage01NativePlacement *c, const MarvelStage01PlacementRoom *r,
                    MarvelSceneIdentity template_id, MarvelStage01PlacementPool *out)
{
    MarvelStage01PlacementPool pool={0};
    if (!template_id || !out || !c->ops->read_template_pool ||
        !c->ops->read_template_pool(c->ops->ctx,template_id,&pool) ||
        !retained_room(c,r) || pool.template_id!=template_id ||
        (pool.native_pool && !pool.template_lease))
        return false;
    *out=pool;
    return true;
}

static bool eligible_body(MarvelStage01NativePlacement *c, const MarvelStage01PlacementRoom *r,
                          const MarvelStage01PlacementPool *pool, const Player *body)
{
    if (!body || !pool || !pool->native_pool || !pool->template_lease ||
        !c->ops->owns_template_body ||
        !c->ops->owns_template_body(c->ops->ctx,pool,body) ||
        !retained_room(c,r))
        return false;
    const ScenePool *p=pool->native_pool;
    const SceneObject *object=&body->c.obj;
    unsigned occurrences=0;
    if (p->count<0 || (p->count && !p->objects)) return false;
    for (int i=0;i<p->count;++i)
        if (p->objects[i]==object) ++occurrences;
    return occurrences==1 && object->kind==OBJ_PLAYER &&
           object->pooled && object->disposed;
}

static bool pool_candidate(MarvelStage01NativePlacement *c, const MarvelStage01PlacementRoom *r,
                           const MarvelStage01PlacementPool *pool, Player **out)
{
    Player *body=NULL;
    if (pool->native_pool &&
        (!c->ops->read_disposed_time ||
         !marvel_native_player_pool_candidate(pool->native_pool,c->ops->read_disposed_time,
            c->ops->ctx,&body)))
        return false;
    if (!retained_room(c,r) || (body && !eligible_body(c,r,pool,body))) return false;
    *out=body;
    return true;
}

static bool member_still_live(MarvelStage01NativePlacement *c,
    const MarvelStage01PlacementRoom *r, SceneObject *object, uint64_t incarnation)
{
    uint64_t actual=0;
    return retained_room(c,r) && incarnation &&
        sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,object,&actual) &&
        actual==incarnation && object->kind==OBJ_PLAYER &&
        ((Player *)object)->c.scene==r->scene;
}

static bool lifecycle_visit(MarvelStage01NativePlacement *c,
    const MarvelStage01PlacementRoom *r, SceneObject *object, uint64_t incarnation,
    bool (*operation)(void *,Player *))
{
    return operation && member_still_live(c,r,object,incarnation) &&
        operation(c->ops->ctx,(Player *)object) &&
        member_still_live(c,r,object,incarnation);
}

/* Source GameObjectPoolManager.SpawnObject on the ordinary local empty
 * GUID/unrestricted index path. Use the actual pooled typed Player, no
 * constructor that clears it or publishes a new controller seat. */
static bool spawn_with_lock(MarvelStage01NativePlacement *, MarvelSceneIdentity,
                            MarvelSpawnPoint, MarvelSceneIdentity *, unsigned);
static bool spawn_locked(MarvelStage01NativePlacement *c, MarvelSceneIdentity template_id,
                         MarvelSpawnPoint pos, MarvelSceneIdentity *out, unsigned depth)
{
    MarvelStage01PlacementRoom r;
    MarvelStage01PlacementPool pool;
    Player *body=NULL;
    const MarvelStage01PlacementOps *ops=c->ops;
    if (!out || !isfinite(pos.x) || !isfinite(pos.y) || !isfinite(pos.z) ||
        !ops->attach_scene || !live_room(c,&r) ||
        !pool_at(c,&r,template_id,&pool) || !pool_candidate(c,&r,&pool,&body))
        return false;
    if (!body) {
        int32_t count=5;
        const bool existing=pool.native_pool!=NULL;
        if (existing) {
            bool known_max=false;
            int32_t max=0;
            if (!ops->read_registered_pool_max ||
                !ops->read_registered_pool_max(ops->ctx,template_id,&known_max,&max) ||
                !retained_room(c,&r))
                return false;
            count=2;
            if (known_max) {
                if (max<0) return false;
                const float growth=(float)max*.2f;
                const double ceiling=ceil((double)growth);
                if (ceiling>INT32_MAX) return false;
                count=(int32_t)ceiling;
            }
        }
        if (!ops->grow_original_pool ||
            !ops->grow_original_pool(ops->ctx,template_id,count,true,existing) ||
            !retained_room(c,&r))
            return false;
        return spawn_with_lock(c,template_id,pos,out,depth+1);
    }

    SceneObject *object=&body->c.obj; // captured opaque native pool member
    /* Original set_Scene happens before physical append, again inside
     * source GameObjectLayer.AddGameObject immediately after list insert,
     * and again after conditional Init. A disposed member isn't a live
     * incarnation until the native append succeeds. */
    if (!ops->attach_scene(ops->ctx,body,r.scene) ||
        !eligible_body(c,&r,&pool,body) || body->c.scene!=r.scene ||
        !sceneAddPooledPlayerBody(r.scene,object))
        return false;
    uint64_t incarnation=0;
    if (!sceneNativeMembershipRead(r.scene->nativeMembership,r.scene,object,&incarnation))
        return false;
    /* Native list insertion above does not perform the original typed
     * layer Add's registration setter/BaseSceneObject write. Complete
     * those reached source operations before clearing Disposed. */
    if (!ops->attach_scene(ops->ctx,body,r.scene) ||
        !member_still_live(c,&r,object,incarnation) ||
        !ops->set_original_base_scene_object ||
        !ops->set_original_base_scene_object(ops->ctx,body,false) ||
        !member_still_live(c,&r,object,incarnation) ||
        !ops->set_original_disposed ||
        !ops->set_original_disposed(ops->ctx,body,false) ||
        !member_still_live(c,&r,object,incarnation) || object->disposed)
        return false;
    object->initialPos=(Vec3){pos.x,pos.y,pos.z};
    object->startActive=true;
    if (!lifecycle_visit(c,&r,object,incarnation,ops->clear_original_creator))
        return false;
    if (!object->initialized &&
        (!lifecycle_visit(c,&r,object,incarnation,ops->init_original_if_needed) ||
         !object->initialized))
        return false;
    if (!ops->attach_scene(ops->ctx,body,r.scene) ||
        !member_still_live(c,&r,object,incarnation) ||
        !lifecycle_visit(c,&r,object,incarnation,ops->reset_original) ||
        !lifecycle_visit(c,&r,object,incarnation,ops->post_reset_original) ||
        !lifecycle_visit(c,&r,object,incarnation,ops->load_original) ||
        !lifecycle_visit(c,&r,object,incarnation,ops->just_spawned_original))
        return false;

    /* Fresh authored first-room explicit spawn: Reset preserves
     * InitialPosition and places physical XY on that real marker. Do
     * not correct a different live result by writing position again. */
    if (object->disposed || object->initialPos.x!=pos.x ||
        object->initialPos.y!=pos.y || object->initialPos.z!=pos.z ||
        object->pos.x!=pos.x || object->pos.y!=pos.y || !isfinite(object->pos.z))
        return false;
    MarvelSceneIdentity actor=0;
    if (!marvel_scene_identity_bind(r.ids,object,&actor) ||
        !member_still_live(c,&r,object,incarnation))
        return false;
    c->pending_actor=actor;
    c->pending_template=template_id;
    *out=actor;
    return true;
}

static bool spawn_with_lock(MarvelStage01NativePlacement *c,
    MarvelSceneIdentity template_id, MarvelSpawnPoint pos,
    MarvelSceneIdentity *out, unsigned depth)
{
    MarvelStage01PlacementRoom r;
    const MarvelStage01PlacementOps *ops=c->ops;
    /* Same bounded unsupported retry guard as stock_actor_pool.c. Never
     * manufacture a candidate from a full/failed pool. Release even on a
     * partially completed source visit. */
    if (depth==64 || !live_room(c,&r) || !ops->enter_original_pool_lock ||
        !ops->leave_original_pool_lock || !ops->enter_original_pool_lock(ops->ctx))
        return false;
    const bool result=retained_room(c,&r) &&
        spawn_locked(c,template_id,pos,out,depth);
    ops->leave_original_pool_lock(ops->ctx);
    return result && retained_room(c,&r);
}

static bool spawn_and_adopt(void *ctx, MarvelSceneIdentity template_id,
                            MarvelSpawnPoint pos, MarvelSceneIdentity *out)
{
    return spawn_with_lock(ctx,template_id,pos,out,0);
}

static bool write_fixed(void *ctx, MarvelSceneIdentity actor, unsigned fixed)
{
    MarvelStage01NativePlacement *c=ctx;
    MarvelStage01PlacementRoom r;
    Player *body;
    if (actor!=c->pending_actor || fixed>=MARVEL_SCENE_HEROES_PER_SEAT ||
        !live_player(c,actor,&r,&body))
        return false;
    body->marvelPlayerIndex=fixed;
    body->marvelPlacementIdentity=actor;
    return true;
}

static bool publish_body(void *ctx, MarvelSceneIdentity participant,
                          MarvelSceneIdentity actor, unsigned fixed, bool existing)
{
    MarvelStage01NativePlacement *c=ctx;
    MarvelStage01PlacementRoom r;
    Player *body;
    int32_t new_player_id=0;
    const int32_t *key=NULL;
    if (actor!=c->pending_actor || !live_player(c,actor,&r,&body) ||
        body->marvelPlacementIdentity!=actor || body->marvelPlayerIndex!=fixed)
        return false;
    if (!existing) {
        if (!c->ops->read_original_player_id ||
            !c->ops->read_original_player_id(c->ops->ctx,participant,&new_player_id) ||
            !live_player(c,actor,&r,&body) ||
            body->marvelPlacementIdentity!=actor || body->marvelPlayerIndex!=fixed)
            return false;
        key=&new_player_id;
    }
    const MarvelStage01PlacedPlayerPublication publication={
        .active_room=r.scene,.room_ids=r.ids,.room_participants=r.participants,
        .placed_player=body
    };
    return marvel_stage01_publish_placed_player(&publication,participant,actor,
              fixed,body->marvelPlayerIndex,existing,key) && retained_room(c,&r);
}

/* Native SpawnIn operands. Remaining source virtual methods are delegated
 * only to the original matching typed owner, never to stock playerSpawn. */
static bool pending_body(MarvelStage01NativePlacement *c, MarvelSceneIdentity actor,
                          MarvelStage01PlacementRoom *r, Player **out)
{
    return actor==c->pending_actor && live_player(c,actor,r,out) &&
        (*out)->marvelPlacementIdentity==actor;
}
static bool read_z(void *ctx, MarvelSceneIdentity actor, float *out)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *p;
    if (!out || !pending_body(c,actor,&r,&p)) return false;
    *out=p->c.obj.pos.z; return true;
}
static bool write_drop(void *ctx, MarvelSceneIdentity actor, bool dropping)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *p;
    if (!pending_body(c,actor,&r,&p)) return false;
    p->spawnDroppingIn=dropping; return true;
}
static bool read_drop(void *ctx, MarvelSceneIdentity actor, bool *out)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *p;
    if (!out || !pending_body(c,actor,&r,&p)) return false;
    *out=p->spawnDroppingIn; return true;
}
static bool cached_cutscene(void *ctx, MarvelSceneIdentity actor, bool *out)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *p;
    uint64_t token=0;
    if (!out || !pending_body(c,actor,&r,&p)) return false;
    SceneObject *cutscene=p->currentCutscene;
    if (cutscene && !sceneNativeMembershipRead(r.scene->nativeMembership,r.scene,
                                               cutscene,&token))
        return false;
    *out=cutscene!=NULL;
    return true;
}

static bool set_player_info(void *ctx, MarvelSceneIdentity actor, MarvelSceneIdentity participant)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *p;
    const MarvelSpawnInOps *t=c->ops->typed_spawn_in;
    if (!t || !t->set_player_info || !pending_body(c,actor,&r,&p) ||
        marvel_scene_actor_at(r.participants,participant,p->marvelPlayerIndex)!=actor ||
        !t->set_player_info(t->ctx,actor,participant) ||
        !pending_body(c,actor,&r,&p))
        return false;
    /* Real virtual retention after SetPlayerInfo must retain the pooled
     * inactive reserve, not deduce retention from a controller seat. */
    return p->c.obj.keepFromPoolRemoval;
}

#define TYPED_ACTOR_READ(wrapper,field,type) \
static bool wrapper(void *ctx, MarvelSceneIdentity actor, type *out) \
{ \
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *p; \
    const MarvelSpawnInOps *t=c->ops->typed_spawn_in; type value; \
    if (!out || !t || !t->field || !pending_body(c,actor,&r,&p) || \
        !t->field(t->ctx,actor,&value) || !pending_body(c,actor,&r,&p)) return false; \
    *out=value; return true; \
}
TYPED_ACTOR_READ(cached_character,read_cached_character_info,MarvelSceneIdentity)
TYPED_ACTOR_READ(fixed_hero,read_actor_fixed_hero_info,MarvelSceneIdentity)
TYPED_ACTOR_READ(has_info,read_has_player_info,bool)
#undef TYPED_ACTOR_READ

static bool selected_hero(void *ctx, MarvelSceneIdentity participant, MarvelSceneIdentity *out)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r;
    const MarvelSpawnInOps *t=c->ops->typed_spawn_in;
    MarvelSceneIdentity value=0;
    if (!out || !t || !t->read_selected_hero_info || !live_room(c,&r) ||
        !t->read_selected_hero_info(t->ctx,participant,&value) ||
        !retained_room(c,&r))
        return false;
    *out=value; return true;
}
static bool spawn_sound(void *ctx, MarvelSceneIdentity actor)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *p;
    const MarvelSpawnInOps *t=c->ops->typed_spawn_in;
    return t && t->play_live_authored_spawn_sound && pending_body(c,actor,&r,&p) &&
        t->play_live_authored_spawn_sound(t->ctx,actor) && pending_body(c,actor,&r,&p);
}
static bool editor_mode(void *ctx, bool *out)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r;
    const MarvelSpawnInOps *t=c->ops->typed_spawn_in; bool value=false;
    if (!out || !t || !t->read_editor_mode || !live_room(c,&r) ||
        !t->read_editor_mode(t->ctx,&value) || !retained_room(c,&r))
        return false;
    *out=value; return true;
}
static bool enter_state(void *ctx, MarvelSceneIdentity actor, MarvelSpawnInEntry state)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *p;
    const MarvelSpawnInOps *t=c->ops->typed_spawn_in;
    return t && t->enter_existing_player_state && pending_body(c,actor,&r,&p) &&
        t->enter_existing_player_state(t->ctx,actor,state) && pending_body(c,actor,&r,&p);
}

static bool virtual_spawn_in(void *ctx, MarvelSceneIdentity actor, const MarvelSpawnRequest *request)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *body;
    if (!request || !pending_body(c,actor,&r,&body) ||
        !c->ops->owns_ordinary_spawn_in ||
        !c->ops->owns_ordinary_spawn_in(c->ops->ctx,body,c->pending_template) ||
        !pending_body(c,actor,&r,&body))
        return false;
    const MarvelSpawnInOps policy={
        .ctx=c,.sample_height_at_live_xy=marvel_stage01_native_spawn_height,
        .read_live_z=read_z,.write_spawn_dropping_in=write_drop,
        .set_player_info=set_player_info,.read_cached_character_info=cached_character,
        .read_spawn_dropping_in=read_drop,.read_selected_hero_info=selected_hero,
        .read_actor_fixed_hero_info=fixed_hero,.play_live_authored_spawn_sound=spawn_sound,
        .read_editor_mode=editor_mode,.read_has_player_info=has_info,
        .read_has_cached_cutscene=cached_cutscene,.enter_existing_player_state=enter_state
    };
    return marvel_apply_player_spawn_in(actor,request->participant,
            request->at_spawn_point,request->forced,&policy);
}

static bool observe_post_body(void *ctx, MarvelSceneIdentity actor, bool *out)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *body;
    const MarvelSpawnPostBodyOps *p=c->ops->post_spawn;
    bool actual=false;
    if (!out || !p || !p->observe_original_body_component ||
        !pending_body(c,actor,&r,&body) ||
        !p->observe_original_body_component(p->ctx,actor,&actual) ||
        !pending_body(c,actor,&r,&body))
        return false;
    *out=actual; return true;
}
static bool reset_post_body(void *ctx, MarvelSceneIdentity actor)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *body;
    const MarvelSpawnPostBodyOps *p=c->ops->post_spawn;
    return p && p->reset_original_displacement && pending_body(c,actor,&r,&body) &&
        p->reset_original_displacement(p->ctx,actor) && pending_body(c,actor,&r,&body);
}
static bool post_spawn(void *ctx, MarvelSceneIdentity actor)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *body;
    if (!pending_body(c,actor,&r,&body)) return false;
    const MarvelSpawnPostBodyOps provider={.ctx=c,
        .observe_original_body_component=observe_post_body,
        .reset_original_displacement=reset_post_body};
    const MarvelSpawnPostBodyResult result=marvel_spawn_post_body_displacement(
        &provider,actor);
    return (result==MARVEL_SPAWN_POST_BODY_ABSENT ||
            result==MARVEL_SPAWN_POST_BODY_RESET_RETURNED) &&
            pending_body(c,actor,&r,&body);
}
static bool current_hero(void *ctx, MarvelSceneIdentity participant, unsigned *out)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; unsigned current;
    if (!out || !live_room(c,&r) || !c->ops->read_current_hero_index ||
        !c->ops->read_current_hero_index(c->ops->ctx,participant,&current) ||
        !retained_room(c,&r))
        return false;
    *out=current; return true;
}
static bool set_active(void *ctx, MarvelSceneIdentity actor, bool active)
{
    MarvelStage01NativePlacement *c=ctx; MarvelStage01PlacementRoom r; Player *body;
    return live_player(c,actor,&r,&body) && body->marvelPlacementIdentity==actor &&
        c->ops->set_original_virtual_active &&
        c->ops->set_original_virtual_active(c->ops->ctx,body,active) &&
        live_player(c,actor,&r,&body) && body->marvelPlacementIdentity==actor &&
        body->c.obj.active==active && body->c.obj.keepFromPoolRemoval;
}

static MarvelNYCutSpawnVisit visit(MarvelStage01NativePlacement *c,
    MarvelSceneIdentity participant, MarvelNYPosition requested, bool at_spawn, bool force)
{
    MarvelStage01PlacementRoom r;
    const MarvelSceneSeat *seat=NULL;
    const MarvelStage01PlacementOps *ops=c->ops;
    SceneObject *marker=NULL;
    MarvelSceneIdentity outer_template=0;
    bool ready=false;
    if (!participant || !at_spawn || !force ||
        !isfinite(requested.x) || !isfinite(requested.y) || !isfinite(requested.z) ||
        !live_room(c,&r) || !ops->owns_authored_player0spawn ||
        !marvel_scene_identity_resolve(r.ids,r.player0spawn,&marker) ||
        !retained_room(c,&r) ||
        !ops->owns_authored_player0spawn(ops->ctx,&r,marker) ||
        !marvel_scene_identity_resolve(r.ids,r.player0spawn,&marker) ||
        !retained_room(c,&r) || !marker->name || strcmp(marker->name,"Player0Spawn") ||
        marker->pos.x!=requested.x || marker->pos.y!=requested.y ||
        marker->pos.z!=requested.z ||
        (requested.x==0.f && requested.y==0.f && requested.z==0.f) ||
        !ops->earlier_outer_gates)
        return MARVEL_NY_CUT_SPAWN_UNAVAILABLE;

    const MarvelSpawnOuterResult earlier=ops->earlier_outer_gates(
        ops->ctx,r.scene_id,participant,at_spawn,force);
    if (!retained_room(c,&r)) return MARVEL_NY_CUT_SPAWN_INCOMPLETE;
    if (earlier==MARVEL_SPAWN_OUTER_REJECTED) return MARVEL_NY_CUT_SPAWN_ORIGINAL_REFUSED;
    if (earlier!=MARVEL_SPAWN_OUTER_READY || !template_at(c,participant,0,&outer_template))
        return MARVEL_NY_CUT_SPAWN_UNAVAILABLE;
    if (!outer_template) return MARVEL_NY_CUT_SPAWN_ORIGINAL_REFUSED;
    if (!get_seat(&r,participant,&seat)) return MARVEL_NY_CUT_SPAWN_UNAVAILABLE;
    if (seat) return MARVEL_NY_CUT_SPAWN_ORIGINAL_REFUSED;
    if (!ops->can_currently_spawn ||
        !ops->can_currently_spawn(ops->ctx,r.scene_id,participant,&ready) ||
        !retained_room(c,&r))
        return MARVEL_NY_CUT_SPAWN_UNAVAILABLE;
    if (!ready) return MARVEL_NY_CUT_SPAWN_ORIGINAL_REFUSED;

    /* Source explicit nonzero vector from the live CutsceneNode. The
     * original position branch does not read PlayerID here. Request's
     * legacy unused metadata field is not a sort key; read actual PlayerID
     * later on original new-key publication. Inner reads each template
     * anew and preserves sequential side effects. */
    const MarvelSpawnRequest req={
        .participant=participant,.position={requested.x,requested.y,requested.z},
        .at_spawn_point=at_spawn,.forced=force
    };
    const MarvelSpawnOps inner={
        .ctx=c,.read_template=template_at,.spawn_and_adopt=spawn_and_adopt,
        .read_live_body_list_exists=list_exists,.write_fixed_index=write_fixed,
        .publish_live_body=publish_body,.virtual_spawn_in=virtual_spawn_in,
        .post_spawn_body_reset_if_present=post_spawn,.read_current_hero_index=current_hero,
        .read_live_body_count=list_count,.read_live_body_at=list_at,
        .set_original_virtual_active=set_active
    };
    if (marvel_spawn_participant(&req,&inner)!=MARVEL_SPAWN_COMPLETE ||
        !retained_room(c,&r))
        return MARVEL_NY_CUT_SPAWN_INCOMPLETE;
    return marvel_spawn_complete_participant_notice(ops->notice,r.scene_id,participant,
            MARVEL_SPAWN_NOTICE_GENUINELY_COMPLETE)==MARVEL_SPAWN_NOTICE_RETURNED &&
            retained_room(c,&r) ? MARVEL_NY_CUT_SPAWN_ORIGINAL_RETURNED :
                                  MARVEL_NY_CUT_SPAWN_INCOMPLETE;
}

MarvelNYCutSpawnVisit marvel_stage01_native_visit_spawn_player(
    void *ctx, MarvelStage01Id scene, MarvelStage01Id participant,
    MarvelNYPosition requested, bool at_spawn, bool force)
{
    MarvelStage01NativePlacement *c=ctx;
    MarvelStage01PlacementRoom r;
    if (c && c->visiting) {
        /* A second unexpected player visit during source side effects
         * is not an ordinary source veto and cannot safely resume. */
        c->failed=true;
        return MARVEL_NY_CUT_SPAWN_INCOMPLETE;
    }
    if (!c || c->failed || !scene || !live_room(c,&r) || r.scene_id!=scene)
        return MARVEL_NY_CUT_SPAWN_UNAVAILABLE;
    c->captured=r; c->visiting=true;
    c->pending_actor=0; c->pending_template=0;
    const MarvelNYCutSpawnVisit result=visit(c,participant,requested,at_spawn,force);
    c->visiting=false;
    c->pending_actor=0; c->pending_template=0;
    c->captured=(MarvelStage01PlacementRoom){0};
    if (result==MARVEL_NY_CUT_SPAWN_INCOMPLETE) c->failed=true;
    return result;
}
