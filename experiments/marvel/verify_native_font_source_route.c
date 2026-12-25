/* Host source test: caller provides actual private disc root and individually
 * approved private MFNB digests (FontList order then explicit Debug). No GPU. */
#include "marvel_frontend_font_stream_owner.h"
#include "marvel_native_font_frame_pin.h"
#include "marvel_owned_files.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char*root;
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
FILE*tmnx_fopen(const char*p,const char*m){
 if(strncmp(p,"D:/Marvel/",10))return NULL;
 char path[1024];int n=snprintf(path,sizeof path,"%s/Marvel/%s",root,p+10);
 return n>0&&(size_t)n<sizeof path?fopen(path,m):NULL;
}
void*dataReadFile(const char*k,size_t*out){
 char path[1024];int n=snprintf(path,sizeof path,"%s/MarvelNative/%s",root,k);
 if(n<0||(size_t)n>=sizeof path)return NULL;
 FILE*f=fopen(path,"rb");if(!f)return NULL;
 if(fseek(f,0,SEEK_END)){fclose(f);return NULL;}long l=ftell(f);
 if(l<=0||fseek(f,0,SEEK_SET)){fclose(f);return NULL;}
 void*b=malloc((size_t)l);if(!b||fread(b,1,(size_t)l,f)!=(size_t)l){free(b);fclose(f);return NULL;}
 assert(!fclose(f));*out=(size_t)l;return b;
}
void C3D_TexDelete(C3D_Tex*t){(void)t;assert(!"no GPU in metadata test");}
/* Host route fixture only (not a real product singleton). Independently
 * records exact bytes/extent and rejects missing or changed occurrence. */
