#include "marvel_stage01_enemy_spawn_sequence_input.h"
#include <string.h>
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool eligible(MarvelCookedStageType t)
{
    return t==MARVEL_COOKED_STAGE_ENEMY||t==MARVEL_COOKED_STAGE_ENEMY_RUSHER||
        t==MARVEL_COOKED_STAGE_TROOPER_SHIELD||t==MARVEL_COOKED_STAGE_BEETLE;
}
static const MarvelCookedRoleField*child(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,size_t index)
{
    const MarvelCookedRoleField*out=NULL;
    for(size_t n=0;n<a->field_count;++n){
        const MarvelCookedRoleField*f=c->fields+a->first_field+n;
        if(f->depth!=1||!f->list[0]||strcmp(f->list[0],"SpawnSequences")||f->index[0]!=index)continue;
        if(out||strcmp(f->owner,"SpawnSequenceIDForList")||strcmp(f->name,"Sequence")||
           f->kind!=MARVEL_ROLE_GUID||f->width!=1||!marvel_cooked_string_equals(f->wire_type,"ParisSerializer.SpawnSequenceIDReadWriter"))return NULL;
        out=f;
    }
    return out;
}
bool marvel_stage01_enemy_spawn_sequence_input(const MarvelStage01TypedCatalog*c,size_t ordinal,
    MarvelCookedGuid*ids,size_t capacity,MarvelStage01EnemySpawnSequenceInput*out)
{
    if(!c||!out||ordinal>=c->object_count||!c->accepted_scene.data||!c->objects||!c->fields)return false;
    const MarvelStage01TypedActor*a=c->objects+ordinal;
    if(!eligible(a->type)||a->first_field>c->field_count||a->field_count>c->field_count-a->first_field||a->is_texture)return false;
    const MarvelCookedRoleField*n=marvel_stage01_typed_scalar(c,a,"Enemy","SpawnSequences"),
       *attack=marvel_stage01_typed_scalar(c,a,"Enemy","SpawnSequenceAttackID");
    if(!n||n->kind!=MARVEL_ROLE_LIST_COUNT||n->value.count>capacity||
       (n->value.count&&!ids)||!attack||attack->kind!=MARVEL_ROLE_GUID||attack->width!=1||
       !marvel_cooked_string_equals(attack->wire_type,"ParisSerializer.EnemyAttackIDReadWriter")||
       marvel_stage01_typed_scalar(c,a,"Enemy","SpawnSequence"))return false;
    size_t actual=0;
    for(size_t i=0;i<a->field_count;++i){
        const MarvelCookedRoleField*f=c->fields+a->first_field+i;
        if(f->depth==1&&f->list[0]&&!strcmp(f->list[0],"SpawnSequences")){
            if(f->index[0]>=n->value.count)return false;
            ++actual;
        }
    }
    if(actual!=n->value.count)return false;
    for(size_t i=0;i<n->value.count;++i)if(!child(c,a,i))return false;
    for(size_t i=0;i<n->value.count;++i)ids[i]=child(c,a,i)->value.guid[0];
    *out=(MarvelStage01EnemySpawnSequenceInput){.catalog=c,.actor=a,.local_attack_reference=attack,
        .list_count=n,.source_ordinal=ordinal,.count=n->value.count,.legacy_id={{0}},.ids=ids};return true;
}
bool marvel_stage01_enemy_spawn_sequence_input_matches(const MarvelStage01EnemySpawnSequenceInput*v)
{
    if(!v||!v->catalog||v->source_ordinal>=v->catalog->object_count||v->actor!=v->catalog->objects+v->source_ordinal||
       !eligible(v->actor->type)||!eq(v->legacy_id,(MarvelCookedGuid){0})||!v->list_count||
       v->list_count!=marvel_stage01_typed_scalar(v->catalog,v->actor,"Enemy","SpawnSequences")||
       v->list_count->kind!=MARVEL_ROLE_LIST_COUNT||v->list_count->value.count!=v->count||
       v->local_attack_reference!=marvel_stage01_typed_scalar(v->catalog,v->actor,"Enemy","SpawnSequenceAttackID")||
       (v->count&&!v->ids))return false;
    for(size_t i=0;i<v->count;++i){
        const MarvelCookedRoleField*f=child(v->catalog,v->actor,i);
        if(!f||!eq(f->value.guid[0],v->ids[i]))return false;
    }
    return true;
}
