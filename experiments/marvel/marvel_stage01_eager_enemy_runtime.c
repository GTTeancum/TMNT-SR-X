#include "marvel_stage01_eager_enemy_runtime.h"
#include <string.h>
static bool fail(MarvelStage01EagerEnemyRuntime*r){if(r)r->failed=true;return false;}
static MarvelStage01CommonRuntimeActor*common_actor(MarvelStage01EagerEnemyRuntime*r,const MarvelStage01LiveCharacter*a)
{
    if(!r||!r->prepared||r->failed||!a||!a->source||!a->join||a->join->native_kind!=OBJ_ENEMY||
       a->room!=r->common->room||!marvel_native_attack_owner_still_live(r->global))return NULL;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r->common,&a->native.common);
    return e&&e->eager==a&&e->common==&a->base&&e->character==&a->native.common&&e->allocation_generation&&
       e->primary&&marvel_retained_anim_owns(r->common->animations,e->primary)&&a->animated.anim_data==&e->primary->base?e:NULL;
}
static MarvelStage01EagerEnemyEntry*entry(MarvelStage01EagerEnemyRuntime*r,MarvelStage01LiveCharacter*a,bool create)
{
    MarvelStage01CommonRuntimeActor*e=common_actor(r,a);
    if(!e)return NULL;
    MarvelStage01EagerEnemyEntry*empty=NULL;
    for(size_t i=0;i<r->capacity;++i){
        MarvelStage01EagerEnemyEntry*v=r->entries+i;
        if(v->actor==a)return v->allocation_generation==e->allocation_generation?v:NULL;
        if(!v->actor&&!empty)empty=v;
    }
    if(!create||!empty)return NULL;
    empty->actor=a;empty->allocation_generation=e->allocation_generation;
    /* Original FSM ctor sets all sentinel state IDs to 255, not a fake
     * current source state. Source Init later clears changed flag. */
    empty->spawn_current=empty->spawn_previous=empty->spawn_next=255;
    return empty;
}
static bool owns_animators(void*ctx,const MarvelStage01LiveCharacter*a)
{
    MarvelStage01EagerEnemyRuntime*r=ctx;MarvelStage01CommonRuntimeActor*e=common_actor(r,a);
    return e&&a->base.initialized&&e->common_ops.owns_actual_actor&&e->common_ops.owns_actual_actor(e->common_ops.ctx,e->common);
}
static bool flags(void*ctx,const MarvelStage01LiveCharacter*a,unsigned*out)
{
    MarvelStage01EagerEnemyRuntime*r=ctx;int32_t alt=0;bool air=false;
    if(!out||!marvel_stage01_common_runtime_attack_flags(r->common,&a->native.common,&alt,&air))return false;
    /* Original GetAttackAnimationFlags moving flag is numeric zero. */
    *out=(air?1u:0u)|(alt%2==0?2u:0u);return true;
}
static bool equipment(void*ctx,const MarvelStage01LiveCharacter*a,MarvelCookedBytes label,MarvelCookedBytes*out)
{
    (void)label;MarvelStage01EagerEnemyRuntime*r=ctx;MarvelStage01CommonRuntimeActor*e=common_actor(r,a);
    if(!e||!out||e->equipment||a->input.equipment)return false;
    const MarvelStage01TypedCatalog*c=a->room->plan->catalog;
    const MarvelCookedRoleField*k=marvel_stage01_typed_scalar(c,a->source,"Character","EquipmentAnimationSet");
    const MarvelCookedRoleField*p=marvel_stage01_typed_scalar(c,a->source,"Character","EquipmentAnimationPairs");
    if(!k||k->kind!=MARVEL_ROLE_STRING||k->width!=1||k->value.text[0].size||
       !p||p->kind!=MARVEL_ROLE_LIST_COUNT||p->value.count)return false;
    *out=(MarvelCookedBytes){0};return true;
}
bool marvel_stage01_eager_enemy_prepare(MarvelStage01EagerEnemyRuntime*r,MarvelStage01CommonRuntime*c,
    const MarvelNativeAttackOwner*g,MarvelStage01EagerEnemyEntry*entries,size_t cap)
{
    if(!r||r->prepared||!c||!c->prepared||!g||!marvel_native_attack_owner_still_live(g)||!entries||!cap)return false;
    for(size_t i=0;i<cap;++i)if(entries[i].actor||entries[i].allocation_generation)return false;
    r->common=c;r->global=g;r->entries=entries;r->capacity=cap;r->prepared=true;
    r->reach=(MarvelStage01EnemyReachOwner){r,g,owns_animators,flags,equipment};
    r->attack_ops=(MarvelStage01EnemyAttackOps){.ctx=&r->reach,.read_attack_reach=marvel_stage01_enemy_live_attack_reach};
    return true;
}
bool marvel_stage01_eager_enemy_register_main_state(void*ctx,MarvelStage01SubtypeActor*s,unsigned i,const char*name)
{
    MarvelStage01EagerEnemyRuntime*r=ctx;MarvelStage01EagerEnemyEntry*v=s?entry(r,s->actor,false):NULL;
    const char*actual=s?marvel_stage01_source_class_state_name(s->type,i):NULL;
    if(!v||!actual||!name||strcmp(actual,name)||i!=v->main_count||i>=36||v->main_states[i])return fail(r);
    v->main_states[i]=actual;++v->main_count;
    if(i==31){
        /* Original Enemy.AddStates appends these six delegates to the
         * separate _fsmSpawnSequence immediately after base main states,
         * before EnemyRusher/Boss derived AddStates continue. */
        const char*spawn[]={"SpawnSequenceStateNone","SpawnSequenceStateIdle","SpawnSequenceStateJumpFall",
            "SpawnSequenceStateLand","SpawnSequenceStateRunIn","SpawnSequenceStateFlyIn"};
        if(v->spawn_count)return fail(r);
        for(size_t n=0;n<6;++n)v->spawn_states[v->spawn_count++]=spawn[n];
    }
    if(i==33&&s->type==MARVEL_COOKED_STAGE_BEETLE){
        /* Original Boss.AddStates: after main StateOutro/StateHop,
         * independent death FSM.Init plus exactly four delegates.
         * Beetle's two derived states are appended afterwards. */
        const char*death[]={"BossDeathStateNotDead","BossDeathStateStaggering",
          "BossDeathStateFalling","BossDeathStatePostWait"};
        if(v->boss_death_count||v->boss_death_initialized)return fail(r);
        v->boss_death_initialized=true;v->boss_death_current=v->boss_death_previous=255;
        for(size_t n=0;n<4;++n)v->boss_death_states[v->boss_death_count++]=death[n];
    }
    return true;
}
bool marvel_stage01_eager_enemy_component_visit(void*ctx,MarvelStage01SubtypeActor*s,const void*component,
    MarvelStage01CommonComponentPhase phase,float dt)
{
    (void)dt;MarvelStage01EagerEnemyRuntime*r=ctx;MarvelStage01EagerEnemyEntry*v=s?entry(r,s->actor,false):NULL;
    if(!v||component!=&v->movement||!v->movement.constructed||v->movement.actor!=s->actor)return fail(r);
    MarvelStage01NativeEnemyMovement*m=&v->movement;
    switch(phase){
    case MARVEL_COMMON_COMPONENT_INIT:
        if(m->initialized||m->owner!=&s->actor->native.enemy)return fail(r);
        /* Original base CharacterComponent.Init empty; actual owner cast to Enemy. */
        m->initialized=true;return true;
    case MARVEL_COMMON_COMPONENT_RESET:
        if(!m->initialized)return fail(r);
        /* Original EnemyMovement.Reset starts then stops seeking. All
         * Nullable fields are explicit source empty; no guessed position. */
        m->seek_destination_has=m->last_movement_direction_has=false;
        m->seek_destination=m->last_movement_direction=(Vec3){0};m->seek_angle_timer=.3f;
        m->has_reached_close_position=m->seeking_close_position=m->seeking_close_attack_position=false;
        m->override_x_has=m->override_y_has=false;m->override_x=m->override_y=0;
        m->reset=true;m->postreset=false;return true;
    case MARVEL_COMMON_COMPONENT_POSTRESET:
        if(!m->reset)return fail(r);
        /* Inherited actual CharacterComponent.PostReset ret. */
        m->postreset=true;return true;
    default:return false; /* exact later movement source behavior not qualified */
    }
}
bool marvel_stage01_eager_enemy_visit(MarvelStage01EagerEnemyRuntime*r,MarvelStage01SubtypeActor*s,
    MarvelStage01SubtypeVisit visit,bool*handled)
{
    if(!r||!s||!s->actor||!handled)return false;
    *handled=true;MarvelStage01LiveCharacter*a=s->actor;MarvelStage01EagerEnemyEntry*v=NULL;
    switch(visit){
    case MARVEL_SUB_ENEMY_MOVEMENT_CONSTRUCT:{
        v=entry(r,a,true);MarvelStage01CommonRuntimeActor*e=common_actor(r,a);
        if(!v||!e||v->movement.constructed)return fail(r);
        v->movement=(MarvelStage01NativeEnemyMovement){.actor=a,.owner=&a->native.enemy,.name="Enemy Movement component",.constructed=true};
        return marvel_stage01_common_runtime_add_component(e,&v->movement)||fail(r);
    }
    case MARVEL_SUB_ENEMY_SPAWN_FSM_INIT:
        v=entry(r,a,false);
        if(!v||v->spawn_initialized||v->spawn_count!=6||v->main_count!=marvel_stage01_source_class_state_count(s->type))return fail(r);
        v->spawn_current=255;v->spawn_changed=false;v->spawn_initialized=true;return true;
    case MARVEL_SUB_ENEMY_LOAD_ATTACK_INSTANCES:
        v=entry(r,a,false);
        return (v&&v->spawn_initialized&&marvel_stage01_enemy_local_load(&v->attacks,a,r->global,&r->attack_ops))||fail(r);
    case MARVEL_SUB_ENEMY_SETUP_ATTACKS_AND_RESET_INSTANCES:
        v=entry(r,a,false);
        return (v&&v->attacks.configured&&marvel_stage01_enemy_local_reset(&v->attacks))||fail(r);
    case MARVEL_SUB_ENEMY_REGISTER_RELOADABLES:
        v=entry(r,a,false);
        /* Exact retail AttackList.AddReloadableAssetUser and
         * SpawnSequenceList.AddReloadableAssetUser are both ret. */
        return (v&&v->attacks.configured)||fail(r);
    case MARVEL_SUB_ENEMY_ATTACK_ACTION_FLAGS:
        v=entry(r,a,false);
        if(!v||!v->attacks.configured)return fail(r);
        /* Actual Enemy.Init lambdas b__771_0/1/2 test Reaction bits 8,16,64
         * on the concatenation of actual Melee and Ranged lists. */
        v->found_grudge=v->found_post_grudge=v->found_block_counter=false;
        for(unsigned k=0;k<2;++k){
            const MarvelStage01EnemyAttackSetting*set=k?v->attacks.ranged:v->attacks.melee;
            size_t count=k?v->attacks.ranged_count:v->attacks.melee_count;
            for(size_t i=0;i<count;++i){
                if(!set[i].configured)return fail(r);
                v->found_grudge|=(set[i].reaction&8u)!=0;
                v->found_post_grudge|=(set[i].reaction&16u)!=0;
                v->found_block_counter|=(set[i].reaction&64u)!=0;
            }
        }
        return true;
    default:
        *handled=false;return true; /* actual remaining source class services, not bypassed */
    }
}
