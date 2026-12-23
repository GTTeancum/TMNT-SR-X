#include "marvel_stage01_breakable_initial.h"
#include <string.h>
#include <math.h>
static const MarvelCookedRoleField* get(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,const char*owner,const char*name,MarvelCookedRoleValueKind k,size_t n)
{
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,owner,name);
    return f&&f->kind==k&&f->width==n?f:NULL;
}
bool marvel_stage01_breakable_initial_source(const MarvelStage01TypedCatalog*c,size_t i,MarvelStage01BreakableInitial*out)
{
    if(!c||!out||i>=c->object_count||!c->accepted_scene.data)return false;
    const MarvelStage01TypedActor*a=c->objects+i;
    if(a->type!=MARVEL_COOKED_STAGE_BREAKABLE&&a->type!=MARVEL_COOKED_STAGE_CUBE_BREAKABLE)return false;
    const MarvelCookedRoleField*spawn=get(c,a,"Breakable","SpawnAnim",MARVEL_ROLE_STRING,1),
       *fall=get(c,a,"Breakable","FallAnim",MARVEL_ROLE_STRING,1),
       *idle=get(c,a,"Character","IdleAnim",MARVEL_ROLE_STRING,1),
       *hurt=get(c,a,"Character","HurtSound",MARVEL_ROLE_STRING,1),
       *fx=get(c,a,"Breakable","PostDeathFXPath",MARVEL_ROLE_STRING,1),
       *pickup=get(c,a,"Breakable","PickupPath",MARVEL_ROLE_STRING,1),
       *sp=get(c,a,"Breakable","SpawnerHandle",MARVEL_ROLE_GUID,1),
       *color=get(c,a,"Breakable","HurtTintedColor",MARVEL_ROLE_RGBA,4),
       *ground=get(c,a,"Breakable","CanOnlyBreakOnGround",MARVEL_ROLE_BOOL,1),
       *pf=get(c,a,"Breakable","IsPlayfield",MARVEL_ROLE_BOOL,1),
       *x=get(c,a,"Breakable","DisableRepulseOnX",MARVEL_ROLE_BOOL,1),
       *y=get(c,a,"Breakable","DisableRepulseOnY",MARVEL_ROLE_BOOL,1);
    if(!spawn||spawn->value.text[0].size||!fall||fall->value.text[0].size||!idle||!idle->value.text[0].size||
       idle->value.text[0].size>120||!hurt||!fx||fx->value.text[0].size||!pickup||pickup->value.text[0].size||
       !sp||memcmp(sp->value.guid[0].identity,(MarvelCookedGuid){0}.identity,16)||!color||!ground||!pf||!x||!y)return false;
    MarvelStage01BreakableInitial v={.source=a,.idle=idle->value.text[0],.source_knockdown_sound=hurt->value.text[0],
       .can_only_ground=ground->value.flag,.playfield=pf->value.flag,.repulse_x=x->value.flag,.repulse_y=y->value.flag,
       .hurt_delay=.01f,.hurt_mode=0};
    /* Original CreateLerp(mode0,HurtTintedColor,Transparent,0,.2,0);
     * delay .01, Ceiling((0+.2+0)/.01), per-frame FNA Color.Lerp,
     * float interpolation then truncation to integer channels. */
    unsigned count=(unsigned)ceilf(.2f/v.hurt_delay);
    if(count!=20)return false;
    v.hurt_count=count;
    for(unsigned frame=0;frame<count;++frame){float t=fminf(1.f,fmaxf(0.f,((float)frame*v.hurt_delay)/.2f));
      for(unsigned k=0;k<4;++k){float value=(float)color->value.rgba[k];v.hurt_frames[frame][k]=(uint8_t)(value+(0.f-value)*t);}}
    *out=v;return true;
}
bool marvel_stage01_breakable_initial_bind(MarvelStage01SubtypeActor*s)
{
    MarvelStage01LiveCharacter*a=s?s->actor:NULL;
    MarvelStage01BreakableInitial plan;
    if(!a||s->breakable_initial_bound||a->native.common.obj.kind!=OBJ_BREAKABLE||
       !a->base.initialized||!marvel_stage01_breakable_initial_source(a->room->plan->catalog,a->join->source_ordinal,&plan)||
       plan.source!=a->source)return false;
    memcpy(s->breakable_hurt_frames,plan.hurt_frames,sizeof plan.hurt_frames);
    s->breakable_hurt_delay=plan.hurt_delay;s->breakable_hurt_mode=plan.hurt_mode;s->breakable_hurt_count=plan.hurt_count;
    s->breakable_knockdown_sound=plan.source_knockdown_sound;s->breakable_initial_bound=true;return true;
}
bool marvel_stage01_breakable_initial_reset(MarvelStage01SubtypeActor*s)
{
    MarvelStage01LiveCharacter*a=s?s->actor:NULL;
    MarvelStage01BreakableInitial plan;
    if(!a||!s->breakable_initial_bound||s->breakable_initial_reset||a->native.common.obj.kind!=OBJ_BREAKABLE||
       !marvel_stage01_breakable_initial_source(a->room->plan->catalog,a->join->source_ordinal,&plan)||plan.source!=a->source)return false;
    Character*c=&a->native.common;
    /* Actual Stage01 source SpawnerHandle empty, source SetupSpawner
     * stores null and reaches neither setup nor deactivation. */
    if(a->base.body_present&&plan.playfield&&!marvel_stage01_common_actor_set_disable_repulse(&a->base,plan.repulse_x,plan.repulse_y))return false;
    if(a->base.body_present){
        /* Actual Stage01 SpawnAnim and FallAnim empty: exact first source
         * FSM.ChangeState(1). Current source FSM has no previous state,
         * so no destructor is reached. First constructor only. */
        if(c->state!=STATE_NONE||a->base.state_count!=10)return false;
        char key[128];memcpy(key,plan.idle.data,plan.idle.size);key[plan.idle.size]=0;
        if(c->obj.flipped){memcpy(key+plan.idle.size,"flip",5);if(animFind(c->anim.set,key)<0)key[plan.idle.size]=0;}
        c->nextState=1;c->previousState=c->state;c->state=1;
        if(!marvel_stage01_common_actor_play(&a->base,key,false,1.f))return false;
        if(plan.can_only_ground&&!a->native.breakable.hasLanded)c->canBeHurt=false;
        c->stateChanged=true;c->nextState=STATE_NONE;
    }
    s->breakable_initial_reset=true;return true;
}
