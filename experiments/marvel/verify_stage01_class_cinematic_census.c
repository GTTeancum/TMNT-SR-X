/* Host-only genuine source census; physical scope admission never inferred. */
#include "marvel_stage01_native_cinematic_sections.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes readfile(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};
}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||!memcmp(a.data,b.data,a.size));}
static MarvelStage01TypedActor rows[600];static MarvelCookedRoleField fields[100000];static MarvelStage01TypedGroup groups[300];static MarvelCookedGuid members[4000];
static MarvelNYCutCast casts[256];static MarvelNYCutChapter chapters[32];static MarvelNYCutAction actions[1024];static MarvelCookedVoice voices[128];
int main(int argc,char**v){
 assert(argc==3);
 MarvelCookedBytes scene=readfile(v[1]);MarvelCookedSceneData sc;
 MarvelStage01TypedCatalog catalog={.objects=rows,.object_capacity=600,.fields=fields,.field_capacity=100000,.groups=groups,.group_capacity=300,.members=members,.member_capacity=4000};
 assert(marvel_stage01_typed_catalog_read(&catalog,scene,&sc));
 unsigned controllers=0,cast_count=0,player=0,named=0,empty=0,nonempty=0,missing=0,active_start=0;
 for(size_t i=0;i<catalog.object_count;++i){
  const MarvelStage01TypedActor*a=rows+i;if(a->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER||a->is_texture)continue;
  /* Original ctor #19715 StartOnReset remains CLR false; original serializer does not set it. */
  const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(&catalog,a,"CutscenePlayer","StartOnReset");assert(!f);bool start_on_reset=false;
  const MarvelCookedRoleField*key=marvel_stage01_typed_scalar(&catalog,a,"CutscenePlayer","CutscenePath");assert(key&&key->kind==MARVEL_ROLE_STRING);
  printf("controller source=%zu active=%d start=%d key=%.*s\n",i,a->common.starts_active,start_on_reset,(int)key->value.text[0].size,key->value.text[0].data);
  if(start_on_reset&&a->common.starts_active)++active_start;
  char path[1024];snprintf(path,sizeof path,"%s/cinematic_%zu",v[2],i);MarvelCookedBytes b=readfile(path);
  MarvelNYCutBuffers storage={casts,chapters,actions,256,32,1024};MarvelNYCutProgram p={0};MarvelCookedActionIssue issue={0};
  assert(marvel_ny_cut_program_read_complete(b,&storage,voices,128,&p,&issue));++controllers;cast_count+=p.cast_count;
  for(size_t k=0;k<p.cast_count;++k){
   const MarvelCookedCutsceneCast*c=&p.casts[k].authored;
   if(c->kind==MARVEL_COOKED_CAST_PLAYER)++player;else ++named;
   if(c->animation_set.size||c->texture_path.size)++nonempty;else ++empty;
   printf(" cast %zu kind=%d target=%.*s anim=%.*s tex=%.*s",k,c->kind,(int)c->game_object_name.size,c->game_object_name.data,
      (int)c->animation_set.size,c->animation_set.data,(int)c->texture_path.size,c->texture_path.data);
   if(c->kind==MARVEL_COOKED_CAST_GAME_OBJECT){size_t n=0;for(size_t j=0;j<catalog.object_count;++j)if(!rows[j].is_texture&&eq(c->game_object_name,rows[j].common.name)){
      ++n;printf(" source=%zu type=%d active=%d",j,rows[j].type,rows[j].common.starts_active);}
     if(!n)++missing;
   }
   puts("");
  }
  free((void*)b.data);
 }
 printf("actual controllers=%u casts=%u player=%u named=%u empty placeholder paths=%u nonempty=%u missing authored names=%u active+StartOnReset=%u\n",
 controllers,cast_count,player,named,empty,nonempty,missing,active_start);
 assert(controllers==30&&cast_count==player+named);
 return 0;
}
