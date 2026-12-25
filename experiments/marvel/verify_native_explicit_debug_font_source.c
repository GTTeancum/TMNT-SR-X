/* Host source test: caller provides actual private disc root and individually
 * approved private MFNB digests (FontList order then explicit Debug). No GPU. */
#include "marvel_frontend_font_stream_owner.h"
#include "marvel_native_font_frame_pin.h"
#include "marvel_owned_files.h"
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
int main(int argc,char**argv){
 assert(argc==11);root=argv[1];
 static const char*paths[]={"manifest/ScopeFontNutshellNews.mfnb","manifest/ScopeFontHUDNumbers.mfnb",
 "manifest/ScopeFontAverageJoe.mfnb","manifest/ScopeFontGroundhog.mfnb","manifest/ScopeFontPommeTilt.mfnb",
 "manifest/ScopeFontPommeTiltThin.mfnb","manifest/ScopeFontRivet.mfnb","manifest/ScopeFontVirtue.mfnb","manifest/ScopeFontDebug.mfnb"};
 MarvelFrontendFontManifestSpec spec[9];for(size_t i=0;i<9;i++)spec[i]=(MarvelFrontendFontManifestSpec){paths[i],argv[i+2],4u*1024u*1024u,1048576u};
 MarvelFrontendFontStreamOwner o={0};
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
 free(rows);free(mf);free(b);assert(marvel_frontend_font_stream_release(&o));
 puts("Original FontList8 + explicit Debug AddGameFont9 PASS: stable first8, exact 3200 source glyphs/8 native slices, 15 raw pages, no GPU residency; no list-row invention.");
}
