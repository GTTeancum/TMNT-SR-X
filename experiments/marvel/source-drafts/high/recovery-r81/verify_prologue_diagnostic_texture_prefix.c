/* Actual typed source prefix fixture. No ContentManager/Scene root,
   native actor constructor, asset load or physical append simulated. */
#include "marvel_prologue_diagnostic_reader.c"
#include <assert.h>
#include <stdio.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&s)&&c.object_count==67);
 MarvelPrologueDiagnosticReader r={.catalog=&c};size_t i;
 assert(exact_row(&r,c.objects,&i)&&i==0&&exact_row(&r,c.objects+1,&i)&&i==1&&!exact_row(&r,c.objects+2,&i));
 for(size_t k=0;k<2;k++){
  MarvelDiagnosticSourceCollection p={0};MarvelCookedObjectPrefix*x=&c.objects[k].common;
  assert(properties(&p,x->instance_properties)&&p.count==5);
  const char*names[]={"Position","Name","RenderPriority","TexturePath","InstanceProperties"};
  for(size_t j=0;j<5;j++)assert(marvel_cooked_string_equals(p.values[j],names[j]));
  assert(x->starts_active);
 }
 printf("actual original rows0/1 exact Main01/Main00, both five original InstanceProperties, both StartActive=true, row2 concrete type %u not admitted by texture reader. No real source ctor/asset/scene.\n",(unsigned)c.objects[2].type);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
