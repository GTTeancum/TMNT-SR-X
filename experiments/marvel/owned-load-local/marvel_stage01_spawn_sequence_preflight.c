#include "marvel_stage01_spawn_sequence_preflight.h"
#include "marvel_source_sha256.h"
#include <stdlib.h>
#include <string.h>
#define K(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1u})
static bool owns(void*u,MarvelCookedBytes key,MarvelCookedBytes b,uint64_t gen){const MarvelStage01SpawnSequencePreflight*p=u;return p&&p->generation==gen&&marvel_cooked_string_equals(key,"SpawnSequences\\SpawnSequences")&&b.data==p->decoded.data&&b.size==p->decoded.size;}
bool marvel_stage01_spawn_sequence_preflight(MarvelStage01SpawnSequencePreflight*p,const MarvelStage01TypedCatalog*c,uint64_t gen){
 if(!p||p->step||!c||!c->accepted_scene.data||!gen)return false;p->generation=gen;p->step=1;
 uint8_t*b=malloc(256*1024);if(!b)return false;MarvelXboxOwnedFiles owner={.compressed_limit=256*1024};MarvelCookedFileOps op=marvel_xbox_owned_file_ops(&owner);
 if(marvel_cooked_open_typed(K("SpawnSequences/SpawnSequences"),&op,p->path,sizeof p->path,b,256*1024,p->window,sizeof p->window,&p->decoded)!=MARVEL_COOKED_CONTENT_OK||p->decoded.data!=b||p->decoded.size!=116894){free(b);return false;}
 const uint8_t want[]={0x90,0x79,0xb1,0x09,0xed,0xcb,0x23,0xcb,0x06,0xd0,0x43,0x18,0x92,0x96,0x53,0xf8,0xbd,0x00,0xce,0xe0,0xa3,0x9a,0x0d,0x3d,0xce,0x1d,0xd8,0xff,0x3f,0x5e,0x16,0xf9};uint8_t sha[32];marvel_source_sha256(b,p->decoded.size,sha);if(memcmp(sha,want,32))return false;
 p->step=2;p->ops=(MarvelNativeSpawnSequenceOps){.ctx=p,.owns_source=owns};
 if(!marvel_native_spawn_sequence_prepare(&p->source,&p->ops,K("SpawnSequences\\SpawnSequences"),p->decoded,gen,&p->serial)||p->source.catalog.row_count!=309||p->source.catalog.action_count!=1395||p->source.catalog.field_count!=3046)return false;
 p->step=3;for(size_t i=0;i<c->object_count;i++){
  const MarvelStage01TypedActor*a=c->objects+i;if(!marvel_stage01_typed_scalar(c,a,"Enemy","SpawnSequences"))continue;
  MarvelCookedGuid ids[100];MarvelStage01EnemySpawnSequenceInput v={0};if(!marvel_stage01_enemy_spawn_sequence_input(c,i,ids,100,&v)||!marvel_stage01_enemy_spawn_sequence_input_matches(&v))return false;
  const MarvelSpawnActionSource**list=NULL;size_t n=0,m=0;if(!marvel_native_spawn_sequence_plan(&p->source,ids,v.count,&list,&n,&m))return false;
  p->actors++;p->matched+=(uint32_t)m;if(!m){if(list||n)return false;continue;}p->players++;p->action_refs+=(uint32_t)n;
  bool pre=true,trigger=false;for(size_t j=0;j<n;j++){
   const MarvelSpawnActionSource*x=list[j];if(x<p->source.catalog.actions||x>=p->source.catalog.actions+p->source.catalog.action_count){free(list);return false;}
   if(marvel_cooked_string_equals(x->tag,"ParisSerializer.SpawnInvulnerabilityActionReadWriter"))p->invulnerability++;
   if(marvel_cooked_string_equals(x->tag,"ParisSerializer.SpawnTriggerActionReadWriter")){if(!j)p->trigger_first++;pre=false;trigger=true;}
   if(pre)p->immediate++;
  }
  free(list);if(!trigger)return false;
 }
 p->accepted=p->actors==211&&p->players==129&&p->matched==143&&p->action_refs==443&&p->invulnerability==23&&p->immediate==15&&p->trigger_first==116&&marvel_native_spawn_sequence_live(&p->source);if(p->accepted)p->step=4;return p->accepted;
}
