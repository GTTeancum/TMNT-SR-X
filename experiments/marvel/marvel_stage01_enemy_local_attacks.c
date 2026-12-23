#include "marvel_stage01_enemy_local_attacks.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static bool fail(MarvelStage01EnemyLocalAttacks*a){if(a)a->failed=true;return false;}
int marvel_stage01_source_attack_state_index(MarvelCookedStageType type,MarvelCookedBytes name)
{
    const char*base[]={"AttackMelee","AttackRanged","Charge","DiveAttack","JumpAttack","StrafeAttack","GrabAttack","GrabDiveAttack"};
    for(int i=0;i<8;++i)if(marvel_cooked_string_equals(name,base[i]))return i;
    if(type==MARVEL_COOKED_STAGE_BEETLE){
        if(marvel_cooked_string_equals(name,"Reposition (Boss)"))return 8;
        if(marvel_cooked_string_equals(name,"ElectroBeam (Beetle)"))return 9;
        if(marvel_cooked_string_equals(name,"MultiShot (Beetle)"))return 10;
    }
    return -1;
}
static const MarvelCookedRoleField *row(const MarvelStage01LiveCharacter*a,const char*list,size_t index,
    const char*owner,const char*name,MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField *f=a->room->plan->catalog->fields+a->source->first_field,*out=NULL;
    for(size_t i=0;i<a->source->field_count;++i){const MarvelCookedRoleField*v=f+i;
        if(v->depth==1&&v->list[0]&&!strcmp(v->list[0],list)&&v->index[0]==index&&
           !strcmp(v->owner,owner)&&!strcmp(v->name,name)&&v->kind==kind&&v->width==width){if(out)return NULL;out=v;}}
    return out;
}
static const MarvelCookedRoleField *attack_row(const MarvelStage01LiveCharacter*a,const char*list,size_t index,size_t item)
{
    const MarvelCookedRoleField*f=a->room->plan->catalog->fields+a->source->first_field,*out=NULL;
    for(size_t i=0;i<a->source->field_count;++i){const MarvelCookedRoleField*v=f+i;
        if(v->depth==2&&v->list[0]&&v->list[1]&&!strcmp(v->list[0],list)&&!strcmp(v->list[1],"AttackList")&&
           v->index[0]==index&&v->index[1]==item&&!strcmp(v->owner,"CharacterAttackInfo")&&!strcmp(v->name,"AttackID")&&
           v->kind==MARVEL_ROLE_GUID&&v->width==2){if(out)return NULL;out=v;}}
    return out;
}
static bool bind_source(MarvelStage01EnemyLocalAttacks*o,MarvelStage01EnemyAttackSetting*v,const char*list,size_t i,bool ranged)
{
    MarvelStage01LiveCharacter*a=o->actor;
    v->id=row(a,list,i,"EnemyAttackSettings","ID",MARVEL_ROLE_GUID,1);
    v->state=row(a,list,i,"EnemyAttackSettings","EnemyAttackState",MARVEL_ROLE_STRING,2);
    const MarvelCookedRoleField*n=row(a,list,i,"EnemyAttackSettings","AttackList",MARVEL_ROLE_LIST_COUNT,0);
    if(!v->id||!v->state||!n)return false;
    v->attack_count=n->value.count;v->index=i;v->ranged=ranged;
    v->state_index=marvel_stage01_source_attack_state_index(a->source->type,v->state->value.text[1]);
    return true;
}
static bool setup_can_grab(MarvelStage01EnemyLocalAttacks*o)
{
    o->can_grab=false;
    for(int k=0;k<2;++k){
        const char*list=k?"RangedAttacks":"MeleeAttacks";MarvelStage01EnemyAttackSetting*rows=k?o->ranged:o->melee;
        size_t count=k?o->ranged_count:o->melee_count;
        for(size_t i=0;i<count;++i){
            const MarvelStage01EnemyAttackSetting*v=rows+i;
            for(size_t j=0;j<v->attack_count;++j){
                const MarvelCookedRoleField*f=attack_row(o->actor,list,i,j);size_t ordinal;const AttackStats*attack=NULL;
                if(!f||!marvel_native_attack_owner_read(o->global,f,MARVEL_ATTACK_CAST_ENEMY,&ordinal,&attack)||!attack)return false;
                if(attack->canInitiateGrab)o->can_grab=true;
            }
            if(v->state_index==6||v->state_index==7)o->can_grab=true;
        }
    }
    o->actor->native.enemy.cls.canGrab=o->can_grab;
    return true;
}
static bool setup(MarvelStage01EnemyLocalAttacks*o)
{
    MarvelStage01LiveCharacter*a=o->actor;
    for(int k=0;k<2;++k){
        const char*list=k?"RangedAttacks":"MeleeAttacks";MarvelStage01EnemyAttackSetting*rows=k?o->ranged:o->melee;
        size_t count=k?o->ranged_count:o->melee_count;
        for(size_t i=0;i<count;++i){
            MarvelStage01EnemyAttackSetting*v=rows+i;
            const MarvelCookedRoleField*d=row(a,list,i,"EnemyAttackSettings","MinDistance",MARVEL_ROLE_F32,1);
            if(!d||!isfinite(d->value.floatv[0]))return false;
            v->range_category=k?4u:2u;v->min_dist_square=d->value.floatv[0]*d->value.floatv[0];
            v->first_attack=NULL;
            if(v->attack_count){
                const MarvelCookedRoleField*f=attack_row(a,list,i,0);size_t ordinal;
                if(!f||!marvel_native_attack_owner_read(o->global,f,MARVEL_ATTACK_CAST_BASE,&ordinal,&v->first_attack))return false;
                if(v->first_attack&&attackIsMelee(v->first_attack)&&
                   !o->ops->read_attack_reach(o->ops->ctx,a,v->first_attack,&v->reach,&v->depth))return false;
            }
            v->direction=0;
            const char*dirs[]={"DirectionStraight","DirectionDown","DirectionUp"};unsigned bits[]={2,8,4};
            for(size_t z=0;z<3;++z){
                const MarvelCookedRoleField*f=row(a,list,i,"EnemyAttackSettings",dirs[z],MARVEL_ROLE_BOOL,1);
                if(!f)return false;
                if(f->value.flag)v->direction|=bits[z];
            }
            /* Setup ORs source reaction flags. Original retained fields
             * remain bound in every instance, no stock combat selectors. */
            const char*reactions[]={"ChanceGrudgeReaction","ChancePostGrudgeReaction","ChanceProximityReaction","ChanceBlockCounterReaction"};
            for(size_t z=0;z<4;++z){
                const MarvelCookedRoleField*f=row(a,list,i,"EnemyAttackSettings",reactions[z],MARVEL_ROLE_I32,1);
                if(!f)return false;
                if(f->value.intv[0]>0)v->reaction|=8u<<z;
            }
            if(!o->ops->finish_original_settings_setup(o->ops->ctx,a,v))return false;
            v->configured=true;
        }
    }
    return o->ops->finish_enemy_setup_attacks(o->ops->ctx,a);
}
bool marvel_stage01_enemy_local_load(MarvelStage01EnemyLocalAttacks*o,MarvelStage01LiveCharacter*a,
    const MarvelNativeAttackOwner*g,const MarvelStage01EnemyAttackOps*ops)
{
    if(!o||o->configured||o->failed||!a||!a->source||a->join->native_kind!=OBJ_ENEMY||
       !g||!marvel_native_attack_owner_still_live(g)||!ops||!ops->read_attack_reach||
       !ops->finish_original_settings_setup||!ops->finish_enemy_setup_attacks)return false;
    const MarvelStage01TypedCatalog*c=a->room->plan->catalog;
    const MarvelCookedRoleField*m=marvel_stage01_typed_scalar(c,a->source,"Enemy","MeleeAttacks"),
        *r=marvel_stage01_typed_scalar(c,a->source,"Enemy","RangedAttacks");
    if(!m||!r||m->kind!=MARVEL_ROLE_LIST_COUNT||r->kind!=MARVEL_ROLE_LIST_COUNT||
       m->value.count>SIZE_MAX/sizeof *o->melee||r->value.count>SIZE_MAX/sizeof *o->ranged)return false;
    o->actor=a;o->global=g;o->ops=ops;o->melee_count=m->value.count;o->ranged_count=r->value.count;
    o->melee=calloc(o->melee_count?o->melee_count:1,sizeof *o->melee);
    o->ranged=calloc(o->ranged_count?o->ranged_count:1,sizeof *o->ranged);
    if(!o->melee||!o->ranged)return fail(o);
    for(size_t i=0;i<o->melee_count;++i)if(!bind_source(o,o->melee+i,"MeleeAttacks",i,false))return fail(o);
    for(size_t i=0;i<o->ranged_count;++i)if(!bind_source(o,o->ranged+i,"RangedAttacks",i,true))return fail(o);
    if(!setup_can_grab(o)||!setup(o))return fail(o);
    o->configured=true;return true;
}
bool marvel_stage01_enemy_local_reset(MarvelStage01EnemyLocalAttacks*o)
{
    if(!o||!o->configured||o->failed||!marvel_native_attack_owner_still_live(o->global)||!setup(o))return fail(o);
    for(size_t i=0;i<o->melee_count;++i)o->melee[i].instance=(MarvelStage01EnemyAttackInstance){0};
    for(size_t i=0;i<o->ranged_count;++i)o->ranged[i].instance=(MarvelStage01EnemyAttackInstance){0};
    return true;
}
bool marvel_stage01_enemy_local_release(MarvelStage01EnemyLocalAttacks*o)
{
    if(!o||!o->actor||o->actor->admitted)return false;
    free(o->melee);free(o->ranged);o->melee=NULL;o->ranged=NULL;o->configured=false;return true;
}
