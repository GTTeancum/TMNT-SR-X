/* Actual typed Prologue IDs in standalone dictionary backing, not
   source Scene construction or actual physical object registration. */
#include "marvel_prologue_scene_owner.c"
#include <assert.h>
#include <stdio.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData src={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&src)&&c.object_count==67);
 MarvelPrologueSceneList l={.element_size=sizeof(MarvelPrologueSceneRegistryEntry)};
 size_t unique=0,duplicates=0,empty=0;
 for(size_t i=0;i<c.object_count;i++){
  MarvelCookedGuid id=c.objects[i].common.id;
  if(guid_empty(id)){++empty;continue;}
  if(lookup(&l,id)!=l.count){++duplicates;continue;}
  MarvelPrologueSceneRegistryEntry e={.id=id};assert(append(&l,&e));++unique;
 }
 assert(unique==67&&!duplicates&&!empty);
 for(size_t i=0;i<c.object_count;i++)assert(lookup(&l,c.objects[i].common.id)==i);
 remove_index(&l,3);assert(l.count==66&&lookup(&l,c.objects[3].common.id)==l.count&&lookup(&l,c.objects[4].common.id)==3);
 /* No fake source object, stage owner, scene construction or registration. */
 for(size_t i=0;i<l.count;i++)assert(!((MarvelPrologueSceneRegistryEntry*)l.rows)[i].object&&!((MarvelPrologueSceneRegistryEntry*)l.rows)[i].native);
 printf("actual named Prologue 67 source GUID keys: %zu unique, %zu duplicates, %zu empty; direct registry list backing test PASS; no Scene/root\n",unique,duplicates,empty);
 free(l.rows);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
