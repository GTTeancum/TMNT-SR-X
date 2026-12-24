/* Host real original Content root and actual retained native TLVL. Source
 * metadata preflight only, never a fake class/Scene or selected source run. */
#include "marvel_stage01_class_cinematic_assets.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct FileOwner {const char*root;unsigned opened,closed;bool ok;} FileOwner;
static MarvelCookedBytes readfile(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};
}
static bool open_file(void*ctx,const char*key,void**handle){
 FileOwner*f=ctx;char path[1024];int n=snprintf(path,sizeof path,"%s/%s",f->root,key);
 if(n<=0||(size_t)n>=sizeof path)return false;
 FILE*p=fopen(path,"rb");if(!p)return false;*handle=p;f->opened++;f->ok=true;return true;
}
static bool pull_file(void*ctx,void*handle,void*out,size_t cap,size_t*n){
 FileOwner*f=ctx;FILE*p=handle;*n=fread(out,1,cap,p);if(ferror(p)){f->ok=false;return false;}return true;
}
static void close_file(void*ctx,void*handle){FileOwner*f=ctx;if(fclose(handle))f->ok=false;f->closed++;}
static bool ok_file(void*ctx){return ((FileOwner*)ctx)->ok;}
static MarvelStage01TypedActor rows[600];static MarvelCookedRoleField fields[100000];static MarvelStage01TypedGroup groups[300];static MarvelCookedGuid members[4000];
int main(int argc,char**v){
 assert(argc==4);
 MarvelCookedBytes scene=readfile(v[1]),level=readfile(v[2]);MarvelCookedSceneData sc;
 MarvelStage01TypedCatalog catalog={.objects=rows,.object_capacity=600,.fields=fields,.field_capacity=100000,.groups=groups,.group_capacity=300,.members=members,.member_capacity=4000};
 assert(marvel_stage01_typed_catalog_read(&catalog,scene,&sc));
 FileOwner files={.root=v[3]};MarvelCookedFileOps ops={.ctx=&files,.open_relative=open_file,.pull=pull_file,.close=close_file,.visit_ok=ok_file};
 MarvelStage01ClassCinematicAssets*a=calloc(1,sizeof*a);uint64_t serial=1;
 assert(a&&marvel_stage01_class_cinematic_assets_prepare_metadata(a,&catalog,level.data,level.size,&ops,&serial));
 assert(a->file_count==29&&a->visits==30&&files.opened==29&&files.closed==29&&a->writer.count==30&&a->writer.cast_count==140&&a->writer.vo_count==13);
 size_t maximum_chapters=0,raw_bytes=0;for(size_t i=0;i<a->file_count;++i)raw_bytes+=a->files[i].decoded.size;
 for(size_t i=0;i<30;++i)if(a->programs[i].chapter_count>maximum_chapters)maximum_chapters=a->programs[i].chapter_count;
 size_t duplicate=0;for(size_t i=0;i<30;++i)for(size_t j=0;j<i;++j)if(a->source_file[i]==a->source_file[j]){
    ++duplicate;assert(a->programs[i].accepted_payload.data==a->programs[j].accepted_payload.data&&a->programs[i].actions!=a->programs[j].actions);
 }
 assert(duplicate==1&&!a->proof&&maximum_chapters==1&&raw_bytes==78961);
 printf("actual retained unique original bytes=%zu max source chapters=%zu\n",raw_bytes,maximum_chapters);
 printf("HOST actual original Content eager reads %u, accepted native TLVL %zu, typed programs %zu, native casts %zu, actions %zu, VO %zu, duplicate immutable resource preserved with distinct mutable programs; no class/Scene/Start.\n",
 files.opened,level.size,a->writer.count,a->writer.cast_count,a->writer.action_count,a->writer.vo_count);
 assert(marvel_stage01_class_cinematic_assets_release(a));
 /* Wrong native copied first action must not compare as accepted even
  * though same original source stamp remains present. */
 LvlHeader*h=(LvlHeader*)level.data;LvlCutsceneAction*action=(LvlCutsceneAction*)((uint8_t*)h+h->cutsceneActionsOffset);
 int32_t old=action->kind;action->kind=old==CS_MARVEL_WAIT?CS_MARVEL_SET_ACTIVE:CS_MARVEL_WAIT;
 assert(!marvel_stage01_class_cinematic_assets_prepare_metadata(a,&catalog,level.data,level.size,&ops,&serial));
 assert(!a->prepared);if(a->generation)assert(marvel_stage01_class_cinematic_assets_release(a));
 action->kind=old;puts("HOST mutated copied native action refused.");
 free(a);free((void*)scene.data);free((void*)level.data);return 0;
}
