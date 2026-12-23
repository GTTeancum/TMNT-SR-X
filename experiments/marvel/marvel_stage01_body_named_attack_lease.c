#include "marvel_stage01_body_named_attack_lease.h"
#include <string.h>

static bool requested_role(MarvelStage01BodyResourceRole r,MarvelCookedBytes n)
{
    return (r==MARVEL_BODY_RES_THROWN_ATTACK&&
            marvel_cooked_string_equals(n,"PlayerThrownOnOthers"))||
           (r==MARVEL_BODY_RES_GRAB_DETECTION_ATTACK&&
            marvel_cooked_string_equals(n,"PlayerGrabDetection"));
}
bool marvel_stage01_body_named_attack_source(const MarvelCookedAttackCatalog *c,
    MarvelStage01BodyResourceRole r,MarvelCookedBytes key,
    const MarvelCookedAttackOccurrence **out)
{
    if(!c||!c->source.data||!c->source.size||!c->occurrences||!out||!requested_role(r,key))
        return false;
    const MarvelCookedAttackOccurrence *found=NULL;
    for(size_t i=0;i<c->count;++i){
        const MarvelCookedAttackOccurrence *x=c->occurrences+i;
        if(x->source_ordinal!=i)return false;
        if(!found&&x->row.name.size==key.size&&x->row.name.data&&
           !memcmp(x->row.name.data,key.data,key.size))found=x;
    }
    /* Player.Init casts its actual first name result to PlayerAttackStats.
     * Never search a later same-name row to repair a class mismatch. */
    if(r==MARVEL_BODY_RES_THROWN_ATTACK&&(!found||found->row.kind!=MARVEL_ATTACK_PLAYER))
        return false;
    *out=found;return true;
}
bool marvel_stage01_body_named_attack_verify(const MarvelCookedAttackCatalog *c,
    const MarvelAttackLineageMount *m,MarvelStage01BodyResourceRole r,
    MarvelCookedBytes key,size_t ordinal,const void *actual_native,MarvelStage01BodyNamedAttack *out)
{
    if(!c||!m||!out||m->catalog!=c||m->source_rows!=c->count||!m->mounted_list||
       !m->mounted_pack.data||!m->ops)return false;
    const MarvelCookedAttackOccurrence *x=NULL;
    if(!marvel_stage01_body_named_attack_source(c,r,key,&x))return false;
    if(!x){
        /* Player.Reset original lookup null skips GenerateDamageInfo.
         * No fake row/id or successful substitute for missing provider.
         * Actual owner still proves its original true-null observation. */
        if(r!=MARVEL_BODY_RES_GRAB_DETECTION_ATTACK||actual_native||ordinal!=SIZE_MAX)
            return false;
        *out=(MarvelStage01BodyNamedAttack){r,key,NULL,SIZE_MAX,NULL,false};return true;
    }
    if(!actual_native)return false;
    MarvelAttackEmissionObservation e={0};
    if(marvel_attack_lineage_verify_occurrence(m,ordinal,actual_native,&e)!=MARVEL_ATTACK_LINEAGE_OK||
       e.source_ordinal!=x->source_ordinal||e.source.authored_class!=x->row.kind||
       memcmp(e.source.final_id.identity,x->row.id.identity,sizeof x->row.id.identity))
       return false;
    *out=(MarvelStage01BodyNamedAttack){r,key,x,ordinal,actual_native,true};return true;
}
