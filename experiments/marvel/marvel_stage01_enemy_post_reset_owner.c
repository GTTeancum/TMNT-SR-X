#include "marvel_stage01_enemy_post_reset_owner.h"
#include <string.h>
#include <math.h>
static bool fail(MarvelStage01EnemyPostResetOwner*o){if(o)o->failed=true;return false;}
static MarvelStage01CommonRuntimeActor*actual(MarvelStage01EnemyPostResetOwner*o,const MarvelStage01LiveCharacter*a)
{
    if(!o||!o->prepared||o->failed||!a||!a->base.initialized||a->failed||a->room!=o->registry->room||
       !marvel_stage01_source_registry_active_scene(o->registry,a->scene))return NULL;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(o->enemies->common,&a->native.common);
    return e&&e->eager==a&&e->common==&a->base&&e->common_ops.owns_actual_actor(e->common_ops.ctx,e->common)?e:NULL;
}
static MarvelStage01EnemyPostResetEntry*entry(MarvelStage01EnemyPostResetOwner*o,MarvelStage01LiveCharacter*a,bool create)
{
    MarvelStage01CommonRuntimeActor*e=actual(o,a);if(!e)return NULL;
    MarvelStage01EnemyPostResetEntry*empty=NULL;
    for(size_t i=0;i<o->capacity;++i){
        MarvelStage01EnemyPostResetEntry*v=o->entries+i;
        if(v->actor==a)return v->allocation_generation==e->allocation_generation?v:NULL;
        if(!v->actor&&!empty)empty=v;
    }
    if(!empty||!create)return NULL;
    empty->actor=a;empty->allocation_generation=e->allocation_generation;return empty;
}
bool marvel_stage01_enemy_post_reset_prepare(MarvelStage01EnemyPostResetOwner*o,MarvelStage01EagerEnemyRuntime*e,
    MarvelStage01EnemyResetOwner*r,MarvelStage01EnemySequenceRuntime*q,MarvelStage01LiveFactoryOwner*f,
    MarvelStage01SourceRegistry*registry,MarvelStage01EnemyPostResetEntry*entries,size_t cap)
{
    if(!o||o->prepared||!e||!e->prepared||!r||!r->prepared||r->enemies!=e||!q||!q->prepared||q->enemies!=e||
       !f||!f->configured||!registry||!registry->prepared||f->room!=registry->room||!entries||!cap)return false;
    for(size_t i=0;i<cap;++i)if(entries[i].actor||entries[i].allocation_generation)return false;
    *o=(MarvelStage01EnemyPostResetOwner){e,r,q,f,registry,entries,cap,true,false};return true;
}
static bool flag(const MarvelStage01LiveCharacter*a,const char*owner,const char*name,bool*out)
{
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(a->room->plan->catalog,a->source,owner,name);
    if(!f||f->kind!=MARVEL_ROLE_BOOL||f->width!=1)return false;
    *out=f->value.flag;return true;
}
static bool key(const MarvelStage01LiveCharacter*a,const char*owner,const char*name,char*out,size_t cap)
{
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(a->room->plan->catalog,a->source,owner,name);
    if(!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1||f->value.text[0].size>=cap)return false;
    if(f->value.text[0].size)memcpy(out,f->value.text[0].data,f->value.text[0].size);
    out[f->value.text[0].size]=0;return true;
}
static bool idle_entry(MarvelStage01EnemyPostResetOwner*o,MarvelStage01SubtypeActor*s,MarvelStage01EnemyPostResetEntry*v)
{
    MarvelStage01LiveCharacter*a=s->actor;Character*c=&a->native.common;
    MarvelStage01EnemyResetEntry*state=NULL;
    for(size_t i=0;i<o->reset->capacity;++i)if(o->reset->entries[i].actor==a){state=o->reset->entries+i;break;}
    if(!state||!a->base.body_present||a->native.enemy.target /* no source target at first InitState */)return false;
    bool flight_type,switching,limited,authority;
    if(!flag(a,"Enemy","IsFlyingType",&flight_type)||!flag(a,"Enemy","CanSwitchFlyingToTarget",&switching)||
       !flag(a,"Enemy","FlyLimitedByCamBlockSettings",&limited)||
       !o->reset->ops->read_original_authority(o->reset->ops->ctx,a,&authority)||!authority)return false;
    const MarvelStage01NativeContent*src=a->room->plan->original;MarvelCookedHeight h;
    if(!src||!src->has_collision||!marvel_cooked_get_height(&src->collision,src->height_rows,src->height_count,c->obj.pos.x,c->obj.pos.y,&h))return false;
    bool flying=state->is_flying&&flight_type;
    /* Actual six original Idle initial actors have no CamBlock/target.
     * Original ShouldBeFlying keeps flight over source flag512 and
     * otherwise may recover if source flight type can't switch to target. */
    if(v->camblock||v->spawner)return false;
    bool desired=flying;
    if(!(flying&&(h.flag&512u))&&s->flying_recover_timer<=0.f&&flight_type&&!switching)desired=true;
    if(!marvel_stage01_enemy_reset_is_flying(o->reset,a,desired))return false;
    const MarvelStage01TypedCatalog*cat=a->room->plan->catalog;
    const MarvelCookedRoleField*w=marvel_stage01_typed_scalar(cat,a->source,"Enemy","WeightAttack"),
       *g=marvel_stage01_typed_scalar(cat,a->source,"Enemy","WeightGrab"),
       *roam=marvel_stage01_typed_scalar(cat,a->source,"Enemy","RoamingIdleTime");
    if(!w||w->kind!=MARVEL_ROLE_I32||!g||g->kind!=MARVEL_ROLE_I32||!roam||roam->kind!=MARVEL_ROLE_F32||roam->width!=2||
       !o->reset->ops->owns_actual_source_rng(o->reset->ops->ctx,a->scene))return false;
    int64_t weight=(int64_t)w->value.intv[0]+g->value.intv[0];
    a->native.enemy.preferGrabSlot=weight>0&&(float)sceneRandomDouble(a->scene,"Enemy.StateIdle.PreferGrab")<(float)g->value.intv[0]/(float)weight;
    /* PreviousState is exactly 255 from SetState, so DistanceCheckTime
     * random not reached. Actual Target is null, TrySelectNextAttack
     * returns false without selecting/advancing any source attack. */
    v->roam_idle_timer=sceneRandomFloat(a->scene,"Enemy.StateIdle.RoamingIdleTime",roam->value.floatv[0],roam->value.floatv[1]);
    float accel,max;
    if(!a->base.ops->read_gravity(a->base.ops->ctx,&a->base,&accel,&max))return false;
    c->speed=(Vec3){0};c->accel=(Vec3){0,0,accel};c->maxSpeed=(Vec3){0,0,max}; /* original StartIdleMovement */
    bool ground=false,falling_idle=false;
    if(!marvel_stage01_common_actor_is_on_ground(&a->base,&ground)||
       !flag(a,"Character","JumpDownPlayWhenFallingIdle",&falling_idle))return false;
    bool current_flight=state->is_flying&&flight_type;
    char jump[128],land[128],idle[128],flight_idle[128];
    if(!key(a,"Character","JumpDownAnim",jump,sizeof jump)||!key(a,"Character","LandAnim",land,sizeof land)||
       !key(a,"Character","IdleAnim",idle,sizeof idle)||!key(a,"Enemy","IdleAnimFlying",flight_idle,sizeof flight_idle))return false;
    if(falling_idle&&!ground&&!current_flight&&!a->base.can_treat_pit_like_floor&&jump[0]&&animFind(c->anim.set,jump)>=0)
        return marvel_stage01_common_actor_play(&a->base,jump,false,1.f);
    if(ground&&!current_flight&&land[0]){
        int ji=animFind(c->anim.set,jump),li=animFind(c->anim.set,land);
        if(c->anim.anim==ji)return marvel_stage01_common_actor_play(&a->base,land,false,1.f);
        if(c->anim.anim==li)return true;
    }
    /* Actual Enemy.get_IdleAnimName uses source object Pos.Z >
     * actual RigidBody.FloorHeight+2, not simply IsFlying. */
    const char*name=c->obj.pos.z>c->floorHeight+2.f&&flight_idle[0]?flight_idle:idle;
    return !strcmp(animatorName(&c->anim),name)||marvel_stage01_common_actor_play(&a->base,name,false,1.f);
}
bool marvel_stage01_enemy_initial_state_entry(MarvelStage01EnemyPostResetOwner*o,MarvelStage01SubtypeActor*s,
    unsigned i,const char*name,int step,float dt)
{
    MarvelStage01EnemyPostResetEntry*v=s?entry(o,s->actor,false):NULL;MarvelStage01LiveCharacter*a=s?s->actor:NULL;
    const char*exact=s?marvel_stage01_source_class_state_name(s->type,i):NULL;
    if(!v||!a||!exact||!name||strcmp(exact,name)||step!=0||dt!=0||a->native.common.state!=i)return false;
    Character*c=&a->native.common;
    if(i==7)return idle_entry(o,s,v);
    if(i!=0&&i!=1&&i!=2)return false;
    if(i!=1){
        if(!marvel_stage01_common_actor_stop(&a->base)||
           !marvel_stage01_common_runtime_toggle_shadow(o->enemies->common,c,false,false))return false;
    }
    if(!marvel_stage01_common_actor_set_body_enabled(&a->base,false))return false;
    if(i!=1)c->canBeHurt=false; /* exact DamageTaker source setter field */
    MarvelStage01EnemySequenceResetVisit reason=i==0?MARVEL_SEQUENCE_RESET_WAIT_HIDDEN:
       i==1?MARVEL_SEQUENCE_RESET_WAIT_CAMBLOCK:MARVEL_SEQUENCE_RESET_WAIT_VISIBILITY;
    const MarvelStage01EnemySequenceEntry*q=marvel_stage01_enemy_sequence_member(o->sequences,a);
    if(!q)return false;
    /* Source StateSpawnWaiting has a real nullable SpawnSequencePlayer.
     * Authored rows252/253 reference absent source sequence GUID and
     * carriers359/365 have genuine empty source lists. A valid native
     * null-source receipt means no virtual Reset/Start call, not a
     * fabricated empty sequence. Real Spawner.InitializeSpawning still
     * executes at the actual hidden-state call below. */
    if(q->player.present&&(!marvel_stage01_enemy_sequence_reset_reached(o->sequences,a,reason)||
       !marvel_stage01_enemy_sequence_start_pre_spawn(o->sequences,a)))return false;
    return i!=0||!v->spawner||marvel_stage01_live_spawner_initialize_spawning(v->spawner);
}
bool marvel_stage01_enemy_post_reset(MarvelStage01EnemyPostResetOwner*o,MarvelStage01SubtypeActor*s)
{
    MarvelStage01LiveCharacter*a=s?s->actor:NULL;MarvelStage01EnemyPostResetEntry*v=entry(o,a,true);
    if(!v||v->set_state_complete||!s->init_complete||!marvel_stage01_enemy_initial_state_live(o->registry,o->factory,a,&v->source,&v->spawner,&v->camblock)||
       v->spawner!=s->source_spawner)return fail(o);
    MarvelStage01EagerEnemyEntry*runtime=NULL;
    for(size_t i=0;i<o->enemies->capacity;++i)if(o->enemies->entries[i].actor==a){runtime=o->enemies->entries+i;break;}
    if(!runtime||!runtime->spawn_initialized||runtime->spawn_count!=6||
       !runtime->movement.postreset||!marvel_stage01_enemy_sequence_member(o->sequences,a))return fail(o);
    if(s->type==MARVEL_COOKED_STAGE_BEETLE){
      /* Original Boss.InitState executes independent death FSM.SetState(0)
       * before Enemy.InitState; actual NotDead step0 method returns. */
      if(!runtime->boss_death_initialized||runtime->boss_death_count!=4||runtime->boss_death_current!=255||
         strcmp(runtime->boss_death_states[0],"BossDeathStateNotDead"))return fail(o);
      runtime->boss_death_previous=255;runtime->boss_death_current=0;runtime->boss_death_changed=true;
    }
    /* Original Enemy.InitState first SetState(0) on separate spawn FSM;
     * SpawnSequenceStateNone actual step0 body ret. */
    runtime->spawn_previous=255;runtime->spawn_current=0;runtime->spawn_changed=true;
    Character*c=&a->native.common;unsigned state=v->source.source_initial_state;
    if(state>=runtime->main_count||state>=36||!runtime->main_states[state])return fail(o);
    c->previousState=255;c->state=(uint8_t)state;
    if(!marvel_stage01_enemy_initial_state_entry(o,s,state,runtime->main_states[state],0,0.f))return fail(o);
    c->stateChanged=true;
    if(v->spawner){
        if(!marvel_stage01_common_actor_set_active(&a->base,false))return fail(o);
        c->obj.keepFromPoolRemoval=true;
    }
    v->set_state_complete=true;return true;
}
