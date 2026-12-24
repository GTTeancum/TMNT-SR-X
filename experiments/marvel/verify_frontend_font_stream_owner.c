/* Host only: exact authorized content/converted file reads and original
 * FontManager metadata Init, no fake GPU textures, no frontend context. */
#include "marvel_frontend_font_stream_owner.h"
#include "marvel_source_sha256.h"
#include "marvel_owned_files.h"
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
 size_t glyphs=0,tiles=0,packed=0,index_bytes=0,old_bytes=0,lookup_count=0;
 for(size_t i=0;i<o.manager.capacity;i++){
  MarvelNativePagedFont*f=o.manager.fonts+i;
  assert(f->packed_glyphs&&f->packed_index&&!f->compact&&!f->glyphs&&!f->glyph_index&&!f->resident_bytes&&marvel_native_paged_font_live(f));
  glyphs+=f->source.glyph_count;tiles+=f->tile_count;packed+=f->packed_bytes;
  index_bytes+=65536u*sizeof *f->packed_index;
  old_bytes+=f->source.glyph_count*sizeof(MarvelCompactFontGlyph)+65536u*sizeof(int32_t);
  /* Independently reopen actual original source bytes, parse full typed rows,
   * and compare every exact declared ordinal and all 65,536 glyph lookups,
   * including original fallback behavior, against retained compact owner. */
  size_t cap=4u*1024u*1024u;uint8_t*b=malloc(cap);assert(b);
  MarvelXboxOwnedFiles file={.compressed_limit=cap};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&file);
  MarvelCookedBytes source;MarvelCookedBytes key={(const uint8_t*)f->font_key,strlen(f->font_key)};
  assert(marvel_cooked_open_typed(key,&ops,o.path,sizeof o.path,b,cap,o.window,sizeof o.window,&source)==MARVEL_COOKED_CONTENT_OK);
  size_t n=f->source.glyph_count;MarvelOriginalFontGlyph*rows=calloc(n,sizeof *rows);int32_t*index=malloc(65536u*sizeof *index);
  uint8_t seen[8192];MarvelOriginalGameFont decoded;assert(rows&&index&&marvel_original_game_font_read(source,rows,n,seen,&decoded)&&decoded.glyph_count==n);
  for(size_t j=0;j<65536u;j++)index[j]=-1;
  for(size_t j=0;j<n;j++){
   MarvelOriginalFontGlyph got;assert(marvel_native_paged_font_source_glyph_at(f,j,&got)&&!memcmp(&got,rows+j,sizeof got));
   index[rows[j].code]=(int32_t)j;
  }
  for(int32_t code=0;code<65536;code++){
   int32_t j=index[code];if(j<0&&code==179)j=index[12539];if(j<0&&(code==8211||code==12540))j=index['-'];if(j<0)j=index['?'];
   MarvelOriginalFontGlyph got;bool found=marvel_native_paged_font_glyph_read(f,code,&got);
   assert(found==(j>=0));if(found)assert(!memcmp(&got,rows+j,sizeof got));++lookup_count;
  }
  printf("FONT %s: exact %zu glyph rows, packed stride %zu, bytes %zu\n",f->font_key,n,f->packed_stride,f->packed_bytes);
  free(index);free(rows);free(b);
 }
 assert(o.verified_fonts==8&&o.verified_pages==14&&glyphs==229778&&tiles==585&&lookup_count==524288);
 printf("Actual full stream owner font metadata Init 8, source pages 14, glyphs %zu, exact source lookup comparisons %zu, actual verified native file slices %zu, zero GPU residency; packed %zu + index %zu vs old %zu, reduction %zu bytes\n",glyphs,lookup_count,tiles,packed,index_bytes,old_bytes,old_bytes-packed-index_bytes);
 assert(marvel_frontend_font_stream_release(&o));return 0;
}
