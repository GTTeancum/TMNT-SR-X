#include "marvel_port_save_reopen_projection.h"
#include <math.h>
#include <string.h>
static bool same(MarvelPortSaveText a,MarvelPortSaveText b)
{return a.size&&a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
bool marvel_port_save_reopen_projection(const uint8_t*record,size_t size,const MarvelPortSaveReopenKeys*keys,MarvelPortSaveLogical*out)
{
 MarvelPortSaveLogical q={0};
 if(!keys||!out||!marvel_port_save_decode(record,size,&q)||q.accepted_eula||q.player_index||q.save_slot||
    q.source_version!=7||q.stats_version!=1||q.profile_version!=1||q.stage_index!=255||q.last_story.size||
    q.story_count||q.cube_count||q.vault_count||q.corps_count)return false;
 /* The owned port writer emits these exact retained canonical names/order.
    Original #432 resolves Hero names and base #13324 uses known keys. Do
    not silently drop a foreign/missing key, map by untrusted ordinal, or
    treat invalid data as the missing source path. */
 for(unsigned i=0;i<MARVEL_PORT_SAVE_ACHIEVEMENTS;++i)
    if(!same(keys->achievements[i],q.achievements[i].key))return false;
 for(unsigned i=0;i<MARVEL_PORT_SAVE_STATS;++i){
    const MarvelPortSaveStat*s=q.stats+i;
    if(!same(keys->stats[i],s->key)||keys->stat_type[i]!=s->type||s->increment)return false;
    if(s->type==1){float value;memcpy(&value,&s->value,sizeof value);if(!isfinite(value))return false;}
 }
 for(unsigned i=0;i<MARVEL_PORT_SAVE_HEROES;++i)if(!same(keys->heroes[i],q.heroes[i].name))return false;
 *out=q;return true; /* no publication of Loaded or EULA, no source mutation */
}
