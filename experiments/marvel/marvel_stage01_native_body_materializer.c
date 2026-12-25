#include "marvel_stage01_native_body_materializer.h"
#include "marvel_stage01_hero_initial_components.h"

#include <float.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BYTES(s) ((MarvelCookedBytes){(const uint8_t *)(s),sizeof(s)-1})
_Static_assert(offsetof(MarvelStage01DetachedBody,player)==0,"native Player first");
_Static_assert(offsetof(Player,c)==0 && offsetof(Character,obj)==0,"native carrier ABI");

static const ObjectVT body_vt;
static bool body_owned(const MarvelStage01DetachedBody *b)
{
    if (!b || !b->owner || !b->owner->allocations || !b->allocation_generation ||
        !b->plan || !b->plan->source || b->player.c.obj.vt!=&body_vt ||
        b->player.c.obj.kind!=OBJ_PLAYER)
        return false;
    unsigned seen=0;
    for (size_t i=0;i<b->owner->capacity;++i)
        if (b->owner->allocations[i]==b) ++seen;
    return seen==1;
}
static bool usable(const MarvelStage01DetachedBody *b)
{
    return body_owned(b) && !b->owner->failed && b->phase!=MARVEL_NATIVE_BODY_FAULT &&
        b->phase!=MARVEL_NATIVE_BODY_RETIRING;
}
static void fail(MarvelStage01DetachedBody *b,const char *why)
{
    if (!b || !b->owner || b->phase==MARVEL_NATIVE_BODY_FAULT) return;
    b->phase=MARVEL_NATIVE_BODY_FAULT; b->owner->failed=true;
    if (b->plan && b->plan->source && b->plan->source->report_product_failure)
        b->plan->source->report_product_failure(b->plan->source->ctx,b,why);
}
bool marvel_stage01_native_materialized_body(MarvelStage01NativeBodyOwner *owner,
    const Player *player,MarvelStage01DetachedBody **out)
{
    MarvelStage01DetachedBody *found=NULL;
    if (!owner || !owner->allocations || !player || !out) return false;
    /* Compare opaque address first, never dereference unproved input. */
    for (size_t i=0;i<owner->capacity;++i) {
        MarvelStage01DetachedBody *b=owner->allocations[i];
        if ((const void *)b==(const void *)player) {
            if (found) return false;
            found=b;
        }
    }
    if (!body_owned(found) || found->owner!=owner) return false;
    *out=found; return true;
}
static MarvelStage01DetachedBody *from_native(SceneObject *object)
{
    if (!object || object->vt!=&body_vt || object->kind!=OBJ_PLAYER)
        return NULL;
    MarvelStage01DetachedBody *b=(MarvelStage01DetachedBody *)object;
    return body_owned(b)?b:NULL;
}
static bool same_room_live(MarvelStage01DetachedBody *b,Scene *s)
{
    uint64_t life;
    return usable(b) && s && b->player.c.scene==s &&
        s->nativeMembership && sceneNativeMembershipRead(s->nativeMembership,s,
            &b->player.c.obj,&life) && !b->player.c.obj.disposed;
}
static bool source_lease(const MarvelStage01NativeBodyPlan *p)
{
    return p && p->lease && p->lease->input && p->assets && p->source &&
        p->assets->input==p->lease->input && p->assets->template_lease==p->lease->template_lease &&
        marvel_stage01_body_input_lease_matches(p->lease,p->lease->input,
            p->lease->input->source.template_id,p->lease->template_lease,
            p->lease->input->source.actor_template_key);
}
bool marvel_stage01_native_body_resource_scope_live(const MarvelStage01DetachedBody*b)
{
    if(!usable(b))return false;
    const MarvelStage01BodyNativeReadBatch*q=b->common_init_batch;
    if(!q)return source_lease(b->plan);
    /* Complete actual lease before and after the synchronous original
     * body constructor/Init transaction (and a separate reached Reset).
     * Intermediate source visits authenticate the exact current
     * registry/lease/revision/source identity. Individual demanded
     * resources and independent common owner backing remain checked.
     * No open original Init transaction survives READY, another body,
     * or a later frame. */
    return (b->phase==MARVEL_NATIVE_BODY_ALLOCATED||b->phase==MARVEL_NATIVE_BODY_CONSTRUCTED||
        b->phase==MARVEL_NATIVE_BODY_INITIALIZING||(b->phase==MARVEL_NATIVE_BODY_READY&&b->source_reset_batch_active))&&q->registry==b->plan->assets&&
        q->lease==b->plan->lease&&marvel_stage01_body_native_batch_live(q);
}
static bool resource(MarvelStage01BodyNativeReadBatch *batch,MarvelStage01BodyResourceRole role,
    MarvelCookedBytes key,uint64_t parent,MarvelStage01BodyNativeResourceView *out)
{
    return marvel_stage01_body_native_batch_view(batch,role,key,parent,out);
}
static bool copy_key(char *out,size_t cap,MarvelCookedBytes key)
{
    if (key.size>=cap || (key.size && (!key.data || memchr(key.data,0,key.size))))
        return false;
    if (key.size) memcpy(out,key.data,key.size);
    out[key.size]=0; return true;
}

/* Gather actual mounted resources; no data-only set, no native asset
 * fallback or guessed clip index. Source palette label is not physical row. */
static bool prepare_resources_inner(MarvelStage01DetachedBody *b,MarvelStage01BodyNativeReadBatch *batch)
{
    const MarvelStage01NativeBodyPlan *p=b->plan;
    const MarvelStage01BodyInput *d=p->lease->input;
    MarvelStage01BodyNativeResourceView v;
    if (!resource(batch,MARVEL_BODY_RES_PRIMARY_DATA,d->animator_key,0,&b->primary_view) ||
        !b->primary_view.native_anim)
        return false;
    uint64_t main=b->primary_view.dependency.resource;
    for (unsigned i=0;i<MARVEL_STAGE01_CHARACTER_INIT_CLIPS;++i) {
        b->character_clip[i]=-1; // actual empty AnimationID
        if (d->character_clips[i].size) {
            if (!resource(batch,MARVEL_BODY_RES_PRIMARY_CLIP,d->character_clips[i],main,&v) ||
                v.native_anim!=b->primary_view.native_anim || v.native_clip_ordinal<0)
                return false;
            b->character_clip[i]=v.native_clip_ordinal;
        }
    }
    if (!resource(batch,MARVEL_BODY_RES_SILHOUETTE_PALETTE,BYTES("Silhouette"),main,&v) ||
        v.dependency.palette_index<0 || v.native_anim!=b->primary_view.native_anim)
        return false;
    b->silhouette_source_label_index=v.dependency.palette_index;
    if (!resource(batch,MARVEL_BODY_RES_SPECIAL_HUD_DATA,p->lease->globals.special_hud_key,
                  0,&b->special_hud_view) || !b->special_hud_view.native_anim ||
        !resource(batch,MARVEL_BODY_RES_PLAYERS_HUD_DATA,BYTES("Animations\\HUD\\Players\\Players"),
                  0,&b->spawn_hud_view) || !b->spawn_hud_view.native_anim ||
        !resource(batch,MARVEL_BODY_RES_SWAP_DATA,BYTES("Animations\\FX\\Swap\\Swap"),0,&b->swap_view) ||
        !b->swap_view.native_anim)
        return false;
    uint64_t swap=b->swap_view.dependency.resource;
    if (!resource(batch,MARVEL_BODY_RES_SWAP_CLIP,BYTES("SparkSwap"),swap,&v) ||
        v.native_anim!=b->swap_view.native_anim || v.native_clip_ordinal<0)
        return false;
    b->swap_out_clip=v.native_clip_ordinal;
    if (!resource(batch,MARVEL_BODY_RES_SWAP_CLIP,BYTES("SparkAssist"),swap,&v) ||
        v.native_anim!=b->swap_view.native_anim || v.native_clip_ordinal<0)
        return false;
    b->swap_in_clip=v.native_clip_ordinal;
    if (!resource(batch,MARVEL_BODY_RES_GRAB_MENU,BYTES("Menu\\Project\\GrabReaction"),0,&b->grab_menu_view) ||
        !b->grab_menu_view.native_object ||
        !resource(batch,MARVEL_BODY_RES_GRAB_CONTROL,BYTES("ButtonToPress"),
                  b->grab_menu_view.dependency.resource,&b->grab_button_view) ||
        !b->grab_button_view.native_object ||
        !resource(batch,MARVEL_BODY_RES_THROWN_ATTACK,BYTES("PlayerThrownOnOthers"),0,&b->throw_attack_view) ||
        !b->throw_attack_view.native_object)
        return false;
    if (!resource(batch,MARVEL_BODY_RES_GRAB_DETECTION_ATTACK,BYTES("PlayerGrabDetection"),0,&b->grab_detection_view))
        return false;
    const AttackStats *thrown=b->throw_attack_view.native_object;
    /* Owner proof precedes pointer read; source casts to PlayerAttackStats. */
    if (thrown->cls!=ATTACK_CLASS_PLAYER ||
        !memchr(thrown->name,0,sizeof thrown->name) || strcmp(thrown->name,"PlayerThrownOnOthers"))
        return false;
    if (p->lease->globals.effective_shadow_type==2 &&
        (!resource(batch,MARVEL_BODY_RES_SHADOW_DATA,BYTES("Animations\\Shadow\\Shadow"),0,&b->shadow_view) ||
         !b->shadow_view.native_anim))
        return false;
    b->web_idle_clip=b->web_grazed_clip=-1;
    if (d->has_web_rope) {
        if (!resource(batch,MARVEL_BODY_RES_WEB_ROPE_DATA,d->web_rope_key,0,&b->web_view) ||
            !b->web_view.native_anim)
            return false;
        uint64_t web=b->web_view.dependency.resource;
        if (d->web_pull_can_activate) {
            if (!resource(batch,MARVEL_BODY_RES_WEB_ROPE_CLIP,d->web_idle_clip,web,&v) ||
                v.native_anim!=b->web_view.native_anim || v.native_clip_ordinal<0) return false;
            b->web_idle_clip=v.native_clip_ordinal;
            if (!resource(batch,MARVEL_BODY_RES_WEB_ROPE_CLIP,d->web_grazed_clip,web,&v) ||
                v.native_anim!=b->web_view.native_anim || v.native_clip_ordinal<0) return false;
            b->web_grazed_clip=v.native_clip_ordinal;
        }
    }
    return true;
}

