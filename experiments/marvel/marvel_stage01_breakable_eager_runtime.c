#include "marvel_stage01_breakable_eager_runtime.h"
#include <string.h>
#include <math.h>
static bool fail(MarvelStage01BreakableEagerRuntime*o){if(o)o->failed=true;return false;}
static bool actual(const MarvelStage01BreakableEagerRuntime*o,const MarvelStage01SubtypeActor*s)
{
    const MarvelStage01LiveCharacter*a=s?s->actor:NULL;const MarvelStage01SourceRegistryRow*r=NULL;
    return o&&!o->failed&&o->session&&o->session->prepared&&!o->session->failed&&s&&a&&s->runtime==&o->session->subtypes&&
       (s->type==MARVEL_COOKED_STAGE_BREAKABLE||s->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE)&&a->source->type==s->type&&a->join->native_kind==OBJ_BREAKABLE&&!a->pool_allocated&&
       a->admitted&&a->base.initialized&&!a->failed&&marvel_stage01_source_registry_find_body(o->session->registry,&a->native.common.obj,&r)&&
       r&&r->source==a->source&&r->member_id&&!r->pooled&&!r->external;
}
static MarvelStage01BreakableEagerEntry*entry(MarvelStage01BreakableEagerRuntime*o,MarvelStage01SubtypeActor*s,bool create)
{
    if(!actual(o,s))return NULL;
    for(size_t i=0;i<o->count;++i)if(o->rows[i].source==s)return o->rows+i;
    if(!create||o->count>=13)return NULL;
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!marvel_stage01_source_registry_find_body(o->session->registry,&s->actor->native.common.obj,&r)||!r)return NULL;
    MarvelStage01BreakableEagerEntry*v=o->rows+o->count++;v->source=s;v->member=r->member_id;return v;
}
static const MarvelCookedRoleField*field(const MarvelStage01SubtypeActor*s,const char*owner,const char*name,MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(s->actor->room->plan->catalog,s->actor->source,owner,name);
    return f&&f->kind==kind&&f->width==width?f:NULL;
}
static bool init(MarvelStage01BreakableEagerRuntime*o,MarvelStage01SubtypeActor*s)
{
    MarvelStage01BreakableEagerEntry*v=entry(o,s,true);
    const MarvelCookedRoleField*color=field(s,"Breakable","HurtTintedColor",MARVEL_ROLE_RGBA,4);
    Character*c=&s->actor->native.common;
    if(!v||v->initialized||!color||!c->cls||c->cls!=&s->actor->native.breakable.cls)return false;
    /* Original Breakable.Init sets KnockdownSound.ID to actual HurtSound.ID.
     * Native source class mutable binding is already exact source read. */
    memcpy(s->actor->native.breakable.cls.knockdownSound,c->cls->hurtSound,sizeof c->cls->hurtSound);
    /* Original TintedFlashAnimation.CreateLerp(FlashMode0,HurtTintedColor,
     * Transparent,0,.2,0). Source time step .01, Ceil(duration/step),
     * actual FNA Color.Lerp MathHelper.Lerp then conv.i4. */
    const float step=.01f,duration=.2f;
    if((int)ceil((double)(duration/step))!=20)return false;
    for(size_t i=0;i<20;++i){
        const float t=((float)i*step)/duration;
        for(size_t k=0;k<4;++k){const float from=color->value.rgba[k];
          v->colors[i][k]=(uint8_t)(int)(from+(0.f-from)*t);}
    }
    v->hurt_flash=(FlashAnim){step,FLASH_MODE_FLASH,20,v->colors};
    v->initialized=true;return true;
}
static bool reset(MarvelStage01BreakableEagerRuntime*o,MarvelStage01SubtypeActor*s)
{
    MarvelStage01BreakableEagerEntry*v=entry(o,s,false);MarvelStage01LiveCharacter*a=s->actor;Character*c=&a->native.common;
    const MarvelCookedRoleField*sp=field(s,"Breakable","SpawnerHandle",MARVEL_ROLE_GUID,1),
       *playfield=field(s,"Breakable","IsPlayfield",MARVEL_ROLE_BOOL,1),
       *spawn=field(s,"Breakable","SpawnAnim",MARVEL_ROLE_STRING,1),*fall=field(s,"Breakable","FallAnim",MARVEL_ROLE_STRING,1),
       *idle=field(s,"Character","IdleAnim",MARVEL_ROLE_STRING,1),*ground=field(s,"Breakable","CanOnlyBreakOnGround",MARVEL_ROLE_BOOL,1);
    if(!v||!v->initialized||v->reset_visits!=a->reset_visits||v->reset_visits==UINT64_MAX||!sp||memcmp(sp->value.guid[0].identity,(MarvelCookedGuid){0}.identity,16)||!playfield||playfield->value.flag||
       !spawn||spawn->value.text[0].size||!fall||fall->value.text[0].size||!idle||!ground||!a->base.body_present||
       ((v->reset_visits==0&&c->state!=255)||(v->reset_visits!=0&&
          (c->state!=1||v->post_reset_visit!=v->reset_visits||a->post_reset_visit!=a->reset_visits)))||
       a->base.state_count!=10||!idle->value.text[0].size||idle->value.text[0].size>=123)return false;
    /* Original SetupSpawner sees genuine empty GUID. Original source
     * Breakable.Reset has no spawn/fall clips in these actual rows; exact
     * ChangeState(Idle1) invokes new state Init immediately (not deferred). */
    v->post_death_fx=v->spawner=NULL;
    /* Source FSM.ChangeState #9758 always visits old valid state Quit
       (phase4) before storing previous/current, even when same state.
       Original Breakable.StateIdle #4979 phase4 calls virtual
       Character.set_CanBeHurt(true) -> DamageTaker.set_CanBeHurt #20138
       direct backing field. The genuine second pre-tick reset's old Idle1
       therefore must execute this exact source Quit, not force state255. */
    c->nextState=1;
    if(c->state==1)c->canBeHurt=true;
    c->previousState=c->state;c->state=1;
    char key[128];memcpy(key,idle->value.text[0].data,idle->value.text[0].size);key[idle->value.text[0].size]=0;
    if(c->obj.flipped){char flipped[128];strcpy(flipped,key);strcat(flipped,"flip");
      if(animFind(c->anim.set,flipped)>=0)strcpy(key,flipped);}
    if(!marvel_stage01_common_actor_play(&a->base,key,false,1.f))return false;
    if(ground->value.flag&&!a->native.breakable.hasLanded)c->canBeHurt=false;
    c->stateChanged=true;c->nextState=255;
    ++v->change_state_visits;
    v->reset=true;v->post_reset=false;++v->reset_visits;return true;
}
bool marvel_stage01_breakable_eager_prepare(MarvelStage01BreakableEagerRuntime*o,MarvelStage01EagerSession*s)
{
    if(!o||o->session||!s)return false;o->session=s;return true;
}
bool marvel_stage01_breakable_eager_visit(void*u,MarvelStage01SubtypeActor*s,MarvelStage01SubtypeVisit v,float dt)
{
    MarvelStage01BreakableEagerRuntime*o=u;
    if(dt!=0.f||!actual(o,s))return fail(o);
    switch(v){
    case MARVEL_SUB_BREAKABLE_HURT_FLASH:return init(o,s)||fail(o);
    case MARVEL_SUB_BREAKABLE_RESET_SPAWNER_AND_STATE:return reset(o,s)||fail(o);
    case MARVEL_SUB_BREAKABLE_RESET_CUBE_SAVE:{
        MarvelStage01BreakableEagerEntry*x=entry(o,s,false);
        const MarvelCookedRoleField*f=field(s,"NonPlayerCharacter","PickupToDropHandle",MARVEL_ROLE_GUID,1);
        /* Actual sole CosmicCubeBreakable has a TriggerHandle to actual
         * CubePickup but empty PickupToDropHandle; derived Reset's
         * get_PickupToDrop returns null. No save query is reached. */
        return (x&&x->reset&&s->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE&&f&&
          !memcmp(f->value.guid[0].identity,(MarvelCookedGuid){0}.identity,16))||fail(o);}
    case MARVEL_SUB_POST_RESET:{
        MarvelStage01BreakableEagerEntry*x=entry(o,s,false);
        /* No Breakable override of PostReset in source. Shared Character
         * PostReset already executed actual component list. */
        if(!x||!x->reset||x->reset_visits!=s->actor->reset_visits||x->post_reset_visit>=x->reset_visits)return fail(o);
        x->post_reset_visit=x->reset_visits;x->post_reset=true;return true;}
    default:return false;
    }
}
bool marvel_stage01_breakable_eager_bool(void*u,const MarvelStage01SubtypeActor*s,MarvelStage01CommonBool k,bool*out)
{
    MarvelStage01BreakableEagerRuntime*o=u;
    /* Character.get_CanToggleShadow is exact literal true; no concrete
     * Breakable override, unlike Enemy source. */
    if(!out||!actual(o,s)||k!=MARVEL_COMMON_CAN_TOGGLE_SHADOW)return false;
    *out=true;return true;
}
bool marvel_stage01_breakable_eager_special(void*u,MarvelStage01SubtypeActor*s,MarvelStage01CommonVisit v,float dt,bool flag)
{
    (void)dt;(void)flag;MarvelStage01BreakableEagerRuntime*o=u;
    if(!actual(o,s)||v!=MARVEL_COMMON_SOURCE_PAUSED_OVERLAYS)return false;
    MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&o->session->common->common,&s->actor->native.common);
    if(!a)return false;
    /* Character.set_Paused visits additional OverlayComponents. Actual
     * Breakable does not construct another source class component; High
     * has already applied ordinary overlay setter. */
    for(size_t i=0;i<a->component_count;++i)if(a->components[i]!=&a->character->overlay)return false;
    return true;
}
