#include "marvel_stage01_source_class_owner.h"
#include <string.h>
/* Exact virtual state registration order from the source class AddStates
 * methods. SpawnSequence and BossDeath are separate FSMs, not main states. */
static const char*enemy_states[]={"SpawnWaitingHidden","SpawnWaitingCamBlock","SpawnWaitingVisibility","Spawning",
    "Pending","Roaming","MoveToStartAction","Idle","Seeking","AttackMelee","AttackRanged","Hurt","Stagger",
    "KnockdownFall","GetUp","KO","KOFalling","GrabReaction","GrabReactionPushAway","DiveAttack","StrafeAttack","Charge",
    "Block","WaitToTurn","JumpAttack","Thrown","WebPulled","GrabAntic","GrabDiveAntic","Grab","GrabAbort","Throw"};
static const char*breakable_states[]={"Spawning","Idle","PreDeath","Death","PostDeath","Bumped","HeldByNPC","Cooldown","Fall","Land"};
static const char*rusher_states[]={"Sliding","AttackWarning","PreAttack","AttackRush"};
static const char*boss_states[]={"Outro","Hop","ElectroBeam","MultiShot"};
unsigned marvel_stage01_source_class_state_count(MarvelCookedStageType type)
{
    switch(type){
    case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_TROOPER_SHIELD:return 32;
    case MARVEL_COOKED_STAGE_ENEMY_RUSHER:case MARVEL_COOKED_STAGE_BEETLE:return 36;
    case MARVEL_COOKED_STAGE_BREAKABLE:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:return 10;
    default:return 0;
    }
}
const char*marvel_stage01_source_class_state_name(MarvelCookedStageType type,unsigned state)
{
    if(state>=marvel_stage01_source_class_state_count(type))return NULL;
    if(type==MARVEL_COOKED_STAGE_BREAKABLE||type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE)return breakable_states[state];
    if(state<32)return enemy_states[state];
    return type==MARVEL_COOKED_STAGE_ENEMY_RUSHER?rusher_states[state-32]:boss_states[state-32];
}
static MarvelStage01SubtypeActor*find(MarvelStage01SourceClassOwner*o,const MarvelStage01LiveCharacter*a)
{
    if(!o||!o->configured||o->failed||!o->subtypes||!a)return NULL;
    for(size_t i=0;i<o->subtypes->capacity;++i)
        if(o->subtypes->actors[i].actor==a)return o->subtypes->actors+i;
    return NULL;
}
static bool fail(MarvelStage01SourceClassOwner*o,MarvelStage01SubtypeActor*a)
{ if(o){o->failed=true;if(o->services&&o->services->fault)o->services->fault(o->services->ctx,a);}return false; }
static bool owns(void*ctx,const MarvelStage01CommonRuntimeActor*e)
{
    MarvelStage01SourceClassOwner*o=ctx;MarvelStage01SubtypeActor*s=e&&e->eager?find(o,e->eager):NULL;
    return s&&s->runtime==o->subtypes&&s->actor&&s->actor->source&&s->type==s->actor->source->type&&
        e->character==&s->actor->native.common&&marvel_stage01_source_class_state_count(s->type)&&
        o->services->owns_source_effectivity(o->services->ctx,s);
}
static bool add_states(void*ctx,MarvelStage01CommonRuntimeActor*e,unsigned*out)
{
    MarvelStage01SourceClassOwner*o=ctx;MarvelStage01SubtypeActor*s=e&&e->eager?find(o,e->eager):NULL;
    if(!owns(o,e)||!out)return fail(o,s);
    unsigned n=marvel_stage01_source_class_state_count(s->type);
    for(unsigned i=0;i<n;++i)
        if(!o->services->register_fsm_state(o->services->ctx,s,i,marvel_stage01_source_class_state_name(s->type,i)))return fail(o,s);
    *out=n;return true;
}
static bool run(void*ctx,MarvelStage01CommonRuntimeActor*e,uint8_t index,int step,float dt)
{
    MarvelStage01SourceClassOwner*o=ctx;MarvelStage01SubtypeActor*s=e&&e->eager?find(o,e->eager):NULL;
    if(!owns(o,e))return fail(o,s);
    const char*n=marvel_stage01_source_class_state_name(s->type,index);
    return (n&&o->services->state_visit(o->services->ctx,s,index,n,step,dt))||fail(o,s);
}
static bool read_bool(void*ctx,const MarvelStage01CommonRuntimeActor*e,MarvelStage01CommonBool k,bool*out)
{
    MarvelStage01SourceClassOwner*o=ctx;MarvelStage01SubtypeActor*s=e&&e->eager?find(o,e->eager):NULL;
    return owns(o,e)&&out&&o->services->read_class_bool(o->services->ctx,s,k,out);
}
static bool ko_state(void*ctx,const MarvelStage01CommonRuntimeActor*e,uint8_t*out)
{
    MarvelStage01SourceClassOwner*o=ctx;MarvelStage01SubtypeActor*s=e&&e->eager?find(o,e->eager):NULL;
    if(!owns(o,e)||!out)return false;
    if(s->type==MARVEL_COOKED_STAGE_BREAKABLE||s->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE){*out=2;return true;}
    *out=15;
    if(s->type==MARVEL_COOKED_STAGE_ENEMY_RUSHER){
        const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(s->actor->room->plan->catalog,s->actor->source,"EnemyRusher","HasSlidingKO");
        if(!f||f->kind!=MARVEL_ROLE_BOOL)return false;
        if(f->value.flag)*out=32;
    }
    return true;
}
static bool component(void*ctx,MarvelStage01CommonRuntimeActor*e,const void*v,MarvelStage01CommonComponentPhase p,float dt)
{
    MarvelStage01SourceClassOwner*o=ctx;MarvelStage01SubtypeActor*s=e&&e->eager?find(o,e->eager):NULL;
    return owns(o,e)&&o->services->component_visit(o->services->ctx,s,v,p,dt);
}
static bool special(void*ctx,MarvelStage01CommonRuntimeActor*e,MarvelStage01CommonVisit v,float dt,bool flag)
{
    MarvelStage01SourceClassOwner*o=ctx;MarvelStage01SubtypeActor*s=e&&e->eager?find(o,e->eager):NULL;
    return owns(o,e)&&o->services->special_visit(o->services->ctx,s,v,dt,flag);
}
/* CharacterVT source-admission dispatch is never used for stock combat.
 * Actual source common runtime calls run() and concrete typed source
 * state methods; direct source predicates below are exact class methods. */