typedef struct RouteRow {
 char key[256];uint8_t sha[32];size_t extent;MarvelFrontendFontSourceKind kind;
} RouteRow;
typedef struct RouteFixture {RouteRow rows[25],pending;size_t count;bool live;} RouteFixture;
static bool canon(MarvelCookedBytes k,char out[256]){
 if(!k.data||!k.size||k.size>=256)return false;
 for(size_t i=0;i<k.size;i++){if(!k.data[i])return false;out[i]=(char)(k.data[i]=='\\'?'/':k.data[i]);}
 out[k.size]=0;return true;
}
static bool begin_route(void*u,MarvelCookedBytes k,MarvelFrontendFontSourceKind kind,uint64_t g,uint64_t*m){
 RouteFixture*f=u;
 if(!f->live||g!=1||!m||*m||f->pending.key[0]||f->count>=25||!canon(k,f->pending.key))return false;
 f->pending.kind=kind;*m=777;
 return (!f->count)==(kind==MARVEL_FONT_SOURCE_LIST_FORCE_GLOBAL);
}
static bool accept_route(void*u,MarvelCookedBytes k,MarvelFrontendFontSourceKind kind,uint64_t g,uint64_t m,MarvelCookedBytes b){
 RouteFixture*f=u;char n[256];
 if(!f->live||g!=1||m!=777||!canon(k,n)||strcmp(n,f->pending.key)||kind!=f->pending.kind||!b.data||!b.size)return false;
 for(size_t i=0;i<f->count;i++)if(!strcmp(n,f->rows[i].key))return false;
 f->pending.extent=b.size;marvel_source_sha256(b.data,b.size,f->pending.sha);
 f->rows[f->count++]=f->pending;f->pending=(RouteRow){0};return true;
}
static bool owns_route(void*u,MarvelCookedBytes k,MarvelFrontendFontSourceKind kind,uint64_t g,uint64_t m,const uint8_t sha[32],size_t n){
 RouteFixture*f=u;char key[256];
 if(!f->live||g!=1||m!=777||!canon(k,key))return false;
 for(size_t i=0;i<f->count;i++){RouteRow*r=f->rows+i;
  if(!strcmp(r->key,key))return r->kind==kind&&r->extent==n&&!memcmp(r->sha,sha,32);
 }
 return false;
}
int main(int argc,char**argv){
 assert(argc==11);root=argv[1];
 static const char*paths[]={"manifest/ScopeFontNutshellNews.mfnb","manifest/ScopeFontHUDNumbers.mfnb",
 "manifest/ScopeFontAverageJoe.mfnb","manifest/ScopeFontGroundhog.mfnb","manifest/ScopeFontPommeTilt.mfnb",
 "manifest/ScopeFontPommeTiltThin.mfnb","manifest/ScopeFontRivet.mfnb","manifest/ScopeFontVirtue.mfnb","manifest/ScopeFontDebug.mfnb"};
 MarvelFrontendFontManifestSpec spec[9];for(size_t i=0;i<9;i++)spec[i]=(MarvelFrontendFontManifestSpec){paths[i],argv[i+2],4u*1024u*1024u,1048576u};
 MarvelFrontendFontStreamOwner o={0};RouteFixture route={.live=true};
 MarvelFrontendFontSourceRoute source_route={&route,begin_route,accept_route,owns_route};
 assert(marvel_frontend_font_stream_bind_source_route(&o,&source_route));
 assert(marvel_frontend_font_stream_prepare(&o,key("Global\\Fonts"),1,spec,8,9u*1048576u));
 assert(o.manager.authored_list_count==8&&o.manager.capacity==8&&!o.manager.debug_added);
 const MarvelNativePagedFont *old=o.manager.fonts;
 assert(marvel_native_font_manager_index(&o.manager,key("Debug"))==0);
 assert(marvel_frontend_font_stream_add_debug(&o,spec+8));
 assert(o.manager.fonts==old&&o.manager.authored_list_count==8&&o.manager.capacity==9&&o.manager.debug_added&&o.verified_fonts==9&&o.verified_pages==15);
 assert(!marvel_frontend_font_stream_add_debug(&o,spec+8)&&marvel_frontend_font_stream_live(&o));
 MarvelNativePagedFont*f=marvel_frontend_font_stream_read(&o,key("Debug"));
 assert(f==o.manager.fonts+8&&f->font_index==SIZE_MAX&&f->source.glyph_count==3200&&f->tile_count==8&&f->page_count==1&&f->source.font_size==8&&f->source.space_size==4);
 assert(f->source_pages[0].width==4096&&f->source_pages[0].height==155&&f->font_list.count==8);
 size_t cap=262144,mn=0;uint8_t*b=malloc(cap);assert(b);MarvelCookedBytes source;
 MarvelXboxOwnedFiles file={.compressed_limit=cap};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&file);
 assert(marvel_cooked_open_typed(key("Fonts\\DebugSettings"),&ops,o.path,sizeof o.path,b,cap,o.window,sizeof o.window,&source)==MARVEL_COOKED_CONTENT_OK);
 void*mf=dataReadFile(paths[8],&mn);assert(mf);
 MarvelNativePagedFont reject={0};assert(!marvel_native_paged_font_prepare(&reject,(MarvelCookedBytes){mf,mn},o.actual_list,source,1,1048576));
 MarvelNativePagedFont trunc={0};assert(!marvel_native_paged_font_prepare_debug(&trunc,(MarvelCookedBytes){mf,mn-1},o.actual_list,source,1,1048576));
 MarvelOriginalFontGlyph *rows=calloc(3200,sizeof *rows);uint8_t seen[8192];MarvelOriginalGameFont actual;
 assert(rows&&marvel_original_game_font_read(source,rows,3200,seen,&actual));
 for(size_t i=0;i<3200;i++){MarvelOriginalFontGlyph g;assert(marvel_native_paged_font_source_glyph_at(f,i,&g)&&!memcmp(&g,rows+i,sizeof g));}
 MarvelNativeFontFramePinSnapshot q;assert(marvel_native_font_manager_frame_pin_snapshot(&o.manager,&q)&&q.fonts==9&&!q.resident_bytes);
 assert(marvel_native_font_manager_frame_begin(&o.manager)&&marvel_native_font_manager_frame_end(&o.manager));
 assert(route.count==25&&!route.pending.key[0]);
 size_t list=0,fonts=0,pages=0;
 for(size_t i=0;i<route.count;i++){list+=route.rows[i].kind==MARVEL_FONT_SOURCE_LIST_FORCE_GLOBAL;fonts+=route.rows[i].kind==MARVEL_FONT_SOURCE_GAME_DEFAULT;pages+=route.rows[i].kind==MARVEL_FONT_SOURCE_TEXTURE_DEFAULT;}
 assert(list==1&&fonts==9&&pages==15);
 route.live=false;assert(!marvel_frontend_font_stream_live(&o));route.live=true;assert(marvel_frontend_font_stream_live(&o));
 free(rows);free(mf);free(b);assert(marvel_frontend_font_stream_release(&o));
 puts("Original FontList8 + explicit Debug AddGameFont9 PASS: stable first8, exact 3200 source glyphs/8 native slices, 15 raw pages, no GPU residency; no list-row invention. Independent route fixture exact 1 forced list/9 game-font/15 raw texture occurrences and retirement rejection.");
}
