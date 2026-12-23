#include "marvel_stage01_eager_one_resource_preflight.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
bool marvel_stage01_eager_one_resource_preflight(MarvelStage01EagerOneResourcePreflight*p,uint64_t gen){
 if(!p||p->step||!gen)return false;p->generation=gen;p->step=1;
 const uint8_t want[]={0xfb,0xc2,0x1f,0x11,0x9a,0x1f,0xaf,0xb3,0x0b,0x2f,0x4e,0xb8,0x3f,0x22,0x7e,0x98,0x15,0x13,0x4a,0x36,0x8b,0xdf,0x62,0x49,0xc1,0x0a,0x0c,0x4c,0xc2,0xfc,0x88,0x90};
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
