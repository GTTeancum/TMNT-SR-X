#include "marvel_stage01_product_global_data.h"
#include "marvel_saving_source_texture.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char *root;
static unsigned mode,opens;
static const char*paths[]={
 "Global/EngineSettings.zpbn","Global/GameSettings.zpbn","Global/MenuSettings.zpbn",
 "Global/InputActionSets.zpbn","InputActions/Menu.zpbn","InputActions/Player.zpbn",
 "Global/RenderPriorities.zpbn","Menu/Project/SavingHUD.zpbn","Animations/Menu/Saving/Saving.zpbn"
};
FILE *tmnx_fopen(const char*k,const char*access){
 const char*prefix="D:/Marvel/";if(strncmp(k,prefix,strlen(prefix))||strcmp(access,"rb"))return NULL;
 k+=strlen(prefix);unsigned i=0;while(i<9&&strcmp(k,paths[i]))i++;if(i==9)return NULL;
 char p[1024];assert(snprintf(p,sizeof p,"%s/%s",root,k)>0);
 FILE*f=fopen(p,"rb");if(f)opens++;
 if(f&&i==8&&mode){uint8_t b[244];assert(fread(b,1,243,f)==243);assert(fclose(f)==0);f=tmpfile();assert(f);
  if(mode==2)b[1]^=1;if(mode==3)b[243]=0;assert(fwrite(b,1,mode==1?242:mode==3?244:243,f)==(mode==1?242u:mode==3?244u:243u));rewind(f);}
 return f;
}
static bool epoch(void*u,uint64_t g){return u&&g==1;}
static bool load(void*u,uint64_t g,MarvelCookedBytes k){return epoch(u,g)&&k.data&&k.size&&mode!=4;}
static void run(unsigned m){
 MarvelStage01ProductGlobalContent*c=calloc(1,sizeof*c);assert(c);MarvelStage01ProductGlobalContentOps o={c,epoch,load};
 mode=0;assert(marvel_stage01_product_global_content_prepare(c,&o,1));
 for(unsigned i=0;i<8;i++){
  MarvelCookedBytes name={(const uint8_t*)paths[i],strlen(paths[i])-5},out={0};
  assert(marvel_stage01_product_global_content_read(c,name,262144,&out)&&out.data&&out.size);
 }
 assert(c->count==8);mode=m;unsigned before=opens;size_t bytes=c->source_bytes;MarvelCookedBytes b={0};
 bool ok=marvel_stage01_product_global_content_read_exact_saving(c,&b);
 if(!m){assert(ok&&opens==before+1&&c->count==9&&c->source_bytes==bytes+1377&&b.size==1377&&b.data);
  const char*k="Animations/Menu/Saving/Saving";assert(marvel_stage01_product_global_content_owns(c,(MarvelCookedBytes){(const uint8_t*)k,strlen(k)},b,1));
  MarvelCookedBytes again={0};assert(!marvel_stage01_product_global_content_read_exact_saving(c,&again)&&opens==before+1);
 }else assert(!ok&&c->count==8&&c->source_bytes==bytes&&!b.data&&!b.size&&opens==before+(m==4?0:1));
 for(size_t i=0;i<c->count;i++)free((void*)c->files[i].bytes.data);SDL_DestroyMutex(c->lock);free(c);
}
int main(int argc,char**argv){
 assert(argc==2);root=argv[1];for(unsigned m=0;m<5;m++)run(m);
 char path[1024];snprintf(path,sizeof path,"%s/Animations/Menu/Saving/SavingTexture.zxnb",root);
 FILE*f=fopen(path,"rb");assert(f);uint8_t b[714],d[25790];assert(fread(b,1,sizeof b,f)==713&&feof(f)&&!ferror(f)&&!fclose(f));
 MarvelCookedBytes out={0};assert(marvel_saving_source_texture_decode((MarvelCookedBytes){b,713},d,sizeof d,&out)&&out.data==d&&out.size==25789);
 for(size_t j=0;j<713;j++){out=(MarvelCookedBytes){0};assert(!marvel_saving_source_texture_decode((MarvelCookedBytes){b,j},d,sizeof d,&out));}
 b[5]^=1;out=(MarvelCookedBytes){0};assert(!marvel_saving_source_texture_decode((MarvelCookedBytes){b,713},d,sizeof d,&out));
 puts("actual authorized raw source fixture: eight prior physical raw reads, exact one Saving .zpbn raw+decoded hash, same raw cache, duplicate/truncated/mutated/trailing/denied read rejected; exact plain Texture2D .zxnb source126x51,713 truncations+mutation rejected. No guest/native physical lease.");
}
