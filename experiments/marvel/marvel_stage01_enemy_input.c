#include "marvel_stage01_enemy_input.h"
#include <string.h>

static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size && (!a.size || (a.data && b.data && !memcmp(a.data,b.data,a.size)));}
static bool named(const MarvelCookedRoleField*f,const char*owner,const char*name)
{return !strcmp(f->owner,owner)&&!strcmp(f->name,name);}
static bool wire(const MarvelCookedRoleField*f,const char*s)
{return marvel_cooked_string_equals(f->wire_type,s);}
static MarvelStage01EnemyRefKind ref(const MarvelCookedRoleField*f)
{
    if(named(f,"AnimatedGameObject","AnimationSet"))return MARVEL_ENEMY_REF_PRIMARY_ANIMATOR;
    if(named(f,"Character","EquipmentAnimationSet"))return MARVEL_ENEMY_REF_EQUIPMENT_ANIMATOR;
    if(wire(f,"ParisSerializer.AnimationIDReadWriter"))return MARVEL_ENEMY_REF_CLIP;
    if(wire(f,"ParisSerializer.SoundIDReadWriter"))return MARVEL_ENEMY_REF_SOUND;
    if(wire(f,"ParisSerializer.EnemyAttackIDReadWriter"))return MARVEL_ENEMY_REF_LOCAL_ATTACK;
    if(wire(f,"ParisSerializer.AttackIDReadWriter")||
       wire(f,"ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.MeleeAttackStats, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]")||
       wire(f,"ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.EnemyAttackStats, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]"))
        return MARVEL_ENEMY_REF_ATTACK;
    if(wire(f,"ParisSerializer.EnemyAttackGroupIDReadWriter"))return MARVEL_ENEMY_REF_ATTACK_GROUP;
    if(wire(f,"ParisSerializer.EnemyAttackStateIDReadWriter"))return MARVEL_ENEMY_REF_ATTACK_STATE;
    if(wire(f,"ParisSerializer.SpawnSequenceIDReadWriter"))return MARVEL_ENEMY_REF_SPAWN_SEQUENCE;
    if(wire(f,"ParisSerializer.KnockdownTypeIDReadWriter"))return MARVEL_ENEMY_REF_KNOCKDOWN;
    if(wire(f,"ParisSerializer.GroupIDReadWriter"))return MARVEL_ENEMY_REF_GROUP;
    if(named(f,"EnemyRusher","RiderPath"))return MARVEL_ENEMY_REF_ACTOR_KEY;
    if(!strcmp(f->owner,"Character")&&(!strcmp(f->name,"DeathFXPath")||
       !strcmp(f->name,"HealthRegenFXPath")||!strcmp(f->name,"PreDeathFXPath")||!strcmp(f->name,"StaggerVFXPath")))return MARVEL_ENEMY_REF_FX_KEY;
    if(named(f,"NonPlayerCharacter","PickupToDropHandle")||named(f,"NonPlayerCharacter","TriggerHandle")||
       named(f,"Enemy","SpawnerHandle"))return MARVEL_ENEMY_REF_SCENE_HANDLE;
    if(!strcmp(f->owner,"Boss")&&(!strcmp(f->name,"IntroCutsceneObjectName")||
       !strcmp(f->name,"OutroCutsceneObjectName")||!strcmp(f->name,"PostCreditCutsceneObjectName")))return MARVEL_ENEMY_REF_SCENE_NAME;
    return MARVEL_ENEMY_REF_NONE;
}
typedef struct Capture {MarvelStage01EnemyInput out;size_t cap;bool found;} Capture;
static bool collect(void*ctx,const MarvelCookedRoleField*f)
{
    Capture*c=ctx;
    if(c->out.field_count>=c->cap)return false;
    MarvelStage01EnemyRefKind k=ref(f);
    if(k==MARVEL_ENEMY_REF_PRIMARY_ANIMATOR){
        if(c->found||f->kind!=MARVEL_ROLE_STRING||f->width!=1||!f->value.text[0].size)return false;
        c->found=true;c->out.animator_key=f->value.text[0];
    }
    c->out.fields[c->out.field_count++]=(MarvelStage01EnemyField){.original=*f,.dependency=k};
    return true;
}
bool marvel_stage01_enemy_input_read(const MarvelStage01EnemySource*s,
    MarvelStage01EnemyField*staging,size_t cap,MarvelStage01EnemyInput*out)
{
    if(!s||!staging||!cap||!out||!s->scene_owner||!s->source_generation)return false;
    MarvelCookedStageType t=marvel_cooked_stage01_role_type(s->prefix.reader_name);
    if(t!=MARVEL_COOKED_STAGE_ENEMY && t!=MARVEL_COOKED_STAGE_ENEMY_RUSHER &&
       t!=MARVEL_COOKED_STAGE_TROOPER_SHIELD && t!=MARVEL_COOKED_STAGE_BEETLE)return false;
    Capture c={.out={.source=*s,.type=t,.fields=staging},.cap=cap};
    MarvelCookedReader r=s->typed_tail;
    if(!marvel_cooked_stage01_role_read(&r,t,collect,&c)||!c.found)return false;
    *out=c.out;return true;
}
bool marvel_stage01_enemy_input_lease_matches(const MarvelStage01EnemyInput*i,
    const MarvelStage01EnemyInputOps*ops,uint64_t lease)
{
    if(!i||!ops||!lease||!i->source.scene_owner||!i->source.source_generation||
       !i->field_count||!i->animator_key.size||
       !ops->owns_actual_source_row||!ops->read_live_primary||!ops->owns_reached_init_dependencies||
       !ops->owns_actual_source_row(ops->ctx,i))return false;
    MarvelStage01EnemyResourceProof q={0};
    return ops->read_live_primary(ops->ctx,i,&q)&&q.resource_id&&q.retained_lease&&
      q.parse_generation&&same(i->animator_key,q.exact_key)&&
      ops->owns_reached_init_dependencies(ops->ctx,i,&q,lease);
}

