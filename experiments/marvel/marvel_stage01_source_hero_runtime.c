#include "marvel_stage01_source_hero_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include <limits.h>
#include <math.h>
static const MarvelSourceHeroRuntimeHooks *room_ops(const MarvelSourceHeroRuntime*r)
{return r->room_hooks?r->room_hooks:r->hooks;}
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool body(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b)
{
    MarvelStage01DetachedBody*actual=NULL;
    return r&&r->prepared&&!r->failed&&b&&b->owner==r->bodies&&
        marvel_stage01_native_materialized_body(r->bodies,&b->player,&actual)&&actual==b&&
        b->plan&&b->plan->source==&r->body_ops&&b->plan->first_live==&r->first_ops&&
        b->phase!=MARVEL_NATIVE_BODY_FAULT;
}
MarvelSourceHeroRuntimeEntry *marvel_source_hero_runtime_entry(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b)
{
    if(!body(r,b))return NULL;
    MarvelSourceHeroRuntimeEntry*found=NULL;
    for(size_t i=0;i<r->capacity;i++)if(r->entries[i].allocated&&r->entries[i].body==b){
        if(found||r->entries[i].allocation!=b->allocation_generation)return NULL;
        found=r->entries+i;
    }
    return found;
}
bool marvel_source_hero_runtime_guid_exists(void*u,MarvelCookedGuid g,bool*out)
{
    MarvelSourceHeroRuntime*r=u;bool elsewhere;
    if(!r||!r->prepared||!out||!r->hooks->guid_exists_elsewhere||
        !r->hooks->guid_exists_elsewhere(r->hooks->ctx,g,&elsewhere))return false;
    for(size_t i=0;i<r->capacity;i++)if(r->entries[i].allocated&&eq(g,r->entries[i].source_guid))elsewhere=true;
    *out=elsewhere;return true;
}
static void fault(void*u,MarvelStage01DetachedBody*b,const char*why)
{
    MarvelSourceHeroRuntime*r=u;if(!r)return;
    r->failed=true;r->product->failed=true;r->product->common.failed=true;
    if(r->hooks->fault)r->hooks->fault(r->hooks->ctx,b,why);
}
static bool context(MarvelSourceHeroRuntime*r,MarvelCommonContext*c)
{return r&&r->prepared&&marvel_stage01_product_common_read_context(r->product,c);}
static bool actor_live(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b)
{
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);Scene*s=b?b->player.c.scene:NULL;SceneObject*o=NULL;
    return e&&r->registry&&e->registered&&e->member&&s&&r->registry->room->scene==s&&
        marvel_scene_identity_resolve(&r->registry->room->identities,e->member,&o)&&o==&b->player.c.obj;
}
/* Class-owned source VT is not stock CharacterVT. Later unimplemented
 * combat slots are intercepted by NativeBodyMaterializer and fault when
 * reached rather than passing into stock enum/AttackStats. */
static const CharacterVT hero_dispatch={0}; /* all reached actual first-live operations are installed by materializer; later missing dispatch faults */
static bool owns_dispatch(void*u,const MarvelStage01BodyLease*l,const CharacterVT*v,unsigned states)
{
    MarvelSourceHeroRuntime*r=u;
    const MarvelNativeHeroClassSpec*spec=l?marvel_native_hero_class_spec(l->input):NULL;
    return r&&r->prepared&&!r->failed&&spec&&v==&hero_dispatch&&states==spec->state_count&&
        marvel_stage01_body_input_lease_matches(l,l->input,l->input->source.template_id,l->template_lease,l->input->source.actor_template_key);
}
typedef struct MarvelHeroReachedAttack {
    MarvelSourceHeroRuntime *runtime;
    MarvelStage01DetachedBody *body;
    bool concrete_ctor;
} MarvelHeroReachedAttack;
static bool published_hero_source(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b)
{
    MarvelProductEngineFlags f;
    return body(r,b)&&r->catalog_only_origin&&!r->roster.players&&!r->registry&&r->product->pre_context&&
       r->product->common.published_attack_precontext&&!r->product->room&&!r->product->active&&
       !b->player.c.scene&&!b->player_info&&!b->fixed_hero&&
       marvel_stage01_product_common_precontext_engine_flags(r->product,&f)&&f.use_global_content;
}
static bool reached_hero_name(void*u,const MarvelNativeAttackOwner*a,MarvelCookedBytes name)
{
    MarvelHeroReachedAttack*x=u;if(!x||!x->runtime||!x->body||!name.data||!name.size)return false;
    MarvelSourceHeroRuntime*r=x->runtime;MarvelStage01DetachedBody*b=x->body;
    if(!published_hero_source(r,b)||a!=marvel_attack_fx_runtime_published_attack_owner(r->product->common.fx))return false;
    if(x->concrete_ctor){
        /* Exact concrete original constructor's field initializer call
         * site is the NativeHeroSubclass switch, before base GUID/Init. */
        return b->phase==MARVEL_NATIVE_BODY_ALLOCATED&&b->source_class&&
           b->source_class==marvel_native_hero_class_spec(b->plan->lease->input)&&!marvel_source_hero_runtime_entry(r,b);
    }
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    return b->phase==MARVEL_NATIVE_BODY_INITIALIZING&&e&&e->subclass.preinit_complete&&!e->reloadable&&
       b->hero_components&&b->hero_components->initialized&&marvel_cooked_string_equals(name,"PlayerThrownOnOthers");
}
static bool reached_init_named_attack(void*u,MarvelStage01DetachedBody*b,MarvelCookedBytes name,const AttackStats**out)
{
    MarvelSourceHeroRuntime*r=u;
    if(!body(r,b)||!out||b->phase!=MARVEL_NATIVE_BODY_INITIALIZING)return false;
    if(!r->product->common.published_attack_precontext){
        const MarvelNativeAttackOwner*a=marvel_attack_fx_runtime_attack_owner(r->product->common.fx);size_t ordinal=SIZE_MAX;
        return a&&marvel_native_attack_owner_read_named(a,name,&ordinal,out);
    }
    if(!published_hero_source(r,b))return false;
    const MarvelNativeAttackOwner*a=marvel_attack_fx_runtime_published_attack_owner(r->product->common.fx);
    MarvelHeroReachedAttack x={r,b,false};
    const MarvelOriginalAttackGetterOps reached={.ctx=&x,.owns_reached_name=reached_hero_name};
    size_t ordinal=SIZE_MAX;
    return a&&marvel_native_attack_owner_read_named_reached(a,name,&reached,&ordinal,out);
}
static bool init_visit(void*u,MarvelStage01DetachedBody*b,MarvelStage01BodyInitVisit visit)
{
    MarvelSourceHeroRuntime*r=u;
    if(!body(r,b))return false;
    if(visit==MARVEL_NATIVE_BODY_CTOR_TYPED){
        MarvelSourceHeroRuntimeEntry*e=NULL;
        for(size_t i=0;i<r->capacity;i++)if(!r->entries[i].allocated){e=r->entries+i;break;}
        if(!e||!r->hooks->read_pool_count)return false;
        size_t count;MarvelCookedBytes k=b->plan->lease->input->source.actor_template_key;
        if(!r->hooks->read_pool_count(r->hooks->ctx,b->plan->lease->input->source.template_id,&count)||count>UINT32_MAX)return false;
        const uint8_t*name=k.data;size_t n=k.size;
        for(size_t i=0;i<k.size;i++)if(k.data[i]=='/'||k.data[i]=='\\'){name=k.data+i+1;n=k.size-i-1;}
        if(!n||n>80)return false;
        int len=snprintf(b->source_name,sizeof b->source_name,"POOLED_%.*s_%03u",(int)n,(const char*)name,(unsigned)count);
        if(len<=0||(size_t)len>=sizeof b->source_name)return false;
        *e=(MarvelSourceHeroRuntimeEntry){.body=b,.allocation=b->allocation_generation};
        /* C# concrete field initializers (named AttackID getters/lists) precede
         * Player/Character/GameObject2d base constructor GUID. */
        if(!r->product->common.published_attack_precontext){
            const MarvelNativeAttackOwner*original=marvel_attack_fx_runtime_attack_owner(r->product->common.fx);
            if(!original||!marvel_native_hero_subclass_ctor(&e->subclass,b,original))return false;
        }else {
            if(!published_hero_source(r,b))return false;
            const MarvelNativeAttackOwner*original=marvel_attack_fx_runtime_published_attack_owner(r->product->common.fx);
            MarvelHeroReachedAttack x={r,b,true};
            const MarvelOriginalAttackGetterOps reached={.ctx=&x,.owns_reached_name=reached_hero_name};
            if(!original||!marvel_native_hero_subclass_ctor_reached(&e->subclass,b,original,&reached))return false;
        }
        MarvelCookedGuid guid;
        if(!marvel_source_new_guid(&r->guid_owner,&guid))return false;
        e->constructor_guid=guid;e->source_guid=guid;e->allocated=true;e->ctor_done=true;b->source_instance_guid=guid;
        if(r->hooks->unlink_global_original_messages&&!marvel_source_local_datetime_ticks(NULL,&e->ctor_disposed_field_time))return false;
        b->player.c.obj.disposed=true; /* original GameObject2d ctor initial Disposed */
        if(r->hooks->unlink_global_original_messages){
            if(!r->hooks->unlink_global_original_messages(r->hooks->ctx,b,true)||
               !marvel_source_local_datetime_ticks(NULL,&e->ctor_disposed_set_time))return false;
            ++e->global_unlink_visits;b->disposed_time=e->ctor_disposed_set_time;
        }
        b->player.c.previouslyOnGround=true;b->player.c.equipmentVulnerable=true;
        b->player.cutsceneCollisionsEnabled=true;b->source_delay_next_state=5;
        b->source_state_before_deactivated=255;b->last_show_player_id_time=FLT_MAX;
        b->source_force_network_sync=true;
        int32_t max=r->product->common.settings.engine_typed.max_players;
        if(max<=0||max>MARVEL_SOURCE_MAX_PLAYERS)return false;
        e->special_id_capacity=(size_t)max;
        e->special_waiting_ids=calloc((size_t)max,sizeof *e->special_waiting_ids);
        e->special_activated_ids=calloc((size_t)max,sizeof *e->special_activated_ids);
        if(!e->special_waiting_ids||!e->special_activated_ids)return false;
        e->fly_double_tap[0]=e->fly_double_tap[1]=FLT_MAX; /* actual PlayerJump DoubleTapTrackAction ctor */
        if(b->plan->lease->input->type==MARVEL_BODY_TEMPLATE_NOVA){
            const MarvelStage01BodyInput*in=b->plan->lease->input;bool found=false;
            for(size_t i=0;i<in->field_count;i++){const MarvelCookedRoleField*f=in->fields+i;
                if(!f->depth&&!strcmp(f->owner,"Nova")&&!strcmp(f->name,"NovaForceDuration")){
                    if(found||f->kind!=MARVEL_ROLE_F32||f->width!=1)return false;
                    e->nova_force_duration=f->value.floatv[0];found=true;
                }}
            if(!found)return false;
        }
        if(!r->hooks->unlink_global_original_messages&&!marvel_source_local_datetime_ticks(NULL,&b->disposed_time))return false;
        /* Actual loose GameObject2dReadWriter.Read #1961 (IL0071-007D)
         * overwrites ctor Guid with serialized prefab Guid. Pool manager
         * #12991 never replaces it. Different physical pooled members
         * deliberately share this original authored Guid; native
         * allocation generation distinguishes their lifetime. Only an
         * actual later nonempty requested SpawnObject Guid can replace
         * it (source #13001 IL0127-0146), never a made-up per-member ID. */
        MarvelCookedGuid authored=b->plan->lease->input->prefix.id;
        if(eq(authored,(MarvelCookedGuid){0}))return false;
        e->authored_guid=authored;e->source_guid=authored;b->source_instance_guid=authored;return true;
    }
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    if(!e)return false;
    if(visit==MARVEL_NATIVE_BODY_SUBCLASS_BEFORE_PLAYER_INIT)return marvel_native_hero_subclass_before_player_init(&e->subclass);
    if(visit==MARVEL_NATIVE_BODY_PLAYER_AFTER_THROWN){
        /* Original AttackList.AddReloadableAssetUser on same retained
         * global owner after actual PlayerThrownOnOthers lookup Init.
         * This native owner retains registrations; product forbids changing
         * the source AttackList while these leases/rows are live. */
        if(e->reloadable)return false;
        if(r->product->common.published_attack_precontext){
            if(!published_hero_source(r,b)||!marvel_attack_fx_runtime_published_attack_owner(r->product->common.fx))return false;
        }else if(!marvel_attack_fx_runtime_attack_owner(r->product->common.fx))return false;
        e->reloadable=true;return true;
    }
    if(visit==MARVEL_NATIVE_BODY_SUBCLASS_INIT){
        MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&r->product->common,&b->player.c);
        if(!a||!b->source_class)return false;
        if(b->source_class->init_kind==MARVEL_NATIVE_HERO_INIT_WEB&&
           !marvel_source_web_components_init(&e->web,b,a,r->product->common.settings.engine_typed.logical_resolution[0]))return false;
        if(!marvel_native_hero_subclass_after_player_init(&e->subclass,a,&r->hooks->exact_subclass))return false;
        e->subclass_initialized=true;return true;
    }
    return false; /* actual common/hero initial owner owns all other visits */
}
static bool ctor_values(void*u,MarvelStage01DetachedBody*b,MarvelStage01NativeCtorValues*out)
{
    MarvelSourceHeroRuntime*r=u;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    if(!e||!e->ctor_done||!out)return false;
    const MarvelStage01BodyInput*i=b->plan->lease->input;
    *out=(MarvelStage01NativeCtorValues){.source_constructor_owner=b->allocation_generation,
        .physical_position={i->prefix.x,i->prefix.y,i->prefix.z},.scale=1,.hp=1,.min_hp=0,
        .max_hp=b->player.c.cls->maxHP,.active=true,.visible=true,.body_enabled=false,.can_be_hurt=true,
        .can_do_damage=true,.can_be_pushed=true,.can_pushback_be_mirrored=true,.displacement_enabled=false,
        .boundary_x=true,.boundary_y=true,.camera_top=true,.camera_bottom=true,.camera_margin_override_x=i->camera_offset_horizontal};
    return true;
}
static bool own_pending(const void*u,const SceneObject*o,MarvelCookedGuid guid)
{
    MarvelSourceHeroRuntime*r=(MarvelSourceHeroRuntime*)u;
    if(!r||!o)return false;
    for(size_t i=0;i<r->capacity;i++){
        MarvelSourceHeroRuntimeEntry*e=r->entries+i;
        if(e->allocated&&e->body&&o==&e->body->player.c.obj&&eq(e->source_guid,guid)&&
           e->body->player.c.scene==r->registry->room->scene&&body(r,e->body))return true;
    }
    return false;
}
static bool own_member(const void*u,const SceneObject*o,MarvelCookedGuid guid,MarvelSceneIdentity id)
{
    MarvelSourceHeroRuntime*r=(MarvelSourceHeroRuntime*)u;
    SceneObject*actual=NULL;
    return own_pending(u,o,guid)&&id&&marvel_scene_identity_resolve(&r->registry->room->identities,id,&actual)&&actual==o;
}
/* Original GameObjectRegistry.Register #17882 non-disposed duplicate:
 * source returns a genuine fresh Guid byref WITHOUT TryAdd for this
 * occurrence. The following actual repeated set_Scene unregisters the
 * absent key, then the normal source register adds it. Only a real
 * different currently registered object qualifies this branch.
 * Static authored/texture/overlay, pending and disposed-old branches
 * have separate source semantics and never receive arbitrary IDs here. */
