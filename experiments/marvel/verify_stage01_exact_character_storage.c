/* Compare actual full original CharacterInfo field arrays to exact owned
 * allocation; source-only, no runtime CharacterManager/player selection. */
#include "marvel_stage01_character_info.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool bytes(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool name(const char*a,const char*b){return a==b||(a&&b&&!strcmp(a,b));}
static bool same(const MarvelCookedRoleField*a,const MarvelCookedRoleField*b){
 if(!name(a->owner,b->owner)||!name(a->name,b->name)||a->depth!=b->depth||a->width!=b->width||a->kind!=b->kind||!bytes(a->wire_type,b->wire_type))return false;
 for(size_t i=0;i<a->depth;i++)if(!name(a->list[i],b->list[i])||a->index[i]!=b->index[i])return false;
 switch(a->kind){
  case MARVEL_ROLE_BOOL:return a->value.flag==b->value.flag;
  case MARVEL_ROLE_I32:return a->width<=4&&!memcmp(a->value.intv,b->value.intv,a->width*sizeof(int32_t));
  case MARVEL_ROLE_F32:return a->width<=3&&!memcmp(a->value.floatv,b->value.floatv,a->width*sizeof(float));
  case MARVEL_ROLE_RGBA:return !memcmp(a->value.rgba,b->value.rgba,4);
  case MARVEL_ROLE_STRING:if(a->width>2)return false;for(size_t i=0;i<a->width;i++)if(!bytes(a->value.text[i],b->value.text[i]))return false;return true;
  case MARVEL_ROLE_GUID:if(a->width>3)return false;for(size_t i=0;i<a->width;i++)if(memcmp(a->value.guid[i].identity,b->value.guid[i].identity,16))return false;return true;
  case MARVEL_ROLE_LIST_COUNT:return a->value.count==b->value.count;
  case MARVEL_ROLE_NESTED_OBJECT:return true;
 }
 return false;
}
int main(int argc,char**argv){
 assert(argc==16);size_t total=0;
 for(int i=1;i<argc;i++){
  FILE*f=fopen(argv[i],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
  uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);MarvelCookedBytes source={b,(size_t)n};
  MarvelCookedRoleField*legacy=calloc(1024,sizeof *legacy),*owned=NULL;MarvelStage01CharacterInfo a,c;
  assert(legacy&&marvel_stage01_character_info_decode(source,i,1,legacy,1024,&a)&&marvel_stage01_character_info_decode_owned(source,i,1,1024,&owned,&c));
  assert(owned&&c.fields==owned&&c.count==a.count&&bytes(c.source,a.source)&&bytes(c.actor_template,a.actor_template)&&bytes(c.animator,a.animator));
  for(size_t j=0;j<c.count;j++)assert(same(a.fields+j,c.fields+j));
  total+=c.count;printf("%.*s exact source fields %zu\n",(int)c.internal_name.size,c.internal_name.data,c.count);
  MarvelCookedRoleField*reject=NULL;MarvelStage01CharacterInfo untouched={.character_info=UINT64_MAX};
  assert(!marvel_stage01_character_info_decode_owned(source,i,1,c.count-1,&reject,&untouched)&&!reject&&untouched.character_info==UINT64_MAX);
  assert(!marvel_stage01_character_info_decode_owned((MarvelCookedBytes){b,(size_t)n-1},i,1,1024,&reject,&untouched)&&!reject&&untouched.character_info==UINT64_MAX);
  free(owned);free(legacy);free(b);
 }
 printf("Exact actual 15 CharacterInfo rows, %zu fields vs capacity15360; %zu native i386 logical bytes saved at 92-byte actual field ABI\n",total,(15360-total)*92u);
 return 0;
}