MarvelStage01LocalAttackResult marvel_stage01_enemy_local_attack_source(
    const MarvelStage01EnemyInput*i,const MarvelStage01EnemyField*ref,
    MarvelStage01LocalAttack*out)
{
    if(!i||!ref||!out||!i->fields||!i->field_count||ref->dependency!=MARVEL_ENEMY_REF_LOCAL_ATTACK||
       !wire(&ref->original,"ParisSerializer.EnemyAttackIDReadWriter")||
       ref->original.kind!=MARVEL_ROLE_GUID||ref->original.width!=1)return MARVEL_ENEMY_LOCAL_INVALID;
    bool belongs=false;
    for(size_t n=0;n<i->field_count;n++)if(&i->fields[n]==ref){belongs=true;break;}
    if(!belongs)return MARVEL_ENEMY_LOCAL_INVALID;
    MarvelCookedGuid g=ref->original.value.guid[0],empty={0};
    if(!memcmp(&g,&empty,sizeof g))return MARVEL_ENEMY_LOCAL_EMPTY;
    const char*lists[]={"MeleeAttacks","RangedAttacks"};
    for(size_t a=0;a<2;a++)for(size_t n=0;n<i->field_count;n++){
        const MarvelCookedRoleField*f=&i->fields[n].original;
        if(f->depth!=1||strcmp(f->list[0],lists[a])||!named(f,"EnemyAttackSettings","ID")||
            f->kind!=MARVEL_ROLE_GUID||f->width!=1)continue;
        if(!memcmp(&g,&f->value.guid[0],sizeof g)){
            *out=(MarvelStage01LocalAttack){a==0,f->index[0],&i->fields[n]};return MARVEL_ENEMY_LOCAL_FOUND;
        }
    }
    return MARVEL_ENEMY_LOCAL_MISSING;
}