static bool duplicate_dynamic_guid(MarvelSourceHeroRuntime*r,MarvelSourceHeroRuntimeEntry*e,SceneObject*o){
 if(!r||!e||!o||e->registry_pending_without_insert||e->registry_duplicate_guid_visits==SIZE_MAX)return false;
 SceneObject*prior=NULL;const MarvelStage01SourceRegistryRow*row=NULL;
 if(!marvel_stage01_source_registry_read(r->registry,e->source_guid,&prior)||!prior||prior==o||prior->disposed||
    !marvel_stage01_source_registry_find_body(r->registry,prior,&row)||!row||row->pending||!row->member_id||
    !eq(row->id,e->source_guid)||row->body!=prior)return false;
 MarvelCookedGuid id;bool exists=true;
 if(!marvel_source_new_guid(&r->guid_owner,&id)||eq(id,e->source_guid)||eq(id,(MarvelCookedGuid){0})||
    !marvel_stage01_source_registry_guid_exists(r->registry,id,&exists)||exists)return false;
 /* Same actual allocated physical body + source authored prefab kept
  * separately. Source mutable id is the output of actual Register. */
 e->source_guid=id;e->body->source_instance_guid=id;e->body->common_animated_input.prefix.id=id;
 e->registry_pending_without_insert=true;++e->registry_duplicate_guid_visits;
 return true;
}
static bool register_scene(void*u,MarvelStage01DetachedBody*b,Scene*s)
{
    MarvelSourceHeroRuntime*r=u;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    uint64_t generation;SceneObject*o=&b->player.c.obj;
    if(!e||!s||!r->registry||s!=r->registry->room->scene||b->player.c.scene!=s||e->pending||e->registered||e->registry_pending_without_insert)return false;
    if(!sceneNativeMembershipRead(s->nativeMembership,s,o,&generation)){
        bool occupied=false;
        if(s->nativeMembership->fault||!o->disposed||!o->pooled||o->index!=-1||
           !marvel_stage01_source_registry_guid_exists(r->registry,e->source_guid,&occupied))return false;
        if(occupied)return duplicate_dynamic_guid(r,e,o);
        if(!marvel_stage01_source_registry_register_external_pending(r->registry,e->source_guid,o,r,own_pending))return false;
        e->pending=true;return true;
    }
    uint64_t id=0;
    if(!marvel_scene_identity_bind(&r->registry->room->identities,o,&id)||
       !marvel_stage01_source_registry_register_external(r->registry,e->source_guid,o,id,r,own_member))return false;
    e->member=id;e->registered=true;return true;
}
static bool unregister_scene(void*u,MarvelStage01DetachedBody*b,Scene*s)
{
    MarvelSourceHeroRuntime*r=u;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    if(!e||!s||!r->registry||s!=r->registry->room->scene||b->player.c.scene!=s)return false;
    if(e->registry_pending_without_insert){
       bool exists=true;
       if(e->pending||e->registered||!e->registry_duplicate_guid_visits||
          !marvel_stage01_source_registry_guid_exists(r->registry,e->source_guid,&exists)||exists)return false;
       /* Original Unregister absent key is no-op; next actual Register
        * now inserts the source result Guid on the physical member. */
       e->registry_pending_without_insert=false;return true;
    }
    if(e->pending){if(!marvel_stage01_source_registry_unregister_external_pending(r->registry,e->source_guid,&b->player.c.obj))return false;
        e->pending=false;return true;}
    if(!e->registered||!marvel_stage01_source_registry_unregister_external(r->registry,e->source_guid,&b->player.c.obj,e->member))return false;
    e->registered=false;e->member=0;return true;
}
bool marvel_source_hero_runtime_rebind_current(MarvelSourceHeroRuntime*r,const MarvelStage01SourceRegistryRow*v)
{
    MarvelCommonContext c;SceneObject*actual=NULL;uint64_t life=0;
    if(!r||!v||!v->external||v->pending||v->external_owner!=r||v->owns_external!=own_member||
       !v->body||v->body->kind!=OBJ_PLAYER||!v->member_id||!r->registry||!r->registry->generation||
       v->registration_generation==r->registry->generation||!context(r,&c)||c.active_scene!=r->registry->room->scene)return false;
    MarvelStage01DetachedBody*b=NULL;
    if(!marvel_stage01_native_materialized_body(r->bodies,(Player*)v->body,&b)||!b)return false;
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    if(!e||!e->registered||e->pending||e->registry_pending_without_insert||e->member!=v->member_id||!eq(e->source_guid,v->id)||e->repeat_scene_sets==UINT64_MAX||
       b->player.c.scene!=c.active_scene||!b->player.c.obj.pooled||b->player.c.obj.disposed||
       !marvel_scene_identity_resolve(&r->registry->room->identities,e->member,&actual)||actual!=v->body||
       !sceneNativeMembershipRead(c.active_scene->nativeMembership,c.active_scene,actual,&life)||!life)return false;
    bool occupied=true;
    if(!marvel_stage01_source_registry_guid_exists(r->registry,e->source_guid,&occupied)||occupied)return false;
    /* Original old key unregister after ClearAll is absent/no-op. Actual
     * same source Scene reference written; outer registry owns new append. */
    b->player.c.scene=c.active_scene;++e->repeat_scene_sets;return true;
}
bool marvel_source_hero_runtime_unspawn_for_repeat(MarvelSourceHeroRuntime*r,SceneObject*object,void*u,
 bool(*retire_participant)(void*,MarvelStage01RoomOwner*,const MarvelSceneBinding*))
{
    MarvelCommonContext c;const MarvelStage01SourceRegistryRow*v=NULL;uint64_t life=0;
    if(!r||!object||object->kind!=OBJ_PLAYER||!r->registry||!context(r,&c)||c.active_scene!=r->registry->room->scene||
       !marvel_stage01_source_registry_find_body(r->registry,object,&v)||!v||!v->external||v->pending||
       v->external_owner!=r||v->owns_external!=own_member||!v->member_id||
       !sceneNativeMembershipRead(c.active_scene->nativeMembership,c.active_scene,object,&life)||!life)return false;
    MarvelStage01DetachedBody*b=NULL;
    if(!marvel_stage01_native_materialized_body(r->bodies,(Player*)object,&b)||!b)return false;
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    MarvelStage01RoomOwner*room=r->registry->room;
    if(!e||!e->registered||e->pending||!e->repeat_scene_sets||e->unspawn_visits==UINT64_MAX||e->member!=v->member_id||
       b->base_scene_object||!object->pooled||!object->transient||object->disposed||b->player.c.scene!=c.active_scene)return false;
    MarvelSceneBinding binding={0};bool bound=marvel_scene_actor_binding(&room->participants,e->member,&binding);
    if(bound&&(!retire_participant||binding.participant!=b->player_info||binding.hero_index!=b->player.marvelPlayerIndex))return false;
    const MarvelSceneIdentity member=e->member;const int count=c.active_scene->objectCount;
    /* Original virtual Active(false), Disposed(true) (unlink, Scene null,
     * creator null, DateTime.Now), final base SetScene(null). */
    if(!marvel_stage01_native_body_active(r->bodies,&b->player,false)||
       !marvel_stage01_native_body_set_disposed(r->bodies,&b->player,true)||
       !marvel_stage01_native_body_attach_scene(r->bodies,&b->player,NULL)||
       e->registered||e->pending||e->registry_pending_without_insert||e->member||!object->disposed||object->active||b->player.c.scene)return false;
    sceneRemoveObject(c.active_scene,object);
    if(c.active_scene->objectCount!=count-1||object->index!=-1||
       !marvel_scene_identity_retire(&room->identities,object,life)||c.active_scene->nativeMembership->fault)return false;
    SceneObject*after=NULL;
    if(marvel_scene_identity_resolve(&room->identities,member,&after)||
       (bound&&(!retire_participant(u,room,&binding)||marvel_scene_actor_binding(&room->participants,member,NULL))))return false;
    int64_t disposed_time;
    if(!marvel_stage01_native_body_recorded_disposed_time(r->bodies,&b->player,&disposed_time)||disposed_time<0)return false;
    ++e->unspawn_visits;
    return b->phase==MARVEL_NATIVE_BODY_READY&&object->initialized&&b->allocation_generation==e->allocation;
}
static bool unlink(void*u,MarvelStage01DetachedBody*b)
{
    MarvelSourceHeroRuntime*r=u;
    MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&r->product->common,&b->player.c);
    if(!body(r,b)||!a)return false;
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    if(!e)return false;
    if(r->hooks->unlink_global_original_messages){
       if(e->global_unlink_visits==SIZE_MAX||!r->hooks->unlink_global_original_messages(r->hooks->ctx,b,false))return false;
       ++e->global_unlink_visits;
    }
    return marvel_stage01_product_common_unlink_actor(r->product,a);
}
static bool creator(void*u,MarvelStage01DetachedBody*b)
{MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(u,b);if(!e)return false;e->creator=NULL;return true;}
static bool collision(void*u,MarvelStage01DetachedBody*b,bool*out)
{
    MarvelSourceHeroRuntime*r=u;MarvelCommonContext c;
    if(!body(r,b)||!context(r,&c))return false;
    *out=c.active_scene!=NULL;return true;
}
static bool invalidate(void*u,MarvelStage01DetachedBody*b)
{
    MarvelSourceHeroRuntime*r=u;MarvelCommonContext c;
    if(!body(r,b)||!context(r,&c))return false;
    if(c.active_scene&&!c.collision_invalidation_disabled)sceneInvalidate(c.active_scene,&b->player.c.obj);
    return true;
}
static bool invalidate_body(void*u,MarvelStage01DetachedBody*b)
{
    MarvelSourceHeroRuntime*r=u;
    if(!body(r,b))return false;
    if(b->common.bound&&b->common.body_present)return marvel_stage01_common_runtime_invalidate_body(&r->product->common,&b->player.c);
    return false;
}
static bool cleanup(void*u,MarvelStage01DetachedBody*b)
{
    MarvelSourceHeroRuntime*r=u;MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&r->product->common,&b->player.c);
    return body(r,b)&&a&&!a->linked_body_children_count; /* actual original initial list empty; nonempty later gate */
}
static bool reset_prediction(void*u,MarvelStage01DetachedBody*b)
{
    MarvelSourceHeroRuntime*r=u;MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&r->product->common,&b->player.c);
    if(!body(r,b)||!a)return false;
    a->network_update_timer=0;return true;
}
static bool authority(void*u,MarvelStage01DetachedBody*b,bool*out)
{
    MarvelSourceHeroRuntime*r=u;MarvelCommonContext c;
    if(!body(r,b)||!context(r,&c)||c.network_connected)return false;
    *out=true;return true; /* source local role0 HasAuthority true */
}
static bool editor(void*u,bool*out)
{MarvelCommonContext c;if(!context(u,&c))return false;*out=c.editor;return true;}
static bool cutscene_lock(void*u,MarvelStage01DetachedBody*b)
{
    MarvelSourceHeroRuntime*r=u;
    if(!actor_live(r,b))return false;
    if(r->product->class_local_scene)
        return marvel_stage01_product_common_class_scene_live(r->product)&&
            r->hooks->detect_local_cutscene_lock&&r->hooks->detect_local_cutscene_lock(r->hooks->ctx,b);
    return marvel_stage01_product_detect_player_lock(r->product->cinematics,b);
}
static bool force_sync(void*u,MarvelStage01DetachedBody*b,bool v)
{if(!body(u,b))return false;b->source_force_network_sync=v;return true;}
static bool clear_refs(void*u,MarvelStage01DetachedBody*b)
{return body(u,b); /* retained references cleared by materializer itself; external old fixed health remains through common Reset */}
static bool safe_uninit(void*u,MarvelStage01DetachedBody*b)
{MarvelSourceHeroRuntime*r=u;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);return e&&!e->registered&&!e->pending&&room_ops(r)->safe_uninit&&room_ops(r)->safe_uninit(room_ops(r)->ctx,b);}
static bool date(void*u,int64_t*t){(void)u;return marvel_source_local_datetime_ticks(NULL,t);}
static bool read_difficulty(void*u,int32_t*out)
{
    MarvelSourceHeroRuntime*r=u;MarvelCommonContext c;if(!out||!context(r,&c))return false;
    if(r->product->class_only){*out=1;return true;} /* exact GameInfoBase ctor difficulty1, no Story selection */
    if(r->product->pre_context)return r->hooks->read_precontext_difficulty&&r->hooks->read_precontext_difficulty(r->hooks->ctx,out);
    if(!r->product->catalog||!r->product->catalog->selected)return false;
    *out=r->product->catalog->story->story_difficulty;return true;
}
static bool active_scene(void*u,Scene**out)
{MarvelCommonContext c;if(!context(u,&c))return false;*out=c.active_scene;return true;}
static bool trail_init(void*u,MarvelStage01DetachedBody*b,bool indexed)
{
    MarvelSourceHeroRuntime*r=u;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&r->product->common,&b->player.c);
    return e&&a&&marvel_source_hero_trail_init(&e->trail,b,r->product->common.animations,a->primary,indexed);
}
static bool stage_present(void*u,bool*out)
{MarvelSourceHeroRuntime*r=u;MarvelCommonContext c;if(!out||!context(r,&c))return false;*out=!r->product->class_only&&r->product->catalog&&r->product->catalog->selected!=0;return true;}
static bool stage_prologue(void*u,bool*out)
{MarvelSourceHeroRuntime*r=u;return r&&room_ops(r)->read_stage_prologue&&room_ops(r)->read_stage_prologue(room_ops(r)->ctx,out);}
#define ROSTER(name,fn,args,pass) static bool name args{MarvelSourceHeroRuntime*r=u;return r&&fn pass;}
ROSTER(fixed,marvel_hero_roster_fixed,(void*u,uint64_t p,unsigned i,uint64_t*out),(&r->roster,p,i,out))
ROSTER(selected,marvel_hero_roster_character,(void*u,uint64_t p,uint64_t h,MarvelStage01BodySelectedRequest*out),(&r->roster,p,h,out))
ROSTER(palette,marvel_hero_roster_palette,(void*u,uint64_t h,int32_t*out),(&r->roster,h,out))
ROSTER(limit,marvel_hero_roster_limit,(void*u,uint64_t p,unsigned*out),(&r->roster,p,out))
ROSTER(player_id,marvel_hero_roster_player_id,(void*u,uint64_t p,int32_t*out),(&r->roster,p,out))
ROSTER(char_info,marvel_hero_roster_body_character,(void*u,MarvelStage01DetachedBody*b,const MarvelStage01CharacterInfo**out),(&r->roster,b,out))
ROSTER(current_index,marvel_hero_roster_current_index,(void*u,MarvelStage01DetachedBody*b,unsigned*out),(&r->roster,b,out))
ROSTER(read_hp,marvel_hero_roster_read_hp,(void*u,uint64_t h,int32_t*out),(&r->roster,h,out))
ROSTER(read_max,marvel_hero_roster_read_max_hp,(void*u,uint64_t h,int32_t*out),(&r->roster,h,out))
ROSTER(write_hp,marvel_hero_roster_write_hp,(void*u,uint64_t h,int32_t value),(&r->roster,h,value))
ROSTER(write_max,marvel_hero_roster_write_max_hp,(void*u,uint64_t h,int32_t value),(&r->roster,h,value))
#undef ROSTER
static bool swapped(void*u,uint64_t p,bool v)
{MarvelSourceHeroRuntime*r=u;MarvelSourcePlayer*a=marvel_source_player(r?r->roster.players:NULL,p);if(!a)return false;a->just_swapped=v;return true;}
static bool attack_owner(void*u,MarvelStage01DetachedBody*b,const MarvelNativeAttackOwner**out)
{
    MarvelSourceHeroRuntime*r=u;if(!body(r,b)||!out)return false;
    *out=marvel_attack_fx_runtime_attack_owner(r->product->common.fx);return *out!=NULL;
}
static bool install_health(void*u,MarvelStage01DetachedBody*b,MarvelStage01FixedHealth*h)
{
    MarvelSourceHeroRuntime*r=u;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    MarvelSourcePlayer*p=NULL;unsigned i;MarvelSourceHero*src=h?marvel_hero_roster_find(&r->roster,h->hero_info,&p,&i):NULL;
    if(!e||!src||p->id!=h->participant||i!=h->fixed_index||h!=&b->fixed_health)return false;
    e->health_source=src;e->health_stat=h;e->health_delay_refill=e->vampire_consumption=0;return true;
}
static bool owns_health(void*u,MarvelStage01DetachedBody*b,const MarvelStage01FixedHealth*h)
{
    MarvelSourceHeroRuntime*r=u;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    MarvelSourcePlayer*p=NULL;unsigned i;MarvelSourceHero*src=h?marvel_hero_roster_find(&r->roster,h->hero_info,&p,&i):NULL;
    return e&&src&&e->health_source==src&&e->health_stat==h&&h==&b->fixed_health&&p->id==h->participant&&i==h->fixed_index;
}
static bool source_spawn_sound(void*u,MarvelStage01DetachedBody*b,MarvelSceneIdentity character)
{
    MarvelSourceHeroRuntime*r=u;const MarvelStage01CharacterInfo*c=NULL;
    if(!actor_live(r,b)||!b->player_info||!b->fixed_hero||!character||b->character_info!=character||
       !char_info(r,b,&c)||!c||c->character_info!=character||!room_ops(r)->play_original_spawn_sound)return false;
    return room_ops(r)->play_original_spawn_sound(room_ops(r)->ctx,b,c)&&actor_live(r,b);
}
static bool camera_horizontal(void*u,MarvelStage01DetachedBody*b,int32_t*out)
{MarvelSourceHeroRuntime*r=u;return actor_live(r,b)&&room_ops(r)->read_camera_horizontal&&room_ops(r)->read_camera_horizontal(room_ops(r)->ctx,b,out);}
static bool settings(void*u,MarvelStage01DetachedBody*b,const MarvelStage01FirstLiveSettings*s)
{
    MarvelSourceHeroRuntime*r=u;
    return body(r,b)&&s==&r->first_settings&&marvel_stage01_product_common_owns_globals(r->product,
        r->product->common.settings.engine,s->source,s->owner);
}
static bool flipped(void*u,MarvelStage01DetachedBody*b,bool v)
{return body(u,b)&&marvel_stage01_common_actor_set_flipped(&b->common,v);}
static bool status_slow(void*u,MarvelStage01DetachedBody*b,bool*out)
{
    MarvelSourceHeroRuntime*r=u;MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&r->product->common,&b->player.c);
    if(!body(r,b)||!a||a->status_count)return false;
    *out=false;return true; /* actual source empty list */
}
static bool show_slow(void*u,MarvelStage01DetachedBody*b)
{MarvelSourceHeroRuntime*r=u;return body(r,b)&&room_ops(r)->source_show_slow&&room_ops(r)->source_show_slow(room_ops(r)->ctx,b);}
static bool stop_trail(void*u,MarvelStage01DetachedBody*b)
{MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(u,b);return e&&marvel_source_hero_trail_stop(&e->trail);}
bool marvel_source_hero_runtime_update_backbuffers(MarvelSourceHeroRuntime*r,
    MarvelStage01DetachedBody*b,const MarvelSourceBackBufferOps*o,float dt)
{
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    if(!e||!actor_live(r,b)||!settings(r,b,&r->first_settings))return false;
    e->backbuffers.buffers=b->action_back_buffers;
    e->backbuffers.count=b->action_buffer_count;
    e->backbuffers.special_held=e->special_held;
    e->backbuffers.special_was_held=e->special_was_held;
    e->backbuffers.special_released=e->special_released;
    if(!marvel_source_backbuffers_update(&e->backbuffers,&r->first_settings,o,dt))return false;
    e->special_held=e->backbuffers.special_held;
    e->special_was_held=e->backbuffers.special_was_held;
    e->special_released=e->backbuffers.special_released;
    return true;
}
static bool source_control(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,bool*active,bool*control)
{
    Character*c=&b->player.c;unsigned index;int32_t hp,max;
    *active=*control=false;
    /* Original IsActiveHero #9525 checks native Active, not FSM0,
     * actual PlayerInfo, then actual fixed/current HeroIndex. */
    if(!c->obj.active||!c->state||!b->player_info)return true;
    if(!current_index(r,b,&index))return false;
    if(index!=b->player.marvelPlayerIndex)return true;
    if(!marvel_stage01_first_live_health_read(b,&hp,&max))return false;
    *active=hp>0;
    *control=*active&&c->state!=1;return true;
}
static bool player_controller(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,uint64_t*out)
{
    if(!r||!out||!b)return false;
    *out=0;if(!b->player_info)return true;
    MarvelSourcePlayer*p=marvel_source_player(r->roster.players,b->player_info);
    if(!p)return false;
    *out=p->controller;return true;
}
static bool player_action(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,MarvelSourceBufferAction action,
    bool just,bool raw,bool*out)
{
    uint64_t controller;bool active,control,paused;
    if(!out||!player_controller(r,b,&controller))return false;
    *out=false;if(!controller)return true;
    if(!raw){
        if(!just){if(!source_control(r,b,&active,&control))return false;if(!active)return true;}
        if(b->player.c.scene){
            if(!room_ops(r)->main_hud_paused||!room_ops(r)->main_hud_paused(room_ops(r)->ctx,b->player.c.scene,&paused))return false;
            if(paused)return true;}
    }
    return room_ops(r)->controller_action&&room_ops(r)->controller_action(room_ops(r)->ctx,controller,action,just,out);
}
typedef struct SourceBufferAdapter {MarvelSourceHeroRuntime*r;MarvelStage01DetachedBody*b;} SourceBufferAdapter;
static bool buffer_operands(void*u,MarvelSourceBackBufferOperands*out)
{
    SourceBufferAdapter*x=u;MarvelSourceHeroRuntime*r=x->r;MarvelStage01DetachedBody*b=x->b;
    MarvelCommonContext c;uint64_t controller;bool ground,auth;
    if(!out)return false;
    if(b->source_current_cutscene){*out=(MarvelSourceBackBufferOperands){.cutscene_locked=true};return true;}
    if(!context(r,&c)||!c.active_scene||c.active_scene!=b->player.c.scene||
       !player_controller(r,b,&controller)||!authority(r,b,&auth)||
       !marvel_stage01_common_actor_is_on_ground(&b->common,&ground))return false;
    /* Actual Player/Nova/Web source IsJumping and SpecialAttackState
     * base virtuals: FSM8/9, base IsAerialAttackState false, Special 16. */
    *out=(MarvelSourceBackBufferOperands){.cutscene_locked=b->source_current_cutscene!=0,
        .controller_present=controller!=0,.authority=auth,.in_special=b->player.c.state==16,
        .on_ground=ground,.jumping=b->player.c.state==8||b->player.c.state==9,
        .frozen=b->player.c.freezeTimer>0,.freeze_frame_duration=c.active_scene->freezeFrameDuration};
    return true;
}
static bool buffer_action(void*u,MarvelSourceBufferAction action,bool just,bool*out)
{SourceBufferAdapter*x=u;return player_action(x->r,x->b,action,just,false,out);}
static const MarvelCookedRoleField*body_field(const MarvelStage01DetachedBody*b,const char*owner,const char*name)
{
    const MarvelStage01BodyInput*i=b&&b->plan&&b->plan->lease?b->plan->lease->input:NULL;
    const MarvelCookedRoleField*found=NULL;
    for(size_t j=0;i&&j<i->field_count;j++){
        const MarvelCookedRoleField*f=i->fields+j;
        if(!f->depth&&!strcmp(f->owner,owner)&&!strcmp(f->name,name)){if(found)return NULL;found=f;}
    }
    return found;
}
static bool source_update_buffers(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,float dt)
{
    SourceBufferAdapter x={r,b};MarvelSourceBackBufferOps o={&x,buffer_operands,buffer_action};
    if(!marvel_source_hero_runtime_update_backbuffers(r,b,&o,dt))return false;
    if(b->has_web){
        bool jump;const MarvelCookedRoleField*f=body_field(b,"WebUsingPlayer","WebSwingInputBackInputBackBufferDuration");
        if(b->action_buffer_count!=10||!f||f->kind!=MARVEL_ROLE_F32||!player_action(r,b,MARVEL_SOURCE_BUFFER_JUMP,true,false,&jump))return false;
        if(jump)b->action_back_buffers[9]=f->value.floatv[0];
    }
    return true;
}
static bool source_secondary(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,MarvelStage01DetachedBody**out)
{
    MarvelCommonContext c;if(!out||!context(r,&c))return false;*out=NULL;
    if(!c.active_scene||!b->player_info)return true;
    MarvelSourcePlayer*p=marvel_source_player(r->roster.players,b->player_info);
    if(!p||!r->registry||!p->hero_limit||p->current_hero>=p->hero_limit)return false;
    const MarvelSceneParticipants*rows=&r->registry->room->participants;
    const MarvelSceneSeat*seat=NULL;
    for(unsigned i=0;i<rows->count;i++)if(rows->seats[i].participant==p->id){if(seat)return false;seat=rows->seats+i;}
    if(!seat)return true; /* actual source Scene.Players.ContainsKey false */
    unsigned index=(p->current_hero+1u)%p->hero_limit;
    MarvelSceneIdentity id=marvel_scene_actor_at(rows,p->id,index);
    if(!id)return false; /* unproved indexed actual dictionary value */
    SceneObject*object=NULL;
    if(!marvel_scene_identity_resolve(&r->registry->room->identities,id,&object))return false;
    MarvelStage01DetachedBody*found=NULL;
    for(size_t i=0;i<r->capacity;i++)if(r->entries[i].registered&&r->entries[i].member==id&&
       &r->entries[i].body->player.c.obj==object){if(found)return false;found=r->entries[i].body;}
    if(!found||!actor_live(r,found)||found->player_info!=p->id||found->player.marvelPlayerIndex!=index)return false;
    *out=found;return true;
}
static bool source_hero_ready(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,bool*out)
{
    *out=false;if(b->source_current_cutscene)return true;
    MarvelSourcePlayer*p=marvel_source_player(r->roster.players,b->player_info);
    if(!p||!p->hero_limit||p->hero_limit>MARVEL_SOURCE_HERO_LIMIT||p->current_hero>=p->hero_limit)return false;
    if(p->just_swapped)return true;
    unsigned i=(p->current_hero+1u)%p->hero_limit;const MarvelSourceHero*h=&p->heroes[i];
    if(h->disabled||h->character_index<0||(size_t)h->character_index>=r->roster.players->catalog->count||h->hp<=0)return true;
    MarvelStage01DetachedBody*secondary;
    if(!source_secondary(r,b,&secondary)||!secondary)return false;
    *out=!secondary->player.c.obj.active;return true;
}
static bool source_energy(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,int32_t*out)
{
    bool cheat;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    if(!out||!e||!e->health_source||!room_ops(r)->cheat_active||!room_ops(r)->cheat_active(room_ops(r)->ctx,36,&cheat))return false;
    *out=cheat?e->health_source->max_energy:e->health_source->energy;return true;
}
static bool launcher_cost(const MarvelStage01CharacterInfo*c,int32_t*out)
{
    const MarvelCookedRoleField*f=NULL;
    for(size_t i=0;c&&i<c->count;i++){
        const MarvelCookedRoleField*x=c->fields+i;
        if(x->depth==1&&x->index[0]==0&&!strcmp(x->owner,"SwapActionSettings")&&
           !strcmp(x->list[0],"TeamHelpLauncherAction")&&!strcmp(x->name,"EnergyCost")){
            if(f)return false;
            f=x;}
    }
    if(!f||f->kind!=MARVEL_ROLE_I32)return false;
    *out=f->value.intv[0];return true;
}
static bool predicate(void*u,MarvelStage01DetachedBody*b,MarvelStage01InputPredicate p,bool*out)
{
    MarvelSourceHeroRuntime*r=u;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    if(!e||!out||!actor_live(r,b))return false;
    /* Exact sourced early returns for ordinary active locomotion. Later
     * attack/swap and actual RoomExit overrides stay original-owner gated.
     * Do not suppress positive buffered actions or invent controller state. */
    bool active,control,auth;
    float *buffer=b->action_back_buffers;
    if(b->action_buffer_count<8)return false;
    switch(p) {
    case MARVEL_PLAYER_SPRINT_FAILED:{
        bool flick;
        if(b->player.sprintDigitalDoubleTapTimer>0){*out=false;return true;}
        if(!room_ops(r)->sprint_analog_flick||!room_ops(r)->sprint_analog_flick(room_ops(r)->ctx,&flick))return false;
        *out=flick||!(b->player.sprintAnalogDoubleTapTimer>0);return true;}
    case MARVEL_PLAYER_SWAP:{
        unsigned count;if(!b->player_info||!limit(r,b->player_info,&count))return false;
        if(count<=1||!(buffer[5]>0)){*out=false;return true;}break;}
    case MARVEL_PLAYER_POWER_ATTACK:
        if(!source_control(r,b,&active,&control))return false;
        if(!active||buffer[5]>0||!(buffer[1]>0)){*out=false;return true;}break;
    case MARVEL_PLAYER_SPECIAL_ATTACK:
        if(buffer[5]>0||e->special_released||!(buffer[2]>0)){*out=false;return true;}break;
    case MARVEL_PLAYER_DODGE_BLOCK_PARRY:{
        if(!authority(r,b,&auth)||!source_control(r,b,&active,&control))return false;
        if(!auth||!control||b->player.roomExit){*out=false;return true;}
        bool grounded;
        if(!marvel_stage01_common_actor_is_on_ground(&b->common,&grounded))return false;
        if(!grounded||b->player.c.grabTarget){*out=false;return true;}
        /* Ordinary source Idle/Walk/Sprint is neither Grab nor RisingAttack;
         * later states retain the original virtual predicate provider. */
        if(b->player.c.state!=5&&b->player.c.state!=6&&b->player.c.state!=7)break;
        if(b->has_web)break; /* WebUsingPlayer virtual predicate unresolved */
        *out=buffer[5]<=0&&buffer[4]>0;
        if(*out)buffer[4]=0;
        return true;}
    case MARVEL_PLAYER_RISE:{
        if(!authority(r,b,&auth)||!source_control(r,b,&active,&control))return false;
        if(!auth||!control||b->player.roomExit){*out=false;return true;}
        if(b->player.c.state!=5&&b->player.c.state!=6&&b->player.c.state!=7)break;
        const MarvelStage01CharacterInfo*ci;
        if(!char_info(r,b,&ci)||!ci)return false;
        const MarvelCookedRoleField*f=marvel_stage01_character_info_field(ci,"AttackRising");
        const MarvelNativeAttackOwner*a=marvel_attack_fx_runtime_attack_owner(r->product->common.fx);
        const AttackStats*row=NULL;size_t ord;
        /* Actual source getter Init occurs even with no buffered attack. */
        if(!f||!a||!marvel_native_attack_owner_read(a,f,MARVEL_ATTACK_CAST_BASE,&ord,&row))return false;
        if(!row||!(buffer[0]>0)){*out=false;return true;}
        bool grounded;
        if(!marvel_stage01_common_actor_is_on_ground(&b->common,&grounded))return false;
        *out=grounded&&buffer[3]>0;return true;}
    case MARVEL_PLAYER_LAUNCH:{
        bool ready;int32_t cost,energy;MarvelStage01DetachedBody*other;const MarvelStage01CharacterInfo*ci;
        if(!source_hero_ready(r,b,&ready))return false;
        if(!ready){*out=false;return true;}
        if(!source_secondary(r,b,&other)||!other||!char_info(r,other,&ci)||!launcher_cost(ci,&cost)||!source_energy(r,b,&energy))return false;
        *out=energy>=cost&&buffer[5]>0&&buffer[3]>0;return true;}
    case MARVEL_PLAYER_ATTACK:
        if(!authority(r,b,&auth)||!source_control(r,b,&active,&control))return false;
        *out=auth&&control&&!b->player.roomExit&&buffer[5]<=0&&buffer[0]>0;
        if(*out)buffer[0]=0;
        return true;
    case MARVEL_PLAYER_JUMP:
        if(!authority(r,b,&auth)||!source_control(r,b,&active,&control))return false;
        if(!control||b->source_is_flying){*out=false;return true;}
        if(b->player.roomExit)break; /* actual source RoomExit step action */
        *out=auth&&buffer[3]>0;return true;
    case MARVEL_PLAYER_HEAVY_ATTACK:{
        if(!authority(r,b,&auth)||!source_control(r,b,&active,&control))return false;
        if(!auth||!control){*out=false;return true;}
        const MarvelStage01CharacterInfo*ci;
        if(!char_info(r,b,&ci)||!ci)return false;
        const MarvelCookedRoleField*f=marvel_stage01_character_info_field(ci,"HeavyAttackStartChargingHoldDuration");
        if(!f||f->kind!=MARVEL_ROLE_F32)return false;
        *out=e->backbuffers.attack_hold>=f->value.floatv[0];return true;}
    default:break;
    }
    return room_ops(r)->input_predicate&&room_ops(r)->input_predicate(room_ops(r)->ctx,b,p,out);
}
static bool direction(void*u,MarvelStage01DetachedBody*b,MarvelSourceDirection*out)
{
    MarvelSourceHeroRuntime*r=u;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    uint64_t controller;bool active,control,paused,auth;
    if(!e||!out||!actor_live(r,b))return false;
    *out=(MarvelSourceDirection){0,0};
    if(b->player.roomExit)return room_ops(r)->input_direction&&room_ops(r)->input_direction(room_ops(r)->ctx,b,out);
    if(!player_controller(r,b,&controller)||!source_control(r,b,&active,&control))return false;
    if(!controller||!b->player.c.scene||b->source_current_cutscene||!active)return true;
    MarvelSourcePlayer*p=marvel_source_player(r->roster.players,b->player_info);
    if(!p)return false;
    if(p->local){
        if(!room_ops(r)->main_hud_paused||!room_ops(r)->main_hud_paused(room_ops(r)->ctx,b->player.c.scene,&paused))return false;
        if(paused)return true;}
    if(!room_ops(r)->input_direction||!room_ops(r)->input_direction(room_ops(r)->ctx,b,out)||!isfinite(out->x)||!isfinite(out->y))return false;
    if(out->x||out->y)return true;
    if(!authority(r,b,&auth))return false;
    if(auth)*out=e->bot_direction;
    return true;
}
static bool movement_factor(void*u,MarvelStage01DetachedBody*b,float*out)
{
    MarvelSourceHeroRuntime*r=u;
    MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&r->product->common,&b->player.c);
    if(!out||!actor_live(r,b)||!a||a->status_count>MARVEL_COMMON_RUNTIME_STATUS)return false;
    *out=1;
    for(size_t i=0;i<a->status_count;i++)if(a->status[i]==0){*out=r->tick_settings.slowed_movement_factor;break;}
    return true;
}
static bool sprint_direction(void*u,MarvelStage01DetachedBody*b,float*out)
{if(!body(u,b)||!out)return false;*out=b->player.sprintDir;return true;}
static bool flying(void*u,MarvelStage01DetachedBody*b,float a,bool moving,float dt)
{MarvelSourceHeroRuntime*r=u;return actor_live(r,b)&&room_ops(r)->flying_movement&&room_ops(r)->flying_movement(room_ops(r)->ctx,b,a,moving,dt);}
static bool locomotion(void*u,MarvelStage01DetachedBody*b,MarvelStage01LocomotionVisit v,float dt,bool arg,MarvelSourceDirection d,bool*out)
{
    MarvelSourceHeroRuntime*r=u;
    if(!actor_live(r,b))return false;
    if(v==MARVEL_PLAYER_SPRINT_RESET){
        b->player.sprintAnalogFlickTimer=b->player.sprintAnalogDoubleTapTimer=b->player.sprintDigitalDoubleTapTimer=b->player.sprintDir=0;
        b->player.sprintAnalogCheckDoubleTap=b->player.sprintDigitalCheckDoubleTap=false;*out=true;return true;}
    if(v==MARVEL_PLAYER_SPRINT_UPDATE){
        bool flick;Player*p=&b->player;
        if(!room_ops(r)->sprint_analog_flick||!room_ops(r)->sprint_analog_flick(room_ops(r)->ctx,&flick))return false;
        /* Original PlayerSprint.Update #9826. Decrement timers without
         * clamping; arm double-tap check only when movement ceases. */
        if(flick&&p->sprintAnalogFlickTimer>0)p->sprintAnalogFlickTimer-=dt;
        else if(p->sprintAnalogDoubleTapTimer>0){
            p->sprintAnalogDoubleTapTimer-=dt;
            if(p->sprintAnalogDoubleTapTimer<=0&&p->sprintAnalogCheckDoubleTap)p->sprintAnalogCheckDoubleTap=false;}
        if(p->sprintDigitalDoubleTapTimer>0){
            p->sprintDigitalDoubleTapTimer-=dt;
            if(p->sprintDigitalDoubleTapTimer<=0&&p->sprintDigitalCheckDoubleTap)p->sprintDigitalCheckDoubleTap=false;}
        if(!arg){
            if(p->sprintDigitalDoubleTapTimer>0&&!p->sprintDigitalCheckDoubleTap)p->sprintDigitalCheckDoubleTap=true;
            if(!room_ops(r)->sprint_analog_flick(room_ops(r)->ctx,&flick))return false;
            if(!flick&&p->sprintAnalogDoubleTapTimer>0&&!p->sprintAnalogCheckDoubleTap)p->sprintAnalogCheckDoubleTap=true;}
        *out=true;return true;
    }
    if(v==MARVEL_PLAYER_SPRINT_START){
        bool flick;Player*p=&b->player;MarvelSourceDirection analog,digital;float duration;
        if(!room_ops(r)->sprint_raw_direction||!room_ops(r)->sprint_raw_direction(room_ops(r)->ctx,b,true,true,&analog)||
           !room_ops(r)->sprint_analog_flick||!room_ops(r)->sprint_analog_flick(room_ops(r)->ctx,&flick)||
           !isfinite(analog.x)||!isfinite(analog.y))return false;
        if(fabsf(analog.x)>fabsf(analog.y)){
            if(!marvel_stage01_first_live_settings_read(&r->first_settings,flick?"SprintAnalogFlickTime":"SprintAnalogDoubleTapTime",&duration))return false;
            if(flick)p->sprintAnalogFlickTimer=duration;else p->sprintAnalogDoubleTapTimer=duration;
            p->sprintDir=analog.x>0?1:-1;
        }
        if(!room_ops(r)->sprint_raw_direction(room_ops(r)->ctx,b,false,true,&digital)||!isfinite(digital.x)||!isfinite(digital.y))return false;
        if(fabsf(digital.x)>fabsf(digital.y)){
            if(!marvel_stage01_first_live_settings_read(&r->first_settings,"SprintDigitalDoubleTapTime",&duration))return false;
            p->sprintDigitalDoubleTapTimer=duration;p->sprintDir=digital.x>0?1:-1;}
        *out=true;return true;
    }
    if(v==MARVEL_PLAYER_DO_SPRINT_CHECK){
        bool auth,flick,trigger=false,grounded;Player*p=&b->player;
        if(!authority(r,b,&auth))return false;
        *out=false;if(!auth)return true;
        if(p->roomExit)return room_ops(r)->locomotion_visit&&room_ops(r)->locomotion_visit(room_ops(r)->ctx,b,v,dt,arg,d,out);
        if(arg){
            MarvelSourceDirection digital,analog;
            if(!room_ops(r)->sprint_raw_direction||!room_ops(r)->sprint_raw_direction(room_ops(r)->ctx,b,false,false,&digital)||
               !room_ops(r)->sprint_raw_direction(room_ops(r)->ctx,b,true,false,&analog)||
               !isfinite(digital.x)||!isfinite(digital.y)||!isfinite(analog.x)||!isfinite(analog.y))return false;
            float ds=(digital.x>0)-(digital.x<0),as=(analog.x>0)-(analog.x<0);
            trigger=(p->sprintDigitalCheckDoubleTap&&p->sprintDigitalDoubleTapTimer>0&&ds==p->sprintDir&&fabsf(digital.x)>fabsf(digital.y))||
                (p->sprintAnalogCheckDoubleTap&&p->sprintAnalogDoubleTapTimer>0&&as==p->sprintDir&&fabsf(analog.x)>fabsf(analog.y));
        }else{
            if(!room_ops(r)->sprint_analog_flick||!room_ops(r)->sprint_analog_flick(room_ops(r)->ctx,&flick))return false;
            trigger=flick&&p->sprintAnalogFlickTimer>0;
        }
        if(!trigger)return true;
        if(!marvel_stage01_common_actor_is_on_ground(&b->common,&grounded))return false;
        if(grounded){if(!marvel_stage01_native_body_change_state(b,7))return false;*out=true;}
        return true;
    }
    if(v==MARVEL_PLAYER_CHECK_HEAVY){
        bool auth,heavy;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
        if(!e||!authority(r,b,&auth))return false;
        *out=false;if(!auth)return true;
        if(e->waiting_to_release_heavy_input){
            MarvelSourceDirection current,initial=e->initial_heavy_input_direction;
            if(!direction(r,b,&current))return false;
            if((!current.x&&!current.y)||
               (fabsf(initial.y)>=fabsf(initial.x)&&fabsf(current.y)<fabsf(current.x))||
               (fabsf(initial.x)>=fabsf(initial.y)&&fabsf(current.x)<fabsf(current.y)))
                e->waiting_to_release_heavy_input=false;
        }
        if(e->waiting_to_release_heavy_input)return true;
        if(!predicate(r,b,MARVEL_PLAYER_HEAVY_ATTACK,&heavy))return false;
        if(!heavy)return true; /* source pure attack-phase prefix, no reached side effects */
        /* Actual positive heavy attack still requires original attack
         * phase/damage HasHit, exact StartAttack and native typed state. */
    }
    return room_ops(r)->locomotion_visit&&room_ops(r)->locomotion_visit(room_ops(r)->ctx,b,v,dt,arg,d,out);
}
static bool late_owns(void*u,MarvelStage01BodyClass t,unsigned s)
{MarvelSourceHeroRuntime*r=u;return room_ops(r)->owns_late_state&&room_ops(r)->owns_late_state(room_ops(r)->ctx,t,s);}
static bool late_state(void*u,MarvelStage01DetachedBody*b,Scene*s,uint8_t st,int step,float dt)
{MarvelSourceHeroRuntime*r=u;return body(r,b)&&room_ops(r)->source_late_state&&room_ops(r)->source_late_state(room_ops(r)->ctx,b,s,st,step,dt);}
static bool external_visit(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,Scene*s,MarvelStage01BodyActorVisit visit,float dt,SceneObject*sender,int msg,const void*param)
{return room_ops(r)->source_actor_visit&&room_ops(r)->source_actor_visit(room_ops(r)->ctx,b,s,visit,dt,sender,msg,param);}
typedef struct HeroVisibilityCamera {MarvelSourceHeroRuntime*r;MarvelStage01DetachedBody*b;} HeroVisibilityCamera;
static bool hero_visible_rect(void*u,const Scene*s,Rect rect,bool*out)
{
    HeroVisibilityCamera*c=u;
    return c&&c->b->player.c.scene==s&&room_ops(c->r)->scene_visible_rect&&
        room_ops(c->r)->scene_visible_rect(room_ops(c->r)->ctx,c->b,rect,out);
}
static bool recompute_visibility(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b)
{
    HeroVisibilityCamera camera={r,b};
    return marvel_stage01_common_runtime_visibility(&r->product->common,&b->player.c,&camera,hero_visible_rect);
}
typedef struct SourceTickSettingsSink {MarvelSourceHeroTickSettings t;unsigned mask;} SourceTickSettingsSink;
static bool tick_setting(void*u,const MarvelCookedGlobalField*f)
{
    SourceTickSettingsSink*s=u;if(f->list||strcmp(f->owner,"GameSettings"))return true;
    unsigned bit=0;float*fv=NULL;int32_t*iv=NULL;
    if(!strcmp(f->name,"EnergyRegenInterval")){bit=1;fv=&s->t.energy_regen_interval;}
    else if(!strcmp(f->name,"EnergyRegenCount")){bit=2;iv=&s->t.energy_regen_count;}
    else if(!strcmp(f->name,"EnergyRegenConcentrationMultiplier")){bit=4;iv=&s->t.energy_concentration_multiplier;}
    else if(!strcmp(f->name,"VampireHPLossTickTime")){bit=8;fv=&s->t.vampire_loss_interval;}
    else if(!strcmp(f->name,"VampireHPLoss")){bit=16;iv=&s->t.vampire_hp_loss;}
    else if(!strcmp(f->name,"ShowPlayerIdDoubleTapTimer")){bit=32;fv=&s->t.show_id_doubletap;}
    else if(!strcmp(f->name,"EnergyPerBar")){bit=64;iv=&s->t.energy_per_bar;}
    else if(!strcmp(f->name,"SlowedMovementSpeedFactor")){bit=128;fv=&s->t.slowed_movement_factor;}
    else return true;
    if((s->mask&bit)||f->width!=1||(fv&&(f->kind!=MARVEL_GLOBAL_F32||!isfinite(f->u.floats[0])))||
       (iv&&f->kind!=MARVEL_GLOBAL_I32))return false;
    if(fv)*fv=f->u.floats[0];else *iv=f->u.ints[0];s->mask|=bit;return true;
}
bool marvel_source_hero_tick_settings_decode(MarvelCookedBytes game,MarvelSourceHeroTickSettings*out)
{
    SourceTickSettingsSink s={0};MarvelCookedGameSettingsOps o={.ctx=&s,.field=tick_setting};
    if(!out||marvel_cooked_game_settings_read(game,&o,NULL,NULL)!=MARVEL_GAME_SETTINGS_OK||s.mask!=255)return false;
    *out=s.t;return true;
}
static bool source_alive(MarvelStage01DetachedBody*b,bool*out)
{
    int32_t hp=b->player.c.hp,max=b->player.c.maxHP;
    if(b->fixed_health.installed&&!marvel_stage01_first_live_health_read(b,&hp,&max))return false;
    *out=hp>0;return true;
}
static bool tick_early(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,MarvelSourceHeroRuntimeEntry*e,float dt)
{
    Player*p=&b->player;Character*c=&p->c;bool auth,alive;
    if(!marvel_source_hero_trail_tick(&e->trail,dt))return false;
    if(p->roomExit){
        if(p->roomExitStartTimer>0)p->roomExitStartTimer-=dt;
        c->collideWithBoundaryX=false;c->ignoreWalls=true;
    }
    if(!authority(r,b,&auth)||!source_alive(b,&alive))return false;
    const Vec3 cam=c->col.camera,world=c->col.correction;
    bool crushed=auth&&alive&&(
      (fabsf(cam.x)>4&&fabsf(world.x)>4&&((cam.x>0)!=(world.x>0)))||
      (fabsf(cam.y)>4&&fabsf(world.y)>4&&((cam.y>0)!=(world.y>0)))||
      (!p->spawnDroppingIn&&fabsf(cam.x)>r->product->common.settings.engine_typed.logical_resolution[0]*.5f));
    if(crushed){
        p->crushedTimer+=dt;
        if(p->crushedTimer>1){
            if(!external_visit(r,b,c->scene,MARVEL_NATIVE_BODY_SOURCE_CRUSH_TELEPORT,dt,NULL,0,NULL))return false;
            c->col.camera=c->col.correction=(Vec3){0,0,0};
            if(!marvel_stage01_native_body_change_state(b,9))return false;
            p->crushedTimer=0;}
    }else p->crushedTimer=0;
    return true;
}
static bool fly_double_tap(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,MarvelSourceHeroRuntimeEntry*e,float dt)
{
    uint64_t controller;bool y;
    if(!player_controller(r,b,&controller))return false;
    if(!controller)return true;
    if(!player_action(r,b,MARVEL_SOURCE_BUFFER_JUMP,true,true,&y))return false;
    if(y)e->fly_double_tap[0]=0;
    else if(e->fly_double_tap[0]<FLT_MAX){
        if(!player_action(r,b,MARVEL_SOURCE_BUFFER_JUMP,false,true,&y))return false;
        if(y)e->fly_double_tap[0]+=dt;
        else {e->fly_double_tap[1]=e->fly_double_tap[0];e->fly_double_tap[0]=FLT_MAX;}
    }
    if(e->fly_double_tap[1]<FLT_MAX)e->fly_double_tap[1]+=dt;
    return true;
}
static bool custom(MarvelSourceHeroRuntime*r,int32_t id,bool*out)
{return room_ops(r)->custom_config_active&&room_ops(r)->custom_config_active(room_ops(r)->ctx,id,out);}
static bool health_tick(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,float dt)
{
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);bool vampire,disabled;
    if(!e||!e->health_source||!custom(r,9,&vampire))return false;
    MarvelSourceHero*h=e->health_source;
    if(vampire){
        if(h->hp>1){e->vampire_consumption+=dt;
            if(e->vampire_consumption>=r->tick_settings.vampire_loss_interval){
                e->vampire_consumption=0;int32_t hp=h->hp-r->tick_settings.vampire_hp_loss;
                if(!marvel_stage01_first_live_health_set_hp(b,hp<1?1:hp))return false;}}
        return true;
    }
    if(!custom(r,8,&disabled))return false;
    if(disabled||h->hp<=0||h->hp_to_recover<=h->hp)return true;
    int32_t diff;if(!read_difficulty(r,&diff)||diff<0||diff>2)return false;
    MarvelCookedDifficultyF32 delays=r->product->common.settings.common.hp_refill_tick_time;
    float delay=diff==0?delays.easy:diff==1?delays.normal:delays.hard;
    e->health_delay_refill+=dt;
    if(e->health_delay_refill>=delay){
        int32_t old=h->hp;e->health_delay_refill=0;
        if(!marvel_stage01_first_live_health_set_hp(b,old+1))return false;
        if(h->hp>old&&!external_visit(r,b,b->player.c.scene,MARVEL_NATIVE_BODY_SOURCE_HP_RECOVERED,dt,NULL,0,NULL))return false;}
    return true;
}
static bool source_regen(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,float dt)
{
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);bool no_regen,concentration,auth;
    if(!e||!e->health_source||!custom(r,5,&no_regen))return false;
    const MarvelCookedRoleField*f=body_field(b,"Character","EnableHealthRegen");
    if(!f||f->kind!=MARVEL_ROLE_BOOL)return false;
    bool health_regen=f->value.flag;
    MarvelSourceHero*h=e->health_source;
    if(!no_regen||health_regen){
        float interval=r->tick_settings.energy_regen_interval;
        h->energy_regen_timer+=dt;
        if(health_regen){
            f=body_field(b,"Character","HealthRegenInterval");
            if(!f||f->kind!=MARVEL_ROLE_F32)return false;
            interval=f->value.floatv[0];}
        if(h->energy_regen_timer>=interval){
            int32_t amount=r->tick_settings.energy_regen_count,energy;
            if(health_regen){
                f=body_field(b,"Character","HealthRegenAmount");
                if(!f||f->kind!=MARVEL_ROLE_I32)return false;
                amount=f->value.intv[0];
            }else{
                /* Both actual supported source classes inherit same
                 * base EnergyRegenCount; source Duo getter requires sibling. */
                MarvelStage01DetachedBody*other;
                if(!source_secondary(r,b,&other)||!other)return false;}
            if(!custom(r,2,&concentration)||!source_energy(r,b,&energy))return false;
            int64_t sum=(int64_t)energy+(int64_t)amount*(concentration?r->tick_settings.energy_concentration_multiplier:1);
            h->energy=sum<0?0:sum>h->max_energy?h->max_energy:(int32_t)sum;h->energy_regen_timer=0;}
    }
    if(!authority(r,b,&auth))return false;
    if(auth&&h->ammo!=h->max_ammo&&b->player.c.state!=15){
        h->ammo_refill_cooldown-=dt;
        if(h->ammo_refill_cooldown<=0){
            h->ammo=h->max_ammo;
            if(!external_visit(r,b,b->player.c.scene,MARVEL_NATIVE_BODY_SOURCE_AMMO_REFILLED,dt,NULL,42,h))return false;}
    }
    return true;
}
static bool source_climb(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,float dt)
{
    Player*p=&b->player;Character*c=&p->c;
    p->climbOutRepositionDelay-=dt;
    if(p->climbOutRepositionDelay>0)return true;
    const CollisionMap*m=c->scene?c->scene->map:NULL;
    if(!m||!r->registry||r->registry->room->prepared.native_scene!=c->scene)return false;
    Vec3 v=c->obj.pos;
    /* Native map point query was verified against every actual source
     * Stage01 cell. Scope only finite supported physical map coords. */
    if(!isfinite(v.x)||!isfinite(v.y))return false;
    uint16_t flags=0;int16_t z=physicsHeightAt(m,v.x,v.y,&flags);
    if(flags==256){
        v.z=z>0?z:0;p->climbOutPos=v;
        MarvelStage01DetachedBody*other;
        if(!source_secondary(r,b,&other))return false;
        if(other)other->player.climbOutPos=v;}
    p->climbOutRepositionDelay=.1f;return true;
}
static bool tick_player(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,MarvelSourceHeroRuntimeEntry*e,float dt)
{
    Character*c=&b->player.c;Player*p=&b->player;bool active,control,alive,ready,config,auth,camera,beat;
    Rect zone;
    const MarvelStage01CharacterInfo*ci;
    if(!char_info(r,b,&ci)||!ci||!e->health_source||!source_alive(b,&alive))return false;
    if(e->in_combat_timer>0)e->in_combat_timer-=dt;
    const MarvelCookedRoleField*f=marvel_stage01_character_info_field(ci,"Flying");
    if(!f||f->kind!=MARVEL_ROLE_BOOL)return false;
    if(f->value.flag&&b->source_is_flying&&b->action_back_buffers[3]>0){
        b->action_back_buffers[3]=0;
        if(!external_visit(r,b,c->scene,MARVEL_NATIVE_BODY_SOURCE_TOGGLE_FLYING,dt,NULL,0,NULL))return false;}
    if(!fly_double_tap(r,b,e,dt))return false;
    if(alive){
        if(!custom(r,9,&config))return false;
        if((e->in_combat_timer>0||(config&&!b->source_current_cutscene&&!p->roomExit))&&!health_tick(r,b,dt))return false;
        MarvelStage01DetachedBody*other;
        if(!source_secondary(r,b,&other))return false;
        if(other&&!other->player.c.obj.active&&!config&&!health_tick(r,other,dt))return false;
        if(!source_control(r,b,&active,&control))return false;
        if(control){
            if(!source_hero_ready(r,b,&ready))return false;
            if(ready&&b->action_back_buffers[5]>0&&
               !external_visit(r,b,c->scene,MARVEL_NATIVE_BODY_SOURCE_TEAM_PASSIVE,dt,NULL,0,NULL))return false;}
        if(!source_regen(r,b,dt)||(other&&!other->player.c.obj.active&&!source_regen(r,other,dt)))return false;
        if(!source_control(r,b,&active,&control))return false;
        if(control&&c->state!=39&&!source_climb(r,b,dt))return false;
    }
    b->source_time_since_attack+=dt;b->source_hero_swap_cancel_window-=dt;
    if(e->team_swap_timer>0)e->team_swap_timer-=dt;else if(e->team_swap_target)e->team_swap_target=NULL;
    if(!room_ops(r)->current_camera_zone||!room_ops(r)->current_camera_zone(room_ops(r)->ctx,c->scene,&camera,&beat,&zone))return false;
    if(camera&&beat){
        bool clear=c->state==38||c->state==1||c->state==39||
            ((c->state==9||c->state==30)&&c->obj.pos.z<0&&c->speed.z<0)||p->roomExit;
        if(clear)c->collisionMask&=(uint16_t)~1024u;else c->collisionMask|=1024u;
    }
    if(!source_update_buffers(r,b,dt)||!b->hero_components||
       !marvel_source_combat_ring_tick(&b->hero_components->ring,dt,camera,zone))return false;
    e->bot_direction=(MarvelSourceDirection){0,0};
    if(!authority(r,b,&auth))return false;
    if(auth&&alive){
        int32_t cheat;float duration;
        if(!room_ops(r)->cheat_value||!room_ops(r)->cheat_value(room_ops(r)->ctx,34,&cheat))return false;
        if(cheat==2||cheat==3){
            if(!marvel_stage01_first_live_settings_read(&r->first_settings,"InputBackBufferDuration",&duration))return false;
            if(cheat==2&&b->action_back_buffers[0]<=0)b->action_back_buffers[0]=duration;
            if(cheat==3&&b->action_back_buffers[1]<=-3)b->action_back_buffers[1]=duration;
        }else if(cheat){
            e->bot_direction=(MarvelSourceDirection){1,0};
            if(c->col.camera.y==0&&c->col.correction.x!=0)e->bot_direction.y=1;
        }
    }
    return true;
}
static bool tick_after_common(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,MarvelSourceHeroRuntimeEntry*e,float dt)
{
    Player*p=&b->player;Character*c=&p->c;bool active,control,alive,grounded,edge;uint64_t controller;
    if(p->isInGrabRecovery){
        p->grabRecoveryTimer-=dt;
        if(p->grabRecoveryTimer<0&&!external_visit(r,b,c->scene,MARVEL_NATIVE_BODY_SOURCE_STOP_GRAB_RECOVERY,dt,NULL,0,NULL))return false;}
    if(b->player_info&&!b->source_current_cutscene){
        MarvelSourcePlayer*source=marvel_source_player(r->roster.players,b->player_info);
        if(!source)return false;
        if(source->combo_points_expiration_timer>0){
            source->combo_points_expiration_timer-=dt;
            if(source->combo_points_expiration_timer<=0&&source->combo_points!=0&&
               !external_visit(r,b,c->scene,MARVEL_NATIVE_BODY_SOURCE_COMBO_ZERO,dt,NULL,0,source))return false;}}

    if(b->last_show_player_id_time<10)b->last_show_player_id_time+=dt;
    if(!source_control(r,b,&active,&control)||!source_alive(b,&alive))return false;
    if(control){
        if(e->spawn_id_show_timer<2)e->spawn_id_show_timer+=dt;
        if(!player_controller(r,b,&controller))return false;
        if(controller){
            if(!player_action(r,b,MARVEL_SOURCE_BUFFER_SHOW_PLAYER_ID,true,true,&edge))return false;
            if(edge){
                int all=b->last_show_player_id_time<=r->tick_settings.show_id_doubletap;
                if(!external_visit(r,b,c->scene,MARVEL_NATIVE_BODY_SOURCE_SHOW_PLAYER_ID,dt,NULL,all,NULL))return false;
                b->last_show_player_id_time=0;}}
    }
    if(!marvel_stage01_common_actor_is_on_ground(&b->common,&grounded))return false;
    if(grounded&&alive&&c->state!=38){
        if(b->source_current_cutscene&&c->state!=1&&active){if(!marvel_stage01_native_body_change_state(b,1))return false;}
        else if(p->shouldCelebrate&&!marvel_stage01_native_body_change_state(b,2))return false;
        p->isDoubleJump=false;}
    /* Original RigidBody.PreviousDisplacement = Position-PreviousPosition.
     * Native physics leaves the physical body position pending until
     * Actor2d.PostTick. Use actual pending body and native previousPos. */
    if(grounded&&c->obj.visibleOnScreen&&p->spawnDroppingIn){
        const Vec3 pos=c->hasPendingBodyPos?c->pendingBodyPos:b->common.body_position;
        if(fabsf(pos.z-c->previousPos.z)<16)p->spawnDroppingIn=false;
    }
    return true;
}
static bool source_ammo(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,int32_t*out)
{
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);bool cheat;
    if(!e||!e->health_source||!out||!room_ops(r)->cheat_active||!room_ops(r)->cheat_active(room_ops(r)->ctx,37,&cheat))return false;
    *out=cheat?e->health_source->max_ammo:e->health_source->ammo;return true;
}
static bool player_post_tick(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,MarvelSourceHeroRuntimeEntry*e,float dt)
{
    Character*c=&b->player.c;MarvelCommonContext cx;bool active,control;int32_t energy,ammo;
    if(!context(r,&cx)||!cx.active_scene||cx.active_scene!=c->scene)return false;
    if(cx.active_scene->freezeFrameDuration>0)return true;
    if(b->player_info&&!swapped(r,b->player_info,false))return false;
    if(b->player.specialActivationFreezeFramePending){
        if(!external_visit(r,b,c->scene,MARVEL_NATIVE_BODY_SOURCE_SPECIAL_FREEZE,dt,NULL,0,NULL))return false;
    }else if(e->special_held||e->special_released||e->special_ready_for_teamup){
        if(!external_visit(r,b,c->scene,MARVEL_NATIVE_BODY_SOURCE_SPECIAL_HOLD,dt,NULL,0,NULL))return false;
    }else if(b->special_hud.visible)b->special_hud.visible=false;
    if(!source_control(r,b,&active,&control))return false;
    if(active&&(c->state==11||c->state==12||c->state==15||c->state==16||c->state==18||c->state==19||c->state==37)){
        const char*idle=marvel_stage01_first_live_idle_anim(c),*current=animatorName(&c->anim);
        if(!idle||!current)return false;
        if(!strcmp(idle,current)&&!marvel_stage01_native_body_change_state(b,5))return false;
    }
    if(!b->player_info)return true; /* no source PlayerInfo effect */
    if(!source_energy(r,b,&energy)||!source_ammo(r,b,&ammo))return false;
    if(b->old_energy!=energy){
        int32_t bar=r->tick_settings.energy_per_bar;if(bar<1)bar=1;
        if(b->old_energy>=0&&energy/bar>b->old_energy/bar&&
            !external_visit(r,b,c->scene,MARVEL_NATIVE_BODY_SOURCE_ENERGY_GAIN_FX,dt,NULL,0,NULL))return false;
        b->old_energy=energy;
    }
    /* Original RefreshAmmo returns immediately when PlayerInfo is nonnull
     * (verified #9575); preserve even odd original behavior. */
    (void)ammo;
    return true;
}
static bool subtype_tick(MarvelSourceHeroRuntime*r,MarvelStage01DetachedBody*b,MarvelSourceHeroRuntimeEntry*e,float dt)
{
    if(!b->has_web){
        if(b->nova_force_time_remaining>0){
            b->nova_force_time_remaining-=dt;
            if(b->nova_force_time_remaining<=0&&!external_visit(r,b,b->player.c.scene,MARVEL_NATIVE_BODY_SOURCE_NOVA_PASSIVE_CONSUME,dt,NULL,1,NULL))return false;}
        return true;
    }
    e->web.swing.cooldown-=dt;
    if(e->web.swing.kick_count&&e->web.swing.character){
        bool grounded;if(!marvel_stage01_common_actor_is_on_ground(&b->common,&grounded))return false;
        if(grounded)e->web.swing.kick_count=0;}
    animatorTick(&b->web_tip,dt);
    if(b->player.c.freezeTimer<=0&&e->web_pull_break_type&&
       !external_visit(r,b,b->player.c.scene,MARVEL_NATIVE_BODY_SOURCE_WEB_PULL_BREAK,dt,NULL,0,NULL))return false;
    return true;
}
static bool actor_visit(void*u,MarvelStage01DetachedBody*b,Scene*s,MarvelStage01BodyActorVisit visit,float dt,SceneObject*sender,int msg,const void*param)
{
    MarvelSourceHeroRuntime*r=u;MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);Player*p=&b->player;Character*c=&p->c;
    if(!e)return false;
    if(visit!=MARVEL_NATIVE_BODY_UNINIT&&!actor_live(r,b))return false;
    switch(visit){
    case MARVEL_NATIVE_BODY_RESET_BEFORE_PLAYER_ANIMS:
        if(!marvel_source_hero_trail_reset(&e->trail))return false;
        e->leaving=false;p->crushedTimer=0;p->roomExit=NULL;p->roomExitStartTimer=0;
        p->isDoubleJump=p->isSprintJump=p->isSuperJump=c->wasStateInterrupted=false;b->source_is_flying=false;
        p->fallInHoleDamage=p->attackMovementState=0;p->forceHeavyAttackFullyCharged=false;
        b->source_state_before_deactivated=255;b->source_time_since_attack=r->product->common.settings.swap_link_window;
        b->source_hero_swap_attacked=false;b->source_hero_swap_cancel_window=0;e->previous_speed=(Vec3){0,0,0};
        p->sprintAnalogFlickTimer=p->sprintAnalogDoubleTapTimer=p->sprintDigitalDoubleTapTimer=p->sprintDir=0;
        p->sprintAnalogCheckDoubleTap=p->sprintDigitalCheckDoubleTap=false;
        /* Original Player.Reset exact direct source fields and actual
         * embedded DoubleTapTrackAction(PlayerJump). Both timers FLT_MAX. */
        e->current_team_swap_settings=NULL;e->current_flying_z_offset=0;
        e->fly_double_tap[0]=e->fly_double_tap[1]=FLT_MAX;
        e->heavy_swing_fully_charged=false;e->block_start_timer=0;
        return true;
    case MARVEL_NATIVE_BODY_RESET_GRAB_DETECTION:{
        const MarvelNativeAttackOwner*a=marvel_attack_fx_runtime_attack_owner(r->product->common.fx);
        const AttackStats*row=NULL;size_t ordinal=SIZE_MAX;
        static const uint8_t key[]="PlayerGrabDetection";
        /* Materializer just executed actual AttackList.GetAttack/Init and
         * passed its exact native row. Peek confirms same source lineage
         * without replaying the source getter effects. Original
         * DamageInfoEx zero-damage branch has no dynamic bonus call. */
        if(!param||!a||!r->damage_counter||!r->damage_process_generation||
           !marvel_native_attack_owner_peek_named(a,(MarvelCookedBytes){key,sizeof key-1},&ordinal,&row)||
           row!=param||!marvel_grab_detection_damage_generate(&e->grab_detection,a,ordinal,row,&b->player.c.obj,
               r->damage_counter,r->damage_process_generation))return false;
        b->common.source_grab_detection_damage=&e->grab_detection;return true;}
    case MARVEL_NATIVE_BODY_RESET_BEFORE_COMBAT_RING:
        e->team_swap_target=NULL;e->team_swap_timer=0;return true; /* original setter #9435(null) */
    case MARVEL_NATIVE_BODY_RESET_AFTER_PLAYER_ANIMS:
        p->lastMovementFlip=c->obj.flipped;p->cutsceneCollisionsEnabled=true;
        if(c->state==MARVEL_NATIVE_SOURCE_CUTSCENE&&!c->bodyEnabled&&
            !marvel_stage01_common_actor_set_body_enabled(&b->common,true))return false;
        b->source_hidden_by_cinematic=false;p->grabAbortTarget=NULL;p->isInGrabRecovery=false;p->climbOutRepositionDelay=0;
        if(!cutscene_lock(r,b))return false;
        e->finish_celebration=false;p->shouldCelebrate=p->shouldCelebrateWithVO=false;p->specialSparkFX=NULL;
        p->specialActivationFreezeFramePending=p->specialActivationFreezeFrameActive=p->specialActivationCanHoldFrame=false;
        p->specialActivationFreezeFrameTimer=0;
        if(!room_ops(r)->add_camera_target||!room_ops(r)->add_camera_target(room_ops(r)->ctx,b))return false;
        c->collideWithBoundaryX=true;e->death_completed=e->special_held=e->special_was_held=e->special_released=false;
        if(!e->special_waiting_ids||!e->special_activated_ids)return false;
        e->special_waiting_count=0; /* original List.Clear; retained backing */
        e->special_hold_timer=0;e->special_ready_for_teamup=e->special_teamup_bonus=false;
        animatorReset(&b->special_hud);b->old_energy=b->old_ammo=-1;
        e->ammo_refresh_cooldown=e->dodge_time_elapsed=e->grab_reaction_button_timer=0;
        e->special_attack_instance_id=0; /* exact Source Player setter #9579 */
        return true;
    case MARVEL_NATIVE_BODY_LOAD:return true; /* source GameObject2d.Load #9456 ret, no scoped override */
    case MARVEL_NATIVE_BODY_JUSTSPAWN_BASE:
        if(!recompute_visibility(r,b))return false;
        e->spawn_id_show_timer=0;return true;
    case MARVEL_NATIVE_BODY_VISIBILITY:return recompute_visibility(r,b);
    case MARVEL_NATIVE_BODY_RESET_WEB_SWING:return marvel_source_web_swing_reset(&e->web);
    case MARVEL_NATIVE_BODY_RESET_WEB_ROPE_HIDE:return marvel_source_web_rope_hide(&e->web);
    case MARVEL_NATIVE_BODY_TICK_EARLY:return tick_early(r,b,e,dt);
    case MARVEL_NATIVE_BODY_TICK:return tick_player(r,b,e,dt);
    case MARVEL_NATIVE_BODY_TICK_AFTER_COMMON:return tick_after_common(r,b,e,dt);
    case MARVEL_NATIVE_BODY_SUBCLASS_TICK:return subtype_tick(r,b,e,dt);
    case MARVEL_NATIVE_BODY_POSTTICK:return player_post_tick(r,b,e,dt);
    case MARVEL_NATIVE_BODY_FREEZE_TICK:
        if(!source_update_buffers(r,b,dt))return false;
        if(p->specialActivationFreezeFramePending||p->specialActivationFreezeFrameActive||
           p->specialActivationCanHoldFrame)return external_visit(r,b,s,MARVEL_NATIVE_BODY_SOURCE_SPECIAL_FREEZE,dt,sender,msg,param);
        return true;
    case MARVEL_NATIVE_BODY_ADD_MESSAGE_LINKS:
        /* Exact common actor AddMessageLinks via actual source runtime,
         * not native stock object message list. */
        return b->common.animated.ops&&b->common.animated.ops->visit&&
            b->common.animated.ops->visit(b->common.animated.ops->ctx,&b->common.animated,MARVEL_ANIM_ADD_MESSAGE_LINKS,0);
    case MARVEL_NATIVE_BODY_UNINIT:{
        if(!external_visit(r,b,s,visit,dt,sender,msg,param))return false;
        /* Actual owner has withdrawn native membership, pool and resource
         * uses before NativeBodyMaterializer calls this source Uninit. */
        if(e->registered||e->pending)return false;
        if(!marvel_stage01_common_runtime_retire_actor(&r->product->common,&b->player.c))return false;
        marvel_source_web_components_release(&e->web);
        marvel_native_hero_subclass_release(&e->subclass);
        free(e->special_waiting_ids);free(e->special_activated_ids);
        memset(e,0,sizeof *e);return true;}
    default:return external_visit(r,b,s,visit,dt,sender,msg,param);
    }
}
static bool comp_visit(void*u,MarvelStage01DetachedBody*b,const void*p,MarvelStage01CommonComponentPhase phase,float dt)
{MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(u,b);return e&&marvel_source_web_component_visit(&e->web,p,phase,dt);}
static bool comp_pause(void*u,MarvelStage01DetachedBody*b,bool paused)
{MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(u,b);return e&&marvel_source_web_component_pause(&e->web,paused);}
static bool owns_detached_catalog(void*u)
{
    MarvelSourceHeroRuntime*r=u;
    /* Read-only actual CharacterManager source catalog and original global
     * content survive worker completion. No selected roster or scene. */
    return r&&r->prepared&&!r->failed&&r->catalog_only_origin&&!r->roster.players&&!r->first_ops.character_owner&&
        r->product&&r->product->pre_context&&!r->product->class_only&&!r->registry&&!r->product->room&&!r->product->active&&
        r->canonical_catalog&&r->canonical_catalog->sealed&&!r->canonical_catalog->failed&&
        r->owns_canonical_catalog&&r->owns_canonical_catalog(r->catalog_ctx,r->canonical_catalog)&&
        marvel_stage01_product_common_owns_globals(r->product,r->product->pre_engine,r->product->pre_game,r->product->source_generation);
}
static bool guid_next_serial(void*u,uint64_t*out)
{
    MarvelSourceHeroRuntime*r=u;
    return r&&r->prepared&&!r->failed&&r->bodies&&r->bodies->next_allocation_serial&&
       r->bodies->next_allocation_serial(r->bodies->serial_ctx,out);
}
static bool prepare_runtime(MarvelSourceHeroRuntime*r,MarvelStage01ProductCommonOwner*p,
    MarvelStage01NativeBodyOwner*b,MarvelStage01SourceRegistry*registry,MarvelSourcePlayerManager*players,
    const MarvelSourceCharacterCatalog*catalog,void*catalog_ctx,bool(*owns_catalog)(void*,const MarvelSourceCharacterCatalog*),
    const MarvelSourceHeroRuntimeHooks*h,MarvelSourceHeroRuntimeEntry*entries,size_t capacity,uint64_t*serial)
{
    if(!r||r->prepared||!p||!p->prepared||!b||(!registry&&!p->pre_context&&!marvel_stage01_product_common_class_only_live(p))||
       !catalog||!catalog->sealed||catalog->failed||!h||!h->guid_exists_elsewhere||!entries||!capacity||!serial||
       (players?(players->failed||players->catalog!=catalog):(!p->pre_context||p->class_only||registry||!catalog_ctx||
        !owns_catalog||!owns_catalog(catalog_ctx,catalog)||catalog->count!=15)))return false;
    memset(entries,0,capacity*sizeof *entries);
    *r=(MarvelSourceHeroRuntime){.product=p,.bodies=b,.registry=registry,.roster={players},.canonical_catalog=catalog,
        .catalog_ctx=catalog_ctx,.owns_canonical_catalog=owns_catalog,.catalog_only_origin=players==NULL,.hooks=h,
        .entries=entries,.capacity=capacity,.prepared=true};
    r->guid_owner=(MarvelSourceNewGuidOwner){p->source_generation,serial,r,marvel_source_hero_runtime_guid_exists,b->next_allocation_serial?guid_next_serial:NULL};
    if(!marvel_stage01_first_live_settings_decode(p->common.settings.game,p->source_generation,&r->first_settings)||!marvel_source_hero_tick_settings_decode(p->common.settings.game,&r->tick_settings)){
        r->failed=true;return false;}
    r->initial_ops=(MarvelHeroInitialOps){.ctx=r,.read_difficulty=read_difficulty,.read_editor=editor,
        .read_active_scene=active_scene,.init_original_swap_trail=trail_init};
    r->body_ops=(MarvelStage01NativeBodySourceOps){.ctx=r,.owns_original_dispatch=owns_dispatch,.character_dispatch=&hero_dispatch,
        .implements_source_state=late_owns,.run_original_state=late_state,.init_visit=init_visit,.read_ctor_values=ctor_values,
        .actor_visit=actor_visit,.component_visit=comp_visit,.component_pause=comp_pause,
        .unregister_original=unregister_scene,.register_original=register_scene,
        .unlink_all_original_messages=unlink,.clear_original_creator=creator,.read_local_datetime_ticks=date,
        .has_active_collision_manager=collision,.invalidate_original_game_object=invalidate,.invalidate_original_rigid_body=invalidate_body,
        .cleanup_original_linked_children=cleanup,.reset_original_prediction=reset_prediction,.read_original_authority=authority,
        .read_original_editor=editor,.detect_original_cutscene_lock=cutscene_lock,.set_original_force_network_sync=force_sync,
        .read_actual_fixed_hero_ref=fixed,.read_actual_hero_character=selected,.read_actual_hero_palette=palette,
        .read_actual_hero_limit=limit,.read_original_player_id=player_id,.set_original_just_swapped=swapped,.play_original_spawn_sound=source_spawn_sound,
        .owns_safe_uninit=safe_uninit,.clear_original_player_references=clear_refs,.report_product_failure=fault};
    r->first_ops=(MarvelStage01NativeFirstLiveOps){.ctx=r,.character_owner=players?&players->characters:NULL,.owns_detached_catalog=owns_detached_catalog,.read_character_info=char_info,
        .read_attack_owner=attack_owner,.read_fixed_hero=fixed,.read_hero_hp=read_hp,.read_hero_max_hp=read_max,
        .write_hero_hp=write_hp,.write_hero_max_hp=write_max,.read_stage_present=stage_present,.read_stage_prologue=stage_prologue,
        .install_damage_taker_health=install_health,.owns_damage_taker_health=owns_health,.read_camera_horizontal_direction=camera_horizontal,
        .settings=&r->first_settings,.owns_original_settings=settings,.set_flipped=flipped,.read_status_slow=status_slow,
        .show_slow_effect=show_slow,.stop_hero_swap_trail=stop_trail,.read_current_hero_index=current_index,
        .predicate=predicate,.visit=locomotion,.read_direction=direction,.update_flying_movement=flying,
        .read_sprint_direction=sprint_direction,.read_movement_factor=movement_factor,.read_reached_init_named_attack=r->catalog_only_origin?reached_init_named_attack:NULL};
    return true;
}

