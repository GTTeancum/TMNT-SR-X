/* Host only: exact authorized content/converted file reads and original
 * FontManager metadata Init, no fake GPU textures, no frontend context. */
#include "marvel_frontend_font_stream_owner.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char *content_root,*asset_root;
static const char*names[]={"nutshellnews","hudnumbers","averagejoe","groundhog","pommetilt","pommetiltthin","rivet","virtue"};
FILE*tmnx_fopen(const char*p,const char*m){
 const char prefix[]="D:/Marvel/";if(strncmp(p,prefix,sizeof prefix-1))return NULL;
 char path[1024];int n=snprintf(path,sizeof path,"%s/%s",content_root,p+sizeof prefix-1);
 return n>0&&(size_t)n<sizeof path?fopen(path,m):NULL;
}
static void*read_file(const char*p,size_t*n){
 FILE*f=fopen(p,"rb");if(!f)return NULL;
 if(fseek(f,0,SEEK_END)){fclose(f);return NULL;}long l=ftell(f);
 if(l<=0||fseek(f,0,SEEK_SET)){fclose(f);return NULL;}
 uint8_t*b=malloc((size_t)l);if(!b||fread(b,1,(size_t)l,f)!=(size_t)l){free(b);fclose(f);return NULL;}
 assert(!fclose(f));*n=(size_t)l;return b;
}
void*dataReadFile(const char*k,size_t*n){
 char path[1024];
 if(!strncmp(k,"manifest/",9)){
  int l=snprintf(path,sizeof path,"%s/%s",asset_root,k+9);
  return l>0&&(size_t)l<sizeof path?read_file(path,n):NULL;
 }
 if(strncmp(k,"font/Fonts/",11))return NULL;
 void*result=NULL;size_t bytes=0;
 for(size_t i=0;i<8;i++){
  int l=snprintf(path,sizeof path,"%s/native-font-%s-private-v1/%s",asset_root,names[i],k);
  if(l<0||(size_t)l>=sizeof path)return NULL;
  size_t size;void*b=read_file(path,&size);if(b){if(result){free(result);free(b);return NULL;}result=b;bytes=size;}
 }
 if(result)*n=bytes;
 return result;
}
void C3D_TexDelete(C3D_Tex*t){(void)t;assert(!"host source metadata test must not own any GPU texture");}
int main(int argc,char**argv){
 assert(argc==3);content_root=argv[1];asset_root=argv[2];
 MarvelFrontendFontManifestSpec spec[8];char path[8][128],hash[8][65];
 for(size_t i=0;i<8;i++){
  int n=snprintf(path[i],sizeof path[i],"manifest/font-%s-private.mfnb",names[i]);assert(n>0&&(size_t)n<sizeof path[i]);
  size_t bytes;void*b=dataReadFile(path[i],&bytes);assert(b);
  uint8_t sha[32];marvel_source_sha256(b,bytes,sha);free(b);
  for(size_t j=0;j<32;j++)sprintf(hash[i]+j*2,"%02x",sha[j]); /* actual independently produced private fixture */
  spec[i]=(MarvelFrontendFontManifestSpec){path[i],hash[i],4u*1024u*1024u,2u*1024u*1024u};
 }
 MarvelFrontendFontStreamOwner o={0};
 assert(marvel_frontend_font_stream_prepare(&o,(MarvelCookedBytes){(const uint8_t*)"Global\\Fonts",12},1,spec,8,16u*1024u*1024u));
 size_t glyphs=0,tiles=0;
 for(size_t i=0;i<o.manager.capacity;i++){
  MarvelNativePagedFont*f=o.manager.fonts+i;assert(f->compact&&!f->glyphs&&!f->resident_bytes&&marvel_native_paged_font_live(f));
  glyphs+=f->source.glyph_count;tiles+=f->tile_count;
 }
 assert(o.verified_fonts==8&&o.verified_pages==14&&glyphs==229778&&tiles==585);
 printf("Actual full stream owner font metadata Init 8, source pages 14, glyphs %zu, actual verified native file slices %zu, zero GPU residency\n",glyphs,tiles);
 assert(marvel_frontend_font_stream_release(&o));return 0;
}
