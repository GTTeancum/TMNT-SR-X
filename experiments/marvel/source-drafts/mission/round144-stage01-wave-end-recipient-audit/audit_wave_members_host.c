#include "cooked_stage01_catalog.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||memcmp(a.data,b.data,a.size)==0);}
int main(int argc,char **argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&n<16*1024*1024);assert(!fseek(f,0,SEEK_SET));uint8_t *buf=malloc((size_t)n);assert(buf&&fread(buf,1,(size_t)n,f)==(size_t)n&&fgetc(f)==EOF);assert(!fclose(f));
 MarvelStage01TypedCatalog c={0};
 c.object_capacity=512;c.field_capacity=350000;c.group_capacity=256;c.member_capacity=2048;
 c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);
 assert(c.objects&&c.fields&&c.groups&&c.members);
 MarvelCookedSceneData scene={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){buf,(size_t)n},&scene));assert(c.object_count==417&&c.group_count==185&&c.member_count==255);
 printf("CATALOG=%zu/%zu/%zu fields=%zu\n",c.object_count,c.group_count,c.member_count,c.field_count);
 for(size_t o=0;o<c.object_count;++o){
  const MarvelStage01TypedActor*a=c.objects+o;if(a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK)continue;
  size_t count=0,occ=0;unsigned roles[64]={0};int seen[512]={0};size_t unique=0;
  for(size_t i=0;i<a->field_count;++i){
   const MarvelCookedRoleField *v=c.fields+a->first_field+i;
   if(v->depth!=1||strcmp(v->list[0],"Waves")||strcmp(v->name,"Group"))continue;
   assert(v->kind==MARVEL_ROLE_STRING&&v->value.text[0].data&&v->index[0]==count);
   size_t g=0;for(;g<c.group_count;++g)if(eq(c.groups[g].name,v->value.text[0]))break;assert(g<c.group_count);
   const MarvelStage01TypedGroup*group=c.groups+g;
   printf("BLOCK=%zu WAVE=%zu GROUP=%zu MEMBERS=%zu\n",o,count,g,group->member_count);++count;
   for(size_t m=0;m<group->member_count;++m){
    const MarvelStage01TypedActor *a2=marvel_stage01_typed_actor(&c,c.members[group->first_member+m]);assert(a2);
    size_t ord=(size_t)(a2-c.objects);assert(ord<c.object_count&&a2->type<64);
    ++roles[a2->type];++occ;if(!seen[ord]){seen[ord]=1;++unique;}
    printf(" MEMBER=%zu TYPE=%u READER=%.*s\n",ord,a2->type,(int)a2->common.reader_name.size,a2->common.reader_name.data);
   }
  }
  printf("SUMMARY BLOCK=%zu WAVES=%zu OCC=%zu UNIQUE=%zu",o,count,occ,unique);for(unsigned k=0;k<64;++k)if(roles[k])printf(" ROLE%u=%u",k,roles[k]);puts("");
 }
 free(c.members);free(c.groups);free(c.fields);free(c.objects);free(buf);return 0;
}
