/* Actual original source prefix only, no Scene/Player/Init. */
#include "marvel_prologue_diagnostic_spawnpoint_source.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&s)&&c.object_count==67);
 for(size_t i=0;i<c.object_count;++i)assert(marvel_prologue_diagnostic_spawnpoint_row(&c,c.objects+i)==(i==4));
 MarvelStage01TypedActor*a=c.objects+4,actual=*a;assert(actual.field_count==0);
 printf("original row4 authored Guid ");for(unsigned k=0;k<16;++k)printf("%02x",a->common.id.identity[k]);puts("");
 /* Reject each explicitly changed type/prefix; original authored GUID is
    retained, never used as a generated native allocation/lifetime. */
 a->field_count=1;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 a->is_texture=true;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 a->type=MARVEL_COOKED_STAGE_WAYPOINTS;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 a->common.reader_name=c.objects[3].common.reader_name;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 a->common.name=c.objects[3].common.name;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 a->common.render_priority.size=0;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 a->common.instance_properties=c.objects[3].common.instance_properties;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 a->common.starts_active=false;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 a->common.x=0;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 a->common.y=0;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 a->common.z=1;assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,a));*a=actual;
 assert(!marvel_prologue_diagnostic_spawnpoint_row(&c,&actual));assert(marvel_prologue_diagnostic_spawnpoint_row(&c,a));
 puts("actual source catalog 67 rows, exact row4 PlayerSpawnPoint admission, 66 wrong rows and 12 prefix/type/identity negatives; no player index assigned");
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);
}