static MarvelStage01SourceClassOwner *owner_of(const Character*c,MarvelStage01CommonRuntimeActor**out)
{
    if(!c)return NULL;
    const MarvelStage01LiveCharacter*a=(const MarvelStage01LiveCharacter*)c;
    if(!a->ops||!a->ops->ctx)return NULL;
    MarvelStage01SubtypeRuntime*r=a->ops->ctx;
    if(!r->configured||!r->common||!r->common_class_ops)return NULL;
    MarvelStage01SourceClassOwner*o=r->common_class_ops->ctx;
    if(!o||o->subtypes!=r)return NULL;
    *out=marvel_stage01_common_runtime_actor(r->common,c);
    return *out&&owns(o,*out)?o:NULL;
}
static bool is_ko(const Character*c)
{
    MarvelStage01CommonRuntimeActor*e=NULL;MarvelStage01SourceClassOwner*o=owner_of(c,&e);
    uint8_t state=255;
    if(!o||!ko_state(o,e,&state))return false;
    if(e->eager->join->native_kind==OBJ_BREAKABLE)return c->state>=2&&c->state<=4;
    return c->state==state;
}
static bool is_hurt(const Character*c)
{
    MarvelStage01CommonRuntimeActor*e=NULL;MarvelStage01SourceClassOwner*o=owner_of(c,&e);
    return o&&e->eager->join->native_kind==OBJ_ENEMY&&c->state==11;
}
static bool is_knockdown(const Character*c)
{
    MarvelStage01CommonRuntimeActor*e=NULL;MarvelStage01SourceClassOwner*o=owner_of(c,&e);
    return o&&e->eager->join->native_kind==OBJ_ENEMY&&c->state==13;
}
static void run_native(Character*c,Scene*s,uint8_t state,int step,float dt)
{
    MarvelStage01CommonRuntimeActor*e=NULL;MarvelStage01SourceClassOwner*o=owner_of(c,&e);
    if(!o||c->scene!=s||!run(o,e,state,step,dt))if(o)fail(o,find(o,e->eager));
}
static const char*idle(const Character*c)
{
    MarvelStage01CommonRuntimeActor*e=NULL;MarvelStage01SourceClassOwner*o=owner_of(c,&e);
    return o?o->services->idle_anim(o->services->ctx,find(o,e->eager)):NULL;
}
static const CharacterVT vt={.runState=run_native,.idleAnim=idle,.isInStateKO=is_ko,.isInStateHurt=is_hurt,.isInStateKnockdown=is_knockdown};
bool marvel_stage01_source_class_owner_prepare(MarvelStage01SourceClassOwner*o,MarvelStage01SubtypeRuntime*r,
    const MarvelStage01SourceClassServices*s)
{
    if(!o||o->configured||!r||!s||!s->ctx||!s->owns_source_effectivity||!s->register_fsm_state||
       !s->state_visit||!s->read_class_bool||!s->component_visit||!s->special_visit||!s->idle_anim||!s->fault)return false;
    o->subtypes=r;o->services=s;
    o->common_class=(MarvelCommonRuntimeClassOps){.ctx=o,.owns_class=owns,.add_states=add_states,.run_state=run,
        .read_class_bool=read_bool,.read_ko_state=ko_state,.subtype_dispatch=&vt,.visit_component=component,.visit_special=special};
    o->configured=true;return true;
}
