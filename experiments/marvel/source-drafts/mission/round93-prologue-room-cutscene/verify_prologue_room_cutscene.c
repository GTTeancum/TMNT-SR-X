#include "marvel_product_prologue_room_cutscene.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};MarvelCookedSceneData s;assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,n},&s)&&c.object_count==67);
 size_t count=0;for(size_t i=0;i<c.object_count;i++){MarvelPrologueCutsceneFields t;if(c.objects[i].type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER){assert(!marvel_prologue_room_cutscene_fields(&c,c.objects+i,&t));continue;}assert(marvel_prologue_room_cutscene_fields(&c,c.objects+i,&t));assert(t.block&&t.lock&&t.host_end&&!t.fade_music&&!t.hide_bodies&&!t.boss_intro&&!t.pause_ko&&!t.overlay&&t.takeover==(i==24));printf("row%zu %.*s\n",i,(int)t.path.size,t.path.data);count++;}assert(count==14);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);}
