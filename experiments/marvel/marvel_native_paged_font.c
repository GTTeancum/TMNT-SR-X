#include "marvel_native_paged_font.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static bool raw(MarvelCookedReader*r,void*out,size_t n){
 MarvelCookedBytes x;if(!marvel_cooked_read_bytes(r,n,&x))return false;
 memcpy(out,x.data,n);return true;}
static bool u32read(MarvelCookedReader*r,uint32_t*out){
 uint8_t b[4];if(!raw(r,b,4))return false;
 *out=(uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;return true;}
static char*txt(MarvelCookedReader*r){
 uint32_t n;if(!u32read(r,&n)||!n||n>=256)return NULL;
 char*p=malloc((size_t)n+1);if(!p)return NULL;
 if(!raw(r,p,n)||memchr(p,0,n)){free(p);return NULL;}p[n]=0;return p;
}
static bool hash(MarvelCookedBytes b,const uint8_t want[32]){
 uint8_t a[32];if(!b.data||!b.size)return false;marvel_source_sha256(b.data,b.size,a);return !memcmp(a,want,32);}
static bool equal(MarvelCookedBytes a,const char*b){return a.data&&b&&a.size==strlen(b)&&!memcmp(a.data,b,a.size);}
static bool verify_native(const MarvelNativeFontTile*t){
 size_t n=0;void*b=dataReadFile(t->key,&n);
 bool ok=b&&n==t->file_bytes&&hash((MarvelCookedBytes){b,n},t->sha);free(b);return ok;
}
static bool read_page(void*u,MarvelCookedBytes prefix,size_t index,MarvelOriginalFontPage*out){
 MarvelNativePagedFont*o=u;if(!o||index>=o->page_count)return false;
 MarvelNativeFontPage*p=&o->pages[index];
 size_t n=strlen(p->source_key);
 if(!p->source_registered||!prefix.data||n<=prefix.size||memcmp(p->source_key,prefix.data,prefix.size))return false;
 char expected[256];int len=snprintf(expected,sizeof expected,"%.*s%zu",(int)prefix.size,prefix.data,index);
 if(len<0||(size_t)len>=sizeof expected||strcmp(expected,p->source_key))return false;
 *out=p->extent;return true;
}
static void release_tile(MarvelNativePagedFont*o,MarvelNativeFontTile*t){
 if(!t->live)return;
 C3D_TexDelete(&t->texture);t->live=t->pinned=false;
 if(o->resident_bytes>=t->decoded_bytes)o->resident_bytes-=t->decoded_bytes;
 else o->resident_bytes=0;
}
static void release_metadata(MarvelNativePagedFont*o){
 if(o->tiles)for(size_t i=0;i<o->tile_count;i++)free(o->tiles[i].key);
 if(o->pages)for(size_t i=0;i<o->page_count;i++)free(o->pages[i].source_key);
 free(o->tiles);free(o->pages);free(o->source_pages);free(o->glyphs);free(o->font_paths);free(o->glyph_index);free(o->font_key);free(o->compact);free(o->packed_glyphs);free(o->packed_blocks);free(o->packed_index);free(o->glyph_run_starts);free(o->owned_texture_prefix);
 memset(o,0,sizeof *o);
}
bool marvel_native_paged_font_trim_after_frame(MarvelNativePagedFont*o,size_t target){
 if(!o||!marvel_native_paged_font_live(o)||o->frame_open)return false;
 size_t actual=0;
 for(size_t i=0;i<o->tile_count;i++){
   MarvelNativeFontTile*t=o->tiles+i;
   if(t->pinned)return false;
   if(!t->live)continue;
   if(!t->texture.data||t->texture.width!=t->width||t->texture.height!=t->height||
      (uint32_t)t->texture.fmt!=t->format||t->texture.size!=t->decoded_bytes||
      t->decoded_bytes>SIZE_MAX-actual)return false;
   actual+=t->decoded_bytes;
 }
 if(actual!=o->resident_bytes)return false;
 while(o->resident_bytes>target){
   MarvelNativeFontTile*old=NULL;
   for(size_t i=0;i<o->tile_count;i++)if(o->tiles[i].live&&(!old||o->tiles[i].last_use<old->last_use))old=o->tiles+i;
   if(!old)return false;
   release_tile(o,old);
 }
 return marvel_native_paged_font_live(o);
}
bool marvel_native_paged_font_release_unloaded(MarvelNativePagedFont*o){
 if(!o||o->frame_open||o->resident_bytes)return false;
 if(o->tiles)for(size_t i=0;i<o->tile_count;i++)if(o->tiles[i].live||o->tiles[i].pinned)return false;
 release_metadata(o);return true;
}
void marvel_native_paged_font_release(MarvelNativePagedFont*o){
 if(!o||o->frame_open)return; /* actual GPU frame must finish first */
 if(o->tiles)for(size_t i=0;i<o->tile_count;i++)release_tile(o,o->tiles+i);
 release_metadata(o);
}
static bool prepare_source(MarvelNativePagedFont*o,MarvelCookedBytes manifest,
 MarvelCookedBytes list,MarvelCookedBytes font,uint64_t generation,size_t budget,bool explicit_debug){
 if(!o||o->prepared||o->tiles||!generation||budget<MARVEL_FONT_TILE_SIZE*MARVEL_FONT_TILE_SIZE*4u)return false;
 MarvelCookedReader r={.bytes=manifest};uint8_t magic[4];uint32_t ver,pages,glyphs,tile_size,font_size,space;
 if(!raw(&r,magic,4)||memcmp(magic,"MFNB",4)||!u32read(&r,&ver)||ver!=1||
    !u32read(&r,&pages)||!pages||pages>64||!raw(&r,o->list_sha,32)||!hash(list,o->list_sha))goto fail;
 o->font_key=txt(&r);
 if(!o->font_key||!raw(&r,o->font_sha,32)||!hash(font,o->font_sha)||!u32read(&r,&glyphs)||!glyphs||glyphs>65536||
    !u32read(&r,&tile_size)||tile_size!=MARVEL_FONT_TILE_SIZE||!u32read(&r,&font_size)||!u32read(&r,&space))goto fail;
 o->font_paths=calloc(4096,sizeof *o->font_paths);o->glyphs=calloc(glyphs,sizeof *o->glyphs);
 o->glyph_index=malloc(65536u*sizeof *o->glyph_index);
 uint8_t*seen=calloc(8192,1);
 if(!o->font_paths||!o->glyphs||!o->glyph_index||!seen){free(seen);goto fail;}
 if(!marvel_original_font_list_read(list,o->font_paths,4096,&o->font_list)||
    !marvel_original_game_font_read(font,o->glyphs,glyphs,seen,&o->source)){
    free(seen);goto fail;
 }
 free(seen);
 if(o->source.texture_prefix.size>=256||!o->source.texture_prefix.data)goto fail;
 o->owned_texture_prefix=malloc(o->source.texture_prefix.size+1u);
 if(!o->owned_texture_prefix)goto fail;
 memcpy(o->owned_texture_prefix,o->source.texture_prefix.data,o->source.texture_prefix.size);
 o->owned_texture_prefix[o->source.texture_prefix.size]=0;
 o->source.texture_prefix.data=(const uint8_t*)o->owned_texture_prefix;
 bool found=false;
 for(size_t i=0;i<o->font_list.count;i++)if(equal(o->font_list.paths[i],o->font_key)){
  if(found)goto fail;
  o->font_index=i;found=true;
 }
 if(explicit_debug){
  if(found||strcmp(o->font_key,"Fonts\\DebugSettings"))goto fail;
  o->font_index=SIZE_MAX;
 }else if(!found)goto fail;
 if(o->source.glyph_count!=glyphs||o->source.texture_count!=pages||
    (uint32_t)o->source.font_size!=font_size||(uint32_t)o->source.space_size!=space)goto fail;
 for(size_t i=0;i<65536;i++)o->glyph_index[i]=-1;
 for(size_t i=0;i<o->source.glyph_count;i++)o->glyph_index[o->glyphs[i].code]=(int32_t)i;
 o->page_count=pages;o->pages=calloc(pages,sizeof *o->pages);o->source_pages=calloc(pages,sizeof *o->source_pages);
 if(!o->pages||!o->source_pages)goto fail;
 for(size_t i=0;i<pages;i++){
  MarvelNativeFontPage*p=o->pages+i;uint32_t id,w,h,n;
  p->source_key=txt(&r);
  if(!p->source_key||!raw(&r,p->source_sha,32)||!u32read(&r,&id)||id!=i||
    !u32read(&r,&w)||!w||w>65536||!u32read(&r,&h)||!h||h>65536||!u32read(&r,&n)||!n||n>16384)goto fail;
  char original[256];int written=snprintf(original,sizeof original,"%.*s%zu",(int)o->source.texture_prefix.size,o->source.texture_prefix.data,i);
  if(written<0||(size_t)written>=sizeof original||strcmp(original,p->source_key))goto fail;
  size_t columns=(w+MARVEL_FONT_TILE_SIZE-1)/MARVEL_FONT_TILE_SIZE,lines=(h+MARVEL_FONT_TILE_SIZE-1)/MARVEL_FONT_TILE_SIZE;
  if(n!=columns*lines||o->tile_count>SIZE_MAX/sizeof(*o->tiles)-n)goto fail;
  p->extent.width=(int32_t)w;p->extent.height=(int32_t)h;p->first_tile=o->tile_count;p->tile_count=n;
  void*t=realloc(o->tiles,(o->tile_count+n)*sizeof(*o->tiles));if(!t)goto fail;o->tiles=t;
  memset(o->tiles+o->tile_count,0,n*sizeof(*o->tiles));o->tile_count+=n;
  for(size_t j=0;j<n;j++){
   MarvelNativeFontTile*t2=o->tiles+p->first_tile+j;
   uint32_t x,y,sw,sh,tw,th,fmt,decoded,file;t2->key=txt(&r);
   if(!t2->key||!raw(&r,t2->sha,32)||!u32read(&r,&x)||!u32read(&r,&y)||!u32read(&r,&sw)||!u32read(&r,&sh)||
      !u32read(&r,&tw)||!u32read(&r,&th)||!u32read(&r,&fmt)||!u32read(&r,&decoded)||!u32read(&r,&file))goto fail;
   size_t expected_x=j%columns*MARVEL_FONT_TILE_SIZE,expected_y=j/columns*MARVEL_FONT_TILE_SIZE;
   char key[256];written=snprintf(key,sizeof key,"font/%s_%zu_%zu.t3x",p->source_key,j%columns,j/columns);
   if(written<0||(size_t)written>=sizeof key||strcmp(key,t2->key)||x!=expected_x||y!=expected_y||
      sw!=(w-x<MARVEL_FONT_TILE_SIZE?w-x:MARVEL_FONT_TILE_SIZE)||sh!=(h-y<MARVEL_FONT_TILE_SIZE?h-y:MARVEL_FONT_TILE_SIZE)||
      tw!=MARVEL_FONT_TILE_SIZE||th!=MARVEL_FONT_TILE_SIZE||fmt!=GPU_RGBA8||
      decoded!=MARVEL_FONT_TILE_SIZE*MARVEL_FONT_TILE_SIZE*4u||!file)goto fail;
   t2->page=i;t2->x=x;t2->y=y;t2->source_width=sw;t2->source_height=sh;t2->width=tw;t2->height=th;
   t2->format=fmt;t2->decoded_bytes=decoded;t2->file_bytes=file;
  }
 }
 if(r.at!=manifest.size)goto fail;
 o->font_list_source=list;o->font_source=font;o->source_generation=generation;o->cache_budget=budget;o->prepared=true;return true;
fail:release_metadata(o);return false;
}
bool marvel_native_paged_font_prepare(MarvelNativePagedFont*o,MarvelCookedBytes manifest,
 MarvelCookedBytes list,MarvelCookedBytes font,uint64_t generation,size_t budget){
 return prepare_source(o,manifest,list,font,generation,budget,false);
}
bool marvel_native_paged_font_prepare_debug(MarvelNativePagedFont*o,MarvelCookedBytes manifest,
 MarvelCookedBytes list,MarvelCookedBytes font,uint64_t generation,size_t budget){
 return prepare_source(o,manifest,list,font,generation,budget,true);
}
static bool source_authority(const MarvelNativePagedFont*o){
 return o&&o->source_authority&&o->source_authority->still_owns&&
   o->source_authority->still_owns(o->source_authority->ctx,"Global\\Fonts",o->list_sha,true,o->source_generation)&&
   o->source_authority->still_owns(o->source_authority->ctx,o->font_key,o->font_sha,true,o->source_generation);
}
bool marvel_native_paged_font_enable_streamed(MarvelNativePagedFont*o,const MarvelNativeFontSourceAuthority*a){
 if(!o||!o->prepared||o->streamed||o->source_init_complete||!a||!a->still_owns)return false;
 for(size_t i=0;i<o->page_count;i++)if(o->pages[i].source_registered)return false;
 o->source_authority=a;
 if(!source_authority(o)){o->source_authority=NULL;return false;}
 o->streamed=true;o->font_source=(MarvelCookedBytes){0};o->source.source=(MarvelCookedBytes){0};
 return true;
}
bool marvel_native_paged_font_register_page_streamed(MarvelNativePagedFont*o,size_t i,MarvelCookedBytes source){
 if(!o||!o->streamed||!source_authority(o)||i>=o->page_count||o->pages[i].source_registered||
    !hash(source,o->pages[i].source_sha))return false;
 MarvelNativeFontPage*p=o->pages+i;
 if(!o->source_authority->still_owns(o->source_authority->ctx,p->source_key,p->source_sha,false,o->source_generation))return false;
 p->extent.source_resource=i+1u;p->extent.retained_lease=i+o->page_count+1u;p->source_registered=true;
 return true; /* caller may now release verified temporary raw source buffer */
}
bool marvel_native_paged_font_register_page(MarvelNativePagedFont*o,size_t i,MarvelCookedBytes source){
 if(!o||!o->prepared||o->streamed||i>=o->page_count||o->pages[i].source_registered||!hash(source,o->pages[i].source_sha))return false;
 MarvelNativeFontPage*p=o->pages+i;p->source_raw=source;
 /* Source page identity issued by actual retained physical original file. */
 p->extent.source_resource=i+1u;p->extent.retained_lease=i+o->page_count+1u;
 p->source_registered=true;return true;
}
static bool streamed_pages(const MarvelNativePagedFont*o){
 if(!o->streamed)return true;
 if(!source_authority(o))return false;
 for(size_t i=0;i<o->page_count;i++)if(!o->pages[i].source_registered||
    !o->source_authority->still_owns(o->source_authority->ctx,o->pages[i].source_key,o->pages[i].source_sha,false,o->source_generation))return false;
 return true;
}
bool marvel_native_paged_font_source_closure(MarvelNativePagedFont*o){
 if(!o||!o->prepared||!streamed_pages(o))return false;
 if(o->compact||o->packed_glyphs)return o->source_geometry_qualified;
 o->source_geometry_qualified=marvel_original_game_font_page_closure(&o->source,read_page,o,o->source_pages,o->page_count);
 return o->source_geometry_qualified;
}
/* Bytewise field packing is native endian-independent and exact for every
 * int32 source field, including negative offsets and constant fields. */
static void write_delta(uint8_t*row,size_t*bit,uint32_t value,unsigned width){
 while(width){
  unsigned offset=(unsigned)(*bit&7u),take=8u-offset;if(take>width)take=width;
  uint32_t mask=(1u<<take)-1u;
  row[*bit/8u]|=(uint8_t)((value&mask)<<offset);
  value>>=take;*bit+=take;width-=take;
 }
}
static bool packed_row(const MarvelNativePagedFont*o,size_t i,const uint8_t**data,const int32_t**minima,const uint8_t**widths,size_t*bit,size_t*limit){
 if(!o||!o->packed_glyphs||i>=o->source.glyph_count)return false;
 if(o->packed_blocks){
  size_t b=i/MARVEL_FONT_PACKED_BLOCK_ROWS,j=i%MARVEL_FONT_PACKED_BLOCK_ROWS;
  if(b>=o->packed_block_count)return false;
  const MarvelPackedFontBlock*p=o->packed_blocks+b;
  size_t end=b+1<o->packed_block_count?o->packed_blocks[b+1].byte_offset:o->packed_bytes;
  if(end<p->byte_offset||end>o->packed_bytes||p->row_bits>18u*32u)return false;
  *data=o->packed_glyphs+p->byte_offset;*minima=p->minima;*widths=p->widths;
  *bit=j*p->row_bits;*limit=(end-p->byte_offset)*8u;
  return *bit<=*limit&&p->row_bits<=*limit-*bit;
 }
 if(!o->packed_stride||o->packed_stride>18u*sizeof(int32_t)||o->source.glyph_count>SIZE_MAX/o->packed_stride||o->packed_bytes!=o->source.glyph_count*o->packed_stride)return false;
 *data=o->packed_glyphs+i*o->packed_stride;*minima=o->packed_min;*widths=o->packed_width;*bit=0;*limit=o->packed_stride*8u;return true;
}
static bool packed_read_delta(const uint8_t*row,size_t*bit,size_t limit,unsigned width,uint32_t*out){
 if(width>32||*bit>limit||width>limit-*bit)return false;
 uint32_t value=0;unsigned shift=0;
 while(width){unsigned offset=(unsigned)(*bit&7u),take=8u-offset;if(take>width)take=width;
  uint32_t mask=(1u<<take)-1u;value|=((uint32_t)(row[*bit/8u]>>offset)&mask)<<shift;
  *bit+=take;shift+=take;width-=take;}
 *out=value;return true;
}
static bool packed_decode(const MarvelNativePagedFont*o,size_t i,MarvelOriginalFontGlyph*out){
 const uint8_t*row,*widths;const int32_t*minima;size_t bit,limit;
 if(!out||!packed_row(o,i,&row,&minima,&widths,&bit,&limit))return false;
 int32_t values[18];
 for(size_t j=0;j<18;j++){
  uint32_t value;int p=o->packed_predictor[j];if(p< -1||p>=(int)j||!packed_read_delta(row,&bit,limit,widths[j],&value))return false;
  int64_t decoded=(int64_t)minima[j]+value+(p<0?0:values[p]);
  if(decoded<INT32_MIN||decoded>INT32_MAX)return false;
  values[j]=(int32_t)decoded;
 }
 memcpy(out,values,sizeof values);return true;
}
static unsigned range_width(int32_t min,int32_t max){uint32_t range=(uint32_t)((int64_t)max-min);unsigned width=0;while(range){++width;range>>=1;}return width;}
/* Candidate correlations are only exact same source texture/page or
 * rectangle/metric fields; no constants assumed for any font. Choose
 * only after scanning all actual source rows and proving int32 delta. */
static const int8_t predict_candidates[18][3]={
 {-1,-1,-1},{-1,-1,-1},{0,-1,-1},{-1,-1,-1},{-1,-1,-1},{-1,-1,-1},
 {-1,-1,-1},{1,-1,-1},{6,-1,-1},{1,7,-1},{2,-1,-1},{3,-1,-1},
 {4,-1,-1},{5,-1,-1},{2,10,-1},{3,11,-1},{4,12,-1},{5,13,-1}};
static int32_t predicted(const int32_t v[18],size_t j,int p){return p<0?v[j]:(int32_t)((int64_t)v[j]-v[p]);}
static void packed_free_data(MarvelNativePagedFont*o){free(o->packed_glyphs);free(o->packed_blocks);o->packed_glyphs=NULL;o->packed_blocks=NULL;o->packed_bytes=o->packed_stride=o->packed_block_count=0;}
bool marvel_native_paged_font_compact_source(MarvelNativePagedFont*o){
 if(!o||!o->streamed||o->compact||o->packed_glyphs||!o->glyphs||!o->glyph_index||
    !o->source.glyph_count||!marvel_native_paged_font_source_closure(o))return false;
 _Static_assert(sizeof(MarvelOriginalFontGlyph)==18*sizeof(int32_t),"unexpected glyph shape");
 int32_t minima[18],maxima[18];memcpy(minima,o->glyphs,sizeof minima);memcpy(maxima,minima,sizeof minima);
 for(size_t i=1;i<o->source.glyph_count;i++){
  int32_t v[18];memcpy(v,o->glyphs+i,sizeof v);
  for(size_t j=0;j<18;j++){if(v[j]<minima[j])minima[j]=v[j];if(v[j]>maxima[j])maxima[j]=v[j];}
 }
 uint8_t widths[18];int8_t predictor[18];size_t bits=0;
 for(size_t j=0;j<18;j++){
  unsigned best=range_width(minima[j],maxima[j]);predictor[j]=-1;
  for(size_t k=0;k<3&&predict_candidates[j][k]>=0;k++){
   int p=predict_candidates[j][k];int64_t mn=INT64_MAX,mx=INT64_MIN;
   for(size_t i=0;i<o->source.glyph_count;i++){int32_t v[18];memcpy(v,o->glyphs+i,sizeof v);int64_t d=(int64_t)v[j]-v[p];if(d<mn)mn=d;if(d>mx)mx=d;}
   if(mn<INT32_MIN||mx>INT32_MAX)continue;
   unsigned w=range_width((int32_t)mn,(int32_t)mx);
   if(w<best){best=w;predictor[j]=(int8_t)p;minima[j]=(int32_t)mn;maxima[j]=(int32_t)mx;}
  }
  widths[j]=(uint8_t)best;bits+=best;
 }
 size_t stride=(bits+7u)/8u;if(!stride)stride=1;
 if(o->source.glyph_count>SIZE_MAX/stride)return false;
 size_t extent=o->source.glyph_count*stride;
 size_t block_count=(o->source.glyph_count+MARVEL_FONT_PACKED_BLOCK_ROWS-1u)/MARVEL_FONT_PACKED_BLOCK_ROWS;
 MarvelPackedFontBlock*blocks=calloc(block_count,sizeof *blocks);if(!blocks)return false;
 size_t block_extent=0;
 for(size_t i=0;i<block_count;i++){
  size_t start=i*MARVEL_FONT_PACKED_BLOCK_ROWS,n=o->source.glyph_count-start;if(n>MARVEL_FONT_PACKED_BLOCK_ROWS)n=MARVEL_FONT_PACKED_BLOCK_ROWS;
  int32_t hi[18],v[18];memcpy(v,o->glyphs+start,sizeof v);
  MarvelPackedFontBlock*b=blocks+i;for(size_t j=0;j<18;j++)hi[j]=b->minima[j]=predicted(v,j,predictor[j]);
  for(size_t k=1;k<n;k++){memcpy(v,o->glyphs+start+k,sizeof v);for(size_t j=0;j<18;j++){int32_t q=predicted(v,j,predictor[j]);if(q<b->minima[j])b->minima[j]=q;if(q>hi[j])hi[j]=q;}}
  unsigned row_bits=0;for(size_t j=0;j<18;j++){b->widths[j]=(uint8_t)range_width(b->minima[j],hi[j]);row_bits+=b->widths[j];}
  b->row_bits=(uint16_t)row_bits;if(block_extent>UINT32_MAX){free(blocks);return false;}b->byte_offset=(uint32_t)block_extent;block_extent+=(row_bits*n+7u)/8u;
 }
 if(block_extent&&block_extent+block_count*sizeof *blocks<extent){extent=block_extent;stride=0;}else{free(blocks);blocks=NULL;block_count=0;}
 uint8_t*packed=calloc(extent,1);if(!packed){free(blocks);return false;}
 uint16_t*index=NULL;uint32_t*runs=NULL;
 /* Retain original row order exactly. Actual authored font codepoints
  * have a small number of ascending runs, not a sorted replacement row
  * array. For compact fonts with few runs, direct binary search in each
  * packed source run removes the dense 65,536-entry ordinal map. */
 size_t run_count=1;
 for(size_t i=1;i<o->source.glyph_count;i++)if(o->glyphs[i-1].code>o->glyphs[i].code)++run_count;
 if(run_count<=64&&o->source.glyph_count<=UINT32_MAX){
  runs=malloc((run_count+1u)*sizeof *runs);if(!runs){free(packed);free(blocks);return false;}
  size_t r=0;runs[r++]=0;
  for(size_t i=1;i<o->source.glyph_count;i++)if(o->glyphs[i-1].code>o->glyphs[i].code)runs[r++]=(uint32_t)i;
  if(r!=run_count){free(runs);free(packed);free(blocks);return false;}
  runs[r]=(uint32_t)o->source.glyph_count;
 }else if(o->source.glyph_count<=UINT16_MAX){
  index=malloc(65536u*sizeof *index);if(!index){free(packed);free(blocks);return false;}
  for(size_t j=0;j<65536u;j++){
   int32_t n=o->glyph_index[j];
   if(n < -1 || (n>=0&&(size_t)n>=o->source.glyph_count)){free(index);free(packed);free(blocks);return false;}
   index[j]=n<0?UINT16_MAX:(uint16_t)n;
  }
 }
 for(size_t i=0;i<o->source.glyph_count;i++){
  int32_t v[18];memcpy(v,o->glyphs+i,sizeof v);size_t bit=0;uint8_t*row;const int32_t*mn;const uint8_t*w;
  if(blocks){const MarvelPackedFontBlock*b=blocks+i/MARVEL_FONT_PACKED_BLOCK_ROWS;row=packed+b->byte_offset;bit=(i%MARVEL_FONT_PACKED_BLOCK_ROWS)*b->row_bits;mn=b->minima;w=b->widths;}
  else {row=packed+i*stride;mn=minima;w=widths;}
  for(size_t j=0;j<18;j++){uint32_t delta=(uint32_t)((int64_t)predicted(v,j,predictor[j])-mn[j]);write_delta(row,&bit,delta,w[j]);}
 }
 memcpy(o->packed_min,minima,sizeof minima);memcpy(o->packed_width,widths,sizeof widths);memcpy(o->packed_predictor,predictor,sizeof predictor);
 o->packed_stride=stride;o->packed_bytes=extent;o->packed_glyphs=packed;o->packed_blocks=blocks;o->packed_block_count=block_count;
 /* Authenticate full lossless reconstruction before releasing any original
  * row. Source physical page/rect closure was already established. */
 for(size_t i=0;i<o->source.glyph_count;i++){
  MarvelOriginalFontGlyph rebuilt;
  if(!packed_decode(o,i,&rebuilt)||memcmp(&rebuilt,o->glyphs+i,sizeof rebuilt)){
   free(index);free(runs);packed_free_data(o);return false;
  }
 }
 if(runs){
  /* Verify all exact run boundaries and source rows before freeing the
   * dense original ordinal map. The original parser already rejects
   * duplicate codepoints; each ascending run can be searched losslessly. */
  for(size_t r=0;r<run_count;r++){
   size_t begin=runs[r],end=runs[r+1];
   if(begin>=end||end>o->source.glyph_count){free(runs);free(index);packed_free_data(o);return false;}
   for(size_t i=begin;i<end;i++){
    int32_t code=o->glyphs[i].code;
    if((i>begin&&o->glyphs[i-1].code>=code)||o->glyph_index[code]!=(int32_t)i){
     free(runs);free(index);packed_free_data(o);return false;
    }
   }
  }
  o->glyph_run_starts=runs;o->glyph_run_count=run_count;free(o->glyph_index);o->glyph_index=NULL;
 }else if(index){o->packed_index=index;free(o->glyph_index);o->glyph_index=NULL;}
 free(o->glyphs);o->glyphs=NULL;o->source.glyphs=NULL;
 /* Retain exactly actual ordered font-list paths rather than capacity.
  * Failure to shrink leaves the valid original allocation in place. */
 if(o->font_list.count&&o->font_list.count<=SIZE_MAX/sizeof *o->font_paths){
  void*paths=realloc(o->font_paths,o->font_list.count*sizeof *o->font_paths);
  if(paths){o->font_paths=paths;o->font_list.paths=paths;}
 }
 return true;
}
bool marvel_native_paged_font_init(MarvelNativePagedFont*o){
 if(!o||o->source_init_complete||!marvel_native_paged_font_source_closure(o))return false;
 for(size_t i=0;i<o->tile_count;i++)if(!verify_native(o->tiles+i))return false;
 o->resource=o->page_count*2u+1u;o->lease=o->resource+1u;o->source_init_complete=true;return true;
}
bool marvel_native_paged_font_live(const MarvelNativePagedFont*o){
 if(!o||!o->prepared||!o->source_init_complete||!o->resource||!o->lease||!o->source_generation||
    !o->source_geometry_qualified||!o->source.glyph_count||
    (!o->glyph_index&&!o->packed_index&&!o->glyph_run_starts)||(!o->glyphs&&!o->compact&&!o->packed_glyphs))return false;
 if(o->glyph_run_starts){
  if(!o->packed_glyphs||o->packed_index||o->glyph_index||!o->glyph_run_count||o->glyph_run_count>64||
     o->glyph_run_starts[0]||o->glyph_run_starts[o->glyph_run_count]!=o->source.glyph_count)return false;
  for(size_t i=0;i<o->glyph_run_count;i++)if(o->glyph_run_starts[i]>=o->glyph_run_starts[i+1])return false;
 }else if(o->glyph_run_count)return false;
 if(o->packed_glyphs){
  if(o->packed_index&&o->source.glyph_count>UINT16_MAX)return false;
  if(o->packed_blocks){if(o->packed_stride||!o->packed_bytes||o->packed_block_count!=(o->source.glyph_count+MARVEL_FONT_PACKED_BLOCK_ROWS-1)/MARVEL_FONT_PACKED_BLOCK_ROWS||o->packed_blocks[0].byte_offset)return false;}
  else if(o->packed_block_count||!o->packed_stride||o->packed_stride>18u*sizeof(int32_t)||o->source.glyph_count>SIZE_MAX/o->packed_stride||o->packed_bytes!=o->source.glyph_count*o->packed_stride)return false;
 }
 for(size_t i=0;i<o->page_count;i++)if(!o->pages[i].source_registered||(!o->streamed&&!o->pages[i].source_raw.data)||
     !o->source_pages[i].source_resource||!o->source_pages[i].retained_lease)return false;
 return streamed_pages(o);
}
static bool packed_code(const MarvelNativePagedFont*o,size_t i,int32_t*out){
 const uint8_t*row,*widths;const int32_t*minima;size_t bit,limit;uint32_t value;
 if(!out||!packed_row(o,i,&row,&minima,&widths,&bit,&limit)||o->packed_predictor[0]!=-1||widths[0]>16||!packed_read_delta(row,&bit,limit,widths[0],&value))return false;
 int64_t answer=(int64_t)minima[0]+value;if(answer<0||answer>65535)return false;
 *out=(int32_t)answer;return true;
}
static int32_t raw_glyph_index(const MarvelNativePagedFont*o,int32_t code){
 if(o->glyph_run_starts){
  for(size_t r=0;r<o->glyph_run_count;r++){
   size_t lo=o->glyph_run_starts[r],hi=o->glyph_run_starts[r+1];
   int32_t first,last;if(!packed_code(o,lo,&first)||!packed_code(o,hi-1,&last))return -1;
   if(code<first||code>last)continue;
   while(lo<hi){
    size_t mid=lo+(hi-lo)/2;int32_t at;
    if(!packed_code(o,mid,&at))return -1;
    if(at==code)return (int32_t)mid;
    if(at<code)lo=mid+1;else hi=mid;
   }
  }
  return -1;
 }
 if(o->packed_index)return o->packed_index[code]==UINT16_MAX?-1:(int32_t)o->packed_index[code];
 return o->glyph_index?o->glyph_index[code]:-1;
}
static int32_t glyph_index(const MarvelNativePagedFont*o,int32_t code){
 if(!marvel_native_paged_font_live(o)||code<0||code>65535)return -1;
 int32_t i=raw_glyph_index(o,code);
 /* Original GameFont.GetGlyphOrFallback #16176: retain exact source
  * glyph when present, then special substitutions, finally '?'. */
 if(i<0&&code==179)i=raw_glyph_index(o,12539);
 if(i<0&&(code==8211||code==12540))i=raw_glyph_index(o,'-');
 if(i<0)i=raw_glyph_index(o,'?');
 return i>=0&&(size_t)i<o->source.glyph_count?i:-1;
}
const MarvelOriginalFontGlyph*marvel_native_paged_font_glyph(const MarvelNativePagedFont*o,int32_t code){
 int32_t i=glyph_index(o,code);return i>=0&&o->glyphs?o->glyphs+i:NULL;
}
bool marvel_native_paged_font_source_glyph_at(const MarvelNativePagedFont*o,size_t i,MarvelOriginalFontGlyph*out){
 if(!o||!o->prepared||!out||i>=o->source.glyph_count)return false;
 if(o->glyphs){*out=o->glyphs[i];return true;}
 if(o->packed_glyphs)return packed_decode(o,i,out);
 if(!o->compact)return false;
 int32_t values[18];values[0]=o->compact[i].code;
 for(size_t j=1;j<18;j++)values[j]=o->compact[i].fields[j-1];
 memcpy(out,values,sizeof values);return true;
}
bool marvel_native_paged_font_glyph_read(const MarvelNativePagedFont*o,int32_t code,MarvelOriginalFontGlyph*out){
 int32_t i=glyph_index(o,code);return i>=0&&marvel_native_paged_font_source_glyph_at(o,(size_t)i,out);
}
bool marvel_native_paged_font_measure_glyph(const MarvelNativePagedFont*o,int32_t code,bool baseline,float*w,float*h){
 if(!w||!h)return false;
 MarvelOriginalFontGlyph g;if(!marvel_native_paged_font_glyph_read(o,code,&g))return false;
 *w=(float)g.zone[2];*h=(float)(baseline?-g.offset_y:g.zone[3]);if(*h<0)*h=0;return true;
}
bool marvel_native_paged_font_frame_begin(MarvelNativePagedFont*o){
 if(!marvel_native_paged_font_live(o)||o->frame_open||o->clock==UINT64_MAX)return false;
 o->frame_open=true;++o->clock;return true;
}
bool marvel_native_paged_font_frame_end(MarvelNativePagedFont*o){
 if(!o||!o->frame_open)return false;
 for(size_t i=0;i<o->tile_count;i++)o->tiles[i].pinned=false;
 o->frame_open=false;return true;
}
bool marvel_native_paged_font_acquire_piece(MarvelNativePagedFont*o,const MarvelPagedFontPiece*p,const C3D_Tex**out){
 if(!marvel_native_paged_font_live(o)||!o->frame_open||!p||!out||p->source_page>=o->page_count)return false;
 const MarvelNativeFontPage*page=o->pages+p->source_page;
 size_t columns=((size_t)page->extent.width+MARVEL_FONT_TILE_SIZE-1)/MARVEL_FONT_TILE_SIZE;
 if(p->tile_x>=columns||p->tile_y>=((size_t)page->extent.height+MARVEL_FONT_TILE_SIZE-1)/MARVEL_FONT_TILE_SIZE)return false;
 MarvelNativeFontTile*t=o->tiles+page->first_tile+p->tile_y*columns+p->tile_x;
 if(t->page!=p->source_page||p->local_x<0||p->local_y<0||p->width<=0||p->height<=0||
    (size_t)p->local_x>t->source_width||(size_t)p->local_y>t->source_height||
    (size_t)p->width>t->source_width-(size_t)p->local_x||(size_t)p->height>t->source_height-(size_t)p->local_y)return false;
 if(!t->live){
   if(t->decoded_bytes>o->cache_budget)return false;
   while(o->resident_bytes>o->cache_budget-t->decoded_bytes){
     MarvelNativeFontTile*old=NULL;
     for(size_t i=0;i<o->tile_count;i++)if(o->tiles[i].live&&!o->tiles[i].pinned&&
         (!old||o->tiles[i].last_use<old->last_use))old=o->tiles+i;
     if(!old)return false; /* cannot evict slices still needed this frame */
     release_tile(o,old);
   }
   if(!verify_native(t)||!dataLoadTexture(t->key,&t->texture))return false;
   dataDecodeFinish();
   if(!t->texture.data||t->texture.width!=t->width||t->texture.height!=t->height||
     (uint32_t)t->texture.fmt!=t->format||t->texture.size!=t->decoded_bytes){C3D_TexDelete(&t->texture);return false;}
   t->live=true;o->resident_bytes+=t->decoded_bytes;
 }
 t->last_use=o->clock;t->pinned=true;*out=&t->texture;return true;
}
static bool acquire(void*u,const MarvelPagedFontPiece*p){
 const C3D_Tex*t=NULL;return marvel_native_paged_font_acquire_piece(u,p,&t)&&t!=NULL;}
bool marvel_native_paged_font_acquire_glyph(MarvelNativePagedFont*o,int32_t code,MarvelOriginalGlyphLayer layer){
 MarvelOriginalFontGlyph g;
 return marvel_native_paged_font_glyph_read(o,code,&g)&&marvel_paged_font_glyph_pieces(&o->source,&g,layer,o->source_pages,o->page_count,acquire,o);
}
