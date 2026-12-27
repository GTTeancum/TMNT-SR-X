#include "marvel_product_prologue_rusher.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
static MarvelCookedBytes read(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};}
int main(int argc,char**argv){
 assert(argc==3);MarvelCookedBytes sb=read(argv[1]),ab=read(argv[2]);
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData scene={0};assert(marvel_stage01_typed_catalog_read(&c,sb,&scene)&&c.object_count==67);
 MarvelCookedAttackOccurrence *storage=calloc(600,sizeof *storage);MarvelCookedAttackCatalog attacks;assert(marvel_cooked_attack_catalog_read(ab,storage,600,&attacks)&&attacks.count==576);
 size_t count=0,gets=0;
 for(size_t i=0;i<c.object_count;i++){const MarvelStage01TypedActor*a=c.objects+i;if(a->type!=MARVEL_COOKED_STAGE_ENEMY_RUSHER)continue;
 MarvelPrologueRusherSource s;assert(marvel_prologue_rusher_read_source(&c,a,&s));assert(!s.rider.size&&!s.lanes&&s.ignore_token&&!s.has_sliding);assert(s.delay==.05f&&s.walk_speed==250&&s.walk_accel==1440);
 printf("row %zu delay %.4f speed %.2f accel %.2f",i,s.delay,s.walk_speed,s.walk_accel);
 for(size_t k=0;k<4;k++){MarvelStage01GuidAttackSource src;MarvelStage01GuidAttackResult rr=marvel_stage01_guid_attack_source(&attacks,s.attack[k],k==1?MARVEL_ATTACK_CAST_MELEE:MARVEL_ATTACK_CAST_ENEMY,&src);assert((k==0&&rr==MARVEL_GUID_ATTACK_FOUND&&src.occurrence->source_ordinal==83)||(k==2&&rr==MARVEL_GUID_ATTACK_FOUND&&src.occurrence->source_ordinal==82)||((k==1||k==3)&&rr==MARVEL_GUID_ATTACK_EMPTY));if(rr==MARVEL_GUID_ATTACK_FOUND)printf(" [%zu:%.*s]",src.occurrence->source_ordinal,(int)src.occurrence->row.name.size,src.occurrence->row.name.data);else printf(" [%d]",rr);gets++;}
 puts("");count++;
 const MarvelCookedRoleField *r=marvel_stage01_typed_scalar(&c,a,"EnemyRusher","RiderPath");assert(r);MarvelCookedRoleField *mut=(MarvelCookedRoleField*)r;MarvelCookedBytes old=mut->value.text[0];mut->value.text[0]=(MarvelCookedBytes){(const uint8_t*)"unsupported",11};assert(!marvel_prologue_rusher_read_source(&c,a,&s));mut->value.text[0]=old;
 const MarvelCookedRoleField *t=marvel_stage01_typed_scalar(&c,a,"EnemyRusher","RushIgnoreToken");assert(t);mut=(MarvelCookedRoleField*)t;bool flag=mut->value.flag;mut->value.flag=false;assert(!marvel_prologue_rusher_read_source(&c,a,&s));mut->value.flag=flag;
 }
 assert(count==14&&gets==56);printf("typed Rusher rows=%zu actual source attack references=%zu\n",count,gets);
 free(storage);free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)sb.data);free((void*)ab.data);
}
