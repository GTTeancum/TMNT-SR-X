#include "cooked_stage01_roles.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool field(void*u,const MarvelCookedRoleField*f){(*(size_t*)u)++;
 if(!f->depth&&f->kind==MARVEL_ROLE_STRING&&f->width==1&&f->value.text[0].size){
  const char*names[]={"AnimationSet","EquipmentAnimationSet","DeathFXPath","PreDeathFXPath","HealthRegenFXPath","WebPullRopeAnimationSetPath","RocketFXAttachedPath","RocketFXDetachedPath"};
  for(size_t i=0;i<sizeof names/sizeof names[0];i++)if(!strcmp(f->name,names[i]))printf("  %s.%s=%.*s\n",f->owner,f->name,(int)f->value.text[0].size,f->value.text[0].data);
 }return true;}
int main(int argc,char**argv){assert(argc==16);size_t pass=0;for(int i=1;i<argc;i++){
 FILE*f=fopen(argv[i],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
 size_t fields=0;MarvelCookedObjectPrefix p;
 bool ok=marvel_cooked_player_template_read((MarvelCookedBytes){b,(size_t)n},&p,field,&fields);
 printf("%s %ld bytes fields=%zu exactEOF=%d\n",argv[i],n,fields,ok);if(ok)++pass;else{free(b);continue;}
 assert(!marvel_cooked_player_template_read((MarvelCookedBytes){b,(size_t)n-1},&p,field,&fields));free(b);}
 assert(pass==15);printf("All15 exact original concrete Player source typed readers, no physical body or pool readiness\n");}
