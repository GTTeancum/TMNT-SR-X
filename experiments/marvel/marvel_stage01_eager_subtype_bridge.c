#include "marvel_stage01_eager_subtype_bridge.h"
#include <string.h>
static bool enemy(const MarvelStage01SubtypeActor*s)
{return s&&s->actor&&s->actor->join&&s->actor->join->native_kind==OBJ_ENEMY;}
static void fault(void*ctx,MarvelStage01SubtypeActor*s)
{
    MarvelStage01EagerSubtypeBridge*b=ctx;
    if(b){b->failed=true;if(b->remaining&&b->remaining->fault)b->remaining->fault(b->remaining->ctx,s);}
}
static bool inputs(void*ctx,MarvelStage01SubtypeActor*s,MarvelStage01NativeCharClassInputs*out)
{MarvelStage01EagerSubtypeBridge*b=ctx;return b&&!b->failed&&marvel_stage01_eager_class_initial_inputs(b->effectivity,s,out);}
static bool owns(void*ctx,const MarvelStage01SubtypeActor*s)
{MarvelStage01EagerSubtypeBridge*b=ctx;return b&&!b->failed&&marvel_stage01_eager_class_owns_effectivity(b->effectivity,s);}
static bool state_register(void*ctx,MarvelStage01SubtypeActor*s,unsigned i,const char*n)
{MarvelStage01EagerSubtypeBridge*b=ctx;return owns(b,s)&&marvel_stage01_eager_class_register_state(b->effectivity,s,i,n);}
static bool visit(void*ctx,MarvelStage01SubtypeActor*s,MarvelStage01SubtypeVisit v,float dt)
{
    MarvelStage01EagerSubtypeBridge*b=ctx;
    if(!owns(b,s))return false;
    if(enemy(s)){
        bool handled=false;
        if(v==MARVEL_SUB_ENEMY_RESET_CURRENT_ATTACK_STEP)return marvel_stage01_enemy_reset_current_attack_step(b->reset,s);
        if(v==MARVEL_SUB_ENEMY_SETUP_SPAWN_SEQUENCE)return marvel_stage01_enemy_sequence_setup(b->sequences,s);
        if(v==MARVEL_SUB_ENEMY_RESET_MOVEMENT_AND_FLYING)return marvel_stage01_enemy_reset_movement_flying(b->reset,s);
        if(v==MARVEL_SUB_ENEMY_RESET_ROAM_TIMER)return marvel_stage01_enemy_reset_roam_timer(b->reset,s);
        if(v==MARVEL_SUB_POST_RESET)return marvel_stage01_enemy_post_reset(b->post_reset,s);
        if(v==MARVEL_SUB_RUSHER_INIT_ATTACKS){
            const MarvelCookedRoleField*r=marvel_stage01_typed_scalar(s->actor->room->plan->catalog,s->actor->source,"EnemyRusher","RiderPath");
            /* Original four exact derived getters already reached by
             * subtype; original source RiderPath empty, no pool request. */
            if(!r||r->kind!=MARVEL_ROLE_STRING||r->value.text[0].size)return false;
            s->rusher_current_drop_count=0;return true;
        }
        if(v==MARVEL_SUB_RUSHER_RESET_SHADOW){
            return marvel_stage01_common_actor_stop(&s->actor->base)&&
                marvel_stage01_common_runtime_toggle_shadow(b->enemy->common,&s->actor->native.common,false,false);
        }
        if(!marvel_stage01_eager_enemy_visit(b->enemy,s,v,&handled))return false;
        if(handled){
            if(v==MARVEL_SUB_ENEMY_SETUP_ATTACKS_AND_RESET_INSTANCES)
                return marvel_stage01_enemy_reset_attack_state(b->reset,s);
            return true;
        }
    }
    return b->remaining&&b->remaining->visit&&b->remaining->visit(b->remaining->ctx,s,v,dt);
}
static bool tougher(void*ctx,const MarvelStage01SubtypeActor*s,bool*a,int*m)
{MarvelStage01EagerSubtypeBridge*b=ctx;return owns(b,s)&&marvel_source_class_read_tougher_enemies(b->context,s,a,m);}
static bool passive(void*ctx,const MarvelStage01SubtypeActor*s,bool*out)
{MarvelStage01EagerSubtypeBridge*b=ctx;return owns(b,s)&&marvel_source_class_read_enemy_passive_speed(b->context,s,out);}
static bool auto_scroll(void*ctx,const MarvelStage01SubtypeActor*s,bool*out)
{MarvelStage01EagerSubtypeBridge*b=ctx;return owns(b,s)&&marvel_source_class_read_autoscroll_level(b->context,s,out);}
static bool registry_read(void*ctx,const MarvelStage01SubtypeActor*s,MarvelCookedGuid id,SceneObject**out)
{MarvelStage01EagerSubtypeBridge*b=ctx;return owns(b,s)&&marvel_stage01_source_registry_read(b->registry,id,out);}
static bool send_registry(void*ctx,MarvelStage01SubtypeActor*s,SceneObject*receiver,int32_t id)
{
    MarvelStage01EagerSubtypeBridge*b=ctx;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!owns(b,s)||!receiver||!receiver->initialized||
       !marvel_stage01_source_registry_find_body(b->registry,receiver,&r)||!r||!r->source)return false;
    if(b->remaining&&b->remaining->send_registry_message)return b->remaining->send_registry_message(b->remaining->ctx,s,receiver,id);
    /* Production actual original typed source dispatch is installed on
     * its real Scene. Isolated class must supply reached concrete owner. */
    const SceneOriginalWaveOps*ops=b->registry->room->membership.originalWaveOps;
    return ops&&ops->send_message&&ops->send_message(ops->ctx,b->registry->room->scene,&s->actor->native.common.obj,receiver,id);
}
static bool add_group(void*ctx,MarvelStage01SubtypeActor*s,const MarvelStage01TypedGroup*g,int n)
{MarvelStage01EagerSubtypeBridge*b=ctx;return owns(b,s)&&b->instances&&marvel_stage01_instanced_pool_add_group(b->instances,g,n);}
static bool owns_group(void*ctx,const MarvelStage01SubtypeActor*s,const MarvelStage01TypedGroup*g,int n)
{MarvelStage01EagerSubtypeBridge*b=ctx;return owns(b,s)&&b->instances&&marvel_stage01_instanced_pool_owns_group(b->instances,g,n);}
static bool message(void*ctx,MarvelStage01SubtypeActor*s,SceneObject*sender,int id,const void*p)
{MarvelStage01EagerSubtypeBridge*b=ctx;return owns(b,s)&&b->remaining&&b->remaining->message&&b->remaining->message(b->remaining->ctx,s,sender,id,p);}
static bool state(void*ctx,MarvelStage01SubtypeActor*s,unsigned i,const char*n,int step,float dt)
{
    MarvelStage01EagerSubtypeBridge*b=ctx;
    if(!owns(b,s))return false;
    /* Source initial SetState is performed by concrete PostReset owner;
     * later explicit source transition/tick requires actual downstream
     * class behavior (not rerun this initial effect). */
    return b->remaining&&b->remaining->state&&b->remaining->state(b->remaining->ctx,s,i,n,step,dt);
}
static bool read_bool(void*ctx,const MarvelStage01SubtypeActor*s,MarvelStage01CommonBool k,bool*out)
{
    MarvelStage01EagerSubtypeBridge*b=ctx;
    if(!owns(b,s)||!out)return false;
    if(enemy(s)&&k==MARVEL_COMMON_CAN_TOGGLE_SHADOW){
        const MarvelStage01EnemySequenceEntry*q=marvel_stage01_enemy_sequence_member(b->sequences,s->actor);
        if(!q||!q->player.present)return false;
        /* Original hidden source shadow flag requires actual IsDone.
         * Current exact pre-spawn Trigger branch is not Done; beyond
         * source pre-spawn must be owned by real later actions. */
        if(q->player.pre_spawn&&q->player.have_play_index){
            *out=false;return true;
        }
    }
    return b->remaining&&b->remaining->read_class_bool&&b->remaining->read_class_bool(b->remaining->ctx,s,k,out);
}
static bool component(void*ctx,MarvelStage01SubtypeActor*s,const void*p,MarvelStage01CommonComponentPhase phase,float dt)
{
    MarvelStage01EagerSubtypeBridge*b=ctx;if(!owns(b,s))return false;
    if(enemy(s))for(size_t i=0;i<b->enemy->capacity;++i)if(b->enemy->entries[i].actor==s->actor&&p==&b->enemy->entries[i].movement)
        return marvel_stage01_eager_enemy_component_visit(b->enemy,s,p,phase,dt);
    return b->remaining&&b->remaining->component&&b->remaining->component(b->remaining->ctx,s,p,phase,dt);
}
static bool special(void*ctx,MarvelStage01SubtypeActor*s,MarvelStage01CommonVisit v,float dt,bool flag)
{
    MarvelStage01EagerSubtypeBridge*b=ctx;
    if(!owns(b,s))return false;
    if(enemy(s)&&v==MARVEL_COMMON_SOURCE_PAUSED_OVERLAYS){
        MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(b->enemy->common,&s->actor->native.common);
        MarvelStage01EagerEnemyEntry*m=NULL;
        for(size_t i=0;i<b->enemy->capacity;++i)if(b->enemy->entries[i].actor==s->actor){m=b->enemy->entries+i;break;}
        if(!e||!m||!m->movement.constructed||!m->movement.initialized)return false;
        /* Original Character.set_Paused loops CharacterComponents and
         * invokes additional handlers only on OverlayComponent subclass.
         * High already performed the actual ordinary primary overlay
         * setter. The exact EnemyMovementComponent is not an overlay;
         * no further source action for this exact reached component list. */
        for(size_t i=0;i<e->component_count;++i)
            if(e->components[i]!=&m->movement&&e->components[i]!=&e->character->overlay)
                return b->remaining&&b->remaining->special&&b->remaining->special(b->remaining->ctx,s,v,dt,flag);
        return true;
    }
    return b->remaining&&b->remaining->special&&b->remaining->special(b->remaining->ctx,s,v,dt,flag);
}
static const char*idle(void*ctx,const MarvelStage01SubtypeActor*s)
{
    MarvelStage01EagerSubtypeBridge*b=ctx;if(!owns(b,s))return NULL;
    const MarvelStage01LiveCharacter*a=s->actor;const MarvelStage01TypedCatalog*c=a->room->plan->catalog;
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a->source,"Character","IdleAnim");
    if(enemy(s)&&a->native.common.obj.pos.z>a->native.common.floorHeight+2.f){
        const MarvelCookedRoleField*q=marvel_stage01_typed_scalar(c,a->source,"Enemy","IdleAnimFlying");
        if(q&&q->kind==MARVEL_ROLE_STRING&&q->value.text[0].size)f=q;
    }
    if(!f||f->kind!=MARVEL_ROLE_STRING||!f->value.text[0].size)return NULL;
    const AnimSet*set=a->native.common.anim.set;
    if(!set||!set->hdr)return NULL;
    for(size_t i=0;i<set->hdr->animCount;++i){
        const char*n=animString(set,set->anims[i].name);
        if(n&&strlen(n)==f->value.text[0].size&&!memcmp(n,f->value.text[0].data,f->value.text[0].size))return n;
    }
    return b->remaining&&b->remaining->idle_anim?b->remaining->idle_anim(b->remaining->ctx,s):NULL;
}
bool marvel_stage01_eager_subtype_bridge_prepare(MarvelStage01EagerSubtypeBridge*b,MarvelStage01EagerClassEffectivity*e,
    MarvelStage01EagerEnemyRuntime*r,MarvelStage01EnemySequenceRuntime*q,MarvelStage01EnemyResetOwner*reset,MarvelStage01EnemyPostResetOwner*post,
    MarvelSourceClassContext*c,MarvelStage01SourceRegistry*registry,MarvelStage01InstancedPoolOwner*instances,const MarvelStage01EagerRemainingServices*remain)
{
    if(!b||b->prepared||!e||!e->prepared||!r||!r->prepared||e->enemy!=r||!q||!q->prepared||q->enemies!=r||
       !reset||!reset->prepared||reset->enemies!=r||!post||!post->prepared||post->enemies!=r||!c||
       !registry||!registry->prepared||e->room!=registry->room)return false;
    b->effectivity=e;b->enemy=r;b->sequences=q;b->reset=reset;b->post_reset=post;b->context=c;b->registry=registry;b->instances=instances;b->remaining=remain;
    b->subtype_ops=(MarvelStage01SubtypeOps){b,inputs,owns,visit,tougher,passive,auto_scroll,registry_read,add_group,owns_group,message,fault,send_registry};
    b->class_services=(MarvelStage01SourceClassServices){b,owns,state_register,state,read_bool,component,special,idle,fault};
    b->prepared=true;return true;
}
