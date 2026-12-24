#include "marvel_stage01_class_cinematic_runtime.h"
#include "marvel_level01_basic_live_actions.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01ClassCinematicRunState*s){if(s){s->failed=true;s->runtime->failed=true;}return false;}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static MarvelCookedBytes text(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,s?strlen(s):0};}
static bool context(MarvelStage01ClassCinematicRuntime*r,MarvelCommonContext*out)
{
    return r&&r->prepared&&!r->failed&&r->scope&&r->scope->prepared&&!r->scope->failed&&r->scope->proof&&
       r->scope->proof->prepared&&!r->scope->proof->failed&&r->scope->proof->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
       r->scope->common&&marvel_stage01_product_common_class_scene_live(r->scope->common)&&
       marvel_stage01_product_common_read_context(r->scope->common,out)&&
       !out->editor&&!out->network_connected&&out->active_scene==r->scope->proof->room.scene&&
       out->room_generation==r->scope->proof->room.room_generation&&
       r->scope->common->class_loading&&gContextLoading&&
       marvel_stage01_source_registry_class_ready(&r->scope->registry);
}
static bool selected_program(void*ctx,const MarvelStage01ClassCinematicBatch*b,const MarvelStage01ClassCinematicEntry*e)
{
    MarvelStage01ClassCinematicRuntime*r=ctx;
    return r&&r->prepared&&!r->failed&&r->scope==b->scope&&marvel_stage01_class_cinematic_assets_owns(r->assets,b,e);
}
static bool live(MarvelStage01ClassCinematicRunState*s)
{
    MarvelCommonContext c;MarvelStage01ClassCinematicEntry*e=s?s->entry:NULL;SceneObject*actual=NULL;
    return s&&s->bound&&!s->retired&&!s->failed&&e&&e->owner&&e->member&&
       context(s->runtime,&c)&&selected_program(s->runtime,e->owner,e)&&
       marvel_scene_identity_resolve(&s->runtime->scope->proof->room.identities,e->member,&actual)&&
       actual==&e->controller.proxy.obj&&marvel_stage01_class_local_scope_verify_actor_join(s->runtime->scope,c.active_scene,e->emitted,e->native_row,actual);
}
static bool current(MarvelStage01ClassCinematicRunState*s,MarvelStage01Id id)
{return live(s)&&s->entry->member==id;}
static bool subject(MarvelStage01ClassCinematicRunState*s,SceneObject*m,const MarvelStage01SourceRegistryRow**out)
{
    return live(s)&&m&&out&&marvel_stage01_source_registry_find_body(&s->runtime->scope->registry,m,out)&&
       *out&&(*out)->source&&(*out)->native_row&&(*out)->member_id&&!(*out)->pending&&!(*out)->pooled&&!(*out)->external;
}
static MarvelLevel01ClassBasicEntry*basic(MarvelStage01ClassCinematicRunState*s,SceneObject*m,
    const MarvelStage01SourceRegistryRow*v)
{
    MarvelLevel01ClassBasicOwner*o=s->runtime->basics;
    if(!o||!o->prepared||o->failed||o->proof!=s->runtime->scope->proof||m->kind!=OBJ_BASICANIM||
       !v||!v->native_row||v->native_row->data<0||v->native_row->data>=60)return NULL;
    MarvelLevel01ClassBasicEntry*e=o->entries+v->native_row->data;
    if(!e->constructed||e->owner!=o||m!=&e->body.obj||e->row!=v->native_row||!e->receipt||
       e->receipt->source_ordinal!=(size_t)(v->source-o->package->catalog->objects)||
       e->body.scene!=s->entry->controller.scene||e->body.anim.set!=e->native_set||
       !o->ops->owns_actual_views(o->ops->ctx,o->package,e->receipt,e->native_set,e->body_view,e->blob_view))return NULL;
    if(m->initialized){
        if(!marvel_level01_class_basic_verify_init(o,o->proof,m))return NULL;
    }else{
        const MarvelStage01ActorJoin*j=o->proof->joins+e->receipt->emitted_index;
        if(!marvel_level01_class_basic_owns_shell(o,o->proof,j,v->source,e->row,m))return NULL;
    }
    return e;
}
static MarvelStage01LiveCharacter*beetle(MarvelStage01ClassCinematicRunState*s,SceneObject*m,const MarvelStage01SourceRegistryRow*v)
{
    MarvelStage01LiveCharacter*c=NULL;const MarvelStage01ClassCinematicRuntimeHooks*h=s->runtime->hooks;
    if(!h||!h->read_actual_beetle||v->source->type!=MARVEL_COOKED_STAGE_BEETLE||
       !h->read_actual_beetle(h->ctx,m,&c)||!c||c->source!=v->source||c->native_row!=v->native_row||
       &c->native.common.obj!=m||c->scene!=s->entry->controller.scene||!c->initialized||
       !marvel_stage01_live_character_matches(c,m)||!marvel_stage01_common_actor_is_live(&c->base)||
       c->base.animated.animator!=&c->native.common.anim)return NULL;
    return c;
}
static bool bind_actor(MarvelStage01ClassCinematicRunState*s,MarvelStage01IntroNativeCastRecord*c,SceneObject*m)
{
    c->native->obj=m;c->actor=0;c->animator=NULL;c->has_body=false;c->animated_gameobject=false;
    if(!m)return true;
    const MarvelStage01SourceRegistryRow*v=NULL;if(!subject(s,m,&v))return false;
    c->actor=v->member_id;Vec3 pos=m->pos;bool flipped=m->flipped;
    /* Source SetGameObject #19655 actual nonnull object: TexturePath only
     * from TextureGameObject (none of these concrete casts), Animator
     * AnimationSetPath/CurrentAnimationName or empty. AnimationTexture
     * is not the Cast.TexturePath operand. Null object retains prior. */
    c->animation_set=(MarvelCookedBytes){0};c->texture_path=(MarvelCookedBytes){0};c->start_animation=(MarvelCookedBytes){0};
    MarvelLevel01ClassBasicEntry*b=NULL;MarvelStage01LiveCharacter*ch=NULL;
    switch(v->source->type){
    case MARVEL_COOKED_STAGE_BASIC_ANIMATED:case MARVEL_COOKED_STAGE_BASIC_SHADOW:{
        b=basic(s,m,v);if(!b)return false;
        const MarvelCookedRoleField*a=marvel_stage01_typed_scalar(s->runtime->assets->catalog,v->source,"BasicAnimatedGameObject","AnimationSet"),
            *t=marvel_stage01_typed_scalar(s->runtime->assets->catalog,v->source,"BasicAnimatedGameObject","AnimationTexture");
        if(!a||a->kind!=MARVEL_ROLE_STRING||!t||t->kind!=MARVEL_ROLE_STRING)return false;
        c->animator=&b->body.anim;c->animated_gameobject=true;c->animation_set=a->value.text[0];
        c->start_animation=text(animatorName(c->animator));break;
    }
    case MARVEL_COOKED_STAGE_BEETLE:
        ch=beetle(s,m,v);if(!ch)return false;
        c->animator=ch->base.animated.animator;c->animated_gameobject=true;c->has_body=ch->base.body_present;
        c->animation_set=ch->base.animated.input->animator_key;c->texture_path=(MarvelCookedBytes){0};
        c->start_animation=text(animatorName(c->animator));break;
    case MARVEL_COOKED_STAGE_BEATEMUP_CAMERA:{
        const Scene*scene=s->entry->controller.scene;
        if(m->kind!=OBJ_CAMERA||!m->initialized||v->source!=s->runtime->scope->camera_source||
           !scene->camera||scene->camera!=s->runtime->scope->camera)return false;
        /* Original GameCamera2d virtual Position is actual stage camera position. */
        pos=(Vec3){scene->camera->x,scene->camera->y,0};break;
    }
    case MARVEL_COOKED_STAGE_CUTSCENE_NODE:if(m->kind!=OBJ_MARVEL_CUTSCENE_NODE)return false;break;
    case MARVEL_COOKED_STAGE_CURVE:if(m->kind!=OBJ_MARVEL_CURVE_OBJECT)return false;break;
    case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:if(m->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT)return false;break;
    case MARVEL_COOKED_STAGE_PARTICLE_FX: /* source #15966/#15968 getters invoke base raw Position/flip */
        if(m->kind!=OBJ_PARTICLEFX)return false;break;
    default:return false;
    }
    if(!isfinite(pos.x)||!isfinite(pos.y)||!isfinite(pos.z))return false;
    c->native->pos=c->start_position=pos;c->native->flipped=c->start_flipped=flipped;
    return true;
}
static bool native_binding(MarvelStage01ClassCinematicRunState*s,MarvelStage01IntroNativeCastRecord*c)
{
    if(!c->actor)return !c->native->obj&&!c->animator;
    SceneObject*m=NULL;const MarvelStage01SourceRegistryRow*v=NULL;
    return marvel_scene_identity_resolve(&s->runtime->scope->proof->room.identities,c->actor,&m)&&
       m==c->native->obj&&subject(s,m,&v)&&v->member_id==c->actor;
}
static bool actual_basic(void*ctx,const Scene*scene,const BasicAnim*body)
{
    MarvelStage01ClassCinematicRunState*s=ctx;const MarvelStage01SourceRegistryRow*v=NULL;
    return body&&scene==s->entry->controller.scene&&subject(s,(SceneObject*)&body->obj,&v)&&
       basic(s,(SceneObject*)&body->obj,v)!=NULL&&body->obj.initialized;
}
static bool write_visible(MarvelStage01ClassCinematicRunState*s,MarvelStage01IntroNativeCastRecord*c,bool visible)
{
    c->native->visible=visible;
    if(!c->animated_gameobject)return true;
    SceneObject*m=c->native->obj;const MarvelStage01SourceRegistryRow*v=NULL;
    if(!subject(s,m,&v))return false;
    if(m->kind==OBJ_BASICANIM){
        MarvelLevel01ClassBasicEntry*b=basic(s,m,v);if(!b||!m->initialized)return false;
        MarvelLevel01BasicLiveActionOwner o={.ctx=s,.room=s->entry->controller.scene,.body=&b->body,
           .canonical_original_set=b->body.data->animSet,.current_original_actor=actual_basic};
        return marvel_basic_live_set_visible(&o,visible);
    }
    MarvelStage01LiveCharacter*ch=beetle(s,m,v);
    return ch&&marvel_stage01_common_actor_set_visible(&ch->base,visible);
}
static bool write_alpha_one(MarvelStage01ClassCinematicRunState*s,MarvelStage01IntroNativeCastRecord*c)
{
    c->native->alpha=1.f;
    if(!c->animated_gameobject)return true;
    SceneObject*m=c->native->obj;const MarvelStage01SourceRegistryRow*v=NULL;
    if(!subject(s,m,&v))return false;
    if(m->kind==OBJ_BASICANIM){
        MarvelLevel01ClassBasicEntry*b=basic(s,m,v);if(!b||!m->initialized)return false;
        MarvelLevel01BasicLiveActionOwner o={.ctx=s,.room=s->entry->controller.scene,.body=&b->body,
           .canonical_original_set=b->body.data->animSet,.current_original_actor=actual_basic};
        uint8_t rgba[4];if(!marvel_basic_live_get_rgba(&o,rgba))return false;
        rgba[3]=255;return marvel_basic_live_set_rgba(&o,rgba); /* actual reset alpha=1 */
    }
    MarvelStage01LiveCharacter*ch=beetle(s,m,v);const MarvelStage01ClassCinematicRuntimeHooks*h=s->runtime->hooks;
    if(!ch||!h||!h->publish_actual_character_rgba)return false;
    uint8_t rgba[4];memcpy(rgba,ch->base.animated.current_rgba,4);rgba[3]=255;
    memcpy(ch->base.animated.current_rgba,rgba,4);
    return h->publish_actual_character_rgba(h->ctx,&ch->base,rgba);
}
static bool init_cast(void*ctx,MarvelStage01Id owner,const MarvelCookedCutsceneCast*a,MarvelStage01Id*out)
{
    MarvelStage01ClassCinematicRunState*s=ctx;
    if(!current(s,owner)||!a||!out||s->cast_count>=s->cast_capacity||*s->runtime->serial==UINT64_MAX)return fail(s);
    size_t i=s->cast_count;MarvelNYCutProgram*p=s->entry->program;CutscenePlayer*cp=&s->entry->controller;
    if(i>=p->cast_count||a!=&p->casts[i].authored||cp->casts[i].data!=cp->castData+i||cp->casts[i].obj||p->owner!=owner)return fail(s);
    CutsceneCast*n=cp->casts+i;
    n->visible=a->visible;n->alpha=a->alpha;n->flipped=a->horizontal_flipped;n->pos=(Vec3){a->position[0],a->position[1],a->position[2]};
    MarvelStage01IntroNativeCastRecord*c=s->casts+i;
    *c=(MarvelStage01IntroNativeCastRecord){.id=++*s->runtime->serial,.ordinal=i,.native=n,.authored=a,
       .start_position={a->start_position[0],a->start_position[1],a->start_position[2]},.start_flipped=a->start_horizontal_flipped,
       .animation_set=a->animation_set,.texture_path=a->texture_path,.start_animation=a->start_animation};
    ++s->cast_count;*out=c->id;return true;
}
static bool reset_cast(void*ctx,MarvelStage01Id id,const MarvelCookedCutsceneCast*a)
{
    MarvelStage01ClassCinematicRunState*s=ctx;if(!live(s)||!id||!a)return fail(s);
    MarvelStage01IntroNativeCastRecord*c=NULL;
    for(size_t i=0;i<s->cast_count;++i)if(s->casts[i].id==id)c=s->casts+i;
    if(!c||c->authored!=a||!native_binding(s,c))return fail(s);
    /* Source Cast.Reset then BasicGameObjectCast.Reset previous receiver
     * visibility/alpha, offset zero, restore cached StartPosition/flip,
     * clear SetGameObject then genuine original FindGameObject. */
    if(!write_visible(s,c,a->start_visible))return fail(s);
    c->native->offset=(Vec3){0,0,0};
    if(!write_alpha_one(s,c))return fail(s);
    c->native->pos=c->start_position;c->native->flipped=c->start_flipped;
    if(!bind_actor(s,c,NULL))return fail(s);
    if(a->kind==MARVEL_COOKED_CAST_PLAYER){
        const MarvelStage01ClassCinematicRuntimeHooks*h=s->runtime->hooks;
        MarvelSourcePlayerManager*p=s->runtime->players;
        if(!p||p->failed||p->count||!h||!h->owns_actual_empty_players||!h->owns_actual_empty_players(h->ctx,p)||
           c->animation_set.size||c->texture_path.size)return fail(s);
        c->participant=0;c->native->visible=a->start_visible;return true;
    }
    if(a->kind!=MARVEL_COOKED_CAST_GAME_OBJECT)return fail(s);
    SceneObject*m=sceneFindByName(s->entry->controller.scene,c->native->data->objectName);
    if(!m){
        /* Only genuinely source-absent named row qualifies. Never replace
         * an omitted scoped source actor with a placeholder or null. */
        const MarvelStage01CinematicCastReceipt*r=s->entry->source->cast_receipts+c->ordinal;
        return (r->source==a&&!r->named_room_members&&!c->animation_set.size&&!c->texture_path.size&&
           !marvel_cooked_string_equals(a->game_object_name,"Player0Spawn"))||fail(s);
    }
    const MarvelStage01SourceRegistryRow*v=NULL;
    if(!subject(s,m,&v)||!same(v->source->common.name,a->game_object_name)||!bind_actor(s,c,m))return fail(s);
    return native_binding(s,c)||fail(s);
}
static bool prefix(void*ctx,MarvelStage01Id owner)
{
    MarvelStage01ClassCinematicRunState*s=ctx;if(!current(s,owner))return fail(s);
    /* Source Cutscene ctor preview environment CLR false, not serialized;
     * explicit class reset scope does not enter editor or preview. */
    s->render_offset[0]=s->render_offset[1]=0;return true;
}
static bool stop(void*ctx,MarvelStage01Id owner,bool unlock)
{
    MarvelStage01ClassCinematicRunState*s=ctx;
    if(!current(s,owner)||unlock||!s->entry->program->exhausted)return fail(s);
    s->step_playing=false;return true; /* source Stop(false), loop list already cleared, no unlock */
}
static bool clear_lock(void*ctx,MarvelStage01Id owner)
{MarvelStage01ClassCinematicRunState*s=ctx;if(!current(s,owner))return fail(s);s->entry->controller.lockOwner=false;return true;}
static bool view(void*ctx,MarvelStage01Id owner,MarvelNYCutPlayerView*out)
{
    MarvelStage01ClassCinematicRunState*s=ctx;if(!out||!current(s,owner))return fail(s);
    CutscenePlayer*cp=&s->entry->controller;const MarvelStage01CinematicControllerSource*f=&s->entry->source->flags;
    if(f->start_on_reset||s->runtime->forced_spawn_position.x||s->runtime->forced_spawn_position.y||s->runtime->forced_spawn_position.z||
       (cp->state!=255&&cp->state!=MARVEL_NY_CUT_PLAYER_IDLE))return fail(s);
    /* Exact original offline PacketManager.get_IsHost #11321 true,
     * CutscenePlayer.Role #19749 host1, HasAuthority #9373 true.
     * GameInfoBase.IsLevelStartCutsceneDisabled #18639 false, no Game.exe override.
     * Scene2d ForcedSpawnPos .cctor #13252 Zero, source scope not editor.
     * AudioInitialized is not read by Reset; no audio-manager proof here. */
    *out=(MarvelNYCutPlayerView){.phase=(MarvelNYCutPlayerPhase)cp->state,.authority=true,
       .can_start_without_authority=cp->sourceCanStartWithoutAuthority,.network_host_synched=f->network_host_synched,
       .host_send_end=f->host_send_end,.can_send_lock=f->can_send_lock,.start_active=cp->proxy.obj.startActive,
       .step_playing=s->step_playing,.active_scene=s->runtime->scope->token,.time=cp->time,.client_failsafe=s->client_failsafe};
    return true;
}
static bool spawner(void*ctx,MarvelStage01Id owner)
{
    MarvelStage01ClassCinematicRunState*s=ctx;MarvelNYCutPlayerView v;
    if(!view(s,owner,&v))return false;
    if(!v.start_active||!v.can_send_lock)return true; /* exact source #19776 guards */
    Scene*scene=s->entry->controller.scene;SceneObject*m=&s->entry->controller.proxy.obj;
    if(scene->spawnDisablerCount<0||scene->spawnDisablerCount>SCENE_MAX_SPAWN_DISABLERS)return fail(s);
    sceneRequestSpawnerDisabled(scene,m);
    for(int i=0;i<scene->spawnDisablerCount;++i)if(scene->spawnDisablers[i]==m)return true;
    return fail(s);
}
static bool failsafe(void*ctx,MarvelStage01Id owner,float v)
{MarvelStage01ClassCinematicRunState*s=ctx;if(!current(s,owner)||!isfinite(v))return fail(s);s->client_failsafe=v;return true;}
static bool base_reset(void*ctx,MarvelStage01Id owner)
{
    MarvelStage01ClassCinematicRunState*s=ctx;
    if(!current(s,owner)||!s->runtime->scope->reset_active||!s->entry->has_focus)return fail(s);
    const MarvelStage01TypedCatalog*c=s->runtime->assets->catalog;const MarvelCookedGuid id=s->entry->source->source.actor_guid;
    for(size_t i=0;i<c->group_count;++i)if(c->groups[i].type==3)
       for(size_t j=0;j<c->groups[i].member_count;++j)
          if(!memcmp(c->members[c->groups[i].first_member+j].identity,id.identity,16))return fail(s);
    CutscenePlayer*cp=&s->entry->controller;SceneObject*m=&cp->proxy.obj;
    s->base.has_focus=true;s->base.activate_by_visibility=false;s->base.force_network_sync=false;
    s->base.link_type=0;s->base.hits_processed_count=0;s->base.render_override_count=0;s->base.hand_off_timer=0;s->base.hand_off_reason=0;
    if(!marvel_stage01_class_cinematic_set_active(s->entry->owner,m,m->startActive))return fail(s);
    m->flipped=false;m->link=NULL;m->pos=m->initialPos;sceneInvalidate(cp->scene,m);
    return true;
}
static bool fade(void*ctx,MarvelStage01Id owner)
{MarvelStage01ClassCinematicRunState*s=ctx;if(!current(s,owner))return fail(s);marvel_ny_cut_fade_reset(&s->fade);return true;}
static bool flag(void*ctx,MarvelStage01Id owner,bool value)
{MarvelStage01ClassCinematicRunState*s=ctx;if(!current(s,owner))return fail(s);s->entry->controller.canSendCutsceneLock=value;return true;}
static bool time_value(void*ctx,MarvelStage01Id owner,float value)
{MarvelStage01ClassCinematicRunState*s=ctx;if(!current(s,owner)||!isfinite(value))return fail(s);s->entry->controller.time=value;return true;}
static bool disable(void*ctx,MarvelStage01Id owner)
{
    MarvelStage01ClassCinematicRunState*s=ctx;if(!current(s,owner))return fail(s);
    s->entry->controller.proxy.obj.startActive=false;
    return marvel_stage01_class_cinematic_set_active(s->entry->owner,&s->entry->controller.proxy.obj,false)||fail(s);
}
static bool state(void*ctx,MarvelStage01Id owner,MarvelNYCutPlayerPhase phase,bool reset)
{
    MarvelStage01ClassCinematicRunState*s=ctx;if(!current(s,owner)||phase!=MARVEL_NY_CUT_PLAYER_IDLE||!reset)return fail(s);
    s->previous=MARVEL_NY_CUT_PLAYER_UNINITIALIZED;s->entry->controller.state=phase;
    s->entry->controller.proxy.blocking=s->entry->source->flags.block_wave_completion;return true;
}
static bool bind_ops(void*ctx,MarvelStage01ClassCinematicEntry*e,MarvelNYCutOps*inner,MarvelNYCutPlayerOps*outer)
{
    MarvelStage01ClassCinematicRuntime*r=ctx;MarvelCommonContext c;
    if(!r||!e||!inner||!outer||!context(r,&c)||!selected_program(r,e->owner,e)||e->native_row->data<0||e->native_row->data>=30)return false;
    size_t n=e->native_row->data;MarvelStage01ClassCinematicRunState*s=r->states+n;
    if(s->bound||s->entry||e->source->cutscene.firstCast<0||(size_t)e->source->cutscene.firstCast>140||
       e->program->cast_count>140-(size_t)e->source->cutscene.firstCast)return false;
    *s=(MarvelStage01ClassCinematicRunState){.runtime=r,.entry=e,.casts=r->casts+e->source->cutscene.firstCast,
       .cast_capacity=e->program->cast_count,.previous=MARVEL_NY_CUT_PLAYER_UNINITIALIZED,.bound=true};
    *inner=(MarvelNYCutOps){.ctx=s,.init_cast=init_cast,.reset_prefix=prefix,.reset_cast=reset_cast,
       .stop=stop,.clear_reset_lock_owner=clear_lock};
    *outer=(MarvelNYCutPlayerOps){.ctx=s,.view=view,.apply_level_start_spawner_lock=spawner,.set_failsafe=failsafe,
       .base_reset=base_reset,.fade_reset=fade,.publish_cut_lock_flag=flag,.set_time=time_value,
       .disable_active_and_start_active=disable,.publish_state=state};
    return true; /* no action/tick/sound/start stubs */
}
static bool owns_ops(void*ctx,const MarvelStage01ClassCinematicEntry*e)
{
    MarvelStage01ClassCinematicRuntime*r=ctx;
    if(!r||!e||!e->native_row||e->native_row->data<0||e->native_row->data>=30)return false;
    MarvelStage01ClassCinematicRunState*s=r->states+e->native_row->data;
    return s->entry==e&&e->inner.ctx==s&&e->outer.ctx==s&&live(s);
}
static void retire_ops(void*ctx,MarvelStage01ClassCinematicEntry*e)
{
    MarvelStage01ClassCinematicRuntime*r=ctx;
    if(!r||!e||!e->native_row||e->native_row->data<0||e->native_row->data>=30)return;
    MarvelStage01ClassCinematicRunState*s=r->states+e->native_row->data;
    if(s->entry==e)s->retired=true;
}
bool marvel_stage01_class_cinematic_runtime_prepare(MarvelStage01ClassCinematicRuntime*r,
    MarvelStage01ClassLocalScope*s,MarvelStage01ClassCinematicAssets*a,MarvelLevel01ClassBasicOwner*b,
    MarvelSourcePlayerManager*p,const MarvelStage01ClassCinematicRuntimeHooks*h,uint64_t*serial)
{
    if(!r||r->prepared||r->failed||!s||!s->prepared||s->failed||!a||!a->prepared||a->failed||a->proof!=s->proof||
       !b||!b->prepared||b->failed||b->proof!=s->proof||!serial||*serial>UINT64_MAX-140||
       !s->common||!marvel_stage01_product_common_class_scene_live(s->common)||s->common->active||
       !s->proof->room.scene||s->proof->room.scene->started)return false;
    r->scope=s;r->assets=a;r->basics=b;r->players=p;r->hooks=h;r->serial=serial;
    r->forced_spawn_position=(Vec3){0,0,0}; /* explicit actual fresh class source .cctor state; no source override */
    r->ops=(MarvelStage01ClassCinematicOps){.ctx=r,.owns_selected_program=selected_program,.bind_original_operations=bind_ops,
       .owns_original_operations=owns_ops,.retire_original_operations=retire_ops};
    r->prepared=true;return true;
}
