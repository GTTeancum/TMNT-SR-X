#include "marvel_stage01_common_runtime.h"
#include "marvel_source_gameobject_collision_cache.h"
#include "marvel_stage01_hero_initial_components.h"
#include <math.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

/* One entered original global product session, not a stock game singleton. */
static MarvelCookedBytes bytes(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool keyeq(MarvelCookedBytes a,const char*b){return b&&a.size==strlen(b)&&(!a.size||!memcmp(a.data,b,a.size));}
/* Native MANB retains canonical slash-only source paths. The exact
 * original cooked key normally uses backslashes; only separators are
 * equivalent, not spelling/case. Other original strings stay exact. */
static bool retained_path_eq(MarvelCookedBytes source,const char*canonical)
{
    if(!canonical||source.size!=strlen(canonical)||(source.size&&!source.data))return false;
    for(size_t i=0;i<source.size;i++)
        if((source.data[i]=='\\'?'/':source.data[i])!=(uint8_t)canonical[i])return false;
    return true;
}
static void common_diagnostic(const MarvelStage01CommonRuntimeActor*e,uint32_t stage)
{
    if(e&&e->hero&&e->hero->owner&&e->hero->owner->diagnostic_progress)
        e->hero->owner->diagnostic_progress[0]=stage;
}
static const MarvelCookedRoleField *field(const MarvelStage01CommonRuntimeActor *e,const char *owner,const char *name)
{
    const MarvelStage01CommonCharacterFields *s=e->eager?&e->eager->fields:&e->hero->common_fields;
    const MarvelCookedRoleField *found=NULL;
    if(!s->read)return NULL;
    for(size_t i=0;i<s->count;i++) {
        const MarvelCookedRoleField*f=s->read(s->ctx,i);
        if(!f)return NULL;
        if(!f->depth&&!strcmp(f->owner,owner)&&!strcmp(f->name,name)) {
            if(found)return NULL;
            found=f;
        }
    }
    return found;
}
static bool text(const MarvelStage01CommonRuntimeActor*e,const char*o,const char*k,MarvelCookedBytes*v)
{
    const MarvelCookedRoleField*f=field(e,o,k);
    if(!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1)return false;
    *v=f->value.text[0];return true;
}
static bool bool_field(const MarvelStage01CommonRuntimeActor*e,const char*k,bool*v)
{
    const MarvelCookedRoleField*f=field(e,"Character",k);
    if(!f||f->kind!=MARVEL_ROLE_BOOL)return false;
    *v=f->value.flag;return true;
}
static bool int_field(const MarvelStage01CommonRuntimeActor*e,const char*k,int32_t*v)
{
    const MarvelCookedRoleField*f=field(e,"Character",k);
    if(!f||f->kind!=MARVEL_ROLE_I32||f->width!=1)return false;
    *v=f->value.intv[0];return true;
}
static bool keycopy(MarvelCookedBytes s,char*out,size_t n)
{
    if(s.size>=n||(s.size&&(!s.data||memchr(s.data,0,s.size))))return false;
    if(s.size)memcpy(out,s.data,s.size);
    out[s.size]=0;return true;
}
static bool context(MarvelStage01CommonRuntime*r,MarvelCommonContext*c)
{
    if(!r||!r->prepared||r->failed||!r->ops->read_context||
        !r->ops->read_context(r->ops->ctx,c)||c->source_generation!=r->settings.source_generation)return false;
    if(c->active_scene&&(!r->room||r->room->scene!=c->active_scene||
        r->room->room_generation!=c->room_generation||r->room->failed))return false;
    return true;
}
static bool fail(MarvelStage01CommonRuntimeActor*e,const char*why)
{
    if(e&&!e->failed) {
        e->failed=true;
        if(e->runtime){e->runtime->failed=true;
            if(e->runtime->ops&&e->runtime->ops->fault)e->runtime->ops->fault(e->runtime->ops->ctx,
                e->character?&e->character->obj:NULL,why);}
    }
    return false;
}
static bool member(const MarvelStage01CommonRuntime*r,const MarvelStage01CommonRuntimeActor*e)
{
    if(!r||!r->actors||!e||!r->capacity||r->capacity>SIZE_MAX/sizeof(*e))return false;
    /* Structural membership of the exact actual allocated sidecar entry:
     * same address, alignment and registered slot. No source identity
     * inference from address; all independent source/class checks follow. */
    uintptr_t base=(uintptr_t)r->actors, address=(uintptr_t)e;
    if(address<base)return false;
    uintptr_t delta=address-base;
    if(delta>=r->capacity*sizeof(*e)||delta%sizeof(*e))return false;
    return (r->actors+delta/sizeof(*e))==e&&e->registered;
}
MarvelStage01CommonRuntimeActor *marvel_stage01_common_runtime_actor(MarvelStage01CommonRuntime*r,const Character*c)
{
    if(!r||!r->prepared||!c)return NULL;
    MarvelStage01CommonRuntimeActor*found=NULL;
    for(size_t i=0;i<r->capacity;i++)if(r->actors[i].registered&&r->actors[i].character==c) {
        if(found)return NULL;
        found=r->actors+i;
    }
    return found;
}
static bool hero_paged(const MarvelStage01CommonRuntimeActor*e,const MarvelStage01BodyNativeResourceView*v)
{return e&&e->hero&&e->hero->plan&&e->hero->plan->assets&&e->hero->plan->assets->allow_paged_metadata&&v&&v->paged_metadata;}
static bool retained(const MarvelStage01CommonRuntimeActor*e,const MarvelRetainedAnimAsset*a,bool paged)
{return a&&(paged&&a->paged?marvel_retained_anim_owns_paged(e->runtime->animations,a):marvel_retained_anim_owns(e->runtime->animations,a));}
static bool resources(const MarvelStage01CommonRuntimeActor*e)
{
    MarvelRetainedAnimOwner*o=e->runtime->animations;
    bool primary=e->hero&&hero_paged(e,&e->hero->primary_view),shadow=e->hero&&hero_paged(e,&e->hero->shadow_view);
    return retained(e,e->primary,primary)&&(!e->equipment||retained(e,e->equipment,false))&&
        (!e->shadow_asset||retained(e,e->shadow_asset,shadow))&&
        (!e->palette.live||(primary&&e->primary->paged?marvel_retained_anim_owns_paged_view(o,&e->palette):marvel_retained_anim_owns_view(o,&e->palette)));
}
static bool source_owned(const MarvelStage01CommonRuntimeActor*e)
{
    if(!e||!e->runtime||e->failed||e->runtime->failed||!member(e->runtime,e)||!e->character||
        !e->common||!e->source_generation||!e->allocation_generation||!resources(e))return false;
    if(e->eager) {
        const MarvelStage01LiveCharacter*a=e->eager;const MarvelStage01RoomOwner*r=a->room;
        if(!r||r!=e->runtime->room||r->failed||!r->plan||!r->plan->catalog||!a->join||
            a->join->source_ordinal>=r->plan->catalog->object_count||
            a->source!=r->plan->catalog->objects+a->join->source_ordinal||
            memcmp(a->source->common.id.identity,a->join->source_guid.identity,16)||
            e->character!=&a->native.common||e->common!=&a->base||
            e->source_generation!=r->room_generation||!e->class_ops||!e->class_ops->owns_class||
            !e->class_ops->owns_class(e->class_ops->ctx,e))return false;
        /* Actual source detached SceneInstance clones have independent
         * original allocation proof and GUID. Template source remains
         * immutable; do not invent native Scene membership until spawn. */
        if(a->pool_allocated&&(!a->pool_proof||!a->pool_proof->owns_original_allocation||
            !a->pool_proof->owns_original_allocation(a->pool_proof->ctx,a)||!e->character->obj.pooled))return false;
        if(a->pool_allocated&&!a->admitted&&
            (e->character->obj.index!=-1||e->character->scene))return false;
        /* Actual eager scene shell/native append before CommonActor.Bind. */
        if(a->admitted) {
            uint64_t life;
            if(e->character->scene!=r->scene||!r->scene->nativeMembership||
                !sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,&e->character->obj,&life))return false;
        }
    } else if(e->hero) {
        MarvelStage01DetachedBody*b=e->hero,*actual=NULL;
        if(!marvel_stage01_native_materialized_body(b->owner,&b->player,&actual)||actual!=b||
            e->character!=&b->player.c||e->common!=&b->common||e->allocation_generation!=b->allocation_generation||
            e->source_generation!=b->plan->lease->input->source.content_owner||
            !marvel_stage01_native_body_resource_scope_live(b)||
            b->primary_view.native_anim!=&e->primary->base)return false;
    } else return false;
    return true;
}
static bool owns_actor(void*u,const MarvelStage01NativeCommonActor*a)
{
    MarvelStage01CommonRuntimeActor*e=u;
    return source_owned(e)&&a==e->common&&a->character==e->character;
}
static bool owns_animated(void*u,const MarvelStage01NativeAnimatedBase*a)
{
    MarvelStage01CommonRuntimeActor*e=u;
    if(!source_owned(e)||a!=&e->common->animated||a->object!=&e->character->obj||
        a->animator!=&e->character->anim)return false;
    const MarvelStage01NativeAnimatedInput*i=e->eager?&e->eager->animated:&e->hero->common_animated_input;
    return a->input==i&&i->allocation_generation==e->allocation_generation&&
       i->source_generation==e->source_generation&&i->anim_data==&e->primary->base&&
       retained_path_eq(i->animator_key,e->primary->source_key);
}
static bool src_context(void*u,MarvelCommonContext*c){return context(((MarvelStage01CommonRuntimeActor*)u)->runtime,c);}
static bool editor(void*u,bool*v){MarvelCommonContext c;if(!src_context(u,&c))return false;*v=c.editor;return true;}
static bool active_manager(void*u,bool*v)
{
    MarvelCommonContext c;if(!src_context(u,&c))return false;
    *v=c.active_scene!=NULL;return true; /* entered native Scene owns common collision manager */
}
static bool inv_game(void*u,SceneObject*o)
{
    MarvelStage01CommonRuntimeActor*e=u;MarvelCommonContext c;
    if(!source_owned(e)||o!=&e->character->obj||!src_context(u,&c)||!c.active_scene)return false;
    return marvel_stage01_common_runtime_invalidate_game_object(e->runtime,o);
}
static bool inv_body(void*u,MarvelStage01NativeCommonActor*a)
{
    MarvelStage01CommonRuntimeActor*e=u;
    MarvelCommonContext c;
    if(!owns_actor(u,a)||!src_context(u,&c))return false;
    if(c.collision_invalidation_disabled)return true; /* actual original source DisableInvalidate */
    if(c.active_scene&&e->runtime->collision_cache){
        MarvelSourceCollisionBodyRef ref={a,&e->character->obj,e->allocation_generation};
        if(!marvel_source_collision_cache_invalidate(e->runtime->collision_cache,ref,false))return false;
    }
    e->character->colIsStill=false;e->character->inBodyTest=false;
    return true; /* native physical cache flags + actual source invalidation queue when attached */
}
static bool visibility_group(void*u,const MarvelStage01NativeAnimatedBase*a,bool*v)
{
    MarvelStage01CommonRuntimeActor*e=u;MarvelCommonContext c;
    if(!owns_animated(u,a)||!src_context(u,&c))return false;
    *v=false;
    if(!c.active_scene)return true; /* source actual null */
    const MarvelStage01TypedCatalog*catalog=e->runtime->room->plan->catalog;
    if(!catalog||!catalog->accepted_scene.data)return false;
    for(size_t i=0;i<catalog->group_count;i++) {
        const MarvelStage01TypedGroup*g=catalog->groups+i;
        if(g->type!=3)continue; /* exact source GroupsByTypes.Visibility=3 */
        if(!e->eager)return false; /* actual source dynamic pooled membership owner needed if such group exists */
        if(g->first_member>catalog->member_count||g->member_count>catalog->member_count-g->first_member)return false;
        for(size_t k=0;k<g->member_count;k++)
            if(!memcmp(catalog->members[g->first_member+k].identity,e->eager->instance_guid.identity,16)){
                *v=true;return true;
            }
    }
    return true;
}
static bool active(void*u,MarvelStage01NativeAnimatedBase*a,bool v)
{return owns_animated(u,a)&&marvel_stage01_common_actor_set_active(((MarvelStage01CommonRuntimeActor*)u)->common,v);}
static bool position(void*u,MarvelStage01NativeAnimatedBase*a,Vec3 p)
{return owns_animated(u,a)&&marvel_stage01_common_actor_set_position(((MarvelStage01CommonRuntimeActor*)u)->common,p);}
static bool flipped(void*u,MarvelStage01NativeAnimatedBase*a,bool v)
{return owns_animated(u,a)&&marvel_stage01_common_actor_set_flipped(((MarvelStage01CommonRuntimeActor*)u)->common,v);}
static bool force_sync(void*u,MarvelStage01NativeAnimatedBase*a,bool v)
{
    MarvelStage01CommonRuntimeActor*e=u;
    if(!owns_animated(u,a))return false;
    if(e->hero)return marvel_stage01_native_body_animated_set_force_sync(NULL,a,v);
    a->force_sync=v;return true; /* original base GameObject2d plain field */
}
static bool name_index(const AnimSet*s)
{
    if(!s||!s->hdr||!s->anims)return false;
    for(size_t i=0;i<s->hdr->animCount;i++)if(animFind(s,animString(s,s->anims[i].name))!=(int)i)return false;
    return true;
}
static bool anim_visit(void*u,MarvelStage01NativeAnimatedBase*a,MarvelStage01AnimatedVisit v,float dt)
{
    MarvelStage01CommonRuntimeActor*e=u;Character*c=e->character;
    common_diagnostic(e,220u+(uint32_t)v);
    if(!owns_animated(u,a))return false;
    switch(v) {
    case MARVEL_ANIM_ADD_MESSAGE_LINKS:{
        int32_t ids[32];size_t n;
        if(!e->runtime->ops->link_original_message||
           !marvel_stage01_common_message_links(e->eager?e->eager->source->type:MARVEL_COOKED_STAGE_UNSUPPORTED,
               e->hero!=NULL,c->obj.pooled,ids,32,&n))return false;
        for(size_t i=0;i<n;i++) {
            if(e->source_message_link_visits==SIZE_MAX||
                !e->runtime->ops->link_original_message(e->runtime->ops->ctx,e,ids[i]))return false;
            ++e->source_message_link_visits;
        }
        e->source_messages_linked=true;return true;}
    case MARVEL_ANIM_ANIMATOR_DATA_INIT:return name_index(a->animator->set);
    case MARVEL_ANIM_CLEAR_RENDER_PRIORITY:
        e->render_override=(MarvelCookedBytes){0};e->render_override_key[0]=0;c->renderLayer=NULL;return true;
    case MARVEL_ANIM_CLEAR_HITS:c->hitCount=0;return true;
    case MARVEL_ANIM_RESET_HANDOFF:e->handoff_timer=0;e->handoff_reason=0;return true;
    case MARVEL_ANIM_SET_LINK_NULL:
        if(c->obj.link&&(!e->runtime->ops->clear_original_link||
            !e->runtime->ops->clear_original_link(e->runtime->ops->ctx,e,c->obj.link)))return false;
        c->obj.link=NULL;return true;
    case MARVEL_ANIM_SET_LINK_TYPE_NONE:return !c->obj.link; /* source default LinkType field zero, no linked owner */
    case MARVEL_ANIM_TICK_HITS:
        for(int i=0;i<c->hitCount;i++)if(c->hits[i].multi&&c->hits[i].multiHitTimer>0)c->hits[i].multiHitTimer-=dt;
        return true;
    case MARVEL_ANIM_ANIMATION_FINISHED:
        return e->runtime->ops->source_animation_finished&&
            e->runtime->ops->source_animation_finished(e->runtime->ops->ctx,e,a->animator);
    case MARVEL_ANIM_TICK_HANDOFF: return false; /* first local product scope, no fake network */
    default:return false;
    }
}
static bool network_frequency(void*u,const MarvelStage01NativeAnimatedBase*a,float*v)
{
    MarvelStage01CommonRuntimeActor*e=u;
    if(!owns_animated(u,a))return false;
    if(e->hero&&e->hero->hero_components&&e->hero->hero_components->initialized)
        *v=e->hero->hero_components->update_network_frequency;
    else *v=0.f; /* original base constructor backing field */
    return true;
}
static bool network(void*u,bool*v){MarvelCommonContext c;if(!src_context(u,&c))return false;*v=c.network_connected;return true;}
static bool sector(void*u,float*x,float*y){MarvelStage01CommonRuntimeActor*e=u;*x=e->runtime->settings.sector[0];*y=e->runtime->settings.sector[1];return true;}
static bool source_gate(MarvelStage01CommonRuntimeActor*e,bool*v)
{
    MarvelCommonContext c;if(!source_owned(e)||!context(e->runtime,&c))return false;
    /* Exact Animator2d.ProcessAnimationMessages #16902: active scene is
     * optional; if present read its global disable flag. No actor Scene
     * membership or Disposed predicate here (message receiver may add one). */
    *v=(!c.active_scene||!c.scene_messages_disabled)&&!c.editor;return true;
}
static bool main_gate(void*u,const MarvelStage01NativeAnimatedBase*a,bool*v)
{return owns_animated(u,a)&&source_gate(u,v);}
static bool message_exact(const AnimSet*s,uint32_t k,int32_t t,const char*d)
{
    if(!s||!s->hdr||!s->marvelMsgMeta||!d)return false;
    for(size_t i=0;i<s->hdr->msgCount;i++)if(s->msgs[i].kind==k&&s->marvelMsgMeta[i].customType==t&&
        !strcmp(animString(s,s->msgs[i].data),d))return true;
    return false;
}
static bool can_message(MarvelStage01CommonRuntimeActor*e,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{
    if(!source_owned(e)||!a||!message_exact(s,k,t,d))return false;
    if(k==TANM_MSG_SOUND)return true; /* actual Wave audio hook separately checks exact loaded SFX key */
    return e->runtime->ops->source_message_can&&e->runtime->ops->source_message_deliver&&
        e->runtime->ops->source_message_can(e->runtime->ops->ctx,e,a,s,k,t,d);
}
static bool deliver_message(MarvelStage01CommonRuntimeActor*e,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{
    return k!=TANM_MSG_SOUND&&can_message(e,a,s,k,t,d)&&
        e->runtime->ops->source_message_deliver(e->runtime->ops->ctx,e,a,s,k,t,d);
}
static bool static_sound(MarvelStage01CommonRuntimeActor*e,const Animator*a,const AnimSet*s,const char*d)
{
    MarvelCommonContext c;
    if(!source_owned(e)||!a||!s||!s->hdr||!s->msgs||!s->marvelMsgMeta||a->set!=s||!d||!*d||!context(e->runtime,&c)||c.editor||!gContextLoading||
        !e->runtime->ops->source_sound_qualify)return false;
    /* Static original SoundID association only; the native caller has
     * already proved the exact typed TANM event. Check the same source
     * key exists in the actual originating set, never arbitrary catalog. */
    bool found=false;
    for(size_t i=0;i<s->hdr->msgCount;++i)if(s->msgs[i].kind==TANM_MSG_SOUND&&!strcmp(animString(s,s->msgs[i].data),d))found=true;
    return found&&e->runtime->ops->source_sound_qualify(e->runtime->ops->ctx,e,a,s,d);
}
static bool main_sound(void*u,const MarvelStage01NativeAnimatedBase*a,const Animator*n,const AnimSet*s,const char*d)
{return owns_animated(u,a)&&static_sound(u,n,s,d);}
static bool overlay_sound(void*u,const MarvelStage01NativeCommonActor*a,const Animator*n,const AnimSet*s,const char*d)
{return owns_actor(u,a)&&static_sound(u,n,s,d);}
static bool main_can(void*u,const MarvelStage01NativeAnimatedBase*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{return owns_animated(u,a)&&can_message(u,n,s,k,t,d);}
static bool main_deliver(void*u,MarvelStage01NativeAnimatedBase*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{return owns_animated(u,a)&&deliver_message(u,n,s,k,t,d);}
static bool overlay_gate(void*u,const MarvelStage01NativeCommonActor*a,const Animator*n,bool*v)
{(void)n;return owns_actor(u,a)&&source_gate(u,v);}
static bool overlay_can(void*u,const MarvelStage01NativeCommonActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{return owns_actor(u,a)&&can_message(u,n,s,k,t,d);}
static bool overlay_deliver(void*u,MarvelStage01NativeCommonActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{return owns_actor(u,a)&&deliver_message(u,n,s,k,t,d);}
static void afault(void*u,MarvelStage01NativeAnimatedBase*a,const char*m){(void)a;(void)fail(u,m);}
static void cfault(void*u,MarvelStage01NativeCommonActor*a,const char*m){(void)a;(void)fail(u,m);}
static bool read_bool(void*u,const MarvelStage01NativeCommonActor*a,MarvelStage01CommonBool k,bool*out)
{
    MarvelStage01CommonRuntimeActor*e=u;MarvelCommonContext cx;
    common_diagnostic(e,260u+(uint32_t)k);
    if(!owns_actor(u,a)||!out)return false;
    if(e->hero){bool handled;if(!marvel_stage01_native_body_common_known_bool(a,k,&handled,out))return false;
        if(handled)return true;}
    switch(k){
    case MARVEL_COMMON_IS_3D:if(!src_context(u,&cx))return false;*out=cx.scene_is3d;return true;
    case MARVEL_COMMON_CAN_REPLICATE:if(!src_context(u,&cx)||cx.network_connected)return false;*out=false;return true;
    case MARVEL_COMMON_HAS_OVERLAY:*out=e->character->obj.kind!=OBJ_BREAKABLE;return true;
    case MARVEL_COMMON_HAS_SHADOW:return bool_field(e,"HasShadow",out);
    case MARVEL_COMMON_HAS_TRAIL:*out=e->trail_created;return true;
    case MARVEL_COMMON_HAS_EQUIPMENT_SHADOW:*out=e->equipment!=NULL;return true;
    case MARVEL_COMMON_RESET_HP:*out=!e->hero;return true;
    case MARVEL_COMMON_IS_PLAYER:*out=e->hero!=NULL;return true;
    case MARVEL_COMMON_CAN_STEP_HOP:*out=false;return true; /* exact scoped Character base */
    case MARVEL_COMMON_IS_DESPAWNING:
        if(e->character->obj.kind==OBJ_BREAKABLE){uint8_t state=e->character->state;*out=state==2||state==3||state==4;}
        else *out=false; /* scoped Player and Enemy inherit source GameObject2d */
        return true;
    case MARVEL_COMMON_IS_IN_STATE_THROWN:
        *out=e->character->obj.kind==OBJ_ENEMY&&e->character->state==25;return true;
    case MARVEL_COMMON_CAN_TOGGLE_SHADOW:if(!e->shadow_spawn_toggled){*out=true;return true;}break;
    default:break;
    }
    return e->class_ops&&e->class_ops->read_class_bool&&e->class_ops->read_class_bool(e->class_ops->ctx,e,k,out);
}
static bool shadow_type(void*u,const MarvelStage01NativeCommonActor*a,int32_t*out)
{
    MarvelStage01CommonRuntimeActor*e=u;
    if(!owns_actor(u,a)||!int_field(e,"ShadowType",out))return false;
    if(*out==0)*out=e->runtime->settings.shadow_type;
    return true;
}
static bool gravity(void*u,const MarvelStage01NativeCommonActor*a,float*acc,float*max)
{
    MarvelStage01CommonRuntimeActor*e=u;
    if(!owns_actor(u,a))return false;
    if(e->hero)return marvel_stage01_native_body_common_read_gravity(NULL,a,acc,max);
    *acc=e->character->cls->gravityAcceleration;*max=e->character->cls->gravityMaxSpeed;return true;
}
static bool blink(void*u,float*v){MarvelStage01CommonRuntimeActor*e=u;*v=e->runtime->settings.blink_frequency;return true;}
static bool hop(void*u,float*v){MarvelStage01CommonRuntimeActor*e=u;*v=e->runtime->settings.hop_max;return true;}
static bool floor_at(void*u,const MarvelStage01NativeCommonActor*a,Vec3 p,float*v)
{
    MarvelStage01CommonRuntimeActor*e=u;MarvelCommonContext cx;
    if(!v||!owns_actor(u,a)||!src_context(u,&cx)||!cx.active_scene||!cx.active_scene->map||!e->runtime->room)return false;
    /* Original Playfield.GetHeightAtPos exact source coordinate rule;
     * stock physicsHeightAt differs by one logical Y row. Use same
     * actual admitted Stage/Scene terrain receipt verified against all
     * original source cells, not the stock map projection. */
    const MarvelTstgFloorView*floor=&e->runtime->room->prepared.floor;
    MarvelTstgFloorSample sample;
    if(e->runtime->room->prepared.native_scene!=cx.active_scene||floor->map!=cx.active_scene->map||!marvel_tstg_world_floor(floor,p.x,p.y,&sample))return false;
    *v=(float)sample.height;return true;
}
static bool add_component(void*u,MarvelStage01NativeCommonActor*a,Animator*n)
{
    MarvelStage01CommonRuntimeActor*e=u;
    return owns_actor(u,a)&&n==&e->character->overlay&&marvel_stage01_common_runtime_add_component(e,n);
}
bool marvel_stage01_common_runtime_add_component(MarvelStage01CommonRuntimeActor*e,const void*p)
{
    if(!source_owned(e)||!p||e->component_count>=MARVEL_COMMON_RUNTIME_COMPONENTS)return false;
    for(size_t i=0;i<e->component_count;i++)if(e->components[i]==p)return false;
    e->components[e->component_count++]=p;return true;
}
static bool component_count(void*u,const MarvelStage01NativeCommonActor*a,size_t*out)
{MarvelStage01CommonRuntimeActor*e=u;if(!owns_actor(u,a))return false;*out=e->component_count;return true;}
static bool component_read(void*u,const MarvelStage01NativeCommonActor*a,size_t i,const void**out,bool*overlay)
{
    MarvelStage01CommonRuntimeActor*e=u;if(!owns_actor(u,a)||i>=e->component_count)return false;
    *out=e->components[i];*overlay=*out==&e->character->overlay;return true;
}
static bool component_visit(void*u,MarvelStage01NativeCommonActor*a,const void*p,MarvelStage01CommonComponentPhase k,float dt)
{
    MarvelStage01CommonRuntimeActor*e=u;
    if(!owns_actor(u,a)||p==&e->character->overlay)return false;
    for(size_t i=0;i<e->component_count;i++)if(e->components[i]==p){
        if(e->hero) {
            const MarvelStage01NativeBodySourceOps*s=e->hero->plan->source;
            return s->component_visit&&s->component_visit(s->ctx,e->hero,p,k,dt);
        }
        return e->class_ops&&e->class_ops->visit_component&&e->class_ops->visit_component(e->class_ops->ctx,e,p,k,dt);
    }
    return false;
}
static bool owns_reached_health_pool(void*u,const MarvelAttackFXRuntime*fx,MarvelCookedBytes k,int32_t n,bool persistent)
{
    MarvelStage01CommonRuntimeActor*e=u;
    MarvelCommonContext c;MarvelCookedBytes actual;
    if(!e||!e->runtime||!e->hero||e->hero->phase!=MARVEL_NATIVE_BODY_INITIALIZING||
       e->character!=&e->hero->player.c||e->character->scene||e->runtime->room||
       fx!=e->runtime->fx||!e->runtime->published_attack_precontext||!e->runtime->ops->owns_published_attack_precontext||
       !owns_actor(e,e->common)||!context(e->runtime,&c)||c.active_scene||
       !text(e,"Character","HealthRegenFXPath",&actual)||!keyeq(actual,"FX\\HealthRegen")||
       !keyeq(k,"FX\\HealthRegen")||n!=5||!persistent)return false;
    const MarvelNativeAttackOwner*a=marvel_attack_fx_runtime_published_attack_owner(e->runtime->fx);
    return a&&e->runtime->ops->owns_published_attack_precontext(e->runtime->ops->ctx,a);
}
static bool pool(void*u,MarvelStage01NativeCommonActor*a,MarvelCookedBytes k,int32_t n,bool persistent)
{
    MarvelStage01CommonRuntimeActor*e=u;
    if(!owns_actor(u,a)||n!=5||!persistent)return false;
    if(keyeq(k,"FX\\HealthRegen")){
        if(e->runtime->published_attack_precontext){
            const MarvelOriginalCharacterPoolVisitOps reached={e,owns_reached_health_pool};
            return marvel_attack_fx_runtime_add_character_pool_reached(e->runtime->fx,k,n,persistent,&reached)&&
                marvel_attack_fx_runtime_owns_character_pool_published(e->runtime->fx,k,n,persistent);
        }
        return marvel_attack_fx_runtime_add_character_pool(e->runtime->fx,k,n,persistent)&&
            marvel_attack_fx_runtime_owns_character_pool(e->runtime->fx,k,n,persistent);
    }
    if(keyeq(k,"FX\\SpawnBin"))return e->runtime->particles&&
        marvel_particle_runtime_add_spawnbin(e->runtime->particles,k,n,persistent)&&
        marvel_particle_runtime_owns_spawnbin(e->runtime->particles,k,n,persistent);
    return false;
}
static bool add_states(void*u,MarvelStage01NativeCommonActor*a,unsigned*n)
{
    MarvelStage01CommonRuntimeActor*e=u;
    common_diagnostic(e,290);
    if(!owns_actor(u,a))return false;
    if(e->hero)return marvel_stage01_native_body_common_add_states(NULL,a,n);
    return e->class_ops&&e->class_ops->add_states&&e->class_ops->add_states(e->class_ops->ctx,e,n);
}
static bool run_state(void*u,MarvelStage01NativeCommonActor*a,uint8_t s,int phase,float dt)
{
    MarvelStage01CommonRuntimeActor*e=u;
    if(!owns_actor(u,a))return false;
    if(e->hero)return marvel_stage01_native_body_common_run_state(NULL,a,s,phase,dt);
    return e->class_ops&&e->class_ops->run_state&&e->class_ops->run_state(e->class_ops->ctx,e,s,phase,dt);
}
static bool external_health(void*u,const MarvelStage01NativeCommonActor*a,bool*v)
{
    MarvelStage01CommonRuntimeActor*e=u;if(!owns_actor(u,a))return false;
    if(e->hero)return marvel_stage01_native_body_common_external_health(NULL,a,v);
    *v=false;return true;
}
static bool palette(void*u,MarvelStage01NativeCommonActor*a,int32_t row)
{
    MarvelStage01CommonRuntimeActor*e=u;if(!owns_actor(u,a))return false;
    if(!e->primary->source_palette_rows)return row==0; /* actual source setter's empty palette case */
    if(e->palette.live){e->character->anim.set=&e->primary->base;marvel_retained_anim_release_view(&e->palette);}
    bool paged=e->hero&&hero_paged(e,&e->hero->primary_view)&&e->primary->paged;
    if(!(paged?marvel_retained_anim_create_paged_view(e->runtime->animations,e->primary,row,0,&e->palette):
          marvel_retained_anim_create_view(e->runtime->animations,e->primary,row,0,&e->palette)))return false;
    e->character->anim.set=&e->palette.native_view;return true;
}
static bool special(MarvelStage01CommonRuntimeActor*e,MarvelStage01CommonVisit k,float dt,bool flag)
{return e->class_ops&&e->class_ops->visit_special&&e->class_ops->visit_special(e->class_ops->ctx,e,k,dt,flag);}
static bool pulse(MarvelStage01CommonRuntimeActor*e,int i)
{
    static const char*names[]={"SlowFlashFxCustomColor","RegenFlashFxCustomColor","StaggerFlashFxCustomColor"};
    const MarvelCookedRoleField*f=field(e,"Character",names[i]);
    if(!f||f->kind!=MARVEL_ROLE_RGBA||f->width!=4)return false;
    return marvel_common_runtime_pulse_native(&e->runtime->settings.pulse[i],f->value.rgba,e->pulse+i);
}
static bool shadow_init(MarvelStage01CommonRuntimeActor*e,MarvelCommonRuntimeShadow*s,bool has,bool equipment)
{
    int32_t type;MarvelCookedBytes blob=bytes("Medium");
    if(!shadow_type(e,e->common,&type))return false;
    if(!equipment&&!text(e,"Character","BlobAnimation",&blob))return false;
    s->initialized=true;s->type=type;s->state=0;s->visible=true; /* original ShadowRenderer ctor */
    if(!has||type!=2)return true;
    s->asset=e->shadow_asset;
    if(!retained(e,s->asset,e->hero&&hero_paged(e,&e->hero->shadow_view))||s->asset->base.hdr->msgCount)return false;
    animatorInit(&s->blob,&s->asset->base);
    animatorReset(&s->blob);
    char label[128];if(!keycopy(blob,label,sizeof label))return false;
    s->clip=animFind(&s->asset->base,label);s->has_blob=true;
    if(s->clip>=0)animatorSetAnim(&s->blob,s->clip);
    return true;
}
static bool shadow_tick(MarvelCommonRuntimeShadow*s,float dt)
{
    if(!s->initialized)return true; /* source absent shadow */
    if(s->has_blob&&s->blob.visible)animatorTick(&s->blob,dt);
    return true;
}
static bool visit(void*u,MarvelStage01NativeCommonActor*a,MarvelStage01CommonVisit k,float dt,bool flag)
{
    MarvelStage01CommonRuntimeActor*e=u;Character*c=e->character;
    common_diagnostic(e,300u+(uint32_t)k);
    if(!owns_actor(u,a))return false;
    switch(k){
    case MARVEL_COMMON_BODY_LINK_CLEANUP:if(!e->linked_body_children_count)return true;break;
    case MARVEL_COMMON_BODY_RESET_PREDICTION:e->network_update_timer=0;return true;
    case MARVEL_COMMON_FLASH_CONSTRUCT_INDEXED:case MARVEL_COMMON_FLASH_CONSTRUCT_STANDARD:
        memset(&c->flash,0,sizeof c->flash);e->flash_constructed=true;return true;
    case MARVEL_COMMON_FLASH_PULSE_SLOW:return pulse(e,0);
    case MARVEL_COMMON_FLASH_PULSE_REGEN:return pulse(e,1);
    case MARVEL_COMMON_FLASH_PULSE_STAGGER:return pulse(e,2);
    case MARVEL_COMMON_FLASH_INIT:if(!e->flash_constructed)return false;e->flash_initialized=true;return true;
    case MARVEL_COMMON_FLASH_RESET:flashStop(&c->flash);return e->flash_initialized;
    case MARVEL_COMMON_FLASH_TICK:flashTick(&c->flash,dt);return e->flash_initialized;
    case MARVEL_COMMON_SHADOW_INIT:return shadow_init(e,&e->shadow,flag,false);
    case MARVEL_COMMON_EQUIP_SHADOW_INIT:return shadow_init(e,&e->equipment_shadow,flag,true);
    case MARVEL_COMMON_SHADOW_RESET:{
        bool has;if(!bool_field(e,"HasShadow",&has))return false;
        e->shadow.state=0;e->shadow.force_from_pit=false;e->shadow.visible=has;e->shadow_spawn_toggled=false;
        e->source_shadow_posttick_visits=0;return true;}
    case MARVEL_COMMON_EQUIP_SHADOW_RESET:e->equipment_shadow.state=0;e->equipment_shadow.force_from_pit=false;e->equipment_shadow.visible=flag;return true;
    case MARVEL_COMMON_SHADOW_TOGGLE:
        e->shadow_spawn_toggled=false;e->shadow.visible=flag;c->shadowVisible=flag;
        if(e->equipment_shadow.initialized)e->equipment_shadow.visible=flag;
        return true;
    case MARVEL_COMMON_SHADOW_TICK:return shadow_tick(&e->shadow,dt);
    case MARVEL_COMMON_EQUIP_SHADOW_TICK:return shadow_tick(&e->equipment_shadow,dt);
    case MARVEL_COMMON_SHADOW_POSTTICK:{
        MarvelCommonContext x;if(!src_context(u,&x)||e->source_shadow_posttick_visits==UINT64_MAX||e->source_shadow_total_posttick_visits==UINT64_MAX)return false;
        MarvelCommonRuntimeShadow*sh[]={&e->shadow,&e->equipment_shadow};
        for(size_t i=0;i<2;i++)if(sh[i]->initialized){
            sh[i]->object_position=c->obj.pos;sh[i]->floor=a->shadow_floor;
            sh[i]->x=c->obj.pos.x;sh[i]->y=c->obj.pos.y-(x.scene_is3d?fmaxf(a->shadow_floor,0):0);
        }++e->source_shadow_posttick_visits;++e->source_shadow_total_posttick_visits;return true;}
    case MARVEL_COMMON_STATUS_RESET:e->status_count=0;return true;
    case MARVEL_COMMON_STATUS_TICK:if(!e->status_count)return true;break;
    case MARVEL_COMMON_VALIDATE_GRAB:if(!c->grabInstigator&&!c->grabTarget)return true;break;
    case MARVEL_COMMON_DELAYED_MESSAGES:if(!e->delayed_count)return true;break;
    case MARVEL_COMMON_UPDATE_REINFORCED_ARMOR:if(a->reinforced_max_hp<=0)return true;break;
    case MARVEL_COMMON_SOURCE_PAUSED_OVERLAYS:
        if(!e->component_count||(e->component_count==1&&e->components[0]==&c->overlay))return true;
        if(e->hero){const MarvelStage01NativeBodySourceOps*s=e->hero->plan->source;
            return s->component_pause&&s->component_pause(s->ctx,e->hero,flag);}
        break;
    case MARVEL_COMMON_SOURCE_GRAB_TARGET_CLEAR:if(!c->grabTarget&&!c->grabInstigator)return true;break;
    case MARVEL_COMMON_SOURCE_SYNC_TARGET_CLEAR:if(!c->syncedReactionTarget&&!c->syncedReactionInstigator)return true;break;
    case MARVEL_COMMON_SOURCE_HEALTH_STAT_RESET:return e->hero&&marvel_stage01_native_body_common_reset_health(a,flag);
    default:break;
    }
    return special(e,k,dt,flag);
}
static bool equipment_visit(void*u,MarvelStage01NativeCommonActor*a,MarvelStage01CommonComponentPhase k,float dt)
{(void)dt;MarvelStage01CommonRuntimeActor*e=u;return owns_actor(u,a)&&!e->equipment&&k>=MARVEL_COMMON_COMPONENT_INIT;}
static bool equipment_play(void*u,MarvelStage01NativeCommonActor*a,const char*label,bool replay,float start)
{(void)label;(void)replay;(void)start;MarvelStage01CommonRuntimeActor*e=u;return owns_actor(u,a)&&!e->equipment;}
static void setup_ops(MarvelStage01CommonRuntimeActor*e)
{
    e->animated_ops=(MarvelStage01NativeAnimatedOps){
        .ctx=e,.owns_subject=owns_animated,.set_active=active,.set_position=position,.set_flipped=flipped,
        .set_force_sync=force_sync,.read_editor=editor,.read_visibility_group=visibility_group,
        .active_collision_manager=active_manager,.invalidate_game_object=inv_game,.visit=anim_visit,
        .animation_gate=main_gate,.animation_can_deliver=main_can,.animation_deliver=main_deliver,.animation_qualify_sound=main_sound,
        .read_network_frequency=network_frequency,.read_network_connected=network,.read_sector_size=sector,.fault=afault};
    e->common_ops=(MarvelStage01NativeCommonActorOps){
        .ctx=e,.animated=&e->animated_ops,.owns_actual_actor=owns_actor,.read_bool=read_bool,
        .read_effective_shadow_type=shadow_type,.read_gravity=gravity,.read_blink_frequency=blink,.read_hop_max=hop,
        .read_active_point_floor=floor_at,.invalidate_rigid_body=inv_body,.visit=visit,.add_original_states=add_states,
        .run_state=run_state,.add_overlay_component=add_component,.read_component_count=component_count,
        .read_component=component_read,.component_visit=component_visit,.equipment_visit=equipment_visit,
        .equipment_play=equipment_play,.apply_palette=palette,.add_original_pool=pool,.has_external_health_stat=external_health,
        .overlay_gate=overlay_gate,.overlay_can_deliver=overlay_can,.overlay_qualify_sound=overlay_sound,.overlay_deliver=overlay_deliver,.fault=cfault};
}
static bool prepare_runtime(MarvelStage01CommonRuntime*r,const MarvelCommonRuntimeOps*ops,
    MarvelAttackFXRuntime*fx,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*anim,
    MarvelCookedBytes engine,uint64_t gen,MarvelStage01CommonRuntimeActor*actors,size_t count,uint64_t*serial,bool published)
{
    const MarvelNativeAttackOwner*attack=published?marvel_attack_fx_runtime_published_attack_owner(fx):marvel_attack_fx_runtime_attack_owner(fx);
    MarvelCommonRuntimeSettings settings;
    if(!r||r->prepared||!ops||!ops->owns_global_source||!ops->read_context||!attack||!gen||
        (published&&(!ops->owns_published_attack_precontext||!ops->owns_published_attack_precontext(ops->ctx,attack)))||
        attack->source_generation!=gen||!anim||!anim->accepted_manifest||!actors||!count||!serial||
        !ops->owns_global_source(ops->ctx,engine,attack->settings_source,gen)||
        !marvel_common_runtime_settings_read(engine,attack->settings_source,gen,&settings))return false;
    memset(actors,0,count*sizeof *actors);
    *r=(MarvelStage01CommonRuntime){.ops=ops,.fx=fx,.particles=p,.animations=anim,.settings=settings,
        .actors=actors,.capacity=count,.allocation_serial=serial,.prepared=true,.published_attack_precontext=published};
    return true;
}
bool marvel_stage01_common_runtime_prepare(MarvelStage01CommonRuntime*r,const MarvelCommonRuntimeOps*ops,
    MarvelAttackFXRuntime*fx,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*anim,
    MarvelCookedBytes engine,uint64_t gen,MarvelStage01CommonRuntimeActor*actors,size_t count,uint64_t*serial)
{return prepare_runtime(r,ops,fx,p,anim,engine,gen,actors,count,serial,false);}
bool marvel_stage01_common_runtime_prepare_published(MarvelStage01CommonRuntime*r,const MarvelCommonRuntimeOps*ops,
    MarvelAttackFXRuntime*fx,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*anim,
    MarvelCookedBytes engine,uint64_t gen,MarvelStage01CommonRuntimeActor*actors,size_t count,uint64_t*serial)
{return prepare_runtime(r,ops,fx,p,anim,engine,gen,actors,count,serial,true);}
bool marvel_stage01_common_runtime_attach_room(MarvelStage01CommonRuntime*r,const MarvelStage01RoomOwner*room)
{
    if(!r||!r->prepared||r->failed||r->room||!room||room->failed||!room->room_generation||
        !room->scene||!room->plan||!room->plan->catalog||!room->plan->catalog->accepted_scene.data)return false;
    r->room=room;return true;
}
bool marvel_stage01_common_runtime_attach_collision_cache(MarvelStage01CommonRuntime*r,MarvelSourceCollisionCache*cache)
{
    if(!r||!r->prepared||r->failed||r->collision_cache||!r->room||!cache||!cache->prepared||cache->failed||
       cache->active_scene!=r->room->scene||cache->scene_generation!=r->room->room_generation)return false;
    if(r->gameobject_collision_cache&&!marvel_source_gameobject_collision_bind_bodies(r->gameobject_collision_cache,cache))return false;
    r->collision_cache=cache;return true;
}
bool marvel_stage01_common_runtime_attach_gameobject_cache(MarvelStage01CommonRuntime*r,MarvelSourceGameObjectCollisionCache*c)
{
    if(!r||!r->prepared||r->failed||!r->room||r->gameobject_collision_cache||!c||!c->prepared||c->failed||
       c->registry->room!=r->room||c->scene!=r->room->scene||c->room_generation!=r->room->room_generation)return false;
    if(r->collision_cache&&!marvel_source_gameobject_collision_bind_bodies(c,r->collision_cache))return false;
    r->gameobject_collision_cache=c;return true;
}
bool marvel_stage01_common_runtime_invalidate_game_object(MarvelStage01CommonRuntime*r,SceneObject*o)
{
    MarvelCommonContext c;
    if(!r||!r->prepared||r->failed||!r->room||!o||!r->ops||!r->ops->read_context||
       !r->ops->read_context(r->ops->ctx,&c)||c.active_scene!=r->room->scene||c.room_generation!=r->room->room_generation)return false;
    /* Original CollisionManager.InvalidateGameObject returns immediately
     * when DisableInvalidate is true. In particular detached AddPool
     * Init/Disposed/Active(false) never enters native Scene invalidation
     * while this real global source flag is true. The central hook still
     * handles actual direct native source calls and non-disabled queue. */
    if(c.collision_invalidation_disabled)return true;
#ifdef TMNX_MARVEL_ORIGINAL_INVALIDATION
    /* Complete actual non-disabled native source invalidation hook owns
     * the logical queue. Do not append through our alternate wrapper twice. */
    if(c.active_scene->nativeMembership&&c.active_scene->nativeMembership->originalInvalidationOps){
        sceneInvalidate(c.active_scene,o);
        return !c.active_scene->nativeMembership->fault;
    }
#endif
    if(r->gameobject_collision_cache&&!marvel_source_gameobject_invalidate_physical(r->gameobject_collision_cache,o,false))return false;
    sceneInvalidate(c.active_scene,o); /* physical native invalidation remains, not logical source identity */
    return true;
}
bool marvel_stage01_common_runtime_invalidate_body(MarvelStage01CommonRuntime*r,Character*c)
{
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r,c);
    return e&&e->common&&inv_body(e,e->common);
}
static MarvelStage01CommonRuntimeActor*cache_body(MarvelStage01CommonRuntime*r,const MarvelSourceCollisionBodyRef*ref)
{
    if(!r||!ref)return NULL;
    MarvelStage01CommonRuntimeActor*found=NULL;
    for(size_t i=0;i<r->capacity;i++){
        MarvelStage01CommonRuntimeActor*e=r->actors+i;
        if(e->registered&&e->common==ref->actual_body&&e->character&&&e->character->obj==ref->object&&e->allocation_generation==ref->allocation){
            if(found)return NULL;
            found=e;}
    }
    return found&&source_owned(found)&&found->common->body_present?found:NULL;
}
MarvelStage01CommonRuntimeActor*marvel_stage01_common_runtime_collision_actor(MarvelStage01CommonRuntime*r,const MarvelSourceCollisionBodyRef*ref)
{return cache_body(r,ref);}
bool marvel_stage01_common_runtime_read_collision_body(void*u,const MarvelSourceCollisionBodyRef*ref,MarvelSourceCollisionBodyState*out)
{
    MarvelStage01CommonRuntimeActor*e=cache_body(u,ref);
    if(!e||!out)return false;
    *out=(MarvelSourceCollisionBodyState){.owner_scene=e->character->scene,.mask=e->character->collisionMask,
        .type=e->character->collisionType,.enabled=e->character->bodyEnabled,
        .link_with_collided_objects=e->common->body_link_with_collided_objects};
    return true;
}
bool marvel_stage01_common_runtime_cleanup_collision_body(void*u,const MarvelSourceCollisionBodyRef*ref)
{
    MarvelStage01CommonRuntimeActor*e=cache_body(u,ref);
    return e&&visit(e,e->common,MARVEL_COMMON_BODY_LINK_CLEANUP,0,false);
}
static MarvelStage01CommonRuntimeActor*reserve(MarvelStage01CommonRuntime*r,Character*c)
{
    if(!r||!r->prepared||r->failed||!c||marvel_stage01_common_runtime_actor(r,c))return NULL;
    for(size_t i=0;i<r->capacity;i++)if(!r->actors[i].registered){
        MarvelStage01CommonRuntimeActor*e=r->actors+i;
        memset(e,0,sizeof *e);e->character=c;e->runtime=r;e->registered=true;setup_ops(e);return e;}
    return NULL;
}
static bool read_assets(MarvelStage01CommonRuntimeActor*e)
{
    MarvelCookedBytes key,eq;int32_t type;
    if(!text(e,"AnimatedGameObject","AnimationSet",&key)||!key.size||
        !text(e,"Character","EquipmentAnimationSet",&eq)||!int_field(e,"ShadowType",&type))return false;
    e->primary=e->hero&&hero_paged(e,&e->hero->primary_view)?marvel_retained_anim_read_paged(e->runtime->animations,key):marvel_retained_anim_read(e->runtime->animations,key);
    if(eq.size)e->equipment=marvel_retained_anim_read(e->runtime->animations,eq);
    if(type==0)type=e->runtime->settings.shadow_type;
    if(type==2){MarvelCookedBytes shadow=bytes("Animations\\Shadow\\Shadow");
      e->shadow_asset=e->hero&&hero_paged(e,&e->hero->shadow_view)?marvel_retained_anim_read_paged(e->runtime->animations,shadow):marvel_retained_anim_read(e->runtime->animations,shadow);}
    return e->primary&&(!eq.size||e->equipment)&&(type!=2||e->shadow_asset);
}
bool marvel_stage01_common_runtime_attach_hero(void*u,MarvelStage01DetachedBody*b,
    const MarvelStage01NativeCommonActorOps**out)
{
    MarvelStage01CommonRuntime*r=u;MarvelStage01CommonRuntimeActor*e;
    if(!b||!out||!r||!b->plan->hero_initial||b->plan->hero_initial->settings!=&r->settings||
        !(e=reserve(r,&b->player.c)))return false;
    e->hero=b;e->common=&b->common;e->source_generation=b->common_animated_input.source_generation;
    e->allocation_generation=b->allocation_generation;
    if(!read_assets(e)||!source_owned(e))return fail(e,"actual hero common resource identity");
    *out=&e->common_ops;return true;
}
bool marvel_stage01_common_runtime_prepare_eager(MarvelStage01CommonRuntime*r,MarvelStage01LiveCharacter*a,
    const MarvelCommonRuntimeClassOps*clsops,const MarvelStage01NativeCharClassInputs*input)
{
    MarvelStage01CommonRuntimeActor*e;
    if(!a||!r||a->room!=r->room||!clsops||!input||!a->native.common.cls||!clsops->subtype_dispatch||
        *r->allocation_serial==UINT64_MAX||!(e=reserve(r,&a->native.common)))return false;
    e->eager=a;e->common=&a->base;e->class_ops=clsops;e->allocation_generation=++*r->allocation_serial;
    e->source_generation=a->room->room_generation;
    Character*c=e->character;
    if(!marvel_stage01_complete_common_charclass(&a->wire,input,(CharClass*)c->cls)||!read_assets(e))
        return fail(e,"actual source common class and retained animation");
    const MarvelCookedRoleField *rgba=field(e,"AnimatedGameObject","AnimationColor"),
        *orient=field(e,"AnimatedGameObject","AnimatorOrientation"),*zone=field(e,"AnimatedGameObject","AudibilityZone"),
        *start=field(e,"AnimatedGameObject","EnableAnimationMessagesOnStart"),
        *reenable=field(e,"AnimatedGameObject","ReenableAnimationMessagesOnPlayAnimation"),
        *right=field(e,"AnimatedGameObject","FaceRightOnStart");
    MarvelCookedBytes key;
    if(!text(e,"AnimatedGameObject","AnimationSet",&key)||!rgba||rgba->kind!=MARVEL_ROLE_RGBA||
        !orient||orient->kind!=MARVEL_ROLE_I32||!zone||zone->kind!=MARVEL_ROLE_I32||zone->width!=4||
        !start||start->kind!=MARVEL_ROLE_BOOL||!reenable||reenable->kind!=MARVEL_ROLE_BOOL||!right||right->kind!=MARVEL_ROLE_BOOL)
        return fail(e,"original eager typed animated fields");
    a->animated=(MarvelStage01NativeAnimatedInput){.source_descriptor=a->source,.source_generation=e->source_generation,
        .source_lease=e->primary->lease,.allocation_generation=e->allocation_generation,.prefix=a->source->common,
        .animator_key=key,.anim_data=&e->primary->base,.orientation=orient->value.intv[0],
        .enable_messages_on_start=start->value.flag,.reenable_messages_on_play=reenable->value.flag,.face_right_on_start=right->value.flag};
    a->animated.prefix.id=a->instance_guid;
    if(!a->instance_name)return fail(e,"original named source actor instance");
    a->animated.prefix.name=bytes(a->instance_name);
    memcpy(a->animated.rgba,rgba->value.rgba,4);memcpy(a->animated.audibility_zone,zone->value.intv,sizeof a->animated.audibility_zone);
    a->input=(MarvelStage01NativeCommonActorInput){.animated=&a->animated,.fields=&a->fields,.effective_class=c->cls,
        .equipment=e->equipment?&e->equipment->base:NULL,.class_owner=input->extras.original_class_owner,
        .source_has_indexed_shader=e->primary->source_palette_rows>0};
    a->common_ops=&e->common_ops;
    /* Exact original base Character+DamageTaker+Pushback ctor values,
     * before subclass complete Init and original Reset. Serialized/effective
     * values remain in the separately qualified actual class. */
    c->maxHP=c->cls->maxHP;c->hp=c->maxHP>0?1:0;c->minHP=0;
    c->canBeHurt=true;c->canBePushedBack=true;c->canPushbackBeMirrored=true;
    c->previouslyOnGround=true;c->canDoDamage=true;c->equipmentVulnerable=true;c->scale=1.f;
    e->vtable=*clsops->subtype_dispatch;c->cvt=&e->vtable;
    if(!source_owned(e))return fail(e,"actual eager original class identity");
    return true;
}
bool marvel_stage01_common_runtime_toggle_shadow(MarvelStage01CommonRuntime*r,Character*c,bool visible,bool force)
{
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r,c);
    if(!e||!source_owned(e)||!e->shadow.initialized)return false;
    e->shadow_spawn_toggled=force;e->shadow.visible=visible;c->shadowVisible=visible;
    if(e->equipment_shadow.initialized)e->equipment_shadow.visible=visible;
    return true;
}
bool marvel_stage01_common_runtime_set_render_priority(MarvelStage01CommonRuntime*r,Character*c,MarvelCookedBytes key)
{
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r,c);
    if(!e||!source_owned(e)||key.size>=sizeof e->render_override_key||
       (key.size&&(!key.data||memchr(key.data,0,key.size))))return false;
    e->render_override=(MarvelCookedBytes){0};e->render_override_key[0]=0;c->renderLayer=NULL;
    if(key.size){
        memcpy(e->render_override_key,key.data,key.size);e->render_override_key[key.size]=0;
        e->render_override=(MarvelCookedBytes){(const uint8_t*)e->render_override_key,key.size};
        c->renderLayer=e->render_override_key; /* exact source key, renderer must resolve actual priority */
    }
    return true;
}
bool marvel_stage01_common_runtime_read_render_priority(MarvelStage01CommonRuntime*r,const Character*c,MarvelCookedBytes*out,bool*override)
{
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r,c);
    if(!e||!source_owned(e)||!out||!override||!e->common->animated.input)return false;
    *override=e->render_override.size!=0;
    *out=*override?e->render_override:e->common->animated.input->prefix.render_priority;
    return true;
}
static bool common_frame_rect(const Animator*a,Vec3 p,bool flip,float scale,float rotation,Rect*out)
{
    if(!a||!a->set||!a->set->hdr||!out||scale!=1||rotation!=0||
       !isfinite(p.x)||!isfinite(p.y-p.z)||fabsf(p.x)>INT_MAX/4.f||fabsf(p.y-p.z)>INT_MAX/4.f)return false;
    int x=(int)p.x,y=(int)(p.y-p.z);
    if(a->anim<0||(unsigned)a->anim>=a->set->hdr->animCount||a->frame<0||
       (unsigned)a->frame>=a->set->anims[a->anim].frameCount){
        *out=(Rect){x,y,20,20};return true; /* exact Animator2d.GetFrameRect missing branch */
    }
    const TanmFrame*f=&a->set->frames[a->set->anims[a->anim].firstFrame+(unsigned)a->frame];
    Rect r={f->rectX,f->rectY,f->rectW,f->rectH};
    if(r.w>0){if(flip)r.x=-r.w-r.x;r.x+=x;r.y+=y;}
    *out=r;return true;
}
bool marvel_stage01_common_runtime_visibility(MarvelStage01CommonRuntime*r,Character*c,void*camera,
    bool(*visible_rect)(void*,const Scene*,Rect,bool*))
{
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r,c);MarvelCommonContext x;
    if(!e||!source_owned(e)||!src_context(e,&x)||!e->common->initialized)return false;
    bool visible=true,audible=true;
    if(x.active_scene){
        if(!camera||!visible_rect||!c->scene||c->scene!=x.active_scene)return false;
        if(e->hero&&e->hero->has_web&&c->state==43)return false; /* original WebUsingPlayer collision zone override */
        Rect v;
        if(!common_frame_rect(&c->anim,e->common->animated.animator_position,c->obj.flipped,c->scale,c->animRotation,&v))return false;
        /* Character.GetVisibilityZone source #5559 only equipment overlay.
         * All supported eager source classes / Nova / Spidey have no
         * equipment; dynamic visible equipment needs actual source
         * OverlayComponent transform before this branch can qualify. */
        if(e->common->equip_present&&c->equip.visible)return false;
        if(!visible_rect(camera,x.active_scene,v,&visible))return false;
        const int32_t*z=e->common->animated.input->audibility_zone;
        if(z[0]||z[1]||z[2]||z[3]){
            if(!isfinite(c->obj.pos.x)||!isfinite(c->obj.pos.y)||fabsf(c->obj.pos.x)>INT_MAX/4.f||fabsf(c->obj.pos.y)>INT_MAX/4.f)return false;
            int64_t ax=(int64_t)z[0]+(int)c->obj.pos.x,ay=(int64_t)z[1]+(int)c->obj.pos.y;
            if(ax<INT_MIN||ax>INT_MAX||ay<INT_MIN||ay>INT_MAX)return false;
            Rect ar={(int)ax,(int)ay,z[2],z[3]}; /* exact original OffsetExt raw XY */
            if(!visible_rect(camera,x.active_scene,ar,&audible))return false;
        }else audible=visible;
    }
    c->obj.visibleOnScreen=visible;c->obj.animAudible=audible;return true;
}
bool marvel_stage01_common_runtime_attack_flags(MarvelStage01CommonRuntime*r,const Character*c,int32_t*alternate,bool*started_in_air)
{
    MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(r,c);
    if(!a||!alternate||!started_in_air||!a->common||!a->common_ops.owns_actual_actor||
       !a->common_ops.owns_actual_actor(a->common_ops.ctx,a->common))return false;
    *alternate=a->common->attack_alternate_counter;*started_in_air=a->common->attack_started_in_air;return true;
}
bool marvel_stage01_common_runtime_retire_actor(MarvelStage01CommonRuntime*r,Character*c)
{
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r,c);
    if(!e||c->scene||!c->obj.disposed)return false;
    if(e->palette.live){c->anim.set=&e->primary->base;marvel_retained_anim_release_view(&e->palette);}
    for(size_t i=0;i<3;i++)free(e->pulse[i].colors);
    memset(e,0,sizeof *e);return true;
}
