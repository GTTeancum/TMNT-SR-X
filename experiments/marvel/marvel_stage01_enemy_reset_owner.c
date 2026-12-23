#include "marvel_stage01_enemy_reset_owner.h"
#include <string.h>
#include <math.h>
static bool fail(MarvelStage01EnemyResetOwner*o){if(o)o->failed=true;return false;}
typedef struct {float value;bool seen;} Floor;
static bool read_field(void*ctx,const MarvelCookedGlobalField*f)
{
    Floor*v=ctx;
    if(!f->list&&!strcmp(f->owner,"GameSettings")&&!strcmp(f->name,"FlightFloorOffset")){
        if(v->seen||f->kind!=MARVEL_GLOBAL_F32||f->width!=1||!isfinite(f->u.floats[0]))return false;
        v->value=f->u.floats[0];v->seen=true;
    }
    return true;
}
static MarvelStage01CommonRuntimeActor*actual(MarvelStage01EnemyResetOwner*o,const MarvelStage01LiveCharacter*a)
{
    if(!o||!o->prepared||o->failed||!a||!a->base.initialized||!a->source||a->join->native_kind!=OBJ_ENEMY)return NULL;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(o->enemies->common,&a->native.common);
    return e&&e->eager==a&&e->common==&a->base&&e->common_ops.owns_actual_actor(e->common_ops.ctx,e->common)?e:NULL;
}
static MarvelStage01EnemyResetEntry*entry(MarvelStage01EnemyResetOwner*o,MarvelStage01LiveCharacter*a,bool create)
{
    MarvelStage01CommonRuntimeActor*e=actual(o,a);if(!e)return NULL;
    MarvelStage01EnemyResetEntry*empty=NULL;
    for(size_t i=0;i<o->capacity;++i){
        MarvelStage01EnemyResetEntry*v=o->entries+i;
        if(v->actor==a)return v->allocation_generation==e->allocation_generation?v:NULL;
        if(!v->actor&&!empty)empty=v;
    }
    if(!create||!empty)return NULL;
    empty->actor=a;empty->allocation_generation=e->allocation_generation;
    return empty;
}
static const MarvelCookedRoleField*field(const MarvelStage01LiveCharacter*a,const char*name)
{return marvel_stage01_typed_scalar(a->room->plan->catalog,a->source,"Enemy",name);}
static bool flag(const MarvelStage01LiveCharacter*a,const char*name,bool*out)
{
    const MarvelCookedRoleField*f=field(a,name);
    if(!f||f->kind!=MARVEL_ROLE_BOOL||f->width!=1)return false;
    *out=f->value.flag;return true;
}
static bool random_range(MarvelStage01EnemyResetOwner*o,MarvelStage01LiveCharacter*a,const char*field_name,const char*site,float*out)
{
    const MarvelCookedRoleField*f=field(a,field_name);
    if(!f||f->kind!=MARVEL_ROLE_F32||f->width!=2||!isfinite(f->value.floatv[0])||!isfinite(f->value.floatv[1])||
       !a->scene||!o->ops->owns_actual_source_rng(o->ops->ctx,a->scene))return false;
    *out=sceneRandomFloat(a->scene,site,f->value.floatv[0],f->value.floatv[1]);return isfinite(*out);
}
bool marvel_stage01_enemy_reset_owner_prepare(MarvelStage01EnemyResetOwner*o,MarvelStage01EagerEnemyRuntime*r,
    const MarvelStage01EnemyResetOps*ops,MarvelStage01EnemyResetEntry*entries,size_t cap)
{
    if(!o||o->prepared||!r||!r->prepared||!ops||!ops->owns_actual_source_rng||!ops->read_original_authority||
       !entries||!cap)return false;
    for(size_t i=0;i<cap;++i)if(entries[i].actor||entries[i].allocation_generation)return false;
    Floor floor={0};MarvelCookedGameSettingsOps visit={.ctx=&floor,.field=read_field};
    MarvelCookedStage01Globals globals;
    if(marvel_cooked_game_settings_read(r->common->settings.game,&visit,&globals,NULL)!=MARVEL_GAME_SETTINGS_OK||!floor.seen)return false;
    *o=(MarvelStage01EnemyResetOwner){r,ops,entries,cap,floor.value,true,false};return true;
}
bool marvel_stage01_enemy_reset_current_attack_step(MarvelStage01EnemyResetOwner*o,MarvelStage01SubtypeActor*s)
{
    MarvelStage01EnemyResetEntry*v=s?entry(o,s->actor,true):NULL;
    if(!v)return fail(o);
    v->current_attack_step=0;return true;
}
bool marvel_stage01_enemy_reset_attack_state(MarvelStage01EnemyResetOwner*o,MarvelStage01SubtypeActor*s)
{
    MarvelStage01EnemyResetEntry*v=s?entry(o,s->actor,true):NULL;
    if(!v)return fail(o);
    /* Source initial/current attack step, nullable cooldown overrides, and
     * independent reaction/network/cooldown flags. Do not use unrelated
     * stock EnemySpawn attack-state flags. */
    v->combat_ring_layer=v->grudge_hits=0;
    v->move_to_start_action_next_state=7;
    v->cooldown_override_has=v->initial_cooldown_override_has=v->spawn_ignore_replicated_position=false;
    v->acquire_slot_without_claim=v->previous_attack_projectile=v->started_next_attack_delay=v->started_next_attack_hop=
      v->in_spawn_sequence_attack=v->last_grudge_available=v->grudge_armor=v->grudge_available_network=v->block_counter_network=false;
    v->attack_quick_ranged_timer=v->grudge_remember_timer=v->block_remember_timer=v->reaction_cooldown=0;
    return true;
}
bool marvel_stage01_enemy_reset_is_flying(MarvelStage01EnemyResetOwner*o,MarvelStage01LiveCharacter*a,bool requested)
{
    MarvelStage01EnemyResetEntry*v=entry(o,a,false);MarvelStage01CommonRuntimeActor*e=actual(o,a);
    bool type=false;if(!v||!e||!flag(a,"IsFlyingType",&type)||!e->common->body_present)return fail(o);
    bool old=v->is_flying&&v->is_flying_type;
    v->is_flying_type=type;v->is_flying=requested;
    bool effective=type&&requested;
    if(o->ops->set_can_treat_pit_like_floor){
        if(!o->ops->set_can_treat_pit_like_floor(o->ops->ctx,e->common,effective))return fail(o);
    }else if(!marvel_stage01_common_actor_set_can_treat_pit_like_floor(e->common,effective))return fail(o);
    if(old!=effective){
        bool authority=false;
        if(!o->ops->read_original_authority(o->ops->ctx,a,&authority)||!e->common->animated.ops->set_force_sync||
          !e->common->animated.ops->set_force_sync(e->common->animated.ops->ctx,&e->common->animated,authority))return fail(o);
    }
    return true;
}
bool marvel_stage01_enemy_reset_movement_flying(MarvelStage01EnemyResetOwner*o,MarvelStage01SubtypeActor*s)
{
    MarvelStage01LiveCharacter*a=s?s->actor:NULL;MarvelStage01EnemyResetEntry*v=entry(o,a,true);
    MarvelStage01CommonRuntimeActor*e=actual(o,a);bool flying_type,start;
    if(!v||!e||!flag(a,"IsFlyingType",&flying_type)||!flag(a,"StartFlying",&start))return fail(o);
    if(flying_type){
        if(!marvel_stage01_enemy_reset_is_flying(o,a,start))return false;
        Character*c=e->character;
        if(start){
            c->accel.z=c->speed.z=c->maxSpeed.z=0;
            MarvelCookedHeight h;const MarvelStage01NativeContent*source=a->room->plan->original;
            if(!source||!source->has_collision||!marvel_cooked_get_height(&source->collision,source->height_rows,source->height_count,
                 c->obj.pos.x,c->obj.pos.y,&h))return fail(o);
            if(h.flag&768u){
                float z=fmaxf((float)h.height,0.f)+o->flight_floor_offset;
                if(c->obj.pos.z<z){Vec3 p=c->obj.pos;p.z=z;if(!marvel_stage01_common_actor_set_position(e->common,p))return fail(o);}
            }
        }else{
            float accel,max;
            if(!e->common_ops.read_gravity(e->common_ops.ctx,e->common,&accel,&max))return fail(o);
            c->accel.z=accel;c->speed.z=fmaxf(max,fminf(o->enemies->common->settings.common.jump_impulse,c->speed.z));c->maxSpeed.z=max;
        }
    }
    /* Enemy.Reset calls movement component Reset AGAIN after Character's
     * original component Reset visit. Preserve actual second reached call. */
    MarvelStage01EagerEnemyEntry*m=NULL;
    for(size_t i=0;i<o->enemies->capacity;++i)if(o->enemies->entries[i].actor==a){m=o->enemies->entries+i;break;}
    if(!m||!marvel_stage01_eager_enemy_component_visit(o->enemies,s,&m->movement,MARVEL_COMMON_COMPONENT_RESET,0.f)||
       !random_range(o,a,"SwitchFlyingToTargetDelayInitial","Enemy.Reset.SwitchFlyingToTargetDelayInitial",&s->switch_flying_timer))return fail(o);
    if(start)s->flying_recover_timer=0;
    else if(!random_range(o,a,"FlyingRecoverDelay","Enemy.Reset.FlyingRecoverDelay",&s->flying_recover_timer))return fail(o);
    v->death_explosion_armed=false;return true;
}
bool marvel_stage01_enemy_reset_roam_timer(MarvelStage01EnemyResetOwner*o,MarvelStage01SubtypeActor*s)
{
    MarvelStage01EnemyResetEntry*v=s?entry(o,s->actor,false):NULL;
    /* Actual Enemy.CanRoamDuringAttackTime is literal true; scoped
     * EnemyRusher/TrooperShield/Boss/Beetle define no override. */
    if(!v||!random_range(o,s->actor,"RoamingDuringAttackTime","Enemy.ApplyRandomRoamTimerDuringAttack",&v->roam_timer))return fail(o);
    v->roam_timer_has=true;return true;
}
