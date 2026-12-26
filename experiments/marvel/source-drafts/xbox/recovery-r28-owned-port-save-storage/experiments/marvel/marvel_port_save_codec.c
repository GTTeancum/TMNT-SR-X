#include "marvel_port_save_codec.h"
#include "marvel_source_sha256.h"
#include <string.h>
typedef struct W {uint8_t*p;size_t n,cap;bool ok;} W;
static void bytes(W*w,const void*p,size_t n){if(!w->ok||n>w->cap-w->n||(n&&!p)){w->ok=false;return;}if(n)memcpy(w->p+w->n,p,n);w->n+=n;}
static void u8(W*w,uint8_t v){bytes(w,&v,1);}
static void u32(W*w,uint32_t v){uint8_t x[4];for(unsigned i=0;i<4;i++)x[i]=(uint8_t)(v>>(8*i));bytes(w,x,4);}
static void u64(W*w,uint64_t v){u32(w,(uint32_t)v);u32(w,(uint32_t)(v>>32));}
static void str(W*w,MarvelPortSaveText t){if(t.size>1024||(t.size&&!t.data)){w->ok=false;return;}u32(w,(uint32_t)t.size);bytes(w,t.data,t.size);}
static bool eq(MarvelPortSaveText a,MarvelPortSaveText b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static const char*profile_names[11]={"Difficulty","Freeplay","Concentration","SameCharacterPicks","OldSchoolSuper","HardFocus","FasterEnemies","DoubleHPEnemies","NoRefill","Vampire","LayoutChange"};
static uint32_t read32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
bool marvel_port_save_encode(const MarvelPortSaveLogical*s,uint8_t*out,size_t cap,size_t*n){
 if(!s||!out||!n||cap<44||cap>MARVEL_PORT_SAVE_CAP||s->source_version!=7||s->stats_version!=1||s->profile_version!=1||
 s->stat_count!=19||s->achievement_count!=35||s->hero_count!=15||s->stage_index!=255||s->player_index||s->save_slot||s->accepted_eula||
 s->story_count||s->cube_count||s->vault_count||s->corps_count||s->last_story.size||
 !s->player_name.size||!s->username_present||s->username.size||s->timestamp<=0)return false;
 W w={out,44,cap,true};
 /* Own port-native records retain source logical order, not desktop
  * BinaryWriter representation or PC protection format. */
 u32(&w,s->source_version);u32(&w,s->stats_version);u32(&w,s->achievement_count);
 for(unsigned i=0;i<35;i++){const MarvelPortSaveAchievement*r=s->achievements+i;if(!r->key.size||r->state>2)return false;
  for(unsigned j=0;j<i;j++)if(eq(r->key,s->achievements[j].key))return false;str(&w,r->key);u8(&w,r->state);}
 u32(&w,s->stat_count);
 for(unsigned i=0;i<19;i++){const MarvelPortSaveStat*r=s->stats+i;if(!r->key.size||r->type>1)return false;
  for(unsigned j=0;j<i;j++)if(eq(r->key,s->stats[j].key))return false;str(&w,r->key);u8(&w,r->type);u32(&w,r->value);u32(&w,r->increment);}
 u8(&w,s->stage_index);u8(&w,s->player_index);u8(&w,s->save_slot);u8(&w,s->accepted_eula);
 u8(&w,s->username_present);str(&w,s->username);str(&w,s->player_name);u8(&w,s->vibration);u32(&w,s->hero_count);
 for(unsigned i=0;i<15;i++){const MarvelPortSaveHero*r=s->heroes+i;if(!r->name.size||r->xp<0||r->lock_state>2)return false;
  for(unsigned j=0;j<i;j++)if(eq(r->name,s->heroes[j].name))return false;str(&w,r->name);u8(&w,r->complete);u32(&w,(uint32_t)r->xp);u8(&w,r->lock_state);}
 u32(&w,s->story_count);u64(&w,(uint64_t)s->timestamp);str(&w,s->last_story);u32(&w,s->cube_count);u32(&w,s->vault_count);u32(&w,s->corps_count);
 u32(&w,s->profile_version);u32(&w,11);
 for(unsigned i=0;i<11;i++){const char*p=profile_names[i];str(&w,(MarvelPortSaveText){(const uint8_t*)p,strlen(p)});u8(&w,s->profile[i]);}
 if(!w.ok)return false;
 W hdr={out,0,44,true};bytes(&hdr,"MCPS",4);u32(&hdr,1);u32(&hdr,(uint32_t)(w.n-44));
 uint8_t hash[32];marvel_source_sha256(out+44,w.n-44,hash);bytes(&hdr,hash,32);
 if(!hdr.ok||hdr.n!=44)return false;*n=w.n;return true;
}
typedef struct R {const uint8_t*p;size_t n,off;bool ok;} R;
static const uint8_t* take(R*r,size_t n){if(!r->ok||n>r->n-r->off){r->ok=false;return NULL;}const uint8_t*p=r->p+r->off;r->off+=n;return p;}
static uint8_t r8(R*r){const uint8_t*p=take(r,1);return p?*p:0;}
static uint32_t r32(R*r){const uint8_t*p=take(r,4);return p?read32(p):0;}
static uint64_t r64(R*r){uint32_t lo=r32(r),hi=r32(r);return (uint64_t)hi<<32|lo;}
static bool rb(R*r){uint8_t v=r8(r);if(v>1)r->ok=false;return v!=0;}
static MarvelPortSaveText rs(R*r){size_t n=r32(r);if(n>1024){r->ok=false;return (MarvelPortSaveText){0};}const uint8_t*p=take(r,n);return (MarvelPortSaveText){p,n};}
bool marvel_port_save_decode(const uint8_t*p,size_t n,MarvelPortSaveLogical*out){
 if(!out||!p||n<=44||n>MARVEL_PORT_SAVE_CAP||memcmp(p,"MCPS",4)||read32(p+4)!=1||read32(p+8)!=n-44)return false;
 uint8_t hash[32];marvel_source_sha256(p+44,n-44,hash);if(memcmp(hash,p+12,32))return false;
 /* Strict full port-native typed decode; a recomputed digest over
  * malformed/unowned field structure is not admission. Canonical
  * re-encode independently preserves every field, exact EOF. */
 R r={p,n,44,true};MarvelPortSaveLogical q={0};
 q.source_version=r32(&r);q.stats_version=r32(&r);q.achievement_count=r32(&r);if(q.achievement_count!=35)return false;
 for(unsigned i=0;i<35;i++){q.achievements[i].key=rs(&r);q.achievements[i].state=r8(&r);}
 q.stat_count=r32(&r);if(q.stat_count!=19)return false;
 for(unsigned i=0;i<19;i++){q.stats[i].key=rs(&r);q.stats[i].type=r8(&r);q.stats[i].value=r32(&r);q.stats[i].increment=r32(&r);}
 q.stage_index=r8(&r);q.player_index=r8(&r);q.save_slot=r8(&r);q.accepted_eula=rb(&r);q.username_present=rb(&r);
 q.username=rs(&r);q.player_name=rs(&r);q.vibration=rb(&r);q.hero_count=r32(&r);if(q.hero_count!=15)return false;
 for(unsigned i=0;i<15;i++){q.heroes[i].name=rs(&r);q.heroes[i].complete=rb(&r);uint32_t v=r32(&r);memcpy(&q.heroes[i].xp,&v,4);q.heroes[i].lock_state=r8(&r);}
 q.story_count=r32(&r);uint64_t ticks=r64(&r);if(ticks>INT64_MAX)return false;q.timestamp=(int64_t)ticks;
 q.last_story=rs(&r);q.cube_count=r32(&r);q.vault_count=r32(&r);q.corps_count=r32(&r);q.profile_version=r32(&r);if(r32(&r)!=11)return false;
 for(unsigned i=0;i<11;i++){MarvelPortSaveText k=rs(&r);const char*name=profile_names[i];if(!eq(k,(MarvelPortSaveText){(const uint8_t*)name,strlen(name)}))return false;q.profile[i]=r8(&r);}
 uint8_t canonical[MARVEL_PORT_SAVE_CAP];size_t actual=0;
 if(!r.ok||r.off!=n||!marvel_port_save_encode(&q,canonical,sizeof canonical,&actual)||actual!=n||memcmp(canonical,p,n))return false;
 *out=q;return true;
}
bool marvel_port_save_record_valid(const uint8_t*p,size_t n){
 MarvelPortSaveLogical q={0};return marvel_port_save_decode(p,n,&q);
}
bool marvel_port_save_same_unaccepted_title(const uint8_t*previous,size_t old_size,const uint8_t*next,size_t new_size){
 MarvelPortSaveLogical old={0},q={0};
 if(!marvel_port_save_decode(previous,old_size,&old)||!marvel_port_save_decode(next,new_size,&q)||
    old.accepted_eula||q.accepted_eula||q.timestamp<old.timestamp)return false;
 /* Exact repeat source title scope: actual SaveGame.Write updates UTC and
  * may retain the actual newly joined player name. Compare all other
  * logical fields via canonical re-encode; never silently drop data. */
 q.timestamp=old.timestamp;q.player_name=old.player_name;
 uint8_t canonical[MARVEL_PORT_SAVE_CAP];size_t actual=0;
 return marvel_port_save_encode(&q,canonical,sizeof canonical,&actual)&&actual==old_size&&!memcmp(canonical,previous,actual);
}
