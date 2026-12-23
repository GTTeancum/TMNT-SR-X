#include "marvel_stage01_common_runtime.h"
#include <string.h>
bool marvel_stage01_common_message_links(MarvelCookedStageType type,bool player,bool pooled,
    int32_t *ids,size_t cap,size_t *out)
{
    /* Original GameObject2d #9452 calls ParisObject #9701 (empty) then
     * conditionally18. Original Character #5365; Enemy #7261;
     * EnemyRusher #7943; Player #9591. Source concrete subclasses in
     * Stage01 have no override except Rusher. */
    static const int32_t common[]={54,60,33},enemy[]={74,75,76,78,5,38,109,81,104,103},
        rusher[]={58,130},hero[]={15,16,30,11,8,3,5,31,77,127,85,86,87,88,89,82,32,96,97,56,99,102};
    bool is_enemy=type==MARVEL_COOKED_STAGE_ENEMY||type==MARVEL_COOKED_STAGE_ENEMY_RUSHER||
        type==MARVEL_COOKED_STAGE_TROOPER_SHIELD||type==MARVEL_COOKED_STAGE_BEETLE;
    bool breakable=type==MARVEL_COOKED_STAGE_BREAKABLE||type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE;
    if(!ids||!out||(player?type!=MARVEL_COOKED_STAGE_UNSUPPORTED:(!is_enemy&&!breakable)))return false;
    size_t n=(pooled?1u:0u)+3u+(is_enemy?10u:0u)+(type==MARVEL_COOKED_STAGE_ENEMY_RUSHER?2u:0u)+(player?22u:0u);
    if(n>cap)return false;
    size_t i=0;if(pooled)ids[i++]=18;
    memcpy(ids+i,common,sizeof common);i+=3;
    if(is_enemy){memcpy(ids+i,enemy,sizeof enemy);i+=10;}
    if(type==MARVEL_COOKED_STAGE_ENEMY_RUSHER){memcpy(ids+i,rusher,sizeof rusher);i+=2;}
    if(player){memcpy(ids+i,hero,sizeof hero);i+=22;}
    *out=i;return i==n;
}
