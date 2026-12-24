#include "marvel_original_game_sound_instance.h"
#include <string.h>
static bool same(MarvelCookedBytes b,const char*s){return b.data&&strlen(s)==b.size&&!memcmp(b.data,s,b.size);}
static bool prefix(MarvelCookedBytes b,const char*s){size_t n=strlen(s);return b.data&&b.size>=n&&!memcmp(b.data,s,n);}
static MarvelCookedBytes line_name(MarvelCookedBytes b){
    if(!b.data)return (MarvelCookedBytes){0};
    const uint8_t*p=memchr(b.data,'_',b.size);
    if(!p||p==b.data||p+1>=b.data+b.size)return (MarvelCookedBytes){0};
    return (MarvelCookedBytes){p+1,(size_t)(b.data+b.size-p-1)};
}
bool marvel_original_game_sound_instance_init(const MarvelOriginalGameSoundInstanceOps*ops,const MarvelOriginalAudioInitOwner*o,MarvelOriginalAudioSourceInstance*x)
{
    if(!ops||!o||!x||x->game_sound_instance||x->parse_info_complete||!x->source_name.data||
       !ops->owns_actual_source_class||!ops->find_actual_player_character||!ops->find_actual_loc||
       !ops->owns_actual_source_class(ops->ctx,o,x))return false;
    x->game_sound_instance=true;
    if(prefix(x->source_name,"VO")){
        MarvelCookedBytes parts[12]={0};size_t count=0,start=0;
        for(size_t i=0;i<=x->source_name.size;i++)if(i==x->source_name.size||x->source_name.data[i]=='/'){
            if(count>=12)return false;parts[count++]=(MarvelCookedBytes){x->source_name.data+start,i-start};start=i+1;
        }
        if(count<2)return false; /* original would index part1 */
        MarvelCookedBytes character={0},line={0};
        if(same(parts[1],"Players")){
            if(count<4||parts[2].size>127)return false;
            uint8_t lower[128];for(size_t i=0;i<parts[2].size;i++){
                unsigned c=parts[2].data[i];if(c>=128)return false;lower[i]=(uint8_t)(c>='A'&&c<='Z'?c-'A'+'a':c);
            }
            if(!ops->find_actual_player_character(ops->ctx,(MarvelCookedBytes){lower,parts[2].size},&character)||
               (character.size&&!character.data))return false;
            if(same(parts[3],"Nar")){if(count<5)return false;line=line_name(parts[4]);}
            else if(same(parts[3],"Hints")){if(count<5)return false;line=parts[4];}
        }else if(count==4){character=parts[2];line=line_name(parts[3]);}
        x->source_character_name=character;
        if(line.size){
            uint8_t key[512];size_t n=2+character.size+line.size;
            if(n+2>sizeof key)return false;key[0]='v';key[1]='o';
            if(character.size)memcpy(key+2,character.data,character.size);
            memcpy(key+2+character.size,line.data,line.size);key[n]='P';key[n+1]='C';
            bool found=false;MarvelCookedBytes resolved={0};
            /* Original first checks PC-suffixed original Loc ID; only
             * if absent tests original unsuffixed LocID.IsValid. */
            if(!ops->find_actual_loc(ops->ctx,(MarvelCookedBytes){key,n+2},&resolved,&found))return false;
            if(!found&&!ops->find_actual_loc(ops->ctx,(MarvelCookedBytes){key,n},&resolved,&found))return false;
            if(found){if(!resolved.data||!resolved.size)return false;x->source_bubble_loc=resolved;}
        }
    }
    x->parse_info_complete=true;return true;
}