bool marvel_source_hero_runtime_prepare(MarvelSourceHeroRuntime*r,MarvelStage01ProductCommonOwner*p,
    MarvelStage01NativeBodyOwner*b,MarvelStage01SourceRegistry*registry,MarvelSourcePlayerManager*players,
    const MarvelSourceHeroRuntimeHooks*h,MarvelSourceHeroRuntimeEntry*entries,size_t capacity,uint64_t*serial)
{
    return players&&prepare_runtime(r,p,b,registry,players,players->catalog,NULL,NULL,h,entries,capacity,serial);
}
bool marvel_source_hero_runtime_prepare_catalog(MarvelSourceHeroRuntime*r,MarvelStage01ProductCommonOwner*p,
    MarvelStage01NativeBodyOwner*b,const MarvelSourceCharacterCatalog*c,void*u,bool(*owns)(void*,const MarvelSourceCharacterCatalog*),
    const MarvelSourceHeroRuntimeHooks*h,MarvelSourceHeroRuntimeEntry*entries,size_t capacity,uint64_t*serial)
{
    return prepare_runtime(r,p,b,NULL,NULL,c,u,owns,h,entries,capacity,serial)&&owns_detached_catalog(r);
}
static bool accepts_manager(const MarvelSourceHeroRuntime*r,const MarvelSourcePlayerManager*p,
    void*u,bool(*owns_initial)(void*,const MarvelSourcePlayerManager*))
{
    if(!r||!p||!owns_detached_catalog((void*)r)||p->failed||p->class_empty_only||!p->id||
       p->catalog!=r->canonical_catalog||!p->ops||!p->ops->owns_catalog||!p->ops->owns_catalog(p->ops->ctx,p->catalog))return false;
    if(p->count||p->last_join){
       /* Actual initial logical participant may be created by original
        * UpdatePlatform before worker FinishInit; no selected HeroInfo
        * and no physical source Player association. Same real manager
        * and independent source join proof must both be current. */
       if(!owns_initial||!marvel_source_players_owns_unselected(p,p->id)||!owns_initial(u,p))return false;
    }else if(!marvel_source_players_owns_constructor(p,p->id,true))return false;
    size_t actual=0;
    for(size_t i=0;i<r->capacity;i++){
        const MarvelSourceHeroRuntimeEntry*e=r->entries+i;if(!e->allocated)continue;
        MarvelStage01DetachedBody*b=e->body,*found=NULL;
        if(!b||!e->subclass_initialized||e->registered||e->pending||e->allocation!=b->allocation_generation||b->player.c.scene||
           b->player.c.obj.active||!b->player.c.obj.disposed||b->player_info||b->fixed_hero||b->fixed_health.installed||
           b->phase!=MARVEL_NATIVE_BODY_READY||!marvel_stage01_native_materialized_body(r->bodies,&b->player,&found)||found!=b)return false;
        ++actual;
    }
    return actual==60;
}
bool marvel_source_hero_runtime_accepts_player_manager(const MarvelSourceHeroRuntime*r,const MarvelSourcePlayerManager*p)
{return accepts_manager(r,p,NULL,NULL);}
bool marvel_source_hero_runtime_accepts_initial_manager(const MarvelSourceHeroRuntime*r,const MarvelSourcePlayerManager*p,
    void*u,bool(*owns_initial)(void*,const MarvelSourcePlayerManager*))
{return accepts_manager(r,p,u,owns_initial);}
bool marvel_source_hero_runtime_attach_initial_manager(MarvelSourceHeroRuntime*r,MarvelSourcePlayerManager*p,
    void*u,bool(*owns_initial)(void*,const MarvelSourcePlayerManager*))
{
    if(!accepts_manager(r,p,u,owns_initial))return false;
    r->roster.players=p;r->first_ops.character_owner=&p->characters;
    return marvel_stage01_first_live_dispatch_ready(&r->first_ops);
}
bool marvel_source_hero_runtime_attach_player_manager(MarvelSourceHeroRuntime*r,MarvelSourcePlayerManager*p)
{return marvel_source_hero_runtime_attach_initial_manager(r,p,NULL,NULL);}

