/* Actual complete typed original AttackList host input check. No native
 * emitter/mount/Init owner is manufactured to pass the resource lease. */
#include "marvel_stage01_body_named_attack_lease.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
int main(int argc,char **argv){
 if(argc!=2)return 2;
 FILE*f=fopen(argv[1],"rb");if(!f)return 1;fseek(f,0,SEEK_END);long n=ftell(f);fseek(f,0,SEEK_SET);if(n<=0)return 1;
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelCookedAttackOccurrence *rows=calloc(8192,sizeof(*rows));assert(rows);
 MarvelCookedAttackCatalog c={0};assert(marvel_cooked_attack_catalog_read((MarvelCookedBytes){b,(size_t)n},rows,8192,&c));
 const struct {
   MarvelStage01BodyResourceRole role;const char *name;
 } lookup[]={{MARVEL_BODY_RES_THROWN_ATTACK,"PlayerThrownOnOthers"},{MARVEL_BODY_RES_GRAB_DETECTION_ATTACK,"PlayerGrabDetection"}};
 for(size_t i=0;i<2;++i){
  const MarvelCookedAttackOccurrence *a=NULL;assert(marvel_stage01_body_named_attack_source(&c,lookup[i].role,key(lookup[i].name),&a)&&a);
  MarvelStage01BodyNamedAttack mounted={0};assert(!marvel_stage01_body_named_attack_verify(&c,NULL,lookup[i].role,key(lookup[i].name),a->source_ordinal,NULL,&mounted));
  printf("Actual typed source %s ordinal=%zu class=%d; refused absent native mount\n",lookup[i].name,a->source_ordinal,a->row.kind);
 }
 const MarvelCookedAttackOccurrence *wrong=NULL;
 assert(!marvel_stage01_body_named_attack_source(&c,MARVEL_BODY_RES_THROWN_ATTACK,key("playerthrownonothers"),&wrong));
 assert(!wrong);
 free(rows);free(b);return 0;
}
