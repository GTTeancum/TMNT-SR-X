#include "marvel_stage01_character_pool_source.h"
bool marvel_stage01_character_pool_source(const MarvelStage01TypedCatalog *c,
    MarvelStage01CharacterPoolRequest *out,size_t capacity,size_t *count)
{
    static const char *names[]={"DeathFXPath","PreDeathFXPath","HealthRegenFXPath"};
    if(!c||!out||!count||c->staged||!c->accepted_scene.data||!c->objects||!c->fields)return false;
    size_t n=0;
    for(size_t i=0;i<c->object_count;++i) {
        const MarvelStage01TypedActor *a=c->objects+i;
        if(a->is_texture)continue;
        switch(a->type){
        case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:
        case MARVEL_COOKED_STAGE_TROOPER_SHIELD:case MARVEL_COOKED_STAGE_BEETLE:
        case MARVEL_COOKED_STAGE_BREAKABLE:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:break;
        default:continue;
        }
        for(unsigned k=0;k<3;++k) {
            const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(c,a,"Character",names[k]);
            if(!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1||f->wire_type.size)return false;
            if(!f->value.text[0].size)continue; /* original empty path skips AddPool */
            if(n>=capacity||!f->value.text[0].data)return false;
            out[n++]=(MarvelStage01CharacterPoolRequest){i,a->common.id,k,f->value.text[0],5,true};
        }
    }
    *count=n;return true;
}
