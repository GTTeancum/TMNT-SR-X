#include "marvel_port_save_reopen_projection.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static MarvelPortSaveText text(const char*s){return (MarvelPortSaveText){(const uint8_t*)s,strlen(s)};}
int main(void)
{
 MarvelPortSaveLogical q={.source_version=7,.stats_version=1,.profile_version=1,.achievement_count=35,.stat_count=19,.hero_count=15,
    .stage_index=255,.username_present=true,.player_name={(const uint8_t*)"fixture",7},.vibration=true,.timestamp=123};
 MarvelPortSaveReopenKeys k={0};char ach[35][12],stats[19][12],heroes[15][12];
 for(unsigned i=0;i<35;i++){snprintf(ach[i],sizeof ach[i],"ach%u",i);k.achievements[i]=text(ach[i]);q.achievements[i].key=k.achievements[i];}
 for(unsigned i=0;i<19;i++){snprintf(stats[i],sizeof stats[i],"stat%u",i);k.stats[i]=text(stats[i]);q.stats[i].key=k.stats[i];q.stats[i].type=k.stat_type[i]=i%2;}
 for(unsigned i=0;i<15;i++){snprintf(heroes[i],sizeof heroes[i],"hero%u",i);k.heroes[i]=text(heroes[i]);q.heroes[i].name=k.heroes[i];q.heroes[i].lock_state=i<11?1:0;}
 uint8_t bytes[MARVEL_PORT_SAVE_CAP];size_t n=0;MarvelPortSaveLogical decoded={0};
 assert(marvel_port_save_encode(&q,bytes,sizeof bytes,&n));
 assert(marvel_port_save_reopen_projection(bytes,n,&k,&decoded));
 assert(!decoded.accepted_eula&&decoded.timestamp==123&&decoded.hero_count==15&&decoded.achievement_count==35&&decoded.stat_count==19&&decoded.player_name.size==7);
 MarvelPortSaveReopenKeys wrong=k;wrong.achievements[0]=text("other");assert(!marvel_port_save_reopen_projection(bytes,n,&wrong,&decoded));
 wrong=k;wrong.heroes[14]=text("other");assert(!marvel_port_save_reopen_projection(bytes,n,&wrong,&decoded));
 wrong=k;wrong.stats[18]=text("other");assert(!marvel_port_save_reopen_projection(bytes,n,&wrong,&decoded));
 wrong=k;wrong.stat_type[1]=0;assert(!marvel_port_save_reopen_projection(bytes,n,&wrong,&decoded));
 assert(!marvel_port_save_reopen_projection(bytes,n-1,&k,&decoded));
 bytes[n-1]^=1;assert(!marvel_port_save_reopen_projection(bytes,n,&k,&decoded));bytes[n-1]^=1;
 q.stats[0].increment=1;assert(marvel_port_save_encode(&q,bytes,sizeof bytes,&n));assert(!marvel_port_save_reopen_projection(bytes,n,&k,&decoded));q.stats[0].increment=0;
 q.stats[1].value=0x7f800000;assert(marvel_port_save_encode(&q,bytes,sizeof bytes,&n));assert(!marvel_port_save_reopen_projection(bytes,n,&k,&decoded));q.stats[1].value=0;
 /* Source codec rejects any accepted license or progressed collection even
    in this fixture, never apply user consent or invent source progress. */
 q.accepted_eula=true;assert(!marvel_port_save_encode(&q,bytes,sizeof bytes,&n));q.accepted_eula=false;
 q.story_count=1;assert(!marvel_port_save_encode(&q,bytes,sizeof bytes,&n));q.story_count=0;
 assert(marvel_port_save_encode(&q,bytes,sizeof bytes,&n)&&marvel_port_save_reopen_projection(bytes,n,&k,&decoded));
 /* Reorder actual canonical manager rows independently of serialized
    file order, including tied source priorities. Verify source indices
    and unchanged file order/values, not merely success. */
 MarvelPortSaveReopenKeys reordered=k; uint8_t map[15], unchanged[15];
 for(unsigned i=0;i<15;++i){reordered.heroes[i]=k.heroes[14-i];q.heroes[i].xp=(int32_t)(i*7);}
 assert(marvel_port_save_encode(&q,bytes,sizeof bytes,&n));
 assert(marvel_port_save_reopen_projection(bytes,n,&reordered,&decoded));
 assert(marvel_port_save_reopen_hero_map(&reordered,&decoded,map));
 for(unsigned i=0;i<15;++i){assert(map[i]==14-i);assert(decoded.heroes[i].xp==(int32_t)(i*7));assert(!memcmp(decoded.heroes[i].name.data,k.heroes[i].data,k.heroes[i].size));}
 memset(unchanged,0xaa,sizeof unchanged);memcpy(map,unchanged,sizeof map);
 wrong=reordered;wrong.heroes[14]=wrong.heroes[13];
 assert(!marvel_port_save_reopen_hero_map(&wrong,&decoded,map)&&!memcmp(map,unchanged,sizeof map));
 decoded.heroes[14].name=decoded.heroes[13].name;
 assert(!marvel_port_save_reopen_hero_map(&reordered,&decoded,map)&&!memcmp(map,unchanged,sizeof map));
 puts("MCPS owned unaccepted projection: original 2 positive,10 negative; reverse manager mapping 2 positive,2 negative");
}