bool marvel_source_hero_runtime_bind_damage_counter(MarvelSourceHeroRuntime*r,MarvelOriginalDamageCounter*c,uint64_t process)
{
    if(!r||!r->prepared||r->failed||r->damage_counter||!c||!c->initialized||!process||
        c->process_generation!=process||(r->product->class_only&&!marvel_stage01_product_common_class_scene_live(r->product)))return false;
    r->damage_counter=c;r->damage_process_generation=process;return true;
}

bool marvel_source_hero_runtime_bind_product_room(MarvelSourceHeroRuntime*r,MarvelStage01SourceRegistry*x)
{
 if(!r||!r->prepared||r->failed||r->registry||!r->product||r->product->class_only||r->product->pre_context||!r->product->room||!r->roster.players||r->roster.players->catalog!=r->canonical_catalog||
    !x||!x->prepared||x->failed||x->class_proof||x->room!=r->product->room)return false;
 /* Same original persistent Player allocation table survives context/room entry. */
 for(size_t i=0;i<r->capacity;i++){
  MarvelSourceHeroRuntimeEntry*e=r->entries+i;if(!e->allocated)continue;
  if(!e->body||e->registered||e->pending||!e->subclass_initialized||!e->body->player.c.obj.disposed||e->body->player.c.scene)return false;
 }
 r->registry=x;return true;
}


bool marvel_source_hero_runtime_bind_product_room_hooks(MarvelSourceHeroRuntime*r,MarvelStage01SourceRegistry*x,const MarvelSourceHeroRuntimeHooks*h)
{
    if(!r||r->room_hooks||!r->catalog_only_origin||!h||!h->ctx||h==r->hooks||
       !h->add_camera_target||!h->read_camera_horizontal||!h->scene_visible_rect||
       !h->read_stage_prologue||!h->input_direction||!h->controller_action||!h->main_hud_paused||
       !h->sprint_raw_direction||!h->sprint_analog_flick||!h->current_camera_zone||
       !h->cheat_value||!h->cheat_active||!h->custom_config_active||
       !h->source_actor_visit||!h->play_original_spawn_sound)return false;
    if(!marvel_source_hero_runtime_bind_product_room(r,x))return false;
    r->room_hooks=h;return true;
}