static bool prepare_resources(MarvelStage01DetachedBody*b,MarvelStage01BodyNativeReadBatch *batch)
{
    /* Same actual source Init transaction. Each exact demanded resource
     * row still independently revalidates native backing and source
     * dependency via batch_view. No whole graph reread for each phase. */
    return b&&batch&&b->common_init_batch==batch&&marvel_stage01_native_body_resource_scope_live(b)&&
        prepare_resources_inner(b,batch);
}
static bool init_visit(MarvelStage01DetachedBody *b,MarvelStage01BodyInitVisit step)
{
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    return usable(b) && marvel_stage01_native_body_resource_scope_live(b) && s->init_visit &&
        s->init_visit(s->ctx,b,step) && usable(b)&&marvel_stage01_native_body_resource_scope_live(b);
}
static bool actor_visit(MarvelStage01DetachedBody *b,Scene *scene,MarvelStage01BodyActorVisit step,
    float dt,SceneObject *sender,int message,const void *payload)
{
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    return usable(b) && s->actor_visit &&
        s->actor_visit(s->ctx,b,scene,step,dt,sender,message,payload) && usable(b);
}
static bool active_collision(MarvelStage01DetachedBody *b,bool *out)
{
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    return usable(b) && s->has_active_collision_manager &&
        s->has_active_collision_manager(s->ctx,b,out) && usable(b);
}
static bool invalidate_game(MarvelStage01DetachedBody *b)
{
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    return usable(b) && s->invalidate_original_game_object &&
        s->invalidate_original_game_object(s->ctx,b) && usable(b);
}
static bool invalidate_rigid(MarvelStage01DetachedBody *b)
{
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    return usable(b) && s->invalidate_original_rigid_body &&
        s->invalidate_original_rigid_body(s->ctx,b) && usable(b);
}
static bool set_enabled(MarvelStage01DetachedBody *b,bool value)
{
    if (b->common.bound&&b->common.body_present) return marvel_stage01_common_actor_set_body_enabled(&b->common,value);
    bool manager=false;
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    if (!active_collision(b,&manager)) return false;
    if (manager && (!invalidate_rigid(b) || !invalidate_game(b))) return false;
    if (!value) {
        /* Actual original RigidBody.PlayfieldCollision is a vector; native
         * zero correction and invalidate its cached still-result. */
        b->player.c.col.correction=(Vec3){0,0,0}; b->player.c.colIsStill=false;
        if (!s->cleanup_original_linked_children ||
            !s->cleanup_original_linked_children(s->ctx,b) || !usable(b))
            return false;
    }
    b->player.c.bodyEnabled=value;
    return true;
}
static bool attach_body(MarvelStage01DetachedBody *b,Scene *scene)
{
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    Scene *prior=b->player.c.scene;
    /* GameObject2d.set_Scene always unregisters/registers, even same scene. */
    if (prior && (!s->unregister_original || !s->unregister_original(s->ctx,b,prior) || !usable(b)))
        return false;
    b->player.c.scene=scene;
    return !scene || (s->register_original && s->register_original(s->ctx,b,scene) && usable(b));
}
static bool set_disposed(MarvelStage01DetachedBody *b,bool disposed)
{
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    b->player.c.obj.disposed=disposed;
    if (!disposed) return true; // GameObject2d setter no effects on false
    b->disposed_time_observed=false;
    int64_t ticks;
    if (!s->unlink_all_original_messages || !s->unlink_all_original_messages(s->ctx,b) || !usable(b) ||
        !attach_body(b,NULL) || !s->clear_original_creator ||
        !s->clear_original_creator(s->ctx,b) || !usable(b) ||
        !s->read_local_datetime_ticks || !s->read_local_datetime_ticks(s->ctx,&ticks))
        return false;
    b->disposed_time=ticks; b->disposed_time_observed=true; return true;
}
static bool set_active(MarvelStage01DetachedBody *b,bool active)
{
    if (b->common.bound) return marvel_stage01_common_actor_set_active(&b->common,active);
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    bool manager=false;
    /* Actor2d.Active then base GameObject2d.Active. No equal-value shortcut. */
    if (active && !b->player.c.obj.active &&
        (!s->reset_original_prediction || !s->reset_original_prediction(s->ctx,b) || !usable(b)))
        return false;
    if (!set_enabled(b,active) || !active_collision(b,&manager) ||
        (manager&&!invalidate_game(b))) return false;
    b->player.c.obj.active=active; return true;
}

bool marvel_stage01_native_body_set_enabled(MarvelStage01DetachedBody *b,bool v)
{ return usable(b) && set_enabled(b,v); }

