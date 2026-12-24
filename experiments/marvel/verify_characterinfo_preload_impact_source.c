/* Actual all CharacterInfo source impact preload path census, no pool Init. */
#include "cooked_stage01_character_info.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Row{MarvelCookedBytes name,actor,impact;unsigned seen;}Row;
static bool field(void*u,const MarvelCookedRoleField*f){Row*r=u;if(f->depth)return true;MarvelCookedBytes*b=NULL;unsigned bit=0;
 if(!strcmp(f->name,"InternalName")){b=&r->name;bit=1;}else if(!strcmp(f->name,"ActorTemplate")){b=&r->actor;bit=2;}else if(!strcmp(f->name,"AirAttackGroundImpactFXPath")){b=&r->impact;bit=4;}
 if(b){if((r->seen&bit)||f->kind!=MARVEL_ROLE_STRING||f->width!=1)return false;r->seen|=bit;*b=f->value.text[0];}return true;}
static void show(MarvelCookedBytes b){printf("%.*s",(int)b.size,b.data?(const char*)b.data:"");}
int main(int argc,char**argv){assert(argc==16);size_t reached=0;for(int i=1;i<argc;i++){
 FILE*f=fopen(argv[i],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
 Row r={0};assert(marvel_cooked_character_info_read((MarvelCookedBytes){b,(size_t)n},field,&r)&&r.seen==7);show(r.name);printf(" actor=");show(r.actor);printf(" air-impact=");show(r.impact);putchar('\n');if(r.impact.size)++reached;
 r=(Row){0};assert(!marvel_cooked_character_info_read((MarvelCookedBytes){b,(size_t)n-1},field,&r));free(b);}
 printf("15 full source CharacterInfo exact EOF, %zu nonempty air-impact AddPool paths\n",reached);}
