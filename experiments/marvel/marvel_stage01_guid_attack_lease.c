#include "marvel_stage01_guid_attack_lease.h"
#include <string.h>

static bool eq(MarvelCookedGuid a,MarvelCookedGuid b)
{return !memcmp(&a,&b,sizeof a);}
static bool cast_ok(MarvelStage01GlobalAttackCast c,MarvelCookedAttackClass a)
{
    switch(c){
    case MARVEL_ATTACK_CAST_BASE:return a>=MARVEL_ATTACK_PLAIN&&a<=MARVEL_ATTACK_PROJECTILE;
    case MARVEL_ATTACK_CAST_MELEE:return a==MARVEL_ATTACK_MELEE||a==MARVEL_ATTACK_ENEMY||a==MARVEL_ATTACK_PLAYER;
    case MARVEL_ATTACK_CAST_ENEMY:return a==MARVEL_ATTACK_ENEMY;
    case MARVEL_ATTACK_CAST_PLAYER:return a==MARVEL_ATTACK_PLAYER;
    case MARVEL_ATTACK_CAST_PROJECTILE:return a==MARVEL_ATTACK_PROJECTILE;
    default:return false;
    }
}
static bool final(const MarvelCookedRoleField*f,MarvelStage01GlobalAttackCast c,MarvelCookedGuid*out)
{
    if(!f||f->kind!=MARVEL_ROLE_GUID||c<MARVEL_ATTACK_CAST_BASE||c>MARVEL_ATTACK_CAST_PROJECTILE)return false;
    if(marvel_cooked_string_equals(f->wire_type,"ParisSerializer.AttackIDReadWriter")){
        if(f->width!=2)return false;
        *out=f->value.guid[1];return true;
    }
    static const struct {
        const char*tag;MarvelStage01GlobalAttackCast cast;
    } derived[]={
      {"ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.MeleeAttackStats, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]",MARVEL_ATTACK_CAST_MELEE},
      {"ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.EnemyAttackStats, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]",MARVEL_ATTACK_CAST_ENEMY},
      {"ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.PlayerAttackStats, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]",MARVEL_ATTACK_CAST_PLAYER},
      {"ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.ProjectileAttackStats, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]",MARVEL_ATTACK_CAST_PROJECTILE}
    };
    for(size_t n=0;n<sizeof derived/sizeof derived[0];n++)
      if(marvel_cooked_string_equals(f->wire_type,derived[n].tag)){
        if(f->width!=3||c!=derived[n].cast)return false;
        *out=f->value.guid[2];return true;
      }
    return false; /* EnemyAttackID is local; AttackGroup not a global AttackStats */
}
MarvelStage01GuidAttackResult marvel_stage01_guid_attack_source(
    const MarvelCookedAttackCatalog*c,const MarvelCookedRoleField*f,
    MarvelStage01GlobalAttackCast k,MarvelStage01GuidAttackSource*out)
{
    MarvelCookedGuid id,empty={0};
    if(!out||!final(f,k,&id))return MARVEL_GUID_ATTACK_INVALID;
    if(eq(id,empty))return MARVEL_GUID_ATTACK_EMPTY;
    if(!c||!c->source.data||!c->source.size||!c->occurrences||!c->count)return MARVEL_GUID_ATTACK_INVALID;
    for(size_t i=0;i<c->count;i++){
        const MarvelCookedAttackOccurrence*a=&c->occurrences[i];
        if(a->source_ordinal!=i)return MARVEL_GUID_ATTACK_INVALID;
        if(eq(a->row.id,id)){
            if(!cast_ok(k,a->row.kind))return MARVEL_GUID_ATTACK_WRONG_CLASS;
            *out=(MarvelStage01GuidAttackSource){id,a,k};return MARVEL_GUID_ATTACK_FOUND;
        }
    }
    return MARVEL_GUID_ATTACK_MISSING;
}
bool marvel_stage01_guid_attack_verify(const MarvelCookedAttackCatalog*c,
    const MarvelCookedRoleField*f,MarvelStage01GlobalAttackCast k,
    const MarvelAttackLineageMount*m,size_t emitted,const void*live,MarvelStage01GuidAttackSource*out)
{
    if(!m||m->catalog!=c||!live||!out)return false;
    MarvelStage01GuidAttackSource s;
    if(marvel_stage01_guid_attack_source(c,f,k,&s)!=MARVEL_GUID_ATTACK_FOUND)return false;
    MarvelAttackEmissionObservation v;
    if(marvel_attack_lineage_verify_occurrence(m,emitted,live,&v)!=MARVEL_ATTACK_LINEAGE_OK||
        v.source_ordinal!=s.occurrence->source_ordinal||
        !eq(v.source.final_id,s.final_id)||v.source.authored_class!=s.occurrence->row.kind)return false;
    *out=s;return true;
}
