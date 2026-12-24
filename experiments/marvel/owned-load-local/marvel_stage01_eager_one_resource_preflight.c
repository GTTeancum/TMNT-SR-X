#include "marvel_stage01_eager_one_resource_preflight.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
bool marvel_stage01_eager_one_resource_preflight(MarvelStage01EagerOneResourcePreflight*p,uint64_t gen){
 if(!p||p->step||!gen)return false;p->generation=gen;p->step=1;
 const uint8_t want[]={0xeb,0xe4,0x13,0x95,0xdf,0x9a,0x02,0xdb,0x59,0xf2,0xc4,0x67,0xcf,0x34,0xde,0xbc,0x2f,0x4d,0x5d,0x36,0x24,0x34,0x12,0xeb,0x8e,0x7b,0x0f,0xe4,0xda,0x51,0x0f,0xa1};
 size_t n=0;void*m=dataReadFile("manifest/EagerEnemyOne.manb",&n);uint8_t sha[32];if(!m||n!=934){free(m);return false;}
 marvel_source_sha256(m,n,sha);if(memcmp(sha,want,32)){free(m);return false;}
 bool ok=marvel_retained_anim_manifest_read(&p->owner,(MarvelCookedBytes){m,n});free(m);
 if(!ok||p->owner.count!=2)return false;p->step=2;
 static const char*const names[]={"Animations/Enemies/Bug/BugRank01","Animations/Shadow/Shadow"};
 for(unsigned i=0;i<2;i++){
  MarvelCookedBytes key={(const uint8_t*)names[i],strlen(names[i])};uint8_t*storage=malloc(512*1024);if(!storage)return false;
  MarvelXboxOwnedFiles file={.compressed_limit=512*1024};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&file);
  if(marvel_cooked_open_typed(key,&ops,p->path,sizeof p->path,storage,512*1024,p->window,sizeof p->window,p->actual+i)!=MARVEL_COOKED_CONTENT_OK||p->actual[i].data!=storage){free(storage);return false;}
  if(!marvel_retained_anim_load(&p->owner,key,p->actual[i],gen))return false;
 }
 p->accepted=true;p->step=3;return true;
}