static bool state_live(void *ctx,const Player *p,const Scene *scene)
{
    MarvelStage01DetachedBody *b=ctx;
    return p==&b->player && same_room_live(b,(Scene *)scene);
}
static bool state_auth(void *ctx,const Player *p,bool *out)
{
    MarvelStage01DetachedBody *b=ctx; const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    return p==&b->player && out && s->read_original_authority &&
        s->read_original_authority(s->ctx,b,out);
}
static bool state_info(void *ctx,const Player *p,MarvelSceneIdentity *out)
{
    MarvelStage01DetachedBody *b=ctx;
    if (p!=&b->player || !out || !usable(b)) return false;
    *out=b->player_info; return true;
}
static bool state_editor(void *ctx,bool *out)
{
    MarvelStage01DetachedBody *b=ctx; const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    return s->read_original_editor && s->read_original_editor(s->ctx,out);
}
static bool state_detect_lock(void *ctx,Player *p)
{
    MarvelStage01DetachedBody *b=ctx; const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    return p==&b->player && s->detect_original_cutscene_lock &&
        s->detect_original_cutscene_lock(s->ctx,b);
}
static bool state_body_enabled(void *ctx,Player *p,bool v)
{ MarvelStage01DetachedBody *b=ctx; return p==&b->player && set_enabled(b,v); }
static bool state_invalidate_game(void *ctx,Player *p)
{ MarvelStage01DetachedBody *b=ctx; return p==&b->player && invalidate_game(b); }
static bool state_invalidate_rigid(void *ctx,Player *p)
{ MarvelStage01DetachedBody *b=ctx; return p==&b->player && invalidate_rigid(b); }
static bool state_play_idle(void *ctx,Player *p)
{
    MarvelStage01DetachedBody *b=ctx;
    const char *key=marvel_stage01_first_live_idle_anim(&b->player.c);
    return p==&b->player && marvel_stage01_first_live_play_animation(b,key,false,1.f);
}
static bool state_force_sync(void *ctx,Player *p,bool v)
{
    MarvelStage01DetachedBody *b=ctx; const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    if (p!=&b->player || !s->set_original_force_network_sync ||
        !s->set_original_force_network_sync(s->ctx,b,v)) return false;
    b->source_force_network_sync=v; return true;
}
static bool state_request(void *ctx,Player *p,uint8_t state)
{ MarvelStage01DetachedBody *b=ctx; return p==&b->player && marvel_stage01_native_body_change_state(b,state); }
static MarvelStage01NativePlayerStateOps state_ops(MarvelStage01DetachedBody *b)
{
    return (MarvelStage01NativePlayerStateOps){
        .ctx=b,.owns_live_body=state_live,.read_authority=state_auth,.read_player_info=state_info,
        .read_editor=state_editor,.detect_original_cutscene_lock=state_detect_lock,
        .set_body_enabled=state_body_enabled,.invalidate_game_object=state_invalidate_game,
        .invalidate_rigid_body=state_invalidate_rigid,.play_original_idle=state_play_idle,
        .set_force_network_sync=state_force_sync,.request_source_state=state_request};
}
static bool source_run_state(MarvelStage01DetachedBody *b,Scene *scene,uint8_t state,int step,float dt)
{
    if (!same_room_live(b,scene) || state>=b->source_state_count) return false;
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    const MarvelStage01NativePlayerStateOps ops=state_ops(b);
    if (state==MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO)
        return marvel_stage01_native_player_wait_state(&b->player,scene,&ops,step,dt);
    if (state==MARVEL_NATIVE_SOURCE_CUTSCENE) {
        bool ok=marvel_stage01_native_player_cutscene_state(&b->player,scene,&ops,step,dt);
        if(ok&&step==STEP_DESTRUCTOR&&!b->player.currentCutscene)b->source_current_cutscene=0;
        return ok;
    }
    if ((state>=3 && state<=7) || state==10)
        return marvel_stage01_first_live_state(b,scene,state,step,dt);
    return s->implements_source_state && s->run_original_state &&
        s->implements_source_state(s->ctx,b->plan->lease->input->type,state) &&
        s->run_original_state(s->ctx,b,scene,state,step,dt) && usable(b);
}
static void native_run_state(Character *c,Scene *scene,uint8_t state,int step,float dt)
{
    MarvelStage01DetachedBody *b=from_native(&c->obj);
    if (!b || !source_run_state(b,scene,state,step,dt)) fail(b,"original actor FSM phase");
}
bool marvel_stage01_native_body_change_state(MarvelStage01DetachedBody *b,uint8_t state)
{
    if (!usable(b) || state>=b->source_state_count || !same_room_live(b,b->player.c.scene))
        return false;
    Character *c=&b->player.c;
    Scene *scene=c->scene;
    c->nextState=state;
    if (c->state!=STATE_NONE && !source_run_state(b,scene,c->state,STEP_DESTRUCTOR,0)) {
        fail(b,"original source state destructor"); return false;
    }
    c->previousState=c->state; c->state=state;
    if (!source_run_state(b,scene,state,STEP_CONSTRUCTOR,0)) {
        fail(b,"original source state constructor"); return false;
    }
    c->stateChanged=true; c->nextState=STATE_NONE;
    return true;
}
static bool clear_references(MarvelStage01DetachedBody *b)
{
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    if (!s->clear_original_player_references || !s->clear_original_player_references(s->ctx,b) ||
        !usable(b))
        return false;
    b->player_info=b->fixed_hero=b->alternate_hero=b->character_info=b->alternate_character_info=0;
    b->source_is_flying=false; /* exact original Player.Reset setter */
    b->player.c.obj.keepFromPoolRemoval=b->source_base_keep;
    b->selected_draw=(MarvelStage01BodySelectedView){0};
    b->source_character_info=NULL;
    /* Original previous DamageTaker.HealthStat may still reference old fixed HeroInfo through Character.Reset. */
    b->source_attacks.complete=false;
    return true;
}
bool marvel_stage01_native_body_clear_action_buffers(MarvelStage01DetachedBody *b)
{
    if (!usable(b) || (b->action_buffer_count!=MARVEL_NATIVE_SOURCE_NOVA_BUFFER_COUNT &&
        b->action_buffer_count!=MARVEL_NATIVE_SOURCE_SPIDERMAN_BUFFER_COUNT))
        return false;
    memset(b->action_back_buffers,0,b->action_buffer_count*sizeof *b->action_back_buffers);
    return true;
}
static bool reset_body_inner(MarvelStage01DetachedBody *b)
{
    Scene *scene=b->player.c.scene;
    if (!same_room_live(b,scene) || !clear_references(b) ||
        !actor_visit(b,scene,MARVEL_NATIVE_BODY_RESET_BEFORE_PLAYER_ANIMS,0,NULL,0,NULL) ||
        !marvel_stage01_common_actor_reset(&b->common))
        return false;
    /* Original AnimatedGameObject.Reset resets Animator before setting
     * EnableAnimationMessages from the typed template. The actual Reset
     * prefix callback owns that exact ordering; assert retained flag. */
    b->source_animation_messages_enabled=b->common.animated.animation_messages_enabled;
    if (b->source_animation_messages_enabled!=b->plan->lease->input->animation_messages_on_start) return false;
    const AttackStats *grab=NULL;
    if (!marvel_stage01_first_live_named_attack(b,BYTES("PlayerGrabDetection"),&grab) ||
        grab!=b->grab_detection_view.native_object ||
        (grab&&!actor_visit(b,scene,MARVEL_NATIVE_BODY_RESET_GRAB_DETECTION,0,NULL,0,grab)))
        return false;
    animatorReset(&b->spawn_hud); b->player.hudSpawnIDShowTimer=0.f;
    animatorReset(&b->swap_out); animatorReset(&b->swap_in); b->swap_in.visible=false;
    b->last_show_player_id_time=FLT_MAX;
    if (b->hero_components) {
        /* Exact source Player.Reset #9595: native body filters then team
         * swap target setter/timer and action buffers before real ring. */
        b->player.c.collisionType=COL_PLAYER;b->player.c.collisionMask=COL_PLAYFIELD;
        b->collide_with_tiles=65533u;b->common.collide_with_tiles=65533u;
        if(!actor_visit(b,scene,MARVEL_NATIVE_BODY_RESET_BEFORE_COMBAT_RING,0,NULL,0,NULL)||
           !marvel_stage01_native_body_clear_action_buffers(b)||
           !marvel_stage01_hero_initial_components_reset_ring(b->hero_components,b->plan->hero_initial->settings,
                b->plan->hero_initial->ops))return false;
    }
    if (!actor_visit(b,scene,MARVEL_NATIVE_BODY_RESET_AFTER_PLAYER_ANIMS,0,NULL,0,NULL) ||
        b->player.c.collisionType!=COL_PLAYER || b->player.c.collisionMask!=COL_PLAYFIELD ||
        b->collide_with_tiles!=65533u || !same_room_live(b,scene))
        return false;
    b->source_hidden_by_cinematic=false; /* original Player.Reset _cutsceneHidden */
    if (!b->player.currentCutscene)b->source_current_cutscene=0;
    /* Source SelectStartState(true) starts with FSM.Init; actual original
     * FSM.Init sets current=255 and changed=false only. */
    b->player.c.state=STATE_NONE; b->player.c.stateChanged=false;
    MarvelStage01NativePlayerStateOps ops=state_ops(b);
    if (!marvel_stage01_native_select_start_state(&b->player,scene,&ops))
        return false;
    if (b->plan->lease->input->type==MARVEL_BODY_TEMPLATE_NOVA)
        b->nova_force_time_remaining=0.f;
    else {
        if (!b->web_tip.set || !b->has_web) return false;
        animatorReset(&b->web_tip);
        if (!actor_visit(b,scene,MARVEL_NATIVE_BODY_RESET_WEB_SWING,0,NULL,0,NULL) ||
            !actor_visit(b,scene,MARVEL_NATIVE_BODY_RESET_WEB_ROPE_HIDE,0,NULL,0,NULL))
            return false;
        b->web_pull_unroll_timer=0.f; b->web_tip.visible=false;
    }
    return true;
}
/* Same synchronous source lease scope as Init, never across frame/actor. */
static bool reset_body(MarvelStage01DetachedBody*b)
{
    MarvelStage01BodyNativeReadBatch batch={0};
    if(!usable(b)||!b->source_class||(b->source_class->kind!=MARVEL_NATIVE_HERO_NOVA&&b->source_class->kind!=MARVEL_NATIVE_HERO_SPIDERMAN)||
       b->phase!=MARVEL_NATIVE_BODY_READY||b->common_init_batch||
       b->source_reset_batch_active||!marvel_stage01_body_native_batch_begin(&batch,b->plan->assets,b->plan->lease))return false;
    b->common_init_batch=&batch;b->source_reset_batch_active=true;
    bool ok=reset_body_inner(b);
    b->source_reset_batch_active=false;b->common_init_batch=NULL;
    bool ended=marvel_stage01_body_native_batch_end(&batch);
    return ok&&ended;
}
static bool native_event(MarvelStage01DetachedBody *b,Scene *scene,MarvelStage01BodyActorVisit step,float dt,
    SceneObject *sender,int message,const void *payload)
{
    return same_room_live(b,scene) && actor_visit(b,scene,step,dt,sender,message,payload);
}
#define OBJECT_SIMPLE(name,visit) static void name(SceneObject *o,Scene *s) { \
    MarvelStage01DetachedBody *b=from_native(o); if (!b || !native_event(b,s,visit,0,NULL,0,NULL)) fail(b,#visit); }
#define OBJECT_TICK(name,visit) static void name(SceneObject *o,Scene *s,float dt) { \
    MarvelStage01DetachedBody *b=from_native(o); if (!b || !native_event(b,s,visit,dt,NULL,0,NULL)) fail(b,#visit); }
static void object_reset(SceneObject *o,Scene *s)
{
    MarvelStage01DetachedBody *b=from_native(o);
    if (!b || !same_room_live(b,s) || !reset_body(b)) fail(b,"original Reset");
}
static void object_post_reset(SceneObject *o,Scene *s)
{
    MarvelStage01DetachedBody *b=from_native(o);
    if (!b||!same_room_live(b,s)||!marvel_stage01_common_actor_post_reset(&b->common))
        fail(b,"original Character.PostReset");
}
OBJECT_SIMPLE(object_visible,MARVEL_NATIVE_BODY_VISIBILITY)
OBJECT_SIMPLE(object_lose,MARVEL_NATIVE_BODY_LOSE_FOCUS)
OBJECT_SIMPLE(object_regain,MARVEL_NATIVE_BODY_REGAIN_FOCUS)
OBJECT_SIMPLE(object_post_regain,MARVEL_NATIVE_BODY_POST_REGAIN_FOCUS)
OBJECT_SIMPLE(object_links,MARVEL_NATIVE_BODY_ADD_MESSAGE_LINKS)
static void object_pre(SceneObject *o,Scene *s)
{
    MarvelStage01DetachedBody *b=from_native(o);
    if (!b||!same_room_live(b,s)||!marvel_stage01_common_actor_pre_tick(&b->common))
        fail(b,"original Character.PreTick");
}
static void object_tick(SceneObject *o,Scene *s,float dt)
{
    MarvelStage01DetachedBody *b=from_native(o);
    if (!b||!same_room_live(b,s)) {fail(b,"original Player.Tick room");return;}
    /* Source Player.Tick actual early swap animator, then original
     * trail/room exit/crush prefix before CurrentHeroInfo null gate. */
    if (b->swap_in.visible) {
        animatorTick(&b->swap_in,dt);
        if (b->swap_in.finished)b->swap_in.visible=false;
    }
    if (!native_event(b,s,MARVEL_NATIVE_BODY_TICK_EARLY,dt,NULL,0,NULL)) {
        fail(b,"original Player.Tick early prefix");return;
    }
    if (!b->fixed_hero) { /* original Player.Tick returns; virtual subtype tail still runs */
        if(!native_event(b,s,MARVEL_NATIVE_BODY_SUBCLASS_TICK,dt,NULL,0,NULL))fail(b,"original Player subtype Tick");
        return;
    }
    MarvelStage01BodySelectedRequest actual;
    if (!b->plan->source->read_actual_hero_character(b->plan->source->ctx,b->player_info,b->fixed_hero,&actual) ||
        actual.hero_info!=b->fixed_hero||actual.character_info!=b->character_info) {
        fail(b,"original Player.Tick current CharacterInfo");return;
    }
    if (!native_event(b,s,MARVEL_NATIVE_BODY_TICK,dt,NULL,0,NULL) ||
        !marvel_stage01_common_actor_tick(&b->common,dt) ||
        !native_event(b,s,MARVEL_NATIVE_BODY_TICK_AFTER_COMMON,dt,NULL,0,NULL)||
        !native_event(b,s,MARVEL_NATIVE_BODY_SUBCLASS_TICK,dt,NULL,0,NULL))
        fail(b,"original Player.Tick");
}
static void object_post(SceneObject *o,Scene *s,float dt)
{
    MarvelStage01DetachedBody *b=from_native(o);
    if (!b||!same_room_live(b,s)||!marvel_stage01_common_actor_post_tick(&b->common,dt)||
        !native_event(b,s,MARVEL_NATIVE_BODY_POSTTICK,dt,NULL,0,NULL))
        fail(b,"original Player.PostTick");
}
OBJECT_TICK(object_freeze,MARVEL_NATIVE_BODY_FREEZE_TICK)
#undef OBJECT_SIMPLE
#undef OBJECT_TICK
static void object_message(SceneObject *o,Scene *s,SceneObject *sender,int message,const void *payload)
{
    MarvelStage01DetachedBody *b=from_native(o);
    if (!b || !native_event(b,s,MARVEL_NATIVE_BODY_MESSAGE,0,sender,message,payload))
        fail(b,"original typed message");
}
static const ObjectVT body_vt={
    .reset=object_reset,.postReset=object_post_reset,.preTick=object_pre,.tick=object_tick,
    .tickFreezeFrame=object_freeze,.postTick=object_post,.updateVisibility=object_visible,
    .message=object_message,.loseFocus=object_lose,.regainFocus=object_regain,
    .postRegainFocus=object_post_regain,.addMessageLinks=object_links
};
static void native_play_animation(Character *c,const char *name,bool keep,float speed)
{
    MarvelStage01DetachedBody *b=from_native(&c->obj);
    if (!b || !marvel_stage01_first_live_play_animation(b,name,keep,speed))
        fail(b,"original class PlayAnimation");
}
static MarvelStage01DetachedBody *dispatch_body(Character *c)
{ return c?from_native(&c->obj):NULL; }
static const CharacterVT *original_dispatch(MarvelStage01DetachedBody *b)
{ return usable(b)?b->plan->source->character_dispatch:NULL; }
static void late_attack_result(Character *c,Scene *s,const AttackResult *r,bool local)
{
    MarvelStage01DetachedBody *b=dispatch_body(c);const CharacterVT *v=original_dispatch(b);
    if(v&&v->processAttackResult)v->processAttackResult(c,s,r,local);
    else fail(b,"unsupported reached original ProcessAttackResult");
}
static void late_antic(Character *c,Scene *s)
{
    MarvelStage01DetachedBody *b=dispatch_body(c);const CharacterVT *v=original_dispatch(b);
    if(v&&v->onAttackAnticEnd)v->onAttackAnticEnd(c,s);else fail(b,"unsupported reached original attack antic");
}
static void late_recovery(Character *c,Scene *s)
{
    MarvelStage01DetachedBody *b=dispatch_body(c);const CharacterVT *v=original_dispatch(b);
    if(v&&v->onAttackRecoveryStart)v->onAttackRecoveryStart(c,s);else fail(b,"unsupported reached original attack recovery");
}
static void late_stop_attack(Character *c,Scene *s,bool cont)
{
    MarvelStage01DetachedBody *b=dispatch_body(c);const CharacterVT *v=original_dispatch(b);
    if(v&&v->stopAttack)v->stopAttack(c,s,cont);else fail(b,"unsupported reached original StopAttack");
}
static bool late_hurt(Character *c,Scene *s,const DamageInfo *d)
{
    MarvelStage01DetachedBody *b=dispatch_body(c);const CharacterVT *v=original_dispatch(b);
    if(v&&v->hurt)return v->hurt(c,s,d);
    fail(b,"unsupported reached original Hurt");return false;
}
static void late_wall_splat(Character *c,Scene *s)
{
    MarvelStage01DetachedBody *b=dispatch_body(c);const CharacterVT *v=original_dispatch(b);
    if(v&&v->wallSplat)v->wallSplat(c,s);else fail(b,"unsupported reached original WallSplat");
}
static bool late_can_wall_splat(const Character *c)
{
    MarvelStage01DetachedBody *b=dispatch_body((Character *)c);const CharacterVT *v=original_dispatch(b);
    if(v&&v->canWallSplat)return v->canWallSplat(c);
    fail(b,"unsupported reached original CanWallSplat");return false;
}
static bool native_can_freeze(const Character *c)
{ return c&&c->canCurrentlyBeFrozen; }
static bool native_can_damage(const Character *c)
{
    MarvelStage01DetachedBody *b=dispatch_body((Character *)c);
    if(!usable(b))return false;
    int32_t hp=c->hp,max=c->maxHP;
    if(b->fixed_health.installed&&!marvel_stage01_first_live_health_read(b,&hp,&max)) {
        fail(b,"actual fixed HealthStat.CanCurrentlyDoDamage");return false;
    }
    /* Exact inherited Character.get_CanCurrentlyDoDamage; scoped classes
     * inherit CanDoDamageDuringKO=false. No stock state enum. */
    return (c->state!=38&&hp>0)||c->isThrownByOpponent;
}
static bool native_sync_victim(const Character *c)
{ (void)c;return false; } /* exact inherited actual Character getter returns false */
static bool dispatch_ready(const MarvelStage01NativeBodyPlan *p,unsigned states)
{
    const MarvelStage01NativeBodySourceOps *s=p->source;
    if (!s->character_dispatch || !s->owns_original_dispatch ||
        !s->owns_original_dispatch(s->ctx,p->lease,s->character_dispatch,states) ||
        !s->init_visit ||
        !s->read_ctor_values || !s->actor_visit ||
        !s->unregister_original || !s->register_original || !s->unlink_all_original_messages ||
        !s->clear_original_creator || !s->read_local_datetime_ticks ||
        !s->has_active_collision_manager || !s->invalidate_original_game_object ||
        !s->invalidate_original_rigid_body || !s->cleanup_original_linked_children ||
        !s->reset_original_prediction || !s->read_original_authority || !s->read_original_editor ||
        !s->detect_original_cutscene_lock || !s->set_original_force_network_sync ||
        !s->read_actual_fixed_hero_ref || !s->read_actual_hero_character ||
        !s->read_actual_hero_palette || !s->read_actual_hero_limit || !s->read_original_player_id ||
        !s->set_original_just_swapped || (!p->common_ops&&!p->attach_common_runtime) || !marvel_stage01_first_live_dispatch_ready(p->first_live) ||
        !s->clear_original_player_references ||
        !s->owns_safe_uninit || !s->report_product_failure) return false;
    /* Exact source AddStates ordinals are retained. Class-specific source
     * state8/9 (and later combat) are gated at their actual reached FSM
     * visits; an unreachable later move is not permission to fabricate
     * an AddStates success, nor an initial room construction prerequisite. */
    return true;
}
static const MarvelCookedRoleField *read_common_field(const void *ctx,size_t i)
{
    const MarvelStage01BodyInput *d=ctx;return i<d->field_count?d->fields+i:NULL;
}
static bool bind_common_inner(MarvelStage01DetachedBody *b)
{
    const MarvelStage01BodyInput *d=b->plan->lease->input;
    MarvelStage01NativeAnimatedInput *a=&b->common_animated_input;
    *a=(MarvelStage01NativeAnimatedInput){.source_descriptor=d,
        .source_generation=d->source.content_owner,.source_lease=b->plan->lease->template_lease,
        .allocation_generation=b->allocation_generation,.prefix=d->prefix,.animator_key=d->animator_key,
        .anim_data=b->primary_view.native_anim,.enable_messages_on_start=d->animation_messages_on_start,
        .reenable_messages_on_play=b->source_reenable_animation_messages,.face_right_on_start=d->face_right_on_start};
    static const MarvelCookedGuid empty={0};
    if(memcmp(b->source_instance_guid.identity,empty.identity,16))a->prefix.id=b->source_instance_guid;
    a->prefix.name=(MarvelCookedBytes){(const uint8_t*)b->source_name,strlen(b->source_name)};
    bool rgba=false,orientation=false,zone=false;
    for(size_t i=0;i<d->field_count;++i) {
        const MarvelCookedRoleField *f=d->fields+i;
        if(f->depth||strcmp(f->owner,"AnimatedGameObject"))continue;
        if(!strcmp(f->name,"AnimationColor")) {
            if(rgba||f->kind!=MARVEL_ROLE_RGBA||f->width!=4)return false;
            memcpy(a->rgba,f->value.rgba,4);rgba=true;
        } else if(!strcmp(f->name,"AnimatorOrientation")) {
            if(orientation||f->kind!=MARVEL_ROLE_I32||f->width!=1)return false;
            a->orientation=f->value.intv[0];orientation=true;
        } else if(!strcmp(f->name,"AudibilityZone")) {
            if(zone||f->kind!=MARVEL_ROLE_I32||f->width!=4)return false;
            memcpy(a->audibility_zone,f->value.intv,sizeof a->audibility_zone);zone=true;
        }
    }
    if(!rgba||!orientation||!zone||d->equipment_key.size)return false; /* actual scoped both empty */
    if(b->owner->diagnostic_progress)b->owner->diagnostic_progress[0]=201;
    b->common_fields=(MarvelStage01CommonCharacterFields){d,read_common_field,d->field_count};
    b->common_input=(MarvelStage01NativeCommonActorInput){.animated=a,.fields=&b->common_fields,
        .effective_class=b->player.c.cls,.class_owner=b->plan->class_inputs->extras.original_class_owner,
        .source_has_indexed_shader=b->primary_view.native_anim->hdr->paletteRows>0};
    const MarvelStage01NativeCommonActorOps *common=b->plan->common_ops;
    if (b->plan->attach_common_runtime &&
        !b->plan->attach_common_runtime(b->plan->common_runtime_ctx,b,&common))return false;
    if(b->owner->diagnostic_progress)b->owner->diagnostic_progress[0]=202;
    if(!common||!marvel_stage01_common_actor_bind(&b->common,&b->player.c,&b->common_input,common))return false;
    if(b->owner->diagnostic_progress)b->owner->diagnostic_progress[0]=203;
    if(!marvel_stage01_common_actor_init(&b->common))return false;
    if(b->owner->diagnostic_progress)b->owner->diagnostic_progress[0]=204;
    return b->common.state_count==b->source_state_count;
}
static bool bind_common(MarvelStage01DetachedBody*b)
{
    if(!b||!b->common_init_batch||b->phase!=MARVEL_NATIVE_BODY_INITIALIZING)return false;
    if(b->owner->diagnostic_progress)b->owner->diagnostic_progress[0]=199;
    if(!marvel_stage01_native_body_resource_scope_live(b))return false;
    if(b->owner->diagnostic_progress)b->owner->diagnostic_progress[0]=200;
    return bind_common_inner(b)&&marvel_stage01_native_body_resource_scope_live(b);
}
static void body_diagnostic(MarvelStage01NativeBodyOwner*o,MarvelNativeBodyDiagnosticStage stage,uint64_t allocation)
{
    if(o&&o->diagnostic_progress){o->diagnostic_progress[0]=(uint32_t)stage;o->diagnostic_progress[1]=(uint32_t)allocation;}
}
bool marvel_stage01_native_materialize_detached_player(MarvelStage01NativeBodyOwner *owner,
    const MarvelStage01NativeBodyPlan *p,Player **out)
{
    MarvelStage01BodyNativeReadBatch init_batch={0};
    body_diagnostic(owner,MARVEL_HERO_DIAG_ENTER,0);
    if (!owner || !out || owner->failed || !owner->allocations || !owner->allocation_serial ||
        (!owner->next_allocation_serial&&*owner->allocation_serial==UINT64_MAX) || !source_lease(p))
        return false;
    body_diagnostic(owner,MARVEL_HERO_DIAG_LEASE_VALID,0);
    const MarvelStage01BodyInput *d=p->lease->input;
    const MarvelNativeHeroClassSpec*spec=marvel_native_hero_class_spec(d);
    if(!spec)return false;
    unsigned states=spec->state_count;
    if (!dispatch_ready(p,states)) return false;
    body_diagnostic(owner,MARVEL_HERO_DIAG_DISPATCH_VALID,0);
    CharClass cls;
    if (!marvel_stage01_native_charclass_from_live_source(p->lease,p->class_inputs,
        p->class_proof,&cls)) return false;
    body_diagnostic(owner,MARVEL_HERO_DIAG_CLASS_VALID,0);
    size_t slot=owner->capacity;
    for (size_t i=0;i<owner->capacity;++i) if (!owner->allocations[i]) { slot=i; break; }
    if (slot==owner->capacity) return false;
    uint64_t allocation=0;
    if(owner->next_allocation_serial){
        if(!owner->next_allocation_serial(owner->serial_ctx,&allocation)||!allocation)return false;
    }else allocation=++*owner->allocation_serial;
    MarvelStage01DetachedBody *b=sceneObjectsAlloc(1,sizeof *b);
    if (!b) return false;
    owner->allocations[slot]=b;
    b->owner=owner;b->plan=p;b->allocation_generation=allocation;
    body_diagnostic(owner,MARVEL_HERO_DIAG_ALLOCATED,b->allocation_generation);
    b->phase=MARVEL_NATIVE_BODY_ALLOCATED;b->source_class=spec;b->source_state_count=states;
    b->action_buffer_count=spec->action_buffers;
    b->has_overlay=true; /* actual inherited Character.get_HasOverlay returns true */
    b->source_animation_messages_enabled=true; /* Animator2d ctor */
    bool reenable_found=false;
    for (size_t i=0;i<d->field_count;++i) {
        const MarvelCookedRoleField *f=&d->fields[i];
        if (!strcmp(f->owner,"AnimatedGameObject") && !strcmp(f->name,"ReenableAnimationMessagesOnPlayAnimation")) {
            if (reenable_found || f->depth || f->kind!=MARVEL_ROLE_BOOL) goto failed;
            reenable_found=true;b->source_reenable_animation_messages=f->value.flag;
        }
    }
    if (!reenable_found) goto failed;
    b->has_shadow=d->has_shadow;b->has_web=d->has_web_rope;
    Player *player=&b->player; Character *c=&player->c;
    c->obj.vt=&body_vt;c->obj.kind=OBJ_PLAYER;c->obj.index=-1;
    player->cls=cls;c->cls=&player->cls;
    b->native_character_dispatch=*p->source->character_dispatch;
    b->native_character_dispatch.runState=native_run_state;
    b->native_character_dispatch.playAnimation=native_play_animation;
    b->native_character_dispatch.idleAnim=marvel_stage01_first_live_idle_anim;
    b->native_character_dispatch.isInStateKO=marvel_stage01_first_live_is_ko;
    b->native_character_dispatch.isInStateKnockdown=marvel_stage01_first_live_is_knockdown;
    b->native_character_dispatch.isInStateHurt=marvel_stage01_first_live_is_hurt;
    b->native_character_dispatch.processAttackResult=late_attack_result;
    b->native_character_dispatch.onAttackAnticEnd=late_antic;
    b->native_character_dispatch.onAttackRecoveryStart=late_recovery;
    b->native_character_dispatch.stopAttack=late_stop_attack;
    b->native_character_dispatch.hurt=late_hurt;
    b->native_character_dispatch.wallSplat=late_wall_splat;
    b->native_character_dispatch.canWallSplat=late_can_wall_splat;
    b->native_character_dispatch.canBeFrozen=native_can_freeze;
    b->native_character_dispatch.canCurrentlyDoDamage=native_can_damage;
    b->native_character_dispatch.isInSynchronizedAttackAsVictim=native_sync_victim;
    c->cvt=&b->native_character_dispatch;
    if(!marvel_stage01_body_native_batch_begin(&init_batch,p->assets,p->lease))goto failed;
    b->common_init_batch=&init_batch;
    if (!copy_key(b->source_name,sizeof b->source_name,d->prefix.name) ||
        !prepare_resources(b,&init_batch) || !init_visit(b,MARVEL_NATIVE_BODY_CTOR_TYPED))
        goto failed;
    body_diagnostic(owner,MARVEL_HERO_DIAG_RESOURCES_CTOR,b->allocation_generation);
    MarvelStage01NativeCtorValues v={0};
    if (!p->source->read_ctor_values(p->source->ctx,b,&v) || !v.source_constructor_owner ||
        !isfinite(v.scale) || !isfinite(v.physical_position.x) ||
        !isfinite(v.physical_position.y) || !isfinite(v.physical_position.z))
        goto failed;
    c->obj.name=b->source_name; c->obj.startActive=d->prefix.starts_active;
    c->obj.initialPos=(Vec3){d->prefix.x,d->prefix.y,d->prefix.z};
    c->obj.pos=v.physical_position; c->obj.active=v.active;
    c->scene=v.actual_initial_scene;c->box=cls.collisionBox;c->scale=v.scale;
    c->hp=v.hp;c->minHP=v.min_hp;c->maxHP=v.max_hp;c->visible=v.visible;
    c->canBeHurt=v.can_be_hurt;c->canDoDamage=v.can_do_damage;
    c->canBePushedBack=v.can_be_pushed;c->canPushbackBeMirrored=v.can_pushback_be_mirrored;
    c->displacementEnabled=v.displacement_enabled;c->bodyEnabled=v.body_enabled;
    c->collideWithBoundaryX=v.boundary_x;c->collideWithBoundaryY=v.boundary_y;
    c->collideWithCameraTop=v.camera_top;c->collideWithCameraBottom=v.camera_bottom;
    c->cameraMarginOverrideX=v.camera_margin_override_x;
    c->faceRightOnStart=d->face_right_on_start;
    b->source_base_keep=v.base_keep_from_pool_removal;
    c->obj.keepFromPoolRemoval=b->source_base_keep;
    c->obj.pooled=true; /* actual AddPoolInternal marks before Init */
    b->phase=MARVEL_NATIVE_BODY_CONSTRUCTED;
    body_diagnostic(owner,MARVEL_HERO_DIAG_CTOR_VALUES,b->allocation_generation);

    b->phase=MARVEL_NATIVE_BODY_INITIALIZING;
    /* Common Actor2d/AnimatedGameObject/Character.Init directly executes
     * actual inherited lifecycle on this same real native Player. */
    if (!init_visit(b,MARVEL_NATIVE_BODY_SUBCLASS_BEFORE_PLAYER_INIT)||!bind_common(b))goto failed;
    body_diagnostic(owner,MARVEL_HERO_DIAG_COMMON_INIT,b->allocation_generation);
    /* Actual Player.Init overrides authored Character.KnockdownThreshold
     * with GameSettings.QuickHitCountForPlayerKnockdown. Its action buffer
     * list is 8 (Nova) or 10 (WebUsingPlayer/Spider), not stock six. */
    player->cls.knockdownThreshold=p->class_inputs->globals->quick_hit_count;
    if (!marvel_stage01_native_body_clear_action_buffers(b)) goto failed;
    c->blinkWhenInvulnerable=true;
    animatorInit(&b->special_hud,b->special_hud_view.native_anim);
    animatorInit(&b->spawn_hud,b->spawn_hud_view.native_anim);
    animatorInit(&b->swap_out,b->swap_view.native_anim);
    animatorSetAnim(&b->swap_out,b->swap_out_clip);
    animatorInit(&b->swap_in,b->swap_view.native_anim);
    animatorSetAnim(&b->swap_in,b->swap_in_clip);
    body_diagnostic(owner,MARVEL_HERO_DIAG_PLAYER_ANIMATORS,b->allocation_generation);
    if (p->hero_initial) {
        const MarvelStage01HeroInitialPlan *h=p->hero_initial;
        b->hero_components=calloc(1,sizeof *b->hero_components);
        if(!b->hero_components||!marvel_stage01_hero_initial_components_init(b->hero_components,b,
            h->settings,h->grab_menu,h->grab_scene_ops,h->ops))goto failed;
    } else if (!init_visit(b,MARVEL_NATIVE_BODY_PLAYER_BEFORE_THROWN)) goto failed;
    body_diagnostic(owner,MARVEL_HERO_DIAG_PLAYER_COMPONENTS,b->allocation_generation);
    const AttackStats *thrown=NULL;
    if (!marvel_stage01_first_live_named_attack(b,BYTES("PlayerThrownOnOthers"),&thrown) ||
        !thrown || thrown!=b->throw_attack_view.native_object || thrown->cls!=ATTACK_CLASS_PLAYER) goto failed;
    c->thrownAttack=thrown;
    body_diagnostic(owner,MARVEL_HERO_DIAG_THROWN_ATTACK,b->allocation_generation);
    if (!init_visit(b,MARVEL_NATIVE_BODY_PLAYER_AFTER_THROWN) ||
        !init_visit(b,MARVEL_NATIVE_BODY_SUBCLASS_INIT))
        goto failed;
    /* Source WebUsingPlayer.Init owns its tip Init and actual later data
     * path setter after WebSwing and rope setup. Don't initialize it early
     * on a guessed animation. */
    if (d->has_web_rope && b->web_tip.set!=b->web_view.native_anim) goto failed;
    body_diagnostic(owner,MARVEL_HERO_DIAG_SUBCLASS_INIT,b->allocation_generation);
    if (!c->obj.initialized)goto failed;
    if(owner->diagnostic_progress)owner->diagnostic_progress[0]=400;
    if(!set_disposed(b,true))goto failed;
    if(owner->diagnostic_progress)owner->diagnostic_progress[0]=401;
    if(!set_active(b,false))goto failed;
    body_diagnostic(owner,MARVEL_HERO_DIAG_DISPOSE_INACTIVE,b->allocation_generation);
    b->source_saveable=false; /* actual original pool record Saveable=false */
    /* Full original resource/source lease requalified once at the
     * transaction end before native READY can be published. */
    b->common_init_batch=NULL;
    if(!marvel_stage01_body_native_batch_end(&init_batch))goto failed;
    b->phase=MARVEL_NATIVE_BODY_READY;
    body_diagnostic(owner,MARVEL_HERO_DIAG_READY,b->allocation_generation);
    *out=player;
    return true;
failed:
    b->common_init_batch=NULL;
    if(init_batch.open)(void)marvel_stage01_body_native_batch_end(&init_batch);
    char reason[96];
    unsigned stage=owner->diagnostic_progress?(unsigned)owner->diagnostic_progress[0]:0;
    snprintf(reason,sizeof reason,"detached typed native materializer at stage %u allocation %u",stage,(unsigned)b->allocation_generation);
    fail(b,reason);
    return false;
}

bool marvel_stage01_native_body_allocation_generation(void *ctx,const Player *p,uint64_t *out)
{
    MarvelStage01DetachedBody *b;
    if (!out || !marvel_stage01_native_materialized_body(ctx,p,&b) || !usable(b)) return false;
    *out=b->allocation_generation; return true;
}
bool marvel_stage01_native_body_recorded_disposed_time(void *ctx,const Player *p,int64_t *out)
{
    MarvelStage01DetachedBody *b;
    if (!out || !marvel_stage01_native_materialized_body(ctx,p,&b) || !usable(b) ||
        !p->c.obj.disposed || !b->disposed_time_observed) return false;
    *out=b->disposed_time; return true;
}
bool marvel_stage01_native_body_owns_materialization(void *ctx,const MarvelStage01PoolTemplateRow *r,
    const Player *p,uint64_t generation)
{
    MarvelStage01DetachedBody *b;
    return r && marvel_stage01_native_materialized_body(ctx,p,&b) && usable(b) &&
        b->phase==MARVEL_NATIVE_BODY_READY && b->allocation_generation==generation &&
        b->plan->lease->input==r->typed_input && b->plan->lease->template_lease==r->template_lease &&
        b->plan->lease->input->source.template_id==r->template_id && source_lease(b->plan) &&
        p->c.obj.vt==&body_vt && p->c.cvt==&b->native_character_dispatch &&
        p->c.cls==&p->cls && p->c.obj.pooled && p->c.obj.initialized &&
        b->source_class==marvel_native_hero_class_spec(b->plan->lease->input)&&
        marvel_native_hero_owns_states(b->source_class,p,b->source_states,MARVEL_NATIVE_HERO_MAX_STATES)&&dispatch_ready(b->plan,b->source_state_count);
}
bool marvel_stage01_native_body_pool_batch_begin(MarvelNativeBodyPoolReadBatch*q,
    const MarvelStage01NativeBodyPlan*p,const MarvelStage01PoolTemplateRow*r)
{
    if(!q||q->resources.open||q->plan||!p||!p->lease||!p->lease->input||!r||
       r->typed_input!=p->lease->input||r->template_id!=p->lease->input->source.template_id||
       r->template_lease!=p->lease->template_lease||!r->native_pool)return false;
    const MarvelNativeHeroClassSpec*spec=marvel_native_hero_class_spec(p->lease->input);
    const unsigned states=spec?spec->state_count:0;
    if(!states||!marvel_stage01_body_native_batch_begin(&q->resources,p->assets,p->lease))return false;
    if(!dispatch_ready(p,states)){(void)marvel_stage01_body_native_batch_end(&q->resources);return false;}
    q->plan=p;q->row=r;q->states=states;return true;
}
bool marvel_stage01_native_body_pool_batch_member(const MarvelNativeBodyPoolReadBatch*q,void*ctx,const Player*p,uint64_t generation)
{
    MarvelStage01DetachedBody*b;
    if(!q||!q->plan||!q->row||!q->states||q->resources.registry!=q->plan->assets||q->resources.lease!=q->plan->lease||
       !marvel_stage01_body_native_batch_live(&q->resources)||!marvel_stage01_native_materialized_body(ctx,p,&b)||
       !usable(b)||b->plan!=q->plan||b->phase!=MARVEL_NATIVE_BODY_READY||b->allocation_generation!=generation||
       b->source_state_count!=q->states||b->source_class!=marvel_native_hero_class_spec(b->plan->lease->input)||
       !marvel_native_hero_owns_states(b->source_class,p,b->source_states,MARVEL_NATIVE_HERO_MAX_STATES)||b->plan->lease->input!=q->row->typed_input||
       b->plan->lease->template_lease!=q->row->template_lease||b->plan->lease->input->source.template_id!=q->row->template_id||
       p->c.obj.vt!=&body_vt||p->c.cvt!=&b->native_character_dispatch||p->c.cls!=&p->cls||!p->c.obj.pooled||!p->c.obj.initialized)
        return false;
    return true; /* actual same original class plan, individual native member */
}
bool marvel_stage01_native_body_pool_batch_end(MarvelNativeBodyPoolReadBatch*q)
{
    if(!q||!q->resources.open)return false;
    bool ok=marvel_stage01_body_native_batch_end(&q->resources);
    q->plan=NULL;q->row=NULL;q->states=0;return ok;
}
bool marvel_stage01_native_body_retire(MarvelStage01NativeBodyOwner *owner,Player *p,uint64_t generation)
{
    MarvelStage01DetachedBody *b;
    if (!marvel_stage01_native_materialized_body(owner,p,&b) || b->allocation_generation!=generation ||
        !b->plan->source->owns_safe_uninit ||
        !b->plan->source->owns_safe_uninit(b->plan->source->ctx,b)) return false;
    /* Actual source full Uninit; owner first withdraws actual pool row,
     * identity/lease users and all native callback borrows. This API
     * does not infer quiescence from inactive. Source actor_visit owns
     * that exact prior proof and releases actual nested storage. */
    b->phase=MARVEL_NATIVE_BODY_RETIRING;
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    if (!s->actor_visit || !s->actor_visit(s->ctx,b,NULL,MARVEL_NATIVE_BODY_UNINIT,0,NULL,0,NULL)) {
        fail(b,"native typed Uninit");return false;
    }
    for (size_t i=0;i<owner->capacity;++i)
        if (owner->allocations[i]==b) {
            if(b->hero_components){marvel_stage01_hero_initial_components_release(b->hero_components);free(b->hero_components);}
            owner->allocations[i]=NULL;free(b);return true;
        }
    return false;
}

#define OWNER_BODY(fn,operation) bool fn(void *ctx,Player *p) { \
    MarvelStage01DetachedBody *b; return marvel_stage01_native_materialized_body(ctx,p,&b) && \
    usable(b) && (operation); }
bool marvel_stage01_native_body_attach_scene(void *ctx,Player *p,Scene *s)
{
    MarvelStage01DetachedBody *b;
    return marvel_stage01_native_materialized_body(ctx,p,&b) && usable(b) && attach_body(b,s);
}
bool marvel_stage01_native_body_base_scene(void *ctx,Player *p,bool v)
{
    MarvelStage01DetachedBody *b;
    if (!marvel_stage01_native_materialized_body(ctx,p,&b) || !usable(b)) return false;
    b->base_scene_object=v; return true;
}
bool marvel_stage01_native_body_set_disposed(void *ctx,Player *p,bool v)
{
    MarvelStage01DetachedBody *b;
    return marvel_stage01_native_materialized_body(ctx,p,&b) && usable(b) && set_disposed(b,v);
}
OWNER_BODY(marvel_stage01_native_body_clear_creator,b->plan->source->clear_original_creator(b->plan->source->ctx,b))
OWNER_BODY(marvel_stage01_native_body_reset,reset_body(b))
OWNER_BODY(marvel_stage01_native_body_post_reset,same_room_live(b,p->c.scene)&&marvel_stage01_common_actor_post_reset(&b->common))
OWNER_BODY(marvel_stage01_native_body_load,native_event(b,p->c.scene,MARVEL_NATIVE_BODY_LOAD,0,NULL,0,NULL))
bool marvel_stage01_native_body_just_spawned(void *ctx,Player *p)
{
    MarvelStage01DetachedBody *b;
    if (!marvel_stage01_native_materialized_body(ctx,p,&b) || !usable(b) ||
        !native_event(b,p->c.scene,MARVEL_NATIVE_BODY_JUSTSPAWN_BASE,0,NULL,0,NULL)) return false;
    p->hudSpawnIDShowTimer=0.f;return true;
}
bool marvel_stage01_native_body_active(void *ctx,Player *p,bool v)
{
    MarvelStage01DetachedBody *b;
    return marvel_stage01_native_materialized_body(ctx,p,&b) && usable(b) && set_active(b,v);
}
bool marvel_stage01_native_body_owns_ordinary_spawn(void *ctx,const Player *p,MarvelSceneIdentity id)
{
    MarvelStage01DetachedBody *b;
    return marvel_stage01_native_materialized_body(ctx,p,&b) && usable(b) &&
        b->phase==MARVEL_NATIVE_BODY_READY && b->plan->lease->input->source.template_id==id &&
        source_lease(b->plan); /* Nova and Spiderman inherit verified Player.SpawnIn */
}
#undef OWNER_BODY

static bool same_animation_tables(const AnimSet *a,const AnimSet *b)
{
    return a && b && a->hdr && b->hdr && a->hdr->animCount==b->hdr->animCount &&
        a->hdr->frameCount==b->hdr->frameCount && a->anims==b->anims && a->frames==b->frames;
}
bool marvel_stage01_native_body_set_player_info(MarvelStage01DetachedBody *b,MarvelSceneIdentity participant)
{
    if (!usable(b) || !participant || !same_room_live(b,b->player.c.scene)) return false;
    Player *p=&b->player; const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    if (!p->marvelPlacementIdentity || p->marvelPlayerIndex>=MARVEL_SCENE_HEROES_PER_SEAT)
        return false;
    b->player_info=participant;
    p->c.obj.keepFromPoolRemoval=true; // source virtual getter reads nonnull PlayerInfo
    MarvelStage01BodySelectedRequest own={0},alt={0};
    MarvelSceneIdentity fixed=0,alternate=0;
    unsigned limit;
    if (!s->read_actual_fixed_hero_ref(s->ctx,participant,p->marvelPlayerIndex,&fixed) ||
        !fixed) return false;
    b->fixed_hero=fixed;
    if (!s->read_actual_hero_limit(s->ctx,participant,&limit) || !limit ||
        !s->read_actual_fixed_hero_ref(s->ctx,participant,(p->marvelPlayerIndex+1)%limit,&alternate) ||
        !alternate) return false;
    b->alternate_hero=alternate;
    if (!s->read_actual_hero_character(s->ctx,participant,fixed,&own) ||
        own.participant!=participant || own.hero_info!=fixed) return false;
    b->character_info=own.character_info;
    if (!s->read_actual_hero_character(s->ctx,participant,alternate,&alt) ||
        alt.participant!=participant || alt.hero_info!=alternate) return false;
    b->alternate_character_info=alt.character_info;
    if (!own.character_info || own.template_id!=b->plan->lease->input->source.template_id ||
        own.character_info!=b->plan->lease->input->source.character_info ||
        !s->read_actual_hero_palette(s->ctx,fixed,&own.original_palette_index) ||
        !marvel_stage01_body_native_selected_view(b->plan->assets,b->plan->lease,&own,&b->selected_draw) ||
        !same_animation_tables(p->c.anim.set,b->selected_draw.native_view))
        return false;
    /* Palette setter changes the data view, NOT live animation/frame/
     * timer or sound/event state. Actual mapped physical row from Asset
     * proof, not requested HeroInfo index or silhouette label. */
    p->c.anim.set=b->selected_draw.native_view;
    if (b->has_overlay) {
        MarvelStage01BodySelectedView overlay_view;
        /* The original reads PaletteIndex again for the overlay setter. */
        if (!s->read_actual_hero_palette(s->ctx,fixed,&own.original_palette_index) ||
            !marvel_stage01_body_native_selected_view(b->plan->assets,b->plan->lease,&own,&overlay_view) ||
            !same_animation_tables(p->c.overlay.set,overlay_view.native_view)) return false;
        p->c.overlay.set=overlay_view.native_view;
    }
    int32_t player_id;
    if (!s->set_original_just_swapped(s->ctx,participant,false) ||
        !s->read_original_player_id(s->ctx,participant,&player_id) ||
        player_id<0 || player_id>=MARVEL_SCENE_SEATS) return false;
    char clip[24];
    int n=snprintf(clip,sizeof clip,"P%dIndicator",player_id+1);
    if (n<=0 || (size_t)n>=sizeof clip) return false;
    int ordinal=animFind(b->spawn_hud.set,clip);
    if (ordinal<0) return false;
    animatorSetAnim(&b->spawn_hud,ordinal);
    b->old_energy=b->old_ammo=-1;
    return usable(b) && marvel_stage01_first_live_install_health(b,participant,p->marvelPlayerIndex) &&
        usable(b) && marvel_stage01_first_live_setup_attacks(b) && usable(b) &&
        marvel_stage01_first_live_activate(b) && usable(b);
}

bool marvel_stage01_native_body_common_external_health(void *ctx,const MarvelStage01NativeCommonActor *a,bool *v)
{
    (void)ctx;
    if(!a||!a->character||!v)return false;
    MarvelStage01DetachedBody *b=from_native(&a->character->obj);
    if(!b||&b->common!=a||!usable(b))return false;
    *v=b->fixed_health.installed;return true;
}
bool marvel_stage01_native_body_common_run_state(void *ctx,MarvelStage01NativeCommonActor *a,uint8_t state,int step,float dt)
{
    (void)ctx;
    if(!a||!a->character)return false;
    MarvelStage01DetachedBody *b=from_native(&a->character->obj);
    return b&&&b->common==a&&source_run_state(b,b->player.c.scene,state,step,dt);
}
bool marvel_stage01_native_body_common_reset_health(MarvelStage01NativeCommonActor *a,bool reset)
{
    if(!a||!a->character)return false;
    MarvelStage01DetachedBody *b=from_native(&a->character->obj);
    return b&&&b->common==a&&marvel_stage01_first_live_health_reset_stat(b,reset);
}
bool marvel_stage01_native_body_common_add_states(void *ctx,MarvelStage01NativeCommonActor *a,unsigned *count)
{
    (void)ctx;
    if(!a||!a->character||!count)return false;
    MarvelStage01DetachedBody *b=from_native(&a->character->obj);
    if(!b||&b->common!=a||!usable(b)||b->player.c.state!=STATE_NONE)return false;
    const MarvelNativeHeroClassSpec*spec=marvel_native_hero_class_spec(b->plan->lease->input);
    if(!spec||spec!=b->source_class||spec->state_count!=b->source_state_count||b->player.c.cvt!=&b->native_character_dispatch||
       !marvel_native_hero_bind_states(spec,&b->player,b->source_states,MARVEL_NATIVE_HERO_MAX_STATES))return false;
    *count=spec->state_count;return true;
}

static MarvelStage01DetachedBody *common_body(const MarvelStage01NativeCommonActor *a)
{
    if(!a||!a->character)return NULL;
    MarvelStage01DetachedBody *b=from_native(&a->character->obj);
    return b&&&b->common==a&&usable(b)?b:NULL;
}
bool marvel_stage01_native_body_common_known_bool(const MarvelStage01NativeCommonActor *a,
    MarvelStage01CommonBool which,bool *handled,bool *v)
{
    MarvelStage01DetachedBody *b=common_body(a);
    if(!b||!handled||!v)return false;
    *handled=true;
    switch(which) {
    case MARVEL_COMMON_HAS_OVERLAY:*v=true;break; /* exact inherited getter */
    case MARVEL_COMMON_HAS_SHADOW:*v=b->plan->lease->input->has_shadow;break;
    case MARVEL_COMMON_HAS_TRAIL:*v=false;break; /* common Character trail absent; Player own heroSwapTrail separate */
    case MARVEL_COMMON_HAS_EQUIPMENT_SHADOW:*v=false;break; /* both exact source EquipmentAnimationSet empty */
    case MARVEL_COMMON_RESET_HP:*v=false;break; /* Player override */
    case MARVEL_COMMON_CAN_TOGGLE_SHADOW:*v=true;break;
    case MARVEL_COMMON_IS_PLAYER:*v=true;break;
    case MARVEL_COMMON_CAN_STEP_HOP:*v=true;break; /* Player getter */
    case MARVEL_COMMON_IS_IN_STATE_THROWN:*v=b->player.c.state==32;break;
    default:*handled=false;break; /* actual current Scene/network owner required */
    }
    return true;
}
bool marvel_stage01_native_body_common_read_gravity(void *ctx,const MarvelStage01NativeCommonActor *a,float *accel,float *max)
{
    (void)ctx;MarvelStage01DetachedBody *b=common_body(a);
    if(!b||!accel||!max)return false;
    const Character *c=&b->player.c;
    *accel=c->cls->gravityAcceleration;*max=c->cls->gravityMaxSpeed;
    if(c->state==24||c->state==25||c->state==26) {
        const MarvelCookedRoleField *f=marvel_stage01_character_info_field(b->source_character_info,"AirGrabGravityFactor");
        if(!f||f->kind!=MARVEL_ROLE_F32||f->width!=1)return false;
        if(b->source_character_info)*accel=c->cls->jumpGravityAcceleration*f->value.floatv[0];
        *max*=f->value.floatv[0];
    }
    return isfinite(*accel)&&isfinite(*max);
}
static MarvelStage01DetachedBody *animated_body(MarvelStage01NativeAnimatedBase *a)
{
    if(!a||!a->object)return NULL;
    MarvelStage01DetachedBody *b=from_native(a->object);
    return b&&&b->common.animated==a&&usable(b)?b:NULL;
}
bool marvel_stage01_native_body_animated_set_active(void *ctx,MarvelStage01NativeAnimatedBase *a,bool v)
{
    (void)ctx;MarvelStage01DetachedBody *b=animated_body(a);
    return b&&marvel_stage01_common_actor_set_active(&b->common,v);
}
bool marvel_stage01_native_body_animated_set_position(void *ctx,MarvelStage01NativeAnimatedBase *a,Vec3 p)
{
    (void)ctx;MarvelStage01DetachedBody *b=animated_body(a);
    return b&&marvel_stage01_common_actor_set_position(&b->common,p);
}
bool marvel_stage01_native_body_animated_set_flipped(void *ctx,MarvelStage01NativeAnimatedBase *a,bool v)
{
    (void)ctx;MarvelStage01DetachedBody *b=animated_body(a);
    return b&&marvel_stage01_common_actor_set_flipped(&b->common,v);
}
bool marvel_stage01_native_body_animated_set_force_sync(void *ctx,MarvelStage01NativeAnimatedBase *a,bool v)
{
    (void)ctx;MarvelStage01DetachedBody *b=animated_body(a);
    if(!b||!b->plan->source->set_original_force_network_sync(b->plan->source->ctx,b,v))return false;
    b->source_force_network_sync=v;a->force_sync=v;return true;
}
