#include "cooked_stage_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Proof {MarvelCookedStageChallenge current[32];size_t child,stages,all,stage01;} Proof;
static bool child(void*u,size_t stage,size_t i,const MarvelCookedStageChallenge*c){Proof*p=u;if(stage!=p->stages||i!=p->child||i>=32)return false;p->current[p->child++]=*c;++p->all;return true;}
static bool row(void*u,size_t i,const MarvelCookedStageRow*r){
 Proof*p=u;if(i!=p->stages||r->challenge_count!=p->child)return false;
 if(marvel_cooked_string_equals(r->name,"Stage01")){
  if(p->stage01++)return false;
  printf("Stage01 raw=%zu challenges=%zu\n",i,p->child);
  for(size_t j=0;j<p->child;j++){const MarvelCookedStageChallenge*c=p->current+j;
   printf("  %zu type=%u count=%d guid=",j,(unsigned)c->kind,c->count);
   for(unsigned k=0;k<16;k++)printf("%02x",c->id.identity[k]);
   printf(" reward=%.*s targets=%zu\n",(int)c->cosmic_cube_reward.size,c->cosmic_cube_reward.data?(const char*)c->cosmic_cube_reward.data:"",c->target_count);}
 }
 p->child=0;++p->stages;return true;
}
int main(int argc,char**argv){if(argc!=2)return 2;FILE*f=fopen(argv[1],"rb");if(!f)return 2;
 if(fseek(f,0,SEEK_END))return 2;long n=ftell(f);if(n<=0||fseek(f,0,SEEK_SET))return 2;
 unsigned char*data=malloc((size_t)n);if(!data||fread(data,1,(size_t)n,f)!=(size_t)n||fgetc(f)!=EOF||fclose(f))return 2;
 Proof p={0};MarvelCookedStageListOps ops={.ctx=&p,.challenge=child,.stage=row};
 bool ok=marvel_cooked_stage_list_read((MarvelCookedBytes){data,(size_t)n},&ops,NULL)==MARVEL_STAGE_LIST_OK&&p.stage01==1&&!p.child;
 printf("stages=%zu challenge_children=%zu strict_source=%d\n",p.stages,p.all,ok);free(data);return ok?0:1;}
