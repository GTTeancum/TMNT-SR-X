#include "marvel_stage01_native_vo.h"
#include <limits.h>
bool marvel_stage01_vo_choose(const MarvelStage01VOOps *o,const MarvelCookedVoice *voices,size_t count,bool alive,
    MarvelStage01VOCharacter *characters,size_t capacity,int32_t *sounds,size_t sound_capacity,int32_t *out)
{
    if(!o||!o->read_character_rows||!o->character_id_resolve||!o->sound_id_index||!o->random_inclusive||
        !out||!characters||!sounds||(count&&!voices)||count>sound_capacity||count>INT32_MAX)return false;
    size_t n=0,eligible=0;
    if(!o->read_character_rows(o->ctx,alive,characters,capacity,&n)||n>capacity)return false;
    for(size_t i=0;i<count;++i) {
        MarvelStage01Id id;
        if(!o->character_id_resolve(o->ctx,voices[i].character,&id))return false;
        bool present=false;
        for(size_t j=0;j<n;++j)
            if(id&&characters[j].character_info==id&&(!alive||(characters[j].active&&!characters[j].ko))) {
                present=true;break;
            }
        if(!present)continue;
        int32_t index;
        if(!o->sound_id_index(o->ctx,voices[i].sound,&index))return false;
        if(index>=0)sounds[eligible++]=index;
    }
    if(!eligible){*out=-1;return true;}
    int32_t picked;
    if(!o->random_inclusive(o->ctx,0,(int32_t)eligible-1,&picked)||picked<0||(size_t)picked>=eligible)return false;
    *out=sounds[picked];return true;
}
