/* Actual typed original source groups/member dict key projection, host
   standalone fixture only. No Scene, Stage, renderer, source root. */
#include "marvel_prologue_scene_lifecycle.c"
#include <assert.h>
#include <stdio.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&s)&&c.object_count==67&&c.group_count==66&&c.member_count==58);
 assert(marvel_cooked_string_equals(s.playfield,"Level\\Playfield\\LevelPrologue\\LevelPrologue"));
 assert(marvel_cooked_string_equals(s.hud,"Paris.Game.HUD.MainHUD"));
 size_t count=0,empty_groups=0,missing=0;
 for(size_t i=0;i<c.group_count;i++){
  const MarvelStage01TypedGroup*t=c.groups+i;
  MarvelPrologueSourceGroup g={.typed=t,.name=t->name,.difficulty=t->difficulty,.type=t->type,.capacity=t->member_count};
  if(!g.capacity)++empty_groups;else {g.members=calloc(g.capacity,sizeof *g.members);assert(g.members);}
  for(size_t j=0;j<t->member_count;j++){
   MarvelCookedGuid id=c.members[t->first_member+j];assert(!has_member(&g,id));
   MarvelPrologueSourceGroupMember*m=calloc(1,sizeof *m);assert(m);m->guid=id;g.members[g.count++]=m;assert(has_member(&g,id));++count;
   bool found=false;for(size_t k=0;k<c.object_count;k++)if(guid_equal(c.objects[k].common.id,id)){found=true;break;}
   if(!found)++missing;
  }
  assert(g.count==t->member_count);
  for(size_t j=0;j<g.count;j++)assert(guid_equal(g.members[j]->guid,c.members[t->first_member+j]));
  for(size_t j=0;j<g.count;j++)free(g.members[j]);free(g.members);
 }
 assert(count==58);
 printf("actual source 67 objects/%zu groups/%zu ordered group memberships, %zu empty groups, %zu member GUIDs absent from authored objects; no duplicate key per group; actual MainHUD/named Playfield. No physical group ctor or scene.\n",c.group_count,count,empty_groups,missing);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
